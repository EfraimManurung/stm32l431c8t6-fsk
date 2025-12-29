#include "FSKRadioInit.h"
#include "FSKRadioConfig.h"

Module radioModule(NSS, DIO0, RST, DIO1);
SX1276 radio(&radioModule);

void resetRadioPower() {
  Serial.println(F("[DEBUG] Power off..."));
  Serial.flush();

  // Ensure radio is OFF
  digitalWrite(SX1276_ON, HIGH); // power off
  digitalWrite(RST, LOW);        // hold in reset
  delay(300);

  Serial.println(F("[DEBUG] Release reset..."));
  Serial.flush();
  digitalWrite(RST, HIGH);
  delay(50);

  Serial.println(F("[DEBUG] Power on..."));
  Serial.flush();

  // Critical: Power on with NO interrupts/serial during inrush
  noInterrupts();
  digitalWrite(SX1276_ON, LOW); // power on
  delayMicroseconds(10000);     // 10ms without interrupts
  interrupts();

  // Now wait for stabilization with serial enabled
  delay(1000);

  Serial.println(F("[DEBUG] Power stable"));
  Serial.flush();
  delay(200);
}

bool initRadioFSK() {
  return initRadioFSKCustom(FSK_FREQUENCY, FSK_BIT_RATE, FSK_FREQUENCY_DEV);
}

bool initRadioFSKCustom(float frequency, float bitRate, float freqDev) {
  // Give radio time to power up
  delay(100);

  int state = radio.beginFSK();
  if (state != RADIOLIB_ERR_NONE) {
    Serial.print(F("[ERROR] beginFSK failed with code: "));
    Serial.println(state);
    return false;
  }

  // Configure FSK parameters
  state = radio.setFrequency(frequency);
  state = radio.setBitRate(bitRate);
  state = radio.setFrequencyDeviation(freqDev);
  state = radio.setRxBandwidth(FSK_RX_BANDWIDTH);
  state = radio.setOutputPower(FSK_OUTPUT_POWER);
  state = radio.setCurrentLimit(FSK_CURRENT_LIMIT);
  state = radio.setDataShaping(RADIOLIB_SHAPING_0_5);

  // Set sync word for packet detection
  uint8_t syncWord[] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
  state = radio.setSyncWord(syncWord, 8);

  return state == RADIOLIB_ERR_NONE;
}

bool setNodeAddress(uint8_t nodeAddr) {
  int state = radio.setNodeAddress(nodeAddr);
  state = radio.setBroadcastAddress(NODE_BROADCAST_ADDRESS);
  return state == RADIOLIB_ERR_NONE;
}

bool disableAddressFilter() {
  int state = radio.disableAddressFiltering();
  return state == RADIOLIB_ERR_NONE;
}
