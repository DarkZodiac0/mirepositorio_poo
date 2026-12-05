#include "SistemaControl.h"
#include <cstdio>
#include <cstring>

SistemaControl::SistemaControl(LectorRFID& rfid, IndicadorLED& leds, PantallaLCD& lcd, ServoCompuerta& compuerta)
    : _rfid(rfid),
      _leds(leds),
      _lcd(lcd),
      _compuerta(compuerta),
      _modo(ModoSeguridad::MODO_DOBLE_FACTOR_RFID_ROSTRO),
      _estado(EstadoSistema::ESPERANDO_TARJETA),
      _cmdIdx(0),
      _inicioEstadoMs(0),
      _ultimaIteracionMs(0),
      _contadorCiclosLoop(0) {
    _uidActual[0] = '\0';
    _cmdBuffer[0] = '\0';
}

void SistemaControl::begin(uint32_t ahoraMs) {
    transicionarAEsperandoTarjeta(ahoraMs);
    std::printf("MODE:%u\n", static_cast<unsigned>(_modo));
}

void SistemaControl::establecerModo(ModoSeguridad modo, uint32_t ahoraMs) {
    _modo = modo;
    std::printf("MODE:%u\n", static_cast<unsigned>(_modo));
    if (_estado == EstadoSistema::ESPERANDO_TARJETA || _estado == EstadoSistema::ESPERANDO_ROSTRO) {
        transicionarAEsperandoTarjeta(ahoraMs);
    }
}

void SistemaControl::transicionarAEsperandoTarjeta(uint32_t ahoraMs) {
    _estado = EstadoSistema::ESPERANDO_TARJETA;
    _inicioEstadoMs = ahoraMs;
    _uidActual[0] = '\0';

    _leds.establecerEstado(EstadoLED::APAGADO);
    if (_modo == ModoSeguridad::MODO_DOBLE_FACTOR_RFID_ROSTRO) {
        _lcd.mostrarLineas("Modo 2: RFID+Cam", "Acerque tarjeta");
    } else {
        _lcd.mostrarLineas("Modo 1: SoloRFID", "Acerque tarjeta");
    }
}

void SistemaControl::transicionarAEsperandoRostro(const char* uid, uint32_t ahoraMs) {
    _estado = EstadoSistema::ESPERANDO_ROSTRO;
    _inicioEstadoMs = ahoraMs;
    std::strncpy(_uidActual, uid, MAX_UID_LEN - 1);
    _uidActual[MAX_UID_LEN - 1] = '\0';

    // Paso 1 listo: LED rojo encendido y LCD pidiendo verificacion facial en PC
    _leds.establecerEstado(EstadoLED::ROJO_FIJO);
    _lcd.mostrarLineas("Esperando a la", "verificacion...");
    std::printf("RFID:%s\n", _uidActual);
}

void SistemaControl::transicionarAConcedido(const char* etiqueta, uint32_t ahoraMs) {
    _estado = EstadoSistema::ACCESO_CONCEDIDO;
    _inicioEstadoMs = ahoraMs;

    _leds.establecerEstado(EstadoLED::VERDE_FIJO);
    _compuerta.abrir(ahoraMs);

    char linea2[LCD_COLS + 1];
    if (etiqueta != nullptr && etiqueta[0] != '\0') {
        std::snprintf(linea2, sizeof(linea2), "Puede entrar:%s", etiqueta);
    } else {
        std::snprintf(linea2, sizeof(linea2), "Puede entrar");
    }
    _lcd.mostrarLineas("Acceso concedido", linea2);
    std::printf("EVENT:ALLOWED\n");
}

void SistemaControl::transicionarADenegado(const char* mensajeCorto, const char* codigoEvento, uint32_t ahoraMs) {
    _estado = EstadoSistema::ACCESO_DENEGADO;
    _inicioEstadoMs = ahoraMs;
    _compuerta.cerrar();

    _leds.establecerEstado(EstadoLED::PARPADEO_ROJO);
    _lcd.mostrarLineas("Acceso denegado", (mensajeCorto != nullptr) ? mensajeCorto : "Intente de nuevo");
    std::printf("EVENT:%s\n", (codigoEvento != nullptr) ? codigoEvento : "DENIED");
}

void SistemaControl::procesarSerial(uint32_t ahoraMs) {
    while (Serial.available() > 0) {
        char c = static_cast<char>(Serial.read());
        if (c == '\r') {
            continue;
        }
        if (c == '\n') {
            _cmdBuffer[_cmdIdx] = '\0';
            if (_cmdIdx > 0) {
                ejecutarComandoSerial(_cmdBuffer, ahoraMs);
            }
            _cmdIdx = 0;
        } else if (_cmdIdx < sizeof(_cmdBuffer) - 1) {
            _cmdBuffer[_cmdIdx++] = c;
        } else {
            // Desbordamiento de linea: reiniciar buffer de forma segura
            _cmdIdx = 0;
        }
    }
}

void SistemaControl::ejecutarComandoSerial(const char* linea, uint32_t ahoraMs) {
    if (std::strncmp(linea, "ALLOW", 5) == 0) {
        const char* nombre = "";
        if (linea[5] == ':' && linea[6] != '\0') {
            nombre = linea + 6;
        }
        transicionarAConcedido(nombre, ahoraMs);
    } else if (std::strncmp(linea, "DENY", 4) == 0) {
        const char* motivo = "Rostro invalido";
        if (linea[4] == ':' && linea[5] != '\0') {
            motivo = linea + 5;
        }
        transicionarADenegado(motivo, "DENIED", ahoraMs);
    } else if (std::strcmp(linea, "SET_MODE:1") == 0) {
        establecerModo(ModoSeguridad::MODO_SOLO_RFID, ahoraMs);
    } else if (std::strcmp(linea, "SET_MODE:2") == 0) {
        establecerModo(ModoSeguridad::MODO_DOBLE_FACTOR_RFID_ROSTRO, ahoraMs);
    } else if (std::strcmp(linea, "OPEN") == 0) {
        transicionarAConcedido("MANUAL", ahoraMs);
    }
}

void SistemaControl::actualizar(uint32_t ahoraMs) {
    _contadorCiclosLoop++;
    _ultimaIteracionMs = ahoraMs;

    procesarSerial(ahoraMs);

    if (_estado == EstadoSistema::ESPERANDO_TARJETA) {
        char uidLeido[MAX_UID_LEN];
        if (_rfid.consumirNuevaTarjeta(uidLeido, sizeof(uidLeido))) {
            if (_modo == ModoSeguridad::MODO_SOLO_RFID) {
                std::printf("RFID:%s\n", uidLeido);
                transicionarAConcedido(uidLeido, ahoraMs);
            } else {
                transicionarAEsperandoRostro(uidLeido, ahoraMs);
            }
        }
    } else if (_estado == EstadoSistema::ESPERANDO_ROSTRO) {
        if (ahoraMs - _inicioEstadoMs >= TIMEOUT_VERIFICACION_MS) {
            transicionarADenegado("Tiempo agotado", "TIMEOUT", ahoraMs);
        }
    } else if (_estado == EstadoSistema::ACCESO_CONCEDIDO) {
        if (!_compuerta.estaAbierta() && (ahoraMs - _inicioEstadoMs >= TIEMPO_APERTURA_MS)) {
            transicionarAEsperandoTarjeta(ahoraMs);
        }
    } else if (_estado == EstadoSistema::ACCESO_DENEGADO) {
        if (ahoraMs - _inicioEstadoMs >= TIEMPO_ERROR_MS) {
            transicionarAEsperandoTarjeta(ahoraMs);
        }
    }
}