#include "PantallaLCD.h"
#include <string.h>

PantallaLCD::PantallaLCD(uint8_t rs, uint8_t e, uint8_t d4, uint8_t d5, uint8_t d6, uint8_t d7,
                       uint8_t cols, uint8_t rows)
    : _cols(cols),
      _rows(rows),
      _lcd(rs, e, d4, d5, d6, d7) {
    _fila0Actual[0] = '\0';
    _fila1Actual[0] = '\0';
}

void PantallaLCD::begin() {
    _lcd.begin(_cols, _rows);
    _lcd.clear();
    _fila0Actual[0] = '\0';
    _fila1Actual[0] = '\0';
}

void PantallaLCD::copiarYCompletar(const char* origen, char* destino) {
    uint8_t limite = (_cols < MAX_COLS) ? _cols : MAX_COLS;
    size_t len = (origen != nullptr) ? strlen(origen) : 0;

    if (len > limite) {
        len = limite;
    }

    for (size_t i = 0; i < len; ++i) {
        destino[i] = origen[i];
    }
    for (size_t i = len; i < limite; ++i) {
        destino[i] = ' ';
    }
    destino[limite] = '\0';
}

void PantallaLCD::mostrarLineas(const char* fila0, const char* fila1) {
    char nuevaFila0[MAX_COLS + 1];
    char nuevaFila1[MAX_COLS + 1];

    copiarYCompletar(fila0, nuevaFila0);
    copiarYCompletar(fila1, nuevaFila1);

    if (strcmp(_fila0Actual, nuevaFila0) != 0) {
        strcpy(_fila0Actual, nuevaFila0);
        _lcd.setCursor(0, 0);
        _lcd.print(_fila0Actual);
    }

    if (_rows > 1 && strcmp(_fila1Actual, nuevaFila1) != 0) {
        strcpy(_fila1Actual, nuevaFila1);
        _lcd.setCursor(0, 1);
        _lcd.print(_fila1Actual);
    }
}

void PantallaLCD::actualizar(uint32_t ahoraMs) {
    (void)ahoraMs;
    // La actualizacion visual ocurre al cambiar el texto para evitar parpadeos innecesarios
}