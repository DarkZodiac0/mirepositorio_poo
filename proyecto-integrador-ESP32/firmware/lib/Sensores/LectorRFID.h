#ifndef LECTOR_RFID_H
#define LECTOR_RFID_H

#include "DispositivoBase.h"
#include <SPI.h>
#include <MFRC522.h>

class LectorRFID : public DispositivoBase {
public:
    static constexpr size_t MAX_UID_BUF = 24;

    LectorRFID(uint8_t ssPin, uint8_t rstPin, uint8_t sckPin, uint8_t misoPin, uint8_t mosiPin);

    void begin() override;
    void actualizar(uint32_t ahoraMs) override;

    bool consumirNuevaTarjeta(char* outUid, size_t maxLen);

private:
    uint8_t _ssPin;
    uint8_t _rstPin;
    uint8_t _sckPin;
    uint8_t _misoPin;
    uint8_t _mosiPin;

    MFRC522 _mfrc522;
    char _ultimoUid[MAX_UID_BUF];
    bool _hayTarjetaPendiente;
    uint32_t _ultimoIntentoMs;

    void formatearUidHex(const MFRC522::Uid& uid);
};

#endif // LECTOR_RFID_H