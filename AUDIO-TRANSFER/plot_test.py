import numpy as np
from scipy.io import wavfile
from scipy.fft import fft
import struct

# --- Audio File Parameters (MUST match your FPGA output) ---
FILE_PATH = 'audio.raw'
SAMPLE_RATE = 44100    # Samples per second (Common: 44100, 48000)
BIT_DEPTH = 16         # Bits per sample (e.g., 16-bit signed integer)
CHUNK_SIZE = 4096      # Number of samples for each FFT window (power of 2)

# --- Standard Musical Note Frequencies ---
# This dictionary maps note numbers (where 69 is A4) to note names.
# A4 (440Hz) is MIDI note 69.
def freq_to_note(freq):
    """Converts a frequency in Hz to a MIDI note number and name."""
    if freq < 20: # Ignore very low frequencies (likely noise/DC)
        return None, None
    
    # Calculate MIDI note number using the formula: N = 69 + 12 * log2(f / 440 Hz)
    midi_note_number = round(69 + 12 * np.log2(freq / 440.0))
    
    # Map MIDI number back to note name
    NOTE_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]
    note_name = NOTE_NAMES[midi_note_number % 12]
    octave = midi_note_number // 12 - 1
    
    # Check if the calculated frequency is close to the expected frequency for that MIDI note
    expected_freq = 440.0 * (2.0**((midi_note_number - 69) / 12.0))
    
    if abs(freq - expected_freq) / freq > 0.05: # 5% tolerance
        return None, None # Frequency is too far from a standard note

    return f"{note_name}{octave}", midi_note_number

# --- Main Processing Logic ---

def process_raw_audio(file_path, sample_rate, bit_depth, chunk_size):
    """Reads raw PCM file and prints detected musical notes."""
    
    # Determine the data type for reading (assuming signed integers)
    if bit_depth == 16:
        dtype = np.int16
        bytes_per_sample = 2
    elif bit_depth == 8:
        # Note: 8-bit PCM is typically unsigned, but we'll stick to 16-bit signed for standard quality.
        dtype = np.int8 
        bytes_per_sample = 1
    else:
        print(f"Error: Unsupported bit depth {bit_depth}. Use 16.")
        return

    print(f"Processing '{file_path}' (Sample Rate: {sample_rate} Hz, Bit Depth: {bit_depth}-bit)")

    try:
        # 1. Read the entire raw binary file into a numpy array
        raw_data = np.fromfile(file_path, dtype=dtype)
    except FileNotFoundError:
        print(f"Error: File '{file_path}' not found.")
        return

    total_samples = len(raw_data)
    
    print(f"Total Samples Read: {total_samples}")
    
    detected_notes = []

    # 2. Process data in chunks
    for i in range(0, total_samples - chunk_size, chunk_size):
        chunk = raw_data[i:i + chunk_size]
        
        # Apply a window function (e.g., Hanning) to reduce spectral leakage
        window = np.hanning(chunk_size)
        windowed_chunk = chunk * window
        
        # Compute the Fast Fourier Transform (FFT)
        yf = fft(windowed_chunk)
        
        # We only care about the first half of the FFT result (the positive frequencies)
        N = chunk_size
        T = 1.0 / sample_rate
        xf = np.fft.fftfreq(N, T)[:N//2]
        power = np.abs(yf[0:N//2]) # Get magnitude (power) of the frequencies

        # Find the dominant frequency (the one with the highest power)
        dominant_index = np.argmax(power[1:]) + 1 # +1 to skip the DC component at index 0
        dominant_freq = xf[dominant_index]

        # Convert frequency to musical note
        note_name, midi_note_number = freq_to_note(dominant_freq)
        
        if note_name and (not detected_notes or note_name != detected_notes[-1]):
            # Print new note only if it's different from the last one
            time_sec = i / sample_rate
            print(f"[{time_sec:.3f}s] Note: {note_name} (Freq: {dominant_freq:.2f} Hz)")
            detected_notes.append(note_name)

    print("\n--- Summary ---")
    print("Detected Notes Sequence:", " ".join(detected_notes))

if __name__ == "__main__":
    process_raw_audio(FILE_PATH, SAMPLE_RATE, BIT_DEPTH, CHUNK_SIZE)