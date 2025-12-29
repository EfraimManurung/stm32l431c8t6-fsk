#ifndef FSK_RADIO_INIT_H
#define FSK_RADIO_INIT_H

#include <RadioLib.h>

extern Module radioModule;
extern SX1276 radio;

/**
 * Power reset the radio module
 */
void resetRadioPower();

/**
 * Initialize FSK radio in normal packet mode
 * @return true if successful, false otherwise
 */
bool initRadioFSK();

/**
 * Initialize FSK radio with specific parameters
 * @param frequency Frequency in MHz
 * @param bitRate Bit rate in kbps
 * @param freqDev Frequency deviation in kHz
 * @return true if successful, false otherwise
 */
bool initRadioFSKCustom(float frequency, float bitRate, float freqDev);

/**
 * Set node address for address filtering
 * @param nodeAddr Node address
 * @return true if successful
 */
bool setNodeAddress(uint8_t nodeAddr);

/**
 * Disable address filtering
 * @return true if successful
 */
bool disableAddressFilter();

#endif // FSK_RADIO_INIT_H
