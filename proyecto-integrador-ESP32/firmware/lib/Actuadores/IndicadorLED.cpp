#include "IndicadorLED.h"

IndicadorLED::IndicadorLED(uint8_t pinVerde, uint8_t pinRojo)
    : _pinVerde(pinVerde),
      _pinRojo(pinRojo),
      _estado(EstadoLED::APAGADO),
      _ultimoCambioMs(0),
      _estadoParpadeo(false) {}

void IndicadorLED::begin() {
    pinMode(_pinVerde, OUTPUT);
    pinMode(_pinRojo, OUTPUT);
    establecerEstado(EstadoLED::APAGADO);
}

void IndicadorLED::aplicarSalidas(bool verdeEncendido, bool rojoEncendido) {
    digitalWrite(_pinVerde, verdeEncendido ? HIGH : LOW);
    digitalWrite(_pinRojo, rojoEncendido ? HIGH : LOW);
}

void IndicadorLED::establecerEstado(EstadoLED estado) {
    _estado = estado;
    _estadoParpadeo = false;

    switch (_estado) {
        case EstadoLED::APAGADO:
            aplicarSalidas(false, false);
            break;
        case EstadoLED::ROJO_FIJO:
            aplicarSalidas(false, true);
            break;
        case EstadoLED::VERDE_FIJO:
            aplicarSalidas(true, false);
            break;
        case EstadoLED::PARPADEO_ROJO:
            aplicarSalidas(false, true);
            break;
    }
}

void IndicadorLED::actualizar(uint32_t ahoraMs) {
    if (_estado != EstadoLED::PARPADEO_ROJO) {
        return;
    }

    if (ahoraMs - _ultimoCambioMs >= 250) {
        _ultimoCambioMs = ahoraMs;
        _estadoParpadeo = !_estadoParpadeo;
        aplicarSalidas(false, _estadoParpadeo);
    }
}