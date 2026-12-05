#include "ServoCompuerta.h"

ServoCompuerta::ServoCompuerta(uint8_t pinServo1, uint8_t pinServo2, bool usarSegundo,
                               int anguloCerrado, int anguloAbierto, uint32_t duracionAperturaMs)
    : _pinServo1(pinServo1),
      _pinServo2(pinServo2),
      _usarSegundo(usarSegundo),
      _anguloCerrado(anguloCerrado),
      _anguloAbierto(anguloAbierto),
      _duracionAperturaMs(duracionAperturaMs),
      _abierta(false),
      _inicioAperturaMs(0) {}

void ServoCompuerta::begin() {
    _servo1.attach(_pinServo1);
    if (_usarSegundo) {
        _servo2.attach(_pinServo2);
    }
    cerrar();
}

void ServoCompuerta::escribirAngulo(int angulo) {
    _servo1.write(angulo);
    if (_usarSegundo) {
        _servo2.write(angulo);
    }
}

void ServoCompuerta::abrir(uint32_t ahoraMs) {
    _abierta = true;
    _inicioAperturaMs = ahoraMs;
    escribirAngulo(_anguloAbierto);
}

void ServoCompuerta::cerrar() {
    _abierta = false;
    escribirAngulo(_anguloCerrado);
}

void ServoCompuerta::actualizar(uint32_t ahoraMs) {
    if (_abierta && (ahoraMs - _inicioAperturaMs >= _duracionAperturaMs)) {
        cerrar();
    }
}