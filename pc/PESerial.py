import serial
import struct
import serial.threaded

class PESerial:
    """
    データフォーマット:
    | 識別子(8bit) | 長さ(6bit), 型(2bit) | データ | '\n' |
    型:
    - 0b01: byte (char)
    - 0b10: int
    - 0b11: float
    """

    def __init__(self, port, baudrate=9600, timeout=1):
        """
        プロトコル拡張シリアル通信ライブラリの初期化
        :param port: シリアルポート名 (例: 'COM3', '/dev/ttyUSB0')
        :param baudrate: 通信速度 (デフォルト: 9600)
        :param timeout: タイムアウト時間 (秒, デフォルト: 1)
        """
        self.port = port
        self.baudrate = baudrate
        self.timeout = timeout
        self.serial = None

        self.END = b'\x23'
        self.ESC = b'\x24'
        self.ESC_END = b'\x25'
        self.ESC_ESC = b'\x26'
        self.escape_mode = 0
        self.MAX_LEN = 256
        self.input_buf = [0] * self.MAX_LEN
        self.input_sp = 0
        self.read_row_data = []
        self.reader_thread = None
        self.RxIrqFPtr=None

        self.Open()

    def __del__(self):
        self.Close()

    def Open(self):
        """シリアルポートを開く"""
        if not self.serial or not self.serial.is_open:
            self.serial = serial.Serial(port=self.port, baudrate=self.baudrate, timeout=self.timeout)
            print(f"Serial port {self.port} opened.")

        if not self.reader_thread:
            self.reader_thread = serial.threaded.ReaderThread(self.serial, lambda: self.SerialReader(self))
            self.reader_thread.start()

    def Close(self):
        """シリアルポートを閉じる"""
        if self.reader_thread:
            self.reader_thread.stop()
            self.reader_thread = None

        if self.serial and self.serial.is_open:
            self.serial.close()
            print(f"Serial port {self.port} closed.")
    
    def Attach(self, fptr):
        self.RxIrqFPtr = fptr

    def Detach(self):
        self.RxIrqFPtr = None

    class SerialReader(serial.threaded.Protocol):
        def __init__(self,outer):
            super().__init__()
            self.outer=outer

        def data_received(self, data):
            for byte in data:
                self.outer.input_buf[self.outer.input_sp] = byte.to_bytes(1, byteorder='big')  # 1バイト読み込む

                # 終端処理
                if self.outer.input_buf[self.outer.input_sp] == self.outer.END:
                    temp_sp = self.outer.input_sp
                    self.outer.input_sp = 0
                    self.outer.read_row_data=b''.join(self.outer.input_buf[:temp_sp])
                    if(self.outer.RxIrqFPtr != None):
                        self.outer.RxIrqFPtr()
                
                # エスケープ処理             
                elif self.outer.input_buf[self.outer.input_sp] == self.outer.ESC:
                    self.outer.escape_mode = 1

                elif self.outer.input_buf[self.outer.input_sp] == self.outer.ESC_END and self.outer.escape_mode == 1:
                    self.outer.input_buf[self.outer.input_sp] = self.outer.END
                    self.outer.input_sp += 1
                    self.outer.escape_mode = 0
            
                elif self.outer.input_buf[self.outer.input_sp] == self.outer.ESC_ESC and self.outer.escape_mode == 1:
                    self.outer.input_buf[self.outer.input_sp] = self.outer.ESC
                    self.outer.input_sp += 1
                    self.outer.escape_mode = 0

                elif self.outer.escape_mode == 1:
                    self.outer.escape_mode = 0
                    self.outer.input_sp = 0
                    return False
            
                # それ以外
                else:
                    if self.outer.input_sp >= self.outer.MAX_LEN-1:
                        self.outer.input_sp = 0
                        return False
                    
                    self.outer.input_sp += 1
        

    def ReadRowData(self):
        """シリアルポートからデータを受信"""
        if self.read_row_data != []:
            return self.read_row_data
        else:
            return False
    
    def WriteRowData(self, output):
        """データをシリアルポートに送信"""
        if not self.serial or not self.serial.is_open:
            raise RuntimeError("Serial port is not open.")
        
        for data in output:
            data = struct.pack('>B', data)
            # エスケープ処理
            if data == self.ESC:
                self.serial.write(self.ESC)
                self.serial.write(self.ESC_ESC)

            elif data == self.END:
                self.serial.write(self.ESC)
                self.serial.write(self.ESC_END)
            
            #　それ以外
            else:
                self.serial.write(data)

        # 終端処理
        self.serial.write(self.END)

    def Read(self):
        input = self.ReadRowData()

        if input == False:
            return False
        elif len(input) <= 2:
            return False

        id = input[0]
        header = input[1]
        length = header >> 2
        type_code_bin = header & 0b11
        data_bytes = input[2:]

        type_map = {0b01: ('B', '>B', 1), 0b10: ('i', '>i', 4), 0b11: ('f', '>f', 4)}

        if type_code_bin not in type_map:
            return False

        type_code, struct_fmt, byte_size = type_map[type_code_bin]

        if len(data_bytes) != length * byte_size:
            return False

        data = [
            struct.unpack(struct_fmt, data_bytes[i : i + byte_size])[0]
            for i in range(0, len(data_bytes), byte_size)
        ]

        return id, data, type_code
    
    def Write(self, id, data, type_code='B'):
        type_map = {'B': (0b01,'>B'), 'i': (0b10,'>i'), 'f': (0b11,'>f')}

        if type_code not in type_map:
            return False

        type_code_bin, struct_fmt = type_map[type_code]

        data_bytes = b''.join(struct.pack(struct_fmt, d) for d in data)

        length = len(data)
        if length > 0b111111:  # 最大63
            return False

        header = (length << 2) | type_code_bin

        output = struct.pack(">B", id) + struct.pack(">B", header) + data_bytes

        self.WriteRowData(output)