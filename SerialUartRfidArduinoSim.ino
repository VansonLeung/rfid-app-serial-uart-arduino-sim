#include <ESP8266WiFi.h>

#define BUFFER_SIZE 20 // Define a size for the command buffer

int bufferIndex = 0;

byte commandBuffer[BUFFER_SIZE];

bool isReadingRfid = false;
bool isPendingSingleReadRfid = false;
unsigned long previousMillis = 0;
const long interval = 1000; // 1 second

void setup() {
    Serial.begin(115200); // Start serial communication at 115200 baud
}

void loop() {
  // Check if data is available on the serial port
  while (Serial.available() > 0) {
    byte incomingByte = Serial.read();

    // Store incoming byte to buffer
    if (bufferIndex < BUFFER_SIZE) {
      commandBuffer[bufferIndex++] = incomingByte; // Add byte to buffer
    } else {
      bufferIndex = 0;
    }

    if (bufferIndex > 0 && incomingByte == 0x7E) {
      processCommand();
      bufferIndex = 0;
    }
  }

  // If we are reading RFID, send the data every second
  if (isReadingRfid) {
      unsigned long currentMillis = millis();
      if (currentMillis - previousMillis >= interval) {
          previousMillis = currentMillis;
          sendRfidData();
      }
  }

  if (isPendingSingleReadRfid) {
    isPendingSingleReadRfid = false;
    sendNoRfidData();
  }
}

void processCommand() {
  if (bufferIndex >= 3) {
    if (commandBuffer[0] == 0xBB) {
      if (commandBuffer[1] == 0x00) {
        if (commandBuffer[2] == 0x27) {
          isReadingRfid = true;
        }
        else if (commandBuffer[2] == 0x28) {
          isReadingRfid = false;
        }
        else if (commandBuffer[2] == 0x22) {
          isPendingSingleReadRfid = true;
        }
      }
    }
  }
}

String byteToHex(byte value) {
    String hex = "";
    const char* hexChars = "0123456789ABCDEF";
    hex += hexChars[(value >> 4) & 0x0F]; // Get the first hex digit
    hex += hexChars[value & 0x0F];        // Get the second hex digit
    return hex;
}

void sendRfidData() {
    byte rfidData[] = { 0xBB, 0x02, 0x22, 0x00, 0x11, 0xC0, 0x34, 0x00, 0xE2, 0x00, 0x10, 0x71, 0x00, 0x00, 0x52, 0x9B, 0x09, 0x40, 0xB4, 0x02, 0x16, 0x3D, 0xCB, 0x7E };
    Serial.write(rfidData, sizeof(rfidData)); // Send the RFID data
}

void sendNoRfidData() {
    byte rfidData[] = { 0xBB, 0x01, 0xFF, 0x00, 0x01, 0x15, 0x16, 0x7E };
    Serial.write(rfidData, sizeof(rfidData)); // Send the RFID data
}
