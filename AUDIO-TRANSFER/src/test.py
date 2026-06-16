import serial
import time
import serial.tools.list_ports

PORT_NAME = "COM6"
BAUD_RATE = 115200

print(f"\nAttempting to open {PORT_NAME} at {BAUD_RATE}...")
try:
    # Set a very short timeout to ensure the read is almost non-blocking
    with serial.Serial(PORT_NAME, BAUD_RATE, timeout=0.05) as ser: 
        print(f"✅ {PORT_NAME} opened successfully. Waiting for data...")
        
        # Test loop: read 100 times quickly
        for i in range(100):
            
            # Reads ALL bytes currently waiting in the buffer
            data = ser.read_all() 
            
            if data:
                print(f"\n--- Iteration {i+1} ---")
                print(f"✅ Received {len(data)} bytes: {data.hex()}")
                
                # Attempt to decode the data
                try:
                    decoded_text = data.decode('ascii', errors='ignore')
                    print(f"  Decoded: **{decoded_text.strip()}**")
                except Exception:
                    # If it's not text, print the raw bytes/hex
                    pass
                
                # If we get data, print and break to show success
                # continue the loop to keep reading all data
            else:
                # Use \r to overwrite the line and keep the output clean
                print(f"⏳ Nothing yet... ({i+1}/100)", end='\r', flush=True) 
            
            # Short sleep to give the CPU a break and allow the buffer to fill slightly
            time.sleep(0.01)

except serial.SerialException as e:
    print(f"\n❌ FAILED to connect to {PORT_NAME}: {e}")
except Exception as e:
    print(f"\n❌ An unexpected error occurred: {e}")

print("\nTest finished.")