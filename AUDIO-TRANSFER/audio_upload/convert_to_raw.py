from pydub import AudioSegment
from pydub.utils import which

# tell pydub where ffmpeg is (optional safety)
AudioSegment.converter = which("ffmpeg")

# Correct, absolute paths
INPUT = r"C:\Users\Mara\Documents\PlatformIO\Projects\AudioUIploader\data\file_example_WAV_1MG.wav"
OUTPUT = r"C:\Users\Mara\Documents\PlatformIO\Projects\AudioUIploader\data\audio.raw"

# Load, convert, export
sound = AudioSegment.from_file(INPUT, format="wav")
sound = sound.set_channels(1)
sound = sound.set_frame_rate(8000)
sound = sound.set_sample_width(1)
sound.export(OUTPUT, format="raw")

print("✅ Created:", OUTPUT)
