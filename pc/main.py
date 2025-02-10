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


mbed = PESerial('/dev/tty.usbmodem1102', 115200, 1)

n = 0

while(1):
    AdjustCycle(0.01)

    if(n>=60000):
        n=0
    else:
        n+=1
    mbed.Write(0x00, [n], 'i') #書き込み方法

    rmsg = mbed.Read() #読み込み方法
    if(rmsg != False):
        print(rmsg)