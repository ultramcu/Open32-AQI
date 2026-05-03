#include <Arduino.h>
#include "config.h"
#include "leds.h"

// ---- Pilot LEDs (external, via NPN transistors) ----

void pilotInit() {
  ledcAttachPin(PILOT_R_PIN, LEDC_CH_R);
  ledcAttachPin(PILOT_G_PIN, LEDC_CH_G);
  ledcAttachPin(PILOT_Y_PIN, LEDC_CH_Y);
  ledcSetup(LEDC_CH_R, LEDC_FREQ, LEDC_RESOLUTION);
  ledcSetup(LEDC_CH_G, LEDC_FREQ, LEDC_RESOLUTION);
  ledcSetup(LEDC_CH_Y, LEDC_FREQ, LEDC_RESOLUTION);
}

void pilotSetAll(uint8_t r, uint8_t g, uint8_t y) {
  ledcWrite(LEDC_CH_R, r);
  ledcWrite(LEDC_CH_G, g);
  ledcWrite(LEDC_CH_Y, y);
}

void pilotUpdateAQI(int aqi) {
  if (aqi <= 50) {
    pilotSetAll(0, 255, 0);       // Good — Green ON
  } else if (aqi <= 100) {
    pilotSetAll(0, 0, 255);       // Moderate — Yellow ON
  } else {
    pilotSetAll(255, 0, 0);       // Unhealthy+ — Red ON
  }
}

// ---- Onboard status LEDs (active-low) ----

void statusLedInit() {
  pinMode(LED_STATUS_PIN, OUTPUT);
  pinMode(LED_ERROR_PIN, OUTPUT);
  digitalWrite(LED_STATUS_PIN, HIGH);  // OFF
  digitalWrite(LED_ERROR_PIN, HIGH);   // OFF
}

void statusLedSet(bool status_on, bool error_on) {
  digitalWrite(LED_STATUS_PIN, status_on ? LOW : HIGH);
  digitalWrite(LED_ERROR_PIN, error_on ? LOW : HIGH);
}
