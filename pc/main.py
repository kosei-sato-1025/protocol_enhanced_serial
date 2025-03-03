from PESerial import PESerial
import time

def AdjustCycle(t_s):
    start_time = getattr(AdjustCycle, "static_count", 0)
    while True:
        now_time = time.time()
        if now_time - start_time > t_s:
            start_time = now_time
            setattr(AdjustCycle, "static_count", start_time)
            break

def RxIRQ():
    rmsg = mbed.Read() #読み込み方法
    print(rmsg)

mbed = PESerial('/dev/tty.usbmodem1102', 115200, 1)
mbed.Attach(RxIRQ)

while(1):
    AdjustCycle(0.01)

    mbed.Write(0x00, [0.1, 0.2, 0.3, 0.4], 'f') #書き込み方法
    mbed.Write(0x01, [1, 2, 3, 4], 'i') #書き込み方法