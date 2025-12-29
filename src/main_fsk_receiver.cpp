#include "FSKRadioCLI.h"
#include "FSKRadioConfig.h"
#include "FSKRadioInit.h"
#include "FSKRadioUtils.h"
#include <Arduino.h>
#include <RadioLib.h>
#include <SPI.h>


/* ===================== Radio Instance ===================== */
extern Module radioModule;
extern SX1276 radio;

/* ===================== Receiver State ===================== */
static uint32_t rxCount = 0;
static uint32_t rxErrorCount = 0;
static uint32_t lastStatsTime = 0;
static const uint32_t STATS_INTERVAL = 30000; // Print stats every 30s

/* ===================== Function Implementations ===================== */
void transmitMessage(String msg) {
  // Not used in receiver, but defined to satisfy CLI weak linkage
  Serial.print(F("[RX-TX] Echo not supported: "));
  Serial.println(msg);
}

void printReceiverStats() {
  Serial.println(F("\n====== Receiver Statistics ======"));
  Serial.print(F("Total RX:  "));
  Serial.println(rxCount);
  Serial.print(F("Errors:    "));
  Serial.println(rxErrorCount);
  Serial.print(F("Success %: "));
  if (rxCount + rxErrorCount > 0) {
    uint16_t percent = (rxCount * 100) / (rxCount + rxErrorCount);
    Serial.print(percent);
  } else {
    Serial.print(0);
  }
  Serial.println(F("%"));
  printRadioStats();
  Serial.println(F("=================================\n"));
}

/* ===================== Setup ===================== */
void setup() {
  // Initialize pins
  pinMode(LED_BUILTIN_NETWORK, OUTPUT);
  pinMode(LED_BUILTIN_APPLICATION, OUTPUT);
  pinMode(SX1276_ON, OUTPUT);
  pinMode(RST, OUTPUT);

  digitalWrite(LED_BUILTIN_NETWORK, HIGH);
  digitalWrite(LED_BUILTIN_APPLICATION, HIGH);
  digitalWrite(SX1276_ON, LOW);

  delay(1000);

  // Initialize CLI
  initCLI();

  delay(500);
  Serial.println(F("[BOOT] Resetting radio..."));
  resetRadioPower();

  // Initialize radio
  Serial.print(F("[BOOT] Initializing FSK radio... "));
  if (!initRadioFSK()) {
    Serial.println(F("FAILED"));
    blinkLED(LED_BUILTIN_APPLICATION, 10);
    while (true)
      ;
  }
  Serial.println(F("success!"));

  // Set receiver address with broadcast listen
  if (!setNodeAddress(NODE_ADDRESS_RECEIVER)) {
    Serial.println(F("[BOOT] Failed to set node address"));
  }

  Serial.print(F("[BOOT] Receiver ready! Node address: 0x"));
  Serial.println(NODE_ADDRESS_RECEIVER, HEX);
  blinkLED(LED_BUILTIN_NETWORK, 3);

  lastStatsTime = millis();
}

/* ===================== Main Loop ===================== */
void loop() {
  // Handle CLI commands
  handleCLI();

  // Receive data
  String str;
  int state = radio.receive(str);

  if (state == RADIOLIB_ERR_NONE) {
    // Packet received successfully
    rxCount++;
    Serial.print(F("[RX] "));
    Serial.print(str);
    Serial.print(F(" | "));
    printPacketInfo(str.length());
    blinkLED(LED_BUILTIN_NETWORK, 1);

  } else if (state != RADIOLIB_ERR_RX_TIMEOUT) {
    // Receive error (not timeout)
    rxErrorCount++;
  }

  // Print periodic statistics
  if (millis() - lastStatsTime > STATS_INTERVAL) {
    printReceiverStats();
    lastStatsTime = millis();
  }

  delay(10);
}
