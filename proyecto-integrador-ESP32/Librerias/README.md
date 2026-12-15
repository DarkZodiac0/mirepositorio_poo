# Manual de usuario — Sistema de control de acceso automático (2FA)

Este manual describe la operación diaria, el registro de usuarios, el flujo de autenticación de dos factores (credencial RFID/NFC + reconocimiento facial LBPH) y la resolución de fallas frecuentes del sistema de control de acceso.

---

## 1. Descripción general del sistema

El sistema combina un **firmware en C++ sobre ESP32** (encargado de los periféricos físicos y el control de acceso) con una **aplicación de escritorio en Python (`Tkinter` + OpenCV LBPH)** comunicadas mediante **puerto serial**:

* **Capa de hardware / firmware (ESP32):** gestiona el lector RFID (`LectorRFID`), los indicadores luminosos (`IndicadorLED`), la pantalla (`PantallaLCD`) y el actuador de la compuerta (`ServoCompuerta`) bajo la interfaz abstracta `DispositivoBase` y la coordinación de `SistemaControl`.
* **Capa de escritorio / host (Python):** administra las credenciales (`TarjetaNFC`), ejecuta la verificación biométrica facial con el modelo `rostrosLBPH.yml` y el registro `rostros_db.json`, y coordina los mensajes seriales (`RFID:`, `MODE:`, `EVENT:`, `ALLOW:`, `DENY:`).

---

## 2. Preparación antes de usar

1. **Conexión física:** verifica que el ESP32, el lector RFID, los LEDs indicadores, la pantalla y el servomotor de la compuerta estén correctamente alimentados y cableados en la protoboard o montaje final.
2. **Conexión al equipo:** conecta el ESP32 mediante cable USB a la computadora donde corre la aplicación de escritorio.
3. **Archivos de validación facial:** asegúrate de contar con el modelo entrenado (`rostrosLBPH.yml`) y la base de datos de usuarios (`rostros_db.json`) en la carpeta correspondiente del proyecto en Python.
4. **Inicio del software:** abre la interfaz gráfica en **Tkinter**, selecciona el puerto serial asignado al ESP32 y confirma que la comunicación esté activa.

---

## 3. Operación paso a paso (flujo de acceso 2FA)

### Paso 1: primer factor (tarjeta / etiqueta RFID)
1. Mantén el sistema en reposo esperando lectura.
2. Acerca la tarjeta o etiqueta RFID al lector (`LectorRFID`).
3. El firmware envía el identificador (`uid`) hacia la aplicación en Python por el puerto serial.
4. El host busca el `uid` en los registros y valida mediante `TarjetaNFC` que la credencial exista y se encuentre activa (`activa = True`).
   * Si la tarjeta no está registrada o está inactiva, el acceso se rechaza (`DENY`) sin avanzar al segundo factor.

### Paso 2: segundo factor (reconocimiento facial LBPH)
1. Si la tarjeta es válida, el sistema solicita la verificación facial en la interfaz de `Tkinter`.
2. Coloca el rostro de frente a la cámara con iluminación uniforme y sin obstrucciones severas.
3. El módulo de visión compara la captura contra `rostrosLBPH.yml` y `rostros_db.json`, verificando que la identidad facial corresponda al titular asociado a la credencial (`id_usuario`).

### Paso 3: respuesta de la compuerta e indicadores
* **Acceso concedido (`ALLOW`):**
  * La interfaz muestra la confirmación del usuario autenticado.
  * `IndicadorLED` activa la señal verde (`VERDE_FIJO`).
  * `ServoCompuerta` gira hacia el ángulo de apertura (`_anguloAbierto`) y permanece abierta durante `_duracionAperturaMs` antes de regresar automáticamente al ángulo de cierre (`_anguloCerrado`) sin bloquear el sistema.
* **Acceso denegado (`DENY`):**
  * La compuerta permanece cerrada (`_anguloCerrado`).
  * La interfaz notifica el rechazo y `IndicadorLED` muestra el estado de error/denegación (`ROJO_FIJO` o `PARPADEO_ROJO`).

---

## 4. Registro y mantenimiento de usuarios (resumen operativo)

* **Alta de usuario / credencial:** registra los datos del usuario (`id_usuario`, `nombre`, `rol`, `activa`) vinculados al `uid` de su tarjeta en el registro de credenciales y captura sus muestras faciales para actualizar `rostros_db.json` y reentrenar `rostrosLBPH.yml`.
* **Baja o suspensión:** marca la credencial como inactiva (`activa = False`) o retira su registro para bloquear el acceso de inmediato.

---

## 5. Solución rápida de problemas comunes

| Síntoma | Causa probable | Acción recomendada |
| :--- | :--- | :--- |
| La interfaz de Python no recibe lecturas del RFID | Puerto serial incorrecto, cable USB suelto o baudrate distinto. | Revisa el puerto COM/TTY seleccionado, reconecta el cable USB y verifica que la velocidad serial coincida en firmware y Python. |
| La tarjeta no pasa el primer factor | UID no registrado o credencial marcada como inactiva. | Revisa el registro de la tarjeta y confirma que `activa` esté habilitada para ese usuario. |
| El reconocimiento facial rechaza a un usuario válido | Poca luz, cámara desenfocada o modelo desactualizado. | Mejora la iluminación, limpia/ajusta la cámara y, si hubo cambios en el registro, regenera `rostrosLBPH.yml` y `rostros_db.json`. |
| La compuerta no se abre o no cierra sola | Falta de alimentación externa en servos o cable de señal suelto. | Revisa la alimentación de los servomotores (evitando sobrecargar el regulador del ESP32) y verifica `_pinServo1` / `_pinServo2`. |
| Los LEDs o la pantalla no responden | Pin mal asignado o falso contacto en protoboard. | Verifica continuidad en las conexiones físicas y revisa los pines configurados en `IndicadorLED` y `PantallaLCD`. |

---

## 6. Buenas prácticas de uso

* No desconectes el cable USB ni cortes la energía bruscamente durante la escritura de archivos o actualización de registros.
* Alimenta los servomotores con una fuente adecuada para evitar caídas de voltaje o reinicios del ESP32 al mover la compuerta.
* Mantén respaldados `rostrosLBPH.yml` y `rostros_db.json` al realizar pruebas o ajustes en el sistema.
