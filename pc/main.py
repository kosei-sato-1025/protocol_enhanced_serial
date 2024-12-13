"""
from PESerial import PECore

print(PECore.read(PECore.write(0xFF, [0xEE, 0xFE, 3], 'B')))
"""


from PESerial import PESerial

mbed = PESerial('/dev/tty.usbmodem1102', 9600, 1)
while(1):
    mbed.write(0xFF, [0xEE, 0xFE, 0x33, 0x55], 'B')
    print(mbed.read())



