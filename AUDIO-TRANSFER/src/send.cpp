// send.cpp

#include <SPI.h> 
#include <FS.h> 
#include <Arduino.h> 
#include <LittleFS.h>

// Define the buffer size and the file path
const int BUFFER_SIZE = 1024;
byte audioBuffer[BUFFER_SIZE];
const char* AUDIO_FILE = "/audio.raw";

// NOTE: We must use the SS_PIN defined in the main .ino file.
// If you cannot include the .ino file's definitions, you need to 
// define the SS pin again here or pass it as an argument.
// Assuming your SS pin is D4 for this file's logic as it was in your original code:
const int SS_PIN_AUDIO = D8; // **CRITICAL: ENSURE THIS IS YOUR CORRECT SS PIN**

// Function to handle reading and sending the audio
void sendAudioFile() {
  // Open the file for reading
  // WARNING: SPIFFS is deprecated. Consider LittleFS.
  File audioFile = LittleFS.open("/audio.raw", "r");
  if (!audioFile) {
    Serial.println("❌ Failed to open audio.raw for reading");
    return;
  }
  Serial.println("Starting audio transmission...");
  
  // Keep reading and sending chunks until the end of the file
  while (audioFile.available()) {
    // 1. Read a chunk of data into the buffer
    size_t bytesRead = audioFile.read(audioBuffer, BUFFER_SIZE);
    
    // 2. Begin SPI transfer handshake
    digitalWrite(SS_PIN_AUDIO, LOW); // Assert SS (Slave Select) - Tells FPGA to listen
    
    // 3. Send all bytes in the buffer
    for (size_t i = 0; i < bytesRead; i++) {
      SPI.transfer(audioBuffer[i]);
    }
    
    // 4. End SPI transfer handshake
    digitalWrite(SS_PIN_AUDIO, HIGH); // De-assert SS - Tells FPGA the transfer is complete
  }
  
  audioFile.close();
  Serial.println("✅ Audio transmission finished.");
}

// *** DELETE THE ENTIRE setup() and loop() functions from here! ***
// void setup() { ... } 
// void loop() { ... }