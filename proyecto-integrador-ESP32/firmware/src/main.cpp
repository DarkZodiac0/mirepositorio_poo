#include <Arduino.h>
#include "ConfigHardware.h"
#include "DispositivoBase.h"
#include "LectorRFID.h"
#include "IndicadorLED.h"
#include "PantallaLCD.h"
#include "ServoCompuerta.h"
#include "SistemaControl.h"

// Instanciacion estatica (evita fragmentacion del Heap en tiempo de ejecucion)
static LectorRFID lectorRfid(
    PIN_RFID_SS, PIN_RFID_RST, PIN_RFID_SCK, PIN_RFID_MISO, PIN_RFID_MOSI
);

static IndicadorLED indicadoresLed(
    PIN_LED_VERDE, PIN_LED_ROJO
);

static PantallaLCD pantallaLcd(
    PIN_LCD_RS, PIN_LCD_E, PIN_LCD_D4, PIN_LCD_D5, PIN_LCD_D6, PIN_LCD_D7,
    LCD_COLS, LCD_ROWS
);

static ServoCompuerta compuerta(
    PIN_SERVO_1, PIN_SERVO_2, USAR_SEGUNDO_SERVO,
    ANGULO_CERRADO, ANGULO_ABIERTO, TIEMPO_APERTURA_MS
);

// Arreglo de punteros a la clase base para despacho polimorfico
static DispositivoBase* const dispositivos[] = {
    &lectorRfid,
    &indicadoresLed,
    &pantallaLcd,
    &compuerta
};

static constexpr size_t NUM_DISPOSITIVOS = sizeof(dispositivos) / sizeof(dispositivos[0]);

static SistemaControl sistemaControl(lectorRfid, indicadoresLed, pantallaLcd, compuerta);

void setup() {
    Serial.begin(SERIAL_BAUDRATE);
    uint32_t ahoraMs = millis();

    for (size_t i = 0; i < NUM_DISPOSITIVOS; ++i) {
        dispositivos[i]->begin();
    }

    sistemaControl.begin(ahoraMs);
}

void loop() {
    uint32_t ahoraMs = millis();

    // Actualizacion polimorfica no bloqueante de cada modulo de hardware
    for (size_t i = 0; i < NUM_DISPOSITIVOS; ++i) {
        dispositivos[i]->actualizar(ahoraMs);
    }

    // Orquestacion de estados, modos de seguridad y protocolo Serial
    sistemaControl.actualizar(ahoraMs);
}