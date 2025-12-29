#include "FSKRadioUtils.h"
#include "FSKRadioInit.h"

void blinkLED(uint8_t ledPin, uint8_t n) {
  for (uint8_t i = 0; i < n; i++) {
    digitalWrite(ledPin, LOW);
    delay(150);
    digitalWrite(ledPin, HIGH);
    delay(150);
  }
}

float getRSSI() { return radio.getRSSI(); }

float getSNR() { return radio.getSNR(); }

void printRadioStats() {
  Serial.println(F("\n========== Radio Stats =========="));
  Serial.print(F("RSSI:\t"));
  Serial.print(getRSSI());
  Serial.println(F(" dBm"));
  Serial.print(F("SNR:\t"));
  Serial.print(getSNR());
  Serial.println(F(" dB"));
  Serial.println(F("=================================\n"));
}

void printPacketInfo(uint8_t len) {
  Serial.print(F("[RX] Length: "));
  Serial.print(len);
  Serial.print(F(" | RSSI: "));
  Serial.print(getRSSI());
  Serial.print(F(" dBm | SNR: "));
  Serial.print(getSNR());
  Serial.println(F(" dB"));
}
