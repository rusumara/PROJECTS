#include <Arduino.h>
#include <LittleFS.h>

void setup() {
  Serial.begin(115200);
  delay(500);

  if (!LittleFS.begin()) {
    Serial.println("LittleFS MOUNT FAILED");
    return;
  }
  Serial.println("LittleFS OK");

  File f = LittleFS.open("/audio.raw", "r");
  if (!f) {
    Serial.println("audio.raw MISSING");
    return;
  }
  Serial.print("audio.raw size = ");
  Serial.println(f.size());
  f.close();
}

void loop() {}
