#include <Arduino.h>
#include <WiFi.h>
#include "SinricPro.h"
#include "SinricProSwitch.h"

#define WIFI_SSID     "daksh"
#define WIFI_PASS     "daksh123*"
#define APP_KEY       "5686c877-0c42-4f58-9afb-ff79a53c9ba3"
#define APP_SECRET    "ad8d47a1-3836-4dfe-b4d6-46ebdb1f6231-d81d2620-1f57-4b52-8630-a126ea00d0be"

// ✅ Replace with your 3 SinricPro device IDs
#define SWITCH_ID_1   "69036929acd5d3d66b589e46"
#define RELAYPIN_1    18     // Valid output pin (Relay 1)

#define SWITCH_ID_2   "690369585918d860c0ad5b7c"
#define RELAYPIN_2    19    // Valid output pin (Relay 2)

#define SWITCH_ID_3   "69036974ba649e246c153f37"
#define RELAYPIN_3    5    // Valid output pin (Relay 3)

#define internal      2
#define BAUD_RATE     115200

bool onPowerState1(const String &deviceId, bool &state) {
  Serial.printf("Device 1 turned %s\r\n", state ? "on" : "off");
  digitalWrite(RELAYPIN_1, state ? HIGH : LOW);
  return true;
}

bool onPowerState2(const String &deviceId, bool &state) {
  Serial.printf("Device 2 turned %s\r\n", state ? "on" : "off");
  digitalWrite(RELAYPIN_2, state ? HIGH : LOW);
  return true;
}

bool onPowerState3(const String &deviceId, bool &state) {
  Serial.printf("Device 3 turned %s\r\n", state ? "on" : "off");
  digitalWrite(RELAYPIN_3, state ? HIGH : LOW);
  return true;
}

void setupWiFi() {
  Serial.printf("\r\n[WiFi]: Connecting");
  WiFi.setSleep(false);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.printf(".");
    delay(250);
  }
  Serial.printf(" connected!\r\n[WiFi]: IP-Address is %s\r\n", WiFi.localIP().toString().c_str());
}

void setupSinricPro() {
  pinMode(RELAYPIN_1, OUTPUT);
  pinMode(RELAYPIN_2, OUTPUT);
  pinMode(RELAYPIN_3, OUTPUT);

  digitalWrite(RELAYPIN_1, LOW);
  digitalWrite(RELAYPIN_2, LOW);
  digitalWrite(RELAYPIN_3, LOW);

  SinricProSwitch& mySwitch1 = SinricPro[SWITCH_ID_1];
  mySwitch1.onPowerState(onPowerState1);

  SinricProSwitch& mySwitch2 = SinricPro[SWITCH_ID_2];
  mySwitch2.onPowerState(onPowerState2);

  SinricProSwitch& mySwitch3 = SinricPro[SWITCH_ID_3];
  mySwitch3.onPowerState(onPowerState3);

  SinricPro.onConnected([](){ Serial.printf("Connected to SinricPro\r\n"); });
  SinricPro.onDisconnected([](){ Serial.printf("Disconnected from SinricPro\r\n"); });
  SinricPro.begin(APP_KEY, APP_SECRET);
}

void setup() {
  Serial.begin(BAUD_RATE);
  setupWiFi();
  setupSinricPro();
}

void loop() {
  SinricPro.handle();
}
