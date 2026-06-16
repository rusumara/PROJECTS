# Converts audio.wav to a C array for Arduino
with open("file_example_WAV_1MG.wav", "rb") as f:
    data = f.read()

with open("audio_array.h", "w") as f:
    f.write("const uint8_t audio[] = {")
    for i, b in enumerate(data):
        if i % 16 == 0:
            f.write("\n  ")
        f.write(f"{b},")
    f.write("\n};\n")
