import serial

# serial = serial.Serial('/dev/tty.usbmodem1102', 9600)

# input_buffer = b''
# input_buffer_index = 0
# input_expected_length = 255

# while(1):
#     if serial.in_waiting > 0:
#         input_buffer = input_buffer + serial.read(1)
#         print(input_buffer)
#         byte = input_buffer[input_buffer_index]

#         if input_buffer_index == input_expected_length and byte == 0x0a:
#             input_buffer = b''
#             input_buffer_index = 0
#             input_expected_length = 255

#         elif input_buffer_index == 1:
#             header = input_buffer[1]
#             input_expected_length = (
#                 (header >> 2) + 2
#                 if (header & 0b11) == 0b01
#                 else (header >> 2) * 4 + 2
#             )
#         else:
#             input_buffer_index += 1


# データを改行まで受信
# a = b''
# while(1):
#     if(serial.in_waiting != 0):
#         a = a + serial.readline()
#         length =  (a[1]>>2) + 3 if (a[1] & 0b11) == 0b01 else (a[1]>>2)*4 + 3
#         if(length == len(a)):
#             print(a)
#             a = b''
#         elif(length < len(a)):
#             a = b''

# a = b''
# while(1):
#     if(serial.in_waiting != 0):
#         a = serial.readline()
#         print(a)

a = b'\n'

print('\n')
