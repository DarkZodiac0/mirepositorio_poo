#ifndef CONFIG_HARDWARE_H
#define CONFIG_HARDWARE_H

#include <Arduino.h>

// ==========================================
// 1. RFID RC522 (SPI - VCC estrictamente 3.3V)
// ==========================================
constexpr uint8_t PIN_RFID_SS   = 5;
constexpr uint8_t PIN_RFID_SCK  = 18;
constexpr uint8_t PIN_RFID_MOSI = 23;
constexpr uint8_t PIN_RFID_MISO = 19;
constexpr uint8_t PIN_RFID_RST  = 16;

// ==========================================
// 2. LCD 16x2 Paralelo (Modo 4 bits, RW -> GND)
// ==========================================
constexpr uint8_t PIN_LCD_RS = 32;
constexpr uint8_t PIN_LCD_E  = 12;
constexpr uint8_t PIN_LCD_D4 = 25;
constexpr uint8_t PIN_LCD_D5 = 2;
constexpr uint8_t PIN_LCD_D6 = 15;
constexpr uint8_t PIN_LCD_D7 = 0;

constexpr uint8_t LCD_COLS = 16;
constexpr uint8_t LCD_ROWS = 2;

// ==========================================
// 3. Indicadores LED (Con resistencia 220-330 ohm)
// ==========================================
constexpr uint8_t PIN_LED_VERDE = 26;
constexpr uint8_t PIN_LED_ROJO  = 27;

// ==========================================
// 4. Servomotores (VCC -> Fuente 5V externa, GND comun)
// ==========================================
constexpr uint8_t PIN_SERVO_1 = 13;
constexpr uint8_t PIN_SERVO_2 = 14;
constexpr bool USAR_SEGUNDO_SERVO = false;  // Pon en false si solo conectas 1 servo

constexpr int ANGULO_CERRADO = 0;
constexpr int ANGULO_ABIERTO = 90;

// ==========================================
// 5. Tiempos y Serial (ms)
// ==========================================
constexpr uint32_t SERIAL_BAUDRATE         = 115200;
constexpr uint32_t TIEMPO_APERTURA_MS      = 4000;
constexpr uint32_t TIEMPO_ERROR_MS         = 2500;
constexpr uint32_t TIMEOUT_VERIFICACION_MS = 15000;
constexpr size_t   MAX_UID_LEN             = 24;

#endif // CONFIG_HARDWARE_H