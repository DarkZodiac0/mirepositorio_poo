#include "LectorRFID.h"
#include <stdio.h>
#include <string.h>

LectorRFID::LectorRFID(uint8_t ssPin, uint8_t rstPin, uint8_t sckPin, uint8_t misoPin, uint8_t mosiPin)
    : _ssPin(ssPin),
      _rstPin(rstPin),
      _sckPin(sckPin),
      _misoPin(misoPin),
      _mosiPin(mosiPin),
      _mfrc522(ssPin, rstPin),
      _hayTarjetaPendiente(false),
      _ultimoIntentoMs(0) {
    _ultimoUid[0] = '\0';
}

void LectorRFID::begin() {
    SPI.begin(_sckPin, _misoPin, _mosiPin, _ssPin);
    _mfrc522.PCD_Init();
    _hayTarjetaPendiente = false;
    _ultimoUid[0] = '\0';
}

void LectorRFID::formatearUidHex(const MFRC522::Uid& uid) {
    size_t pos = 0;
    _ultimoUid[0] = '\0';

    for (byte i = 0; i < uid.size && pos + 3 < MAX_UID_BUF; ++i) {
        int escritos = snprintf(_ultimoUid + pos, MAX_UID_BUF - pos, "%02X", uid.uidByte[i]);
        if (escritos > 0) {
            pos += static_cast<size_t>(escritos);
        }
    }
}

void LectorRFID::actualizar(uint32_t ahoraMs) {
    if (ahoraMs - _ultimoIntentoMs < 60) {
        return;
    }
    _ultimoIntentoMs = ahoraMs;

    if (!_mfrc522.PICC_IsNewCardPresent() || !_mfrc522.PICC_ReadCardSerial()) {
        return;
    }

    formatearUidHex(_mfrc522.uid);
    _hayTarjetaPendiente = (_ultimoUid[0] != '\0');

    _mfrc522.PICC_HaltA();
    _mfrc522.PCD_StopCrypto1();
}

bool LectorRFID::consumirNuevaTarjeta(char* outUid, size_t maxLen) {
    if (!_hayTarjetaPendiente || outUid == nullptr || maxLen == 0) {
        return false;
    }

    strncpy(outUid, _ultimoUid, maxLen - 1);
    outUid[maxLen - 1] = '\0';
    _hayTarjetaPendiente = false;
    return true;
}