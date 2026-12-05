#ifndef INDICADOR_LED_H
#define INDICADOR_LED_H

#include "DispositivoBase.h"

enum class EstadoLED : uint8_t {
    APAGADO,
    ROJO_FIJO,
    VERDE_FIJO,
    PARPADEO_ROJO
};

class IndicadorLED : public DispositivoBase {
public:
    IndicadorLED(uint8_t pinVerde, uint8_t pinRojo);

    void begin() override;
    void actualizar(uint32_t ahoraMs) override;

    void establecerEstado(EstadoLED estado);

private:
    uint8_t _pinVerde;
    uint8_t _pinRojo;
    EstadoLED _estado;
    uint32_t _ultimoCambioMs;
    bool _estadoParpadeo;

    void aplicarSalidas(bool verdeEncendido, bool rojoEncendido);
};

#endif // INDICADOR_LED_H