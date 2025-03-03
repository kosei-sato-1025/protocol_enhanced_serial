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

def RxIrq():
    rmsg = mbed.Read()
    if(rmsg!=False):
        print(rmsg)

mbed = PESerial('/dev/tty.usbmodem1102', 921600, 1)
mbed.Attach(RxIrq)

n=0

while(1):
    AdjustCycle(0.01)
    n=n+1
    print(n)
    mbed.Write(0x00, [n,1,2,3,4,5,6,7,8,9,10,11,12,13,141,5,16,17,18,19,20], 'f') #書き込み方法