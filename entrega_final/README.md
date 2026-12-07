# Entrega final - Conectividad Wi-Fi con placa Arduino-compatible (ESP32)

Un ESP32 (programado con el core de Arduino) lee un potenciometro (GPIO34) y envia el valor por IP
(HTTP GET) a `httpbin.org`, registrando codigo HTTP, latencia y RSSI por el monitor serie.

Nota de alcance: la guia pide un modulo ESP8266. El ESP-01 (ESP8266) de Wokwi no respondio a
comandos AT en las pruebas realizadas (Uno con SoftwareSerial, Mega con Serial1, y el ESP-01 solo),
por lo que se uso un ESP32, que Wokwi simula con Wi-Fi. Esta sustitucion se declara en el articulo.

| Archivo | Contenido |
|---|---|
| `wifi_esp32/wifi_esp32.ino` | Sketch documentado |
| `wokwi/diagram.json` | Circuito para Wokwi |
| `registro_mediciones.csv` | Registro original: `t_ms,adc,voltaje_V,codigo_http,latencia_ms,rssi_dBm` |
| `capturas/` | Capturas de la simulacion |
| `articulo/` | Articulo IEEE |

Circuito en Wokwi: https://wokwi.com/projects/482727955538318337

Conexiones: potenciometro VCC a 3V3, GND a GND, SIG a GPIO34. Red simulada `Wokwi-GUEST` (sin clave).

## Estado de validacion
Ejecutado en Wokwi: conexion a `Wokwi-GUEST` al tercer intento (21,7 s), IP 10.10.0.2 y 21 peticiones
HTTP, todas con codigo 200. Latencia: minima 363 ms, maxima 767 ms, media 623 ms, desviacion estandar 78 ms.
Registro original en `registro_mediciones.csv` y `log_conexion.txt`.

No se probo con hardware real. Los valores de latencia y RSSI provienen del simulador.
