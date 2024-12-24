"""
from PESerial import PECore

print(PECore.read(PECore.write(0xFF, [0xEE, 0xFE, 3], 'B')))
"""


from PESerial import PESerial

mbed = PESerial('/dev/tty.usbmodem1102', 9600, 1)
while(1):
    mbed.Write(0xFF, [0xEE, 0xFE, 0x0a, 0x0a], 'B')
    print(mbed.Read())

# mbed = PESerial('/dev/tty.usbmodem1102', 9600, 1)
# print(mbed.Decode(mbed.Encode(0xFF, [0.25, -100000, 0x33, 0x55], 'f')))


