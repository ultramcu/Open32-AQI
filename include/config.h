#ifndef CONFIG_H
#define CONFIG_H

// SPS30 PM Sensor — UART2
#define SPS30_TX_PIN      17   // IO17 TXD2 (ESP32 default)
#define SPS30_RX_PIN      16   // IO16 RXD2 (ESP32 default)
#define PM_EN_CTL_PIN     27   // IO27 Power enable (NPN transistor)

// Pilot LEDs — external via NPN transistors
#define PILOT_R_PIN       13   // IO13 Red
#define PILOT_G_PIN       14   // IO14 Green
#define PILOT_Y_PIN       15   // IO15 Yellow

// LEDC PWM channels for pilot LEDs
#define LEDC_CH_R         0
#define LEDC_CH_G         1
#define LEDC_CH_Y         2
#define LEDC_FREQ         5000
#define LEDC_RESOLUTION   8

// Onboard status LEDs (active-low to 3V3)
#define LED_STATUS_PIN    33   // IO33 Green
#define LED_ERROR_PIN     32   // IO32 Red

// I2C
#define I2C_SDA_PIN       21
#define I2C_SCL_PIN       22

// DS18B20 1-Wire
#define DS18B20_PIN       5    // IO5

// User buttons
#define USER_SW_PIN       34   // IO34 (input-only)
#define USER_SW2_PIN      35   // IO35 (input-only)

// WiFi AP Configuration
#define AP_SSID           "OPEN32-AQI"
#define AP_PASSWORD       "airquality"

// AQI Thresholds (based on PM2.5 ug/m3, US EPA breakpoints)
#define AQI_GOOD          12.0f   // 0-12: Good (Green)
#define AQI_MODERATE      35.4f   // 12.1-35.4: Moderate (Yellow)
                                   // >35.4: Unhealthy (Red)

// Sensor read interval
#define SENSOR_INTERVAL   2000  // ms

#endif
