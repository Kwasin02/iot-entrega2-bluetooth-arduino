/*
 * Entrega 2 - Internet de las cosas (Politécnico Grancolombiano)
 * Control de dos LED (verde y rojo) por Bluetooth con Arduino UNO + HC-05.
 *
 * Autor: Roman Mateo Gomez Diaz
 *
 * Funcionamiento:
 *   El módulo HC-05 recibe caracteres por Bluetooth y los entrega a la placa
 *   por un puerto serie (UART). La placa interpreta cada carácter como un
 *   comando y responde por el mismo enlace.
 *
 * Comandos (un carácter):
 *   V / v : enciende / apaga el LED verde (pin 8)
 *   R / r : enciende / apaga el LED rojo  (pin 7)
 *   A / a : enciende / apaga ambos LED
 *   ?     : informa el estado de los LED y los contadores
 *
 * Modos de compilación (constante SIMULACION):
 *   1 -> simulador (Wokwi/Tinkercad): el enlace "Bluetooth" se emula con el
 *        monitor serie, que usa el puerto serie por hardware (pines 0 y 1).
 *   0 -> montaje real: el HC-05 va en los pines 10 (RX) y 11 (TX) usando
 *        SoftwareSerial, y el puerto serie por hardware queda libre para
 *        depurar por USB. El pin RXD del HC-05 debe ir con divisor de
 *        tensión (1 kΩ y 2 kΩ) porque trabaja a 3,3 V.
 */

#define SIMULACION 1          // cambiar a 0 con el HC-05 físico
#define VELOCIDAD  9600       // baudios; debe coincidir con el HC-05

#if SIMULACION
  #define BT Serial
#else
  #include <SoftwareSerial.h>
  SoftwareSerial BT(10, 11);  // RX, TX de la placa
#endif

const int LED_VERDE = 8;
const int LED_ROJO  = 7;

unsigned long comandosValidos   = 0;
unsigned long comandosInvalidos = 0;

void setup() {
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_ROJO, LOW);

  BT.begin(VELOCIDAD);
#if !SIMULACION
  Serial.begin(VELOCIDAD);    // depuración por USB
#endif
  BT.println(F("Listo. Comandos: V v R r A a ?"));
}

void loop() {
  if (BT.available() > 0) {
    char c = BT.read();
    if (c == '\r' || c == '\n') return;   // ignora fin de línea
    ejecutar(c);
  }
}

void ejecutar(char c) {
  switch (c) {
    case 'V': digitalWrite(LED_VERDE, HIGH); responder(F("OK: LED verde ON"));  break;
    case 'v': digitalWrite(LED_VERDE, LOW);  responder(F("OK: LED verde OFF")); break;
    case 'R': digitalWrite(LED_ROJO, HIGH);  responder(F("OK: LED rojo ON"));   break;
    case 'r': digitalWrite(LED_ROJO, LOW);   responder(F("OK: LED rojo OFF"));  break;
    case 'A': digitalWrite(LED_VERDE, HIGH); digitalWrite(LED_ROJO, HIGH);
              responder(F("OK: ambos ON"));  break;
    case 'a': digitalWrite(LED_VERDE, LOW);  digitalWrite(LED_ROJO, LOW);
              responder(F("OK: ambos OFF")); break;
    case '?': estado(); return;
    default:
      comandosInvalidos++;
      BT.print(F("ERROR: comando desconocido '"));
      BT.print(c);
      BT.println(F("'"));
      return;
  }
  comandosValidos++;
}

void responder(const __FlashStringHelper *msg) {
  BT.println(msg);
}

void estado() {
  BT.print(F("Verde="));  BT.print(digitalRead(LED_VERDE) ? F("ON") : F("OFF"));
  BT.print(F(" Rojo="));  BT.print(digitalRead(LED_ROJO)  ? F("ON") : F("OFF"));
  BT.print(F(" validos=")); BT.print(comandosValidos);
  BT.print(F(" invalidos=")); BT.println(comandosInvalidos);
}
