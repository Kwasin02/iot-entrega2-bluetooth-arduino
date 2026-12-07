/*
 * Entrega final - Internet de las cosas (Politecnico Grancolombiano)
 * Conectividad Wi-Fi con una placa Arduino-compatible (ESP32, Arduino core).
 *
 * Cada INTERVALO_MS lee un potenciometro (GPIO34, hace de sensor), envia el valor
 * por IP con una peticion HTTP GET a un servidor y registra por el monitor serie
 * una linea CSV:  t_ms,adc,voltaje_V,codigo_http,latencia_ms,rssi_dBm
 *
 * Conexiones: potenciometro VCC -> 3V3, GND -> GND, SIG -> GPIO34
 * Red WiFi simulada de Wokwi: "Wokwi-GUEST" (sin clave, canal 6).
 */
#include <WiFi.h>
#include <HTTPClient.h>

const char *SSID_WIFI  = "Wokwi-GUEST";
const char *CLAVE_WIFI = "";
const char *SERVIDOR   = "http://httpbin.org/get";   // devuelve lo que recibe
const int   PIN_SENSOR = 34;
const unsigned long INTERVALO_MS = 5000;

void setup() {
  Serial.begin(115200);
  Serial.println("# Entrega final IoT: placa + WiFi");
  Serial.print("# Conectando a "); Serial.println(SSID_WIFI);
  unsigned long t0 = millis(), tIntento = t0;
  int intentos = 1;
  WiFi.begin(SSID_WIFI, CLAVE_WIFI, 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(250); Serial.print('.');
    if (millis() - tIntento > 8000) {          // reintentar si no conecta en 8 s
      Serial.println();
      Serial.println("# Reintentando conexion WiFi...");
      WiFi.disconnect(); delay(200);
      WiFi.begin(SSID_WIFI, CLAVE_WIFI, 6);
      intentos++; tIntento = millis();
    }
  }
  Serial.println();
  Serial.print("# Conectado en "); Serial.print(millis() - t0); Serial.print(" ms, intentos: "); Serial.println(intentos);
  Serial.print("# IP: "); Serial.println(WiFi.localIP());
  Serial.println("t_ms,adc,voltaje_V,codigo_http,latencia_ms,rssi_dBm");
}

void loop() {
  int adc = analogRead(PIN_SENSOR);                 // 0..4095
  HTTPClient http;
  String url = String(SERVIDOR) + "?pot=" + adc;
  unsigned long t0 = millis();
  http.begin(url);
  int codigo = http.GET();                          // <0 = error de conexion
  unsigned long lat = millis() - t0;
  http.end();
  Serial.print(millis());  Serial.print(',');
  Serial.print(adc);       Serial.print(',');
  Serial.print(adc * 3.3 / 4095.0, 2); Serial.print(',');
  Serial.print(codigo);    Serial.print(',');
  Serial.print(lat);       Serial.print(',');
  Serial.println(WiFi.RSSI());
  delay(INTERVALO_MS);
}
