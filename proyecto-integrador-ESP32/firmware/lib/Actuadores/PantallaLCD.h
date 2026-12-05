#ifndef PANTALLA_LCD_H
#define PANTALLA_LCD_H

#include "DispositivoBase.h"
#include <LiquidCrystal.h>

class PantallaLCD : public DispositivoBase {
public:
    static constexpr uint8_t MAX_COLS = 16;

    PantallaLCD(uint8_t rs, uint8_t e, uint8_t d4, uint8_t d5, uint8_t d6, uint8_t d7,
                uint8_t cols, uint8_t rows);

    void begin() override;
    void actualizar(uint32_t ahoraMs) override;

    void mostrarLineas(const char* fila0, const char* fila1);

private:
    uint8_t _cols;
    uint8_t _rows;
    LiquidCrystal _lcd;

    char _fila0Actual[MAX_COLS + 1];
    char _fila1Actual[MAX_COLS + 1];

    void copiarYCompletar(const char* origen, char* destino);
};

#endif // PANTALLA_LCD_H