import serial
import struct

class PESerial():

    """
    データの形
    | 識別子(8bit) | 長さ(6bit),変数の型(2bit) | 変数、または配列 | '\n' |
    """
    """
    変数の型
    0b01: str(char), 0b10: int, 0b11:float 
    """

    @classmethod
    def write(cls, id, data, type_code = 'B'):
        # 型判定と型コードの設定
        if (type_code == 'B'):
            type_code = 0b01  # byteint
            data_bytes = b''.join(struct.pack('>B', i) for i in data) #intを1バイトのバイナリ列にエンコード
        elif (type_code == 'i'):
            type_code = 0b10  # int
            data_bytes = b''.join(struct.pack('>i', i) for i in data) # intを4バイトのバイナリ形式に変換
        elif (type_code == 'f'):
            type_code = 0b11  # float
            data_bytes = b''.join(struct.pack('>f', i) for i in data)  # floatを4バイトのバイナリ形式に変換
        else:
            return 0

        # 配列の長さ (6ビット)
        length = len(data)
        if length > 0b111111:  # 6ビット(最大63)を超える長さはサポート外
            return 0

        # ヘッダの作成: 配列の長さ(6bit) + 型コード(2bit)
        header = (length << 2) | type_code

        # パケットの組み立て: |1Byteの変数|ヘッダ|データ|改行|
        send_data = struct.pack(">B", id) + struct.pack(">B", header) + data_bytes + b'\n'

        # 整形されたデータを返す
        return send_data
    
    @classmethod
    def read(cls, read_data):
        # 受信したデータ
        id = read_data[0]
        length = read_data[1] >> 2
        type_code = read_data[1] & 0b00000011
        data_bytes = read_data[2:-1]

        if(type_code==0b01):
            data = cls.ToByteInt(data_bytes, length)
            type_code='B'
        elif(type_code==0b10):
            data = cls.ToInt(data_bytes, length)
            type_code='i'
        elif(type_code==0b11):
            data = cls.ToFloat(data_bytes, length)
            type_code='f'
        else:
            data = 0
            type_code = 0

        return id, data, type_code
    
    @staticmethod
    def ToByteInt(data_bytes, length):
        if(len(data_bytes) != length):
            data = 0
        else:
            data = [
                data_bytes[i]
                for i in range(0, len(data_bytes))
            ]
        return data

    @staticmethod
    def ToInt(data_bytes, length):
        if(len(data_bytes) != length*4):
            data = 0
        else:
            data = [
                struct.unpack('>i', data_bytes[i:i+4])[0]
                for i in range(0, len(data_bytes), 4)
            ]
        return data
    
    @staticmethod
    def ToFloat(data_bytes, length):
        if(len(data_bytes) != length*4):
            data = 0
        else:
            data = [
                struct.unpack('>f', data_bytes[i:i+4])[0]
                for i in range(0, len(data_bytes), 4)
            ]
        return data

class PC_PESerial():
    # Protocol Enhanced Serial
    def __init__(self, port, baudrate=9600, timeout=1):
        """
        カスタムシリアル通信ライブラリの初期化
        :param port: シリアルポート名 (例: 'COM3', '/dev/ttyUSB0')
        :param baudrate: 通信速度 (デフォルト: 9600)
        :param timeout: タイムアウト時間 (秒, デフォルト: 1)
        """
        self.port = port
        self.baudrate = baudrate
        self.timeout = timeout
        self.serial = None

        self.open()

        self.input_index = 0
        self.input_lenght = 255
        self.read_data = [None] * 255

    def __del__(self):
        self.close()

    def open(self):
        """シリアルポートを開く"""
        self.serial = serial.Serial(
            port=self.port,
            baudrate=self.baudrate,
            timeout=self.timeout
        )
        print(f"Serial port {self.port} opened.")

    def close(self):
        """シリアルポートを閉じる"""
        if self.serial and self.serial.is_open:
            self.serial.close()
            print(f"Serial port {self.port} closed.")

    def write(self, id, data, type_code = 'B'):
        if not self.serial or not self.serial.is_open:
            raise Exception("Serial port is not open.")

        send_data = PESerial.write(id, data, type_code)
        # シリアルポートに送信
        self.serial.write(send_data)

    def read(self):
        if not self.serial or not self.serial.is_open:
            raise Exception("Serial port is not open.")

        # データを改行まで受信
        while(1):
            if(self.serial.in_waiting != 0):
                self.read_data[self.input_lengthinput_index] = self.serial.read(1)
                if(input[self.input_index]=='\n' and self.input_index == self.input_length):
                    self.input_index = 0
                    self.input_length = 255
                    return PESerial.read(self.read_data)
                elif(self.input_index == 1):
                    self.input_length =  (input[1]>>2) + 2 if (input[1] & 0b11) == 0b01 else (input[1]>>2)*4 + 2
                elif(self.input_index >= self.input_length):
                    self.input_index = 0
                    self.input_length = 255
                    return 0
                else:
                    self.input_index = self.input_index + 1
            else:
                return 0

