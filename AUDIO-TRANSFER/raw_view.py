import serial

ser = serial.Serial("COM4", 115200)

while True:
    b = ser.read(1)
    if b:
        print(int.from_bytes(b, 'big'))
