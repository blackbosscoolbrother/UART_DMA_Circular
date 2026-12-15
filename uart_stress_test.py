
import serial
import time

PORT = "COM13"
BAUDRATE = 115200
TOTAL_BYTES = 115200

data = bytes(i % 256 for i in range(TOTAL_BYTES))

with serial.Serial(PORT, BAUDRATE, timeout=1) as ser:
    time.sleep(0.2)

    start = time.perf_counter()

    sent = ser.write(data)
    ser.flush()

    elapsed = time.perf_counter() - start

    print(f"发送字节数: {sent}")
    print(f"发送耗时: {elapsed:.3f} s")
    print("发送完成")
