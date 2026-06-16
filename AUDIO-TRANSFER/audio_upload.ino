// #include <FS.h>

// void setup() {
//   Serial.begin(115200);
//   if (!SPIFFS.begin()) {
//     Serial.println("SPIFFS Mount Failed");
//     return;
//   }

//   if (SPIFFS.exists("/file_example_MP3_700KB.mp3")) {
//     Serial.println("MP3 file successfully uploaded!");
//   } else {
//     Serial.println("File not found!");
//   }
// }

// void loop() {}

#include <LittleFS.h>

void setup() {
  Serial.begin(115200);
  delay(1000); // Give serial time to initialize
  
  if (!LittleFS.begin()) {
    Serial.println("❌ LittleFS Mount Failed");
    return;
  }

  // Check for the specific file your live_notes.py uses
  if (LittleFS.exists("/audio.raw")) {
    Serial.println("✅ audio.raw found!");
  } else {
    Serial.println("❌ audio.raw NOT found!");
    
    // List all files so you can see what IS there
    Dir dir = LittleFS.openDir("/");
    while (dir.next()) {
      Serial.print("Found other file: ");
      Serial.println(dir.fileName());
    }
  }
}

void loop() {}