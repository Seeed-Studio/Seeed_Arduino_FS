// Wio Terminal regression check for #21. Prepare /A/B/TEST.TXT on the SD card.
// This sketch only reads the card. Both checks should print PASS.
#include <Seeed_Arduino_FS.h>

bool checkPath(const char *path, bool directory) {
  File entry = SD.open(path);
  bool ok = entry && entry.isDirectory() == directory;
  entry.close();
  return ok;
}

bool checkListing() {
  File parent = SD.open("/A");
  if (!parent || !parent.isDirectory()) {
    parent.close();
    return false;
  }

  bool found = false;
  while (true) {
    File entry = parent.openNextFile();
    if (!entry) break;
    if (entry.isDirectory()) {
      File child = SD.open(entry.name());
      if (child && child.isDirectory()) {
        while (true) {
          File item = child.openNextFile();
          if (!item) break;
          if (String(item.name()).endsWith("/A/B/TEST.TXT")) found = true;
          item.close();
        }
      }
      child.close();
    }
    entry.close();
  }
  parent.close();
  return found;
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {}
  if (!SD.begin(SDCARD_SS_PIN, SDCARD_SPI, 4000000UL)) {
    Serial.println("SD initialization failed");
    return;
  }

  bool paths = checkPath("A/B", true) && checkPath("/A/B/", true) &&
               checkPath("/A/B/TEST.TXT", false) && !SD.open("/A/B/TEST.TXT/");
  Serial.println(paths ? "Paths: PASS" : "Paths: FAIL");
  Serial.println(checkListing() ? "Reopen: PASS" : "Reopen: FAIL");
}

void loop() {}
