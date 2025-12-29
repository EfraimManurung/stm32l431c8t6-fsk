#ifndef FSK_RADIO_UTILS_H
#define FSK_RADIO_UTILS_H

#include <Arduino.h>

/**
 * Blink LED n times
 * @param ledPin LED pin to blink
 * @param n Number of blinks
 */
void blinkLED(uint8_t ledPin, uint8_t n);

/**
 * Get current RSSI value
 * @return RSSI in dBm
 */
float getRSSI();

/**
 * Get signal SNR
 * @return SNR in dB
 */
float getSNR();

/**
 * Print radio statistics
 */
void printRadioStats();

/**
 * Print packet info (length, RSSI, SNR)
 * @param len Packet length
 */
void printPacketInfo(uint8_t len);

#endif // FSK_RADIO_UTILS_H
