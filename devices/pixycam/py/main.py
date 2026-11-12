from serial import Serial
import os
import sys
import time



def main():
    if len(sys.argv) != 3:
        print("USAGE: python serial.py PORT BAUD")
        exit()

    port = sys.argv[1]
    baud_rate = int(sys.argv[2])

    write_serial_byte(port, baud_rate)



def write_serial_byte(port: str, baud: int):
    with Serial(port, baud, timeout=1) as ser:
        write_bytes = [0xae, 0xc1, 0x0e, 0x00]
        ser.write(write_bytes)

        # Sleep for a bit to wait for bytes to be written back
        time.sleep(1)

        if ser.in_waiting > 0:
            raw_data = ser.readline()
            print(f"Recieved: {raw_data}")
        else:
            print("No data given")




if __name__ == "__main__":
    main()