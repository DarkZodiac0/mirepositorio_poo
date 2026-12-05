#ifndef DISPOSITIVO_BASE_H
#define DISPOSITIVO_BASE_H

#include <Arduino.h>

class DispositivoBase {
public:
    virtual ~DispositivoBase() = default;

    // Inicializa el hardware del dispositivo
    virtual void begin() = 0;

    // Ejecucion periodica no bloqueante (llamada a traves de puntero a clase base)
    virtual void actualizar(uint32_t ahoraMs) = 0;
};

#endif // DISPOSITIVO_BASE_H