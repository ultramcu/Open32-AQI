# OPEN32-AQI

Open-source air quality monitoring station built on ESP32.

Reads particulate matter data from a Sensirion SPS30 sensor, calculates US EPA AQI from PM2.5 concentration, indicates air quality with pilot LEDs (Green/Yellow/Red), and serves a real-time web dashboard from the ESP32.

## Features

- **SPS30 PM Sensor** — PM1.0, PM2.5, PM4.0, PM10 mass concentration via UART
- **US EPA AQI Calculation** — Real-time AQI with 6-level breakpoints (Good to Hazardous)
- **Pilot LEDs** — Green (AQI 0-50), Yellow (51-100), Red (101+) via PWM
- **Web Dashboard** — Auto-refreshing page served from ESP32 WiFi AP at `192.168.4.1`
- **JSON API** — `/api/data` endpoint for integration

## Hardware

| Component | GPIO | Interface |
|-----------|------|-----------|
| SPS30 RX | IO16 | UART2 |
| SPS30 TX | IO17 | UART2 |
| SPS30 Power Enable | IO27 | Digital (NPN transistor) |
| Pilot LED Red | IO13 | LEDC PWM (NPN transistor) |
| Pilot LED Green | IO14 | LEDC PWM (NPN transistor) |
| Pilot LED Yellow | IO15 | LEDC PWM (NPN transistor) |
| Status LED (Green) | IO33 | Digital (active-low) |
| Error LED (Red) | IO32 | Digital (active-low) |

Optional sensors (code included, currently commented out):
- **SHT30 x2** — I2C temperature/humidity (IO21 SDA, IO22 SCL)
- **DS18B20** — 1-Wire temperature probe (IO5)

## Build

Requires [PlatformIO](https://platformio.org/).

```bash
# Build
pio run

# Upload
pio run --target upload

# Serial monitor
pio device monitor
```

## WiFi

The ESP32 starts a WiFi Access Point:
- **SSID:** `OPEN32-AQI`
- **Password:** `airquality`
- **Dashboard:** `http://192.168.4.1`

## AQI Breakpoints (US EPA PM2.5)

| AQI | PM2.5 (ug/m3) | Level | LED |
|-----|---------------|-------|-----|
| 0-50 | 0.0-12.0 | Good | Green |
| 51-100 | 12.1-35.4 | Moderate | Yellow |
| 101-150 | 35.5-55.4 | Unhealthy for Sensitive Groups | Red |
| 151-200 | 55.5-150.4 | Unhealthy | Red |
| 201-300 | 150.5-250.4 | Very Unhealthy | Red |
| 301-500 | 250.5-500.4 | Hazardous | Red |

## Project Structure

```
include/
  config.h          — Pin definitions and constants
  sensor_data.h     — Shared sensor data struct
src/
  main.cpp          — Setup/loop orchestrator
  aqi.h/.cpp        — US EPA AQI calculation
  leds.h/.cpp       — Pilot LEDs and status LEDs
  sensor_sps30.h/.cpp   — SPS30 PM sensor driver
  sensor_sht30.h/.cpp   — SHT30 temp/humidity (optional)
  sensor_ds18b20.h/.cpp — DS18B20 temperature (optional)
  web_ui.h/.cpp     — WiFi AP, web server, dashboard
```

## License

Open source. Feel free to use, modify, and distribute.
