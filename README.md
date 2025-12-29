# STM32L431C8T6 - FSK Radio

FSK (Frequency Shift Keying) transmitter and receiver implementation using RadioLib on STM32L431C8T6 with SX1276 radio module.

## Features

- **FSK Modulation**: Low-power, long-range communication
- **Two Programs**: Separate transmitter and receiver
- **CLI Interface**: Serial-based command-line for testing and monitoring
- **Address Filtering**: Node-to-node addressing with broadcast support
- **Signal Monitoring**: RSSI and SNR readout
- **Test Patterns**: Built-in test modes for signal verification
- **Memory Optimized**: Minimal RAM/FLASH usage for embedded systems

## Hardware

- **MCU**: STM32L431C8T6
- **Radio**: SX1276 (LoRa/FSK module)
- **Communication**: SPI + GPIO
- **Serial**: 115200 baud

### Pin Configuration

| Signal | Pin |
|--------|-----|
| NSS    | PA4 |
| DIO0   | PB1 |
| RESET  | PA3 |
| DIO1   | PB10|
| LED Network | PA2 |
| LED App | PC13|
| SX1276 Power | PB15|
| TPL5110 DONE | PB13|

## Building

### Transmitter
```bash
# Ensure main_fsk_transmitter.cpp is enabled in platformio.ini
platformio run -e custom_l431c8t6_v1
platformio run -e custom_l431c8t6_v1 -t upload
```

### Receiver
```bash
# Edit platformio.ini to enable main_fsk_receiver.cpp instead
platformio run -e custom_l431c8t6_v1
platformio run -e custom_l431c8t6_v1 -t upload
```

## CLI Commands

### Transmitter
```
send <msg>      - Send custom message (max 62 chars)
test1           - Send test pattern 1 (AAAA)
test2           - Send test pattern 2 (1234567890)
test3           - Send test pattern 3 (Lorem)
rssi            - Get current RSSI in dBm
stats           - Show radio statistics
help            - Print help
```

### Receiver
```
rssi            - Get current RSSI
stats           - Show receiver statistics (RX count, error %, signal metrics)
help            - Print help
```

## Configuration

Edit `include/FSKRadioConfig.h` to customize:

- **Frequency**: Default 915 MHz
- **Bit Rate**: Default 100 kbps
- **Frequency Deviation**: Default 10 kHz
- **Output Power**: Default 10 dBm
- **Node Addresses**: TX=0x01, RX=0x02

## Architecture

### Modular Structure

```
include/
├── FSKRadioConfig.h    - Configuration constants
├── FSKRadioInit.h      - Radio initialization
├── FSKRadioCLI.h       - CLI interface
└── FSKRadioUtils.h     - Utility functions

src/
├── FSKRadioInit.cpp    - Radio setup & reset
├── FSKRadioCLI.cpp     - Command processing
├── FSKRadioUtils.cpp   - LED, RSSI, stats
├── main_fsk_transmitter.cpp - TX program
└── main_fsk_receiver.cpp    - RX program
```

## Testing

1. **Program both boards** (one as transmitter, one as receiver)
2. **Open serial terminals** at 115200 baud
3. **Transmitter**: Type `send Hello` or `test1`
4. **Receiver**: Monitor incoming packets with signal metrics
5. **Check signal quality**: Use `rssi` and `stats` commands

## Limitations

- **Max Packet Size**: 63 bytes (FSK modem limit)
- **Low Power**: Designed for battery operation with TPL5110
- **Limited RAM**: Use modular, lightweight functions
- **Single Frequency**: No frequency hopping

## Troubleshooting

- **No packets received**: Check frequency matches between TX/RX
- **Low RSSI**: Verify antenna connection and proximity
- **SPI errors**: Check wiring, add 100nF decoupling caps near SX1276
- **Initialization fail**: Ensure radio power pin (PB15) is properly configured

## License

Based on RadioLib examples. See https://github.com/jgromes/RadioLib
