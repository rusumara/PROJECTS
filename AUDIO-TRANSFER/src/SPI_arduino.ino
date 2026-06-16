#include <SPI.h>
#include <Arduino.h>
#include <LittleFS.h>
// Define the pin for the Slave Select (CS/SS)
// D8 corresponds to GPIO15 on the ESP8266
const int SS_PIN = D8; 
const int BAUD_RATE = 115200;
const int AUDIO_SAMPLE_RATE = 8000; // 8 kHz sample rate
const long SAMPLE_INTERVAL_US = 1000000L / AUDIO_SAMPLE_RATE; // in microseconds
// Initial byte to send (0xAA = 170 decimal)
extern void sendAudioFile();

void setup() {
  // 1. Initialize Serial communication for debugging
  Serial.begin(BAUD_RATE);
  while(!Serial) {
    ; // wait for serial port to connect. Needed for native USB
  }


  if(!LittleFS.begin()){
    Serial.println("❌ Failed to mount LittleFS");
  }
  else{

  Serial.println("LittleFS mounted successfully.");
  }
  // 2. Set the Slave Select (SS) pin as an output
  pinMode(SS_PIN, OUTPUT);
  // Initially set SS high (inactive)
  digitalWrite(SS_PIN, HIGH); 

  // 3. Initialize the SPI bus
  SPI.begin();

  // 4. Set the SPI parameters (Must match FPGA/VHDL setup!)
  // VHDL typically uses:
  // - Mode 0: Clock Polarity (CPOL) 0, Clock Phase (CPHA) 0
  // - MSB first
  SPI.setBitOrder(MSBFIRST); 
  SPI.setDataMode(SPI_MODE0); 

  // Set clock speed. FPGA max speed is often lower than Arduino's.
  // Using 1 MHz is a safe starting point.
  SPI.setClockDivider(SPI_CLOCK_DIV8); // For ESP8266, 80MHz/8 = 10MHz, use a slower divider if needed.
                                        // For reliable testing, a slower clock (e.g., 500kHz to 1MHz) is best.
  // A specific low frequency can be set with SPI.setFrequency(1000000); // 1 MHz
  Serial.println("SPI master and file system initialized.");
  Serial.print("Sending audio data from LittleFS to FPGA via SPI on SS pin ");
  Serial.print(AUDIO_SAMPLE_RATE);
}


void loop(){
  File audiofile=LittleFS.open("/audio.raw","r");
  if(!audiofile){
    Serial.println("❌ Failed to open audio.raw for reading");
    delay(5000);
    return;
} 

Serial.println("Starting audio transmission...");
unsigned long lastSendTime = micros();
while(audiofile.available()){
  // Ensure we maintain the correct sample rate timing
  while(micros() - lastSendTime < SAMPLE_INTERVAL_US){
    // Busy wait
  }
  lastSendTime += SAMPLE_INTERVAL_US;

  // Read a byte from the audio file
  byte audio_sample = audiofile.read();
  // Begin SPI transfer handshake
  digitalWrite(SS_PIN, LOW); // Assert SS (Slave Select) - Tells FPGA to listen

  // Send the audio byte via SPI
  SPI.transfer(audio_sample);

  // End SPI transfer handshake
  digitalWrite(SS_PIN, HIGH); // De-assert SS - Tells FPGA the transfer is complete
}

audiofile.close();
Serial.println("✅ Audio transmission finished.");
delay(5000); // Wait before next transmission
}

//----LOOP TO CHECK SPI TRANSMISSION - DELETED AS PER INSTRUCTIONS ----
// void loop() {
//   // Use a simple, incrementing pattern for easy debugging.
//   // We'll send the variable 'data_to_send' repeatedly.
  
//   // 1. Activate the Slave Select (SS) by pulling it LOW
//   digitalWrite(SS_PIN, LOW); 

//   // 2. Send the byte 
//   SPI.transfer(data_to_send);

//   // 3. Deactivate the Slave Select (SS) by pulling it HIGH
//   digitalWrite(SS_PIN, HIGH); 

//   // 4. Increment the byte to be sent next time
//   data_to_send++; 
  
//   // 5. Short delay to observe the LEDs
//   delay(100); // Sends a new byte every 100ms
// }
