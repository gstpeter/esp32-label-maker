#include <Arduino.h>
#include <Adafruit_Thermal.h>

#ifndef PRINTER_RX_PIN
#define PRINTER_RX_PIN 16
#endif
#ifndef PRINTER_TX_PIN
#define PRINTER_TX_PIN 17
#endif
#ifndef PRINTER_BAUD
#define PRINTER_BAUD 19200
#endif

HardwareSerial printerSerial(2);
Adafruit_Thermal printer(&printerSerial);

void printHelp() {
  Serial.println(F("ESP32 Label Maker — serial commands:"));
  Serial.println(F("  HELP              — show this help"));
  Serial.println(F("  TEXT <message>    — print a line of text"));
  Serial.println(F("  FEED [n]          — feed paper n lines (default 3)"));
  Serial.println(F("  BARCODE <text>    — print a CODE128 barcode"));
  Serial.println(F("  TEST              — print smoke-test label"));
}

void runSmokeTest() {
  printer.println(F("ESP32 Label Maker"));
  printer.println(F("Smoke test OK"));
  printer.feed(2);
  printer.printBarcode("ESP32-LABEL", CODE128);
  printer.feed(3);
}

void handleCommand(const String &line) {
  if (line.length() == 0) {
    return;
  }

  int spaceIdx = line.indexOf(' ');
  String cmd = spaceIdx >= 0 ? line.substring(0, spaceIdx) : line;
  String args = spaceIdx >= 0 ? line.substring(spaceIdx + 1) : "";
  cmd.toUpperCase();

  if (cmd == F("HELP")) {
    printHelp();
    return;
  }

  if (cmd == F("TEST")) {
    runSmokeTest();
    Serial.println(F("OK: smoke test sent to printer"));
    return;
  }

  if (cmd == F("TEXT")) {
    if (args.length() == 0) {
      Serial.println(F("ERR: TEXT requires a message"));
      return;
    }
    printer.println(args);
    printer.feed(1);
    Serial.println(F("OK: text printed"));
    return;
  }

  if (cmd == F("FEED")) {
    int lines = args.length() > 0 ? args.toInt() : 3;
    if (lines < 1) {
      lines = 1;
    }
    printer.feed(lines);
    Serial.println(F("OK: paper fed"));
    return;
  }

  if (cmd == F("BARCODE")) {
    if (args.length() == 0) {
      Serial.println(F("ERR: BARCODE requires text"));
      return;
    }
    printer.printBarcode(args.c_str(), CODE128);
    printer.feed(2);
    Serial.println(F("OK: barcode sent"));
    return;
  }

  Serial.print(F("ERR: unknown command: "));
  Serial.println(cmd);
  Serial.println(F("Type HELP for available commands."));
}

void setup() {
  Serial.begin(115200);
  delay(500);

  printerSerial.begin(PRINTER_BAUD, SERIAL_8N1, PRINTER_RX_PIN, PRINTER_TX_PIN);
  printer.begin();

  Serial.println();
  Serial.println(F("=== ESP32 Label Maker ==="));
  printHelp();

  runSmokeTest();
}

void loop() {
  static String buffer;

  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (buffer.length() > 0) {
        handleCommand(buffer);
        buffer = "";
      }
    } else {
      buffer += c;
      if (buffer.length() > 256) {
        buffer = "";
        Serial.println(F("ERR: command too long"));
      }
    }
  }
}
