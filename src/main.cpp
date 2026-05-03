#include <Arduino.h>
// #include <Wire.h>
#include "config.h"
#include "sensor_data.h"
#include "sensor_sps30.h"
// #include "sensor_sht30.h"
// #include "sensor_ds18b20.h"
#include "aqi.h"
#include "leds.h"
#include "web_ui.h"

SensorData data = {};

static unsigned long lastSensorRead = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("\n=== OPEN32-AQI Starting ===");

  statusLedInit();

  // Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  bool sps_ok = sps30Init();
  // sht30Init();
  // ds18b20Init();

  pilotInit();
  pilotSetAll(0, 0, 0);

  webserverInit();

  statusLedSet(true, !sps_ok);

  Serial.println("=== OPEN32-AQI Ready ===\n");
}

void loop() {
  webserverHandle();

  unsigned long now = millis();
  if (now - lastSensorRead >= SENSOR_INTERVAL) {
    lastSensorRead = now;

    sps30Read();
    // sht30Read();
    // ds18b20Read();

    if (data.sps30_ok) {
      AQIResult aqi = calculateAQI(data.pm2_5);
      data.aqi = aqi.aqi;
      data.aqi_level = aqi.level;
      data.aqi_color = aqi.color;

      pilotUpdateAQI(aqi.aqi);
      statusLedSet(true, false);

      Serial.printf("[PM] PM2.5=%.1f ug/m3 | AQI=%d (%s)\n",
                    data.pm2_5, aqi.aqi, aqi.level);
    } else {
      data.aqi = 0;
      data.aqi_level = "N/A";
      data.aqi_color = "gray";
      pilotSetAll(0, 0, 0);
      statusLedSet(false, true);
    }
  }
}
