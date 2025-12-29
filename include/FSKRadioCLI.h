#ifndef FSK_RADIO_CLI_H
#define FSK_RADIO_CLI_H

#include <Arduino.h>

/**
 * Initialize CLI interface
 */
void initCLI();

/**
 * Handle incoming CLI commands
 */
void handleCLI();

/**
 * Print available commands
 */
void printHelp();

/**
 * Process CLI command (internal)
 */
void processCLICommand(String cmd);

/**
 * Transmit message via radio (implemented in main)
 */
void transmitMessage(String msg);

#endif // FSK_RADIO_CLI_H
