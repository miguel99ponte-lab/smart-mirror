#include <DHT.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

const char *WIFI_SSID = "NET-1858";
const char *WIFI_PASS = "WTRNMGS9";
const char *MQTT_SERVER = "192.168.1.59";
const int MQTT_PORT = 1883;

// --- ALTERA APENAS ESTAS 2 LINHAS EM CADA ESP32 ---
// ESP32 1 (Quarto):   "ESP32_Quarto"   e "mirror/quarto"
// ESP32 2 (Sala):     "ESP32_Sala"     e "mirror/sala"
// ESP32 3 (Exterior): "ESP32_Exterior" e "mirror/exterior"
const char *MQTT_CLIENT_ID = "ESP32_Sala";
const char *MQTT_TOPIC = "mirror/sala";

#define DHTPIN 27
#define DHTTYPE DHT11
#define GAS_PIN 34
#define BUZZER_PIN 25

const int LIMIAR_GAS = 1500;
const float LIMIAR_TEMP = 45.0f;
const float LIMIAR_HUMIDADE = 85.0f;

const unsigned long PUBLISH_INTERVAL = 10000;
const unsigned long SENSOR_INTERVAL = 2000;

DHT dht(DHTPIN, DHTTYPE);
WiFiClient espClient;
PubSubClient mqttClient(espClient);

unsigned long lastSensorRead = 0;
unsigned long lastPublish = 0;

void ligarWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) {
    delay(250);
  }
}

void ligarMQTT() {
  if (WiFi.status() != WL_CONNECTED) {
    ligarWiFi();
    if (WiFi.status() != WL_CONNECTED) return;
  }
  if (mqttClient.connected()) return;

  unsigned long t0 = millis();
  while (!mqttClient.connected() && millis() - t0 < 5000) {
    if (mqttClient.connect(MQTT_CLIENT_ID)) {
      Serial.println(F("📡 Ligado ao broker MQTT!"));
    } else {
      delay(500);
    }
  }
}

void publicarJSON(float humidade, float tempDHT, int valorGas, bool alerta) {
  ligarMQTT();
  if (!mqttClient.connected()) {
    Serial.println(F("⚠️ Sem ligacao MQTT"));
    return;
  }

  JsonDocument doc;
  doc["device_id"] = MQTT_CLIENT_ID;
  doc["humidity"] = isnan(humidade) ? 0.0f : humidade;
  doc["humidity_ok"] = !isnan(humidade);
  doc["temperature"] = isnan(tempDHT) ? 0.0f : tempDHT;
  doc["temperature_ok"] = !isnan(tempDHT);
  doc["gas"] = valorGas;
  doc["alerta"] = alerta;

  char jsonBuffer[256];
  serializeJson(doc, jsonBuffer);

  mqttClient.publish(MQTT_TOPIC, jsonBuffer);
  Serial.print(F("📤 "));
  Serial.print(MQTT_TOPIC);
  Serial.print(F(" -> "));
  Serial.println(jsonBuffer);
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.print(F("🚀 A iniciar "));
  Serial.println(MQTT_CLIENT_ID);

  dht.begin();

  pinMode(BUZZER_PIN, OUTPUT);
  noTone(BUZZER_PIN);

  mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
  ligarWiFi();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print(F("📶 Wi-Fi ligado | IP: "));
    Serial.println(WiFi.localIP());
    ligarMQTT();
  } else {
    Serial.println(F("⚠️ Wi-Fi nao ligou no arranque"));
  }
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    ligarWiFi();
  }
  if (WiFi.status() == WL_CONNECTED && !mqttClient.connected()) {
    ligarMQTT();
  }
  mqttClient.loop();

  unsigned long now = millis();
  if (now - lastSensorRead < SENSOR_INTERVAL) {
    return;
  }
  lastSensorRead = now;

  float humidade = dht.readHumidity();
  float tempDHT = dht.readTemperature();
  int valorGas = analogRead(GAS_PIN);
  bool alerta = false;

  Serial.println(F("----------------------------------------"));

  if (isnan(humidade)) {
    Serial.println(F("💧 Humidade: erro na leitura"));
  } else {
    Serial.print(F("💧 Humidade: "));
    Serial.print(humidade, 1);
    Serial.println(F("%"));
    if (humidade > LIMIAR_HUMIDADE) {
      Serial.println(F("🚨 ALERTA: Humidade elevada"));
      alerta = true;
    }
  }

  if (isnan(tempDHT)) {
    Serial.println(F("🌡️ Temperatura: erro na leitura"));
  } else {
    Serial.print(F("🌡️ Temperatura: "));
    Serial.print(tempDHT, 1);
    Serial.println(F(" C"));
    if (tempDHT > LIMIAR_TEMP) {
      Serial.println(F("🚨 ALERTA: Temperatura elevada"));
      alerta = true;
    }
  }

  Serial.print(F("🔥 Gas (ADC): "));
  Serial.println(valorGas);
  if (valorGas > LIMIAR_GAS) {
    Serial.println(F("🚨 ALERTA: Limiar de gas ultrapassado"));
    alerta = true;
  }

  if (alerta) {
    tone(BUZZER_PIN, 1000);
  } else {
    noTone(BUZZER_PIN);
  }

  if (now - lastPublish >= PUBLISH_INTERVAL) {
    lastPublish = now;
    publicarJSON(humidade, tempDHT, valorGas, alerta);
  }
}