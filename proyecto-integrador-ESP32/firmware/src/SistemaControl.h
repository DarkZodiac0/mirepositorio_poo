#ifndef SISTEMA_CONTROL_H
#define SISTEMA_CONTROL_H

#include <Arduino.h>
#include "ConfigHardware.h"
#include "LectorRFID.h"
#include "IndicadorLED.h"
#include "PantallaLCD.h"
#include "ServoCompuerta.h"

enum class ModoSeguridad : uint8_t {
    MODO_SOLO_RFID = 1,
    MODO_DOBLE_FACTOR_RFID_ROSTRO = 2
};

enum class EstadoSistema : uint8_t {
    ESPERANDO_TARJETA,
    ESPERANDO_ROSTRO,
    ACCESO_CONCEDIDO,
    ACCESO_DENEGADO
};

class SistemaControl {
public:
    SistemaControl(LectorRFID& rfid, IndicadorLED& leds, PantallaLCD& lcd, ServoCompuerta& compuerta);

    void begin(uint32_t ahoraMs);
    void actualizar(uint32_t ahoraMs);

    void establecerModo(ModoSeguridad modo, uint32_t ahoraMs);
    ModoSeguridad obtenerModo() const { return _modo; }

private:
    LectorRFID& _rfid;
    IndicadorLED& _leds;
    PantallaLCD& _lcd;
    ServoCompuerta& _compuerta;

    ModoSeguridad _modo;
    EstadoSistema _estado;

    char _uidActual[MAX_UID_LEN];
    char _cmdBuffer[64];
    size_t _cmdIdx;

    uint32_t _inicioEstadoMs;
    uint32_t _ultimaIteracionMs;
    uint32_t _contadorCiclosLoop;

    void procesarSerial(uint32_t ahoraMs);
    void ejecutarComandoSerial(const char* linea, uint32_t ahoraMs);

    void transicionarAEsperandoTarjeta(uint32_t ahoraMs);
    void transicionarAEsperandoRostro(const char* uid, uint32_t ahoraMs);
    void transicionarAConcedido(const char* etiqueta, uint32_t ahoraMs);
    void transicionarADenegado(const char* mensajeCorto, const char* codigoEvento, uint32_t ahoraMs);
};

#endif // SISTEMA_CONTROL_H