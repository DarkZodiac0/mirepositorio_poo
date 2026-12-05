#ifndef SERVO_COMPUERTA_H
#define SERVO_COMPUERTA_H

#include "DispositivoBase.h"
#include <ESP32Servo.h>

class ServoCompuerta : public DispositivoBase {
public:
    ServoCompuerta(uint8_t pinServo1, uint8_t pinServo2, bool usarSegundo,
                   int anguloCerrado, int anguloAbierto, uint32_t duracionAperturaMs);

    void begin() override;
    void actualizar(uint32_t ahoraMs) override;

    void abrir(uint32_t ahoraMs);
    void cerrar();
    bool estaAbierta() const { return _abierta; }

private:
    uint8_t _pinServo1;
    uint8_t _pinServo2;
    bool _usarSegundo;
    int _anguloCerrado;
    int _anguloAbierto;
    uint32_t _duracionAperturaMs;

    Servo _servo1;
    Servo _servo2;
    bool _abierta;
    uint32_t _inicioAperturaMs;

    void escribirAngulo(int angulo);
};

#endif // SERVO_COMPUERTA_H