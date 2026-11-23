# Control de LED por Bluetooth con Arduino UNO y HC-05

Entrega 2 — Módulo *Internet de las cosas*, Politécnico Grancolombiano.
Autor: Roman Mateo Gomez Diaz.

Circuito que recibe comandos por Bluetooth (módulo HC-05) en una placa Arduino UNO
y controla dos LED (verde y rojo) mediante comunicación serie.

## Contenido

| Archivo | Descripción |
|---|---|
| `bluetooth_leds/bluetooth_leds.ino` | Sketch documentado |
| `wokwi/diagram.json` | Punto de partida del circuito para Wokwi (revisar conexiones al cargarlo) |
| `registro_pruebas.csv` | Registro de pruebas: columnas "esperado" prellenadas; las "observado" las llena el autor con su simulación |
| `capturas/` | Capturas del montaje y de la ejecución (agregar) |
| `articulo/` | Artículo en formato IEEE (agregar versión final) |

## Conexiones

| Componente | Pin Arduino | Nota |
|---|---|---|
| HC-05 VCC | 5 V | |
| HC-05 GND | GND | |
| HC-05 TXD | D10 | RX de la placa (SoftwareSerial) |
| HC-05 RXD | D11 | Con divisor de tensión 1 kΩ / 2 kΩ (el HC-05 usa 3,3 V) |
| LED verde (+ 220 Ω) | D8 | Cátodo a GND |
| LED rojo (+ 220 Ω) | D7 | Cátodo a GND |

## Comandos

`V`/`v` verde ON/OFF · `R`/`r` rojo ON/OFF · `A`/`a` ambos ON/OFF · `?` estado.

## Modos

- `#define SIMULACION 1`: el enlace Bluetooth se emula con el monitor serie del simulador (pines 0 y 1).
- `#define SIMULACION 0`: montaje con HC-05 en D10/D11 (SoftwareSerial).

## Cómo reproducir

1. Abrir el circuito en Wokwi (enlace público): https://wokwi.com/projects/481460396860821505
2. Cargar `bluetooth_leds/bluetooth_leds.ino` y el circuito.
3. Iniciar la simulación, abrir el monitor serie a 9600 baudios y enviar cada comando.
4. Registrar lo observado en `registro_pruebas.csv` y tomar capturas.

## Estado de validación

El circuito se ejecutó en el simulador Wokwi con `SIMULACION 1`: el enlace Bluetooth se emula
con el monitor serie, porque Wokwi no incluye el módulo HC-05. Las 8 pruebas de
`registro_pruebas.csv` coincidieron con lo esperado (capturas en `capturas/`).

**No** se ha probado con un HC-05 físico: eso exigiría `SIMULACION 0`, SoftwareSerial en los
pines 10/11, el divisor de tensión en el RXD del módulo y el emparejamiento con un teléfono.
