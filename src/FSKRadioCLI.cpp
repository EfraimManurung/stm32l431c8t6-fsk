#include "FSKRadioCLI.h"
#include "FSKRadioConfig.h"
#include "FSKRadioInit.h"
#include "FSKRadioUtils.h"
#include <Arduino.h>


static String inputBuffer = "";

void initCLI() {
  Serial.begin(115200);
  printHelp();
}

void handleCLI() {
  if (Serial.available()) {
    char c = Serial.read();

    if (c == '\n' || c == '\r') {
      if (inputBuffer.length() > 0) {
        processCLICommand(inputBuffer);
        inputBuffer = "";
      }
    } else if (c == '\b' || c == 127) {
      if (inputBuffer.length() > 0) {
        inputBuffer.remove(inputBuffer.length() - 1);
        Serial.write('\b');
        Serial.print(" ");
        Serial.write('\b');
      }
    } else if (c >= 32 && c <= 126) {
      inputBuffer += c;
      Serial.write(c);
    }
  }
}

void printHelp() {
  Serial.println(F("\n====== FSK Radio CLI ======"));
  Serial.println(F("Commands:"));
  Serial.println(F("  send <msg>   - Send custom message (max 62 chars)"));
  Serial.println(F("  test1        - Send test pattern 1"));
  Serial.println(F("  test2        - Send test pattern 2"));
  Serial.println(F("  test3        - Send test pattern 3"));
  Serial.println(F("  rssi         - Get current RSSI"));
  Serial.println(F("  stats        - Show radio statistics"));
  Serial.println(F("  help         - Print this help"));
  Serial.println(F("===========================\n"));
}

void processCLICommand(String cmd) {
  cmd.trim();
  cmd.toLowerCase();

  if (cmd.startsWith("send ")) {
    String msg = cmd.substring(5);
    if (msg.length() > MAX_PACKET_SIZE - 1) {
      Serial.println(F("[CLI] Message too long!"));
      return;
    }
    transmitMessage(msg);

  } else if (cmd == "test1") {
    Serial.println(F("[CLI] Sending test pattern 1: AAAA"));
    transmitMessage("TEST1_AAAA");
    blinkLED(LED_BUILTIN_APPLICATION, 2);

  } else if (cmd == "test2") {
    Serial.println(F("[CLI] Sending test pattern 2: 1234567890"));
    transmitMessage("TEST2_1234567890");
    blinkLED(LED_BUILTIN_APPLICATION, 2);

  } else if (cmd == "test3") {
    Serial.println(F("[CLI] Sending test pattern 3: Lorem"));
    transmitMessage("TEST3_Lorem");
    blinkLED(LED_BUILTIN_APPLICATION, 2);

  } else if (cmd == "rssi") {
    Serial.print(F("[CLI] RSSI: "));
    Serial.print(getRSSI());
    Serial.println(F(" dBm"));

  } else if (cmd == "stats") {
    printRadioStats();

  } else if (cmd == "help") {
    printHelp();

  } else if (cmd.length() > 0) {
    Serial.println(F("[CLI] Unknown command. Type 'help' for commands."));
  }
}

// Weak function for external definition in main programs
__attribute__((weak)) void transmitMessage(String msg) {
  Serial.print(F("[CLI] transmitMessage not implemented: "));
  Serial.println(msg);
}
