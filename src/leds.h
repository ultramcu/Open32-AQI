#ifndef LEDS_H
#define LEDS_H

#include <stdint.h>

void pilotInit();
void pilotSetAll(uint8_t r, uint8_t g, uint8_t y);
void pilotUpdateAQI(int aqi);

void statusLedInit();
void statusLedSet(bool status_on, bool error_on);

#endif
