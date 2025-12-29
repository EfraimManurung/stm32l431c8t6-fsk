#ifndef FSK_RADIO_CONFIG_H
#define FSK_RADIO_CONFIG_H

/* ===================== Pins ===================== */
#define NSS PA4
#define DIO0 PB1
#define RST PA3
#define DIO1 PB10
#define LED_BUILTIN_NETWORK PA2
#define LED_BUILTIN_APPLICATION PC13
#define SX1276_ON PB15
#define TPL5110_DONE PB13

/* ===================== Radio Parameters ===================== */
#define FSK_FREQUENCY 915.0    // MHz
#define FSK_BIT_RATE 100.0     // kbps
#define FSK_FREQUENCY_DEV 10.0 // kHz
#define FSK_RX_BANDWIDTH 250.0 // kHz
#define FSK_OUTPUT_POWER 10.0  // dBm
#define FSK_CURRENT_LIMIT 100  // mA

/* ===================== Limits ===================== */
#define MAX_RADIO_RETRIES 5
#define RADIO_TIMEOUT 5000 // ms
#define MAX_PACKET_SIZE 63 // FSK max packet length

/* ===================== Node Addressing ===================== */
#define NODE_BROADCAST_ADDRESS 0xFF
#define NODE_ADDRESS_TRANSMITTER 0x01
#define NODE_ADDRESS_RECEIVER 0x02

#endif // FSK_RADIO_CONFIG_H
