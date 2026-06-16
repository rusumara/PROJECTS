import serial
import numpy as np
import sys

# ========== CONFIG ==========
PORT = "COM6"          # Basys3 UART COM port
BAUD = 115200
SAMPLE_RATE = 8000     # Hz (rough estimate)
BLOCK_SIZE = 1024  # bytes per read
window = np.hanning(BLOCK_SIZE)  # Apply a Hanning window to reduce spectral leakage


# ========== NOTE MAPPING ==========
NOTE_FREQS = {
    'C4': 261.63, 'C#4': 277.18, 'D4': 293.66, 'D#4': 311.13,
    'E4': 329.63, 'F4': 349.23, 'F#4': 369.99, 'G4': 392.00,
    'G#4': 415.30, 'A4': 440.00, 'A#4': 466.16, 'B4': 493.88,
    'C5': 523.25, 'C#5': 554.37, 'D5': 587.33, 'D#5': 622.25,
    'E5': 659.25, 'F5': 698.46, 'F#5': 739.99, 'G5': 783.99,
    'G#5': 830.61, 'A5': 880.00
}

def freq_to_note(freq):
    if freq <= 0:
        return None
    return min(NOTE_FREQS.keys(), key=lambda n: abs(NOTE_FREQS[n] - freq))


# try:
#     ser = serial.Serial(PORT, BAUD, timeout=1)
#     print(f"Listening on {PORT} @ {BAUD} baud...")
# except serial.SerialException as e:
#     print("🔴 FATAL ERROR: Could not open serial port.")
#     print(f"Reason: {e}")
#     sys.exit(1)

# while True:
#     try:
#         data = ser.read(BLOCK_SIZE)
#         print(f"len={len(data)}  data={data}")
#         # if you get a lot of len=0 -> FPGA sends nothing
#         # if you get stuff like b'OK\r\n' -> it’s text, not raw audio

#     except KeyboardInterrupt:
#         print("Stopping...")
#         break


# ========== SERIAL ==========
try:
    ser = serial.Serial(PORT, BAUD, timeout=1)
    print(f"Listening on {PORT} @ {BAUD} baud...")
except serial.SerialException as e:
    print("🔴 FATAL ERROR: Could not open serial port.")
    print(f"Reason: {e}")
    print("\nTroubleshooting Steps:")
    print("1. Check if the port name is correct (e.g., COM6).")
    print("2. Make sure no other program (like PuTTY or Arduino Monitor) is using the port.")
    print("3. Ensure the Basys3 board is powered on and connected.")
    sys.exit(1)



# ... (lines after the serial setup) ...

# while True:
#     try:
#         data = ser.read(BLOCK_SIZE)
        
#         # We need a line to check for the crash BEFORE the NumPy array processing
#         # This will prove if the crash is from the serial port or NumPy/FFT
#         print(f"DEBUG: Read {len(data)} bytes successfully.")
        
#         if not data:
#             continue

#         # FFT processing starts here (keep the rest of the original code)
#         samples = np.frombuffer(data, dtype=np.uint8).astype(np.float32) - 128
#         N = len(samples) 

#         # ... (rest of the FFT/note detection logic) ...
        
        
#     except KeyboardInterrupt:
#         print("\nStopping the listener...")
#         break

#     # CATCH ALL ERRORS AND PRINT THEM
#     except Exception as e:
#         print(f"\n🔴 CRASH DETECTED: An unexpected error occurred.")
#         print(f"Error Type: {type(e).__name__}")
#         print(f"Error Message: {e}")
#         break

# ser.close()
# print("Serial port closed. Exiting.")
silent_blocks=0
while True:
    try:
        data = ser.read(BLOCK_SIZE)
        if not data or len(data)<BLOCK_SIZE:
            silent_blocks+=1
            if silent_blocks>10:
                print("\nNo data received for a while.")
                break
            continue
       
        if len(data)< BLOCK_SIZE:
            continue # wait until we have enough data
        if not data:
            continue
        # raw bytes are converted into an array of 8 bit integers 
        samples = np.frombuffer(data, dtype=np.uint8).astype(np.float32) - 128
        N = len(samples)  #The values are then converted to floating-point numbers and shifted by subtracting 128. This transforms the audio samples from the unsigned range of 0-255 (common for low-cost ADCs) into a signed, zero-centered range of -128 to 127, which is required for standard signal processing.
        if N!= BLOCK_SIZE:
            print(f"Warning: Expected {BLOCK_SIZE} samples, but got {N}.")
            continue
        samples=samples * window
        #continue

        # FFT
        fft = np.fft.fft(samples)
        freqs = np.fft.fftfreq(N, 1 / SAMPLE_RATE)

        # Get positive frequency magnitudes and normalize
        magnitude = np.abs(fft[:BLOCK_SIZE // 2]) 

        # Find dominant frequency (ignoring the DC component at index 0)
        idx = np.argmax(magnitude[1:]) + 1  # skip DC component

        # Calculate frequency & note
        freq = abs(freqs[idx])
        note = freq_to_note(freq)
        mag_value = magnitude[idx]

        # --------------------------
        # DECISION LOGIC
        # --------------------------
        if note and mag_value > 50.0: # Adjusted threshold for 1024 block size
            print(f"✅ Note: {note} ({freq:.1f} Hz)")
        else:
            # Helpful for seeing if it's just silence
            sys.stdout.write(".") 
            sys.stdout.flush()
        # if note:
        #     if mag_value > 1.0:   # <-- tweak this threshold as needed
        #         print(f"✅ Note: {note}")
        #     else:
        #         print("... (Below detection threshold)")
        # else:
        #     print("... (No close note match)")
        silent_blocks=0
    except KeyboardInterrupt:
        print("\nStopping the listener...")
        break

    except Exception as e:
        print(f"\nAn error occurred: {e}")
        break

ser.close()
print("Serial port closed. Exiting.")
