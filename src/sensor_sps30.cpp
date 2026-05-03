#include <Arduino.h>
#include <sps30.h>
#include "config.h"
#include "sensor_data.h"
#include "sensor_sps30.h"

static SPS30 sps30;
static bool sps30_initialized = false;

static void sps30PowerOn() {
  pinMode(PM_EN_CTL_PIN, OUTPUT);
  digitalWrite(PM_EN_CTL_PIN, HIGH);
  Serial.println("[SPS30] Power ON (IO27 HIGH), waiting 2s...");
  delay(2000);
}

bool sps30Init() {
  sps30PowerOn();

  // Use ESP32 default UART2 pins (RX=16, TX=17)
  Serial2.begin(115200, SERIAL_8N1);

  if (!sps30.begin(&Serial2)) {
    Serial.println("[SPS30] Could not set serial communication channel");
    return false;
  }

  // Enable library debug to see what's happening on the wire
  sps30.EnableDebugging(2);

  Serial.println("[SPS30] Sending probe...");
  if (!sps30.probe()) {
    Serial.println("[SPS30] Could not probe / connect");

    // Debug: check if fan is spinning / any bytes on Serial2
    Serial.printf("[SPS30] DEBUG: Serial2 available bytes: %d\n", Serial2.available());

    // Try raw SHDLC wakeup: send 0xFF to wake sensor
    Serial2.write(0xFF);
    delay(100);
    Serial.printf("[SPS30] DEBUG: after wakeup byte, available: %d\n", Serial2.available());

    // Dump any received bytes
    while (Serial2.available()) {
      Serial.printf("0x%02X ", Serial2.read());
    }
    Serial.println();

    // Disable debug before returning
    sps30.EnableDebugging(0);
    return false;
  }

  sps30.EnableDebugging(0);

  if (!sps30.start()) {
    Serial.println("[SPS30] Could not start measurement");
    return false;
  }

  sps30_initialized = true;
  Serial.println("[SPS30] Initialized OK");
  return true;
}

void sps30Read() {
  if (!sps30_initialized) {
    data.sps30_ok = false;
    return;
  }

  struct sps_values val;
  if (sps30.GetValues(&val) != SPS30_ERR_OK) {
    data.sps30_ok = false;
    return;
  }
  data.pm1_0    = val.MassPM1;
  data.pm2_5    = val.MassPM2;
  data.pm4_0    = val.MassPM4;
  data.pm10     = val.MassPM10;
  data.numPM0_5 = val.NumPM0;
  data.numPM1_0 = val.NumPM1;
  data.numPM2_5 = val.NumPM2;
  data.numPM4_0 = val.NumPM4;
  data.numPM10  = val.NumPM10;
  data.partSize = val.PartSize;
  data.sps30_ok = true;
}
