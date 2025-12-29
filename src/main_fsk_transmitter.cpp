#include "FSKRadioCLI.h"
#include "FSKRadioConfig.h"
#include "FSKRadioInit.h"
#include "FSKRadioUtils.h"
#include <Arduino.h>
#include <RadioLib.h>

/* ===================== Radio Instance ===================== */
extern Module radioModule;
extern SX1276 radio;

/* ===================== Transmitter State ===================== */
static uint32_t lastTxTime = 0;
static const uint32_t TX_INTERVAL = 5000; // Wait 5s between transmissions
static uint32_t txCount = 0;

/* ===================== Function Implementations ===================== */
void transmitMessage(String msg) {
  if (millis() - lastTxTime < 1000) {
    Serial.println(F("[TX] Channel busy, wait..."));
    return;
  }

  Serial.print(F("[TX] Transmitting ("));
  Serial.print(msg.length());
  Serial.print(F(" bytes): "));
  Serial.println(msg);

  int state = radio.transmit(msg);

  if (state == RADIOLIB_ERR_NONE) {
    Serial.println(F("[TX] Packet sent successfully!"));
    txCount++;
    blinkLED(LED_BUILTIN_NETWORK, 1);
  } else if (state == RADIOLIB_ERR_PACKET_TOO_LONG) {
    Serial.println(F("[TX] ERROR: Packet too long!"));
  } else if (state == RADIOLIB_ERR_TX_TIMEOUT) {
    Serial.println(F("[TX] ERROR: Transmission timeout!"));
  } else {
    Serial.print(F("[TX] ERROR: Code "));
    Serial.println(state);
  }

  lastTxTime = millis();
}

/* ===================== Setup ===================== */
void setup() {
  // Initialize pins - START WITH RADIO POWERED OFF
  pinMode(LED_BUILTIN_NETWORK, OUTPUT);
  pinMode(LED_BUILTIN_APPLICATION, OUTPUT);
  pinMode(SX1276_ON, OUTPUT);
  pinMode(RST, OUTPUT);

  digitalWrite(LED_BUILTIN_NETWORK, HIGH);
  digitalWrite(LED_BUILTIN_APPLICATION, HIGH);
  digitalWrite(SX1276_ON, HIGH); // HIGH = POWER OFF (important!)
  digitalWrite(RST, HIGH);       // Keep reset inactive

  delay(1000);

  // Initialize CLI
  initCLI();

  delay(500);

  Serial.println(F("[BOOT] Resetting radio..."));
  resetRadioPower();
  Serial.println(F("[BOOT] Radio reset complete"));

  delay(500);
  // Initialize radio
  Serial.print(F("[BOOT] Initializing FSK radio... "));
  if (!initRadioFSK()) {
    Serial.println(F("FAILED"));
    blinkLED(LED_BUILTIN_APPLICATION, 10);
    while (true)
      ;
  }
  Serial.println(F("success!"));

  // Set transmitter address
  if (!setNodeAddress(NODE_ADDRESS_TRANSMITTER)) {
    Serial.println(F("[BOOT] Failed to set node address"));
  }

  Serial.print(F("[BOOT] Transmitter ready! Node address: 0x"));
  Serial.println(NODE_ADDRESS_TRANSMITTER, HEX);
  blinkLED(LED_BUILTIN_NETWORK, 3);
}

/* ===================== Main Loop ===================== */
void loop() {
  // Handle CLI commands
  handleCLI();

  // Optional: Send periodic heartbeat (uncomment if desired)
  /*
  if (millis() - lastTxTime > TX_INTERVAL) {
    String hb = "[HB] Tx count: " + String(txCount);
    transmitMessage(hb);
  }
  */

  delay(10);
}
