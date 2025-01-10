import serial
import struct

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
        self.input_buffer = b''

        self.Open()

    def __del__(self):
        self.Close()

    def Open(self):
        """シリアルポートを開く"""
        if not self.serial or not self.serial.is_open:
            self.serial = serial.Serial(port=self.port, baudrate=self.baudrate, timeout=self.timeout)
            print(f"Serial port {self.port} opened.")

    def Close(self):
        """シリアルポートを閉じる"""
        if self.serial and self.serial.is_open:
            self.serial.close()
            print(f"Serial port {self.port} closed.")

    def Write(self, id, data, type_code='B'):
        """データをシリアルポートに送信"""
        if not self.serial or not self.serial.is_open:
            raise RuntimeError("Serial port is not open.")

        send_data = self.Encode(id, data, type_code)
        if send_data == False:
            return False
        else:
            return self.serial.write(send_data)

    def Read(self):
        """シリアルポートからデータを受信"""
        if not self.serial or not self.serial.is_open:
            raise RuntimeError("Serial port is not open.")
        
        while(1):
            if(self.serial.in_waiting != 0):
                self.input_buffer = self.input_buffer + self.serial.readline()
                if(len(self.input_buffer)<1):
                    continue
                length =  (self.input_buffer[1]>>2) + 3 if (self.input_buffer[1] & 0b11) == 0b01 else (self.input_buffer[1]>>2)*4 + 3
                if(length == len(self.input_buffer)):
                    data =  self.Decode(self.input_buffer)
                    self.input_buffer  = b''
                    return data
                elif(length < len(self.input_buffer)):
                    self.input_buffer  = b''
            else:
                return False

    def Encode(self, id, data, type_code='B'):
        """データをエンコードして送信可能な形式に変換"""
        type_map = {'B': (0b01,'>B'), 'i': (0b10,'>i'), 'f': (0b11,'>f')}

        if type_code not in type_map:
            return False

        type_code_bin, struct_fmt = type_map[type_code]

        data_bytes = b''.join(struct.pack(struct_fmt, d) for d in data)

        length = len(data)
        if length > 0b111111:  # 最大63
            return False

        header = (length << 2) | type_code_bin
        return struct.pack(">B", id) + struct.pack(">B", header) + data_bytes + b'\n'

    def Decode(self, read_data):
        """受信したデータをデコード"""
        id = read_data[0]
        header = read_data[1]
        length = header >> 2
        type_code_bin = header & 0b11
        data_bytes = read_data[2:-1]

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
