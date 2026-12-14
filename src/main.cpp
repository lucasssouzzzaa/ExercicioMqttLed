// Placa: ESP32. Biblioteca: PubSubClient (Nick O'Leary)
#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID = "SENAI EDUCACIONAL";
const char* WIFI_SENHA = "info@134";
const char* BROKER = "broker.hivemq.com";
const int PINO_LED = 2;
const unsigned long INTERVALO = 500;

WiFiClient wifi;
PubSubClient mqtt(wifi);
String modo = "OFF";
unsigned long ultimoPisca = 0, ultimaTentativa = 0;

void aoReceber(char* topico, byte* dados, unsigned int tam) {
  String cmd;
  for (unsigned int i = 0; i < tam; i++) cmd += (char)dados[i];
  if (cmd != "ON" && cmd != "OFF" && cmd != "BLINK") return;
  modo = cmd;
  if (modo != "BLINK") digitalWrite(PINO_LED, modo == "ON");
  Serial.println("Comando: " + modo);
}

void conectar() {
  if (WiFi.status() != WL_CONNECTED) return;
  String id = "esp32-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  if (mqtt.connect(id.c_str())) {
    mqtt.subscribe("senai/esp32/led", 1);  // troque pelo tópico que seu app usa
    Serial.println("Broker conectado");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PINO_LED, OUTPUT);
  WiFi.begin(WIFI_SSID, WIFI_SENHA);
  mqtt.setServer(BROKER, 1883);
  mqtt.setCallback(aoReceber);
}

void loop() {
  if (!mqtt.connected() && millis() - ultimaTentativa > 3000) {
    ultimaTentativa = millis();
    conectar();
  }
  mqtt.loop();
  if (modo == "BLINK" && millis() - ultimoPisca >= INTERVALO) {
    ultimoPisca = millis();
    digitalWrite(PINO_LED, !digitalRead(PINO_LED));
  }
}