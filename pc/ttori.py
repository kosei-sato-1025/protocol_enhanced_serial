"""
from PESerial import PECore

print(PECore.read(PECore.write(0xFF, [0xEE, 0xFE, 3], 'B')))
"""


from PESerial import PESerial

mbed = PESerial('/dev/tty.usbmodem1102', 9600, 1)
sum = [0,0]
while(1):
    get_odom = mbed.Read()
    #print(get_odom)
    if(get_odom != False):
        _, odom, _ = get_odom
        sum[0] += odom[0]
        sum[1] += odom[1]
        print(sum)


