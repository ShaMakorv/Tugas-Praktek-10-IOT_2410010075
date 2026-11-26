#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// --- Konfigurasi Wi-Fi & MQTT ---
const char* WIFI_SSID     = "NAMA_WIFI_KAMU";
const char* WIFI_PASSWORD = "PASSWORD_WIFI_KAMU";
const char* MQTT_SERVER   = "broker.hivemq.com"; // atau IP broker lokal (mis. Mosquitto)
const int   MQTT_PORT     = 1883;

// --- Topik MQTT (NIM: 2410010075) ---
const char* TOPIC_SUHU  = "iot/2410010075/sensor/suhu";
const char* TOPIC_RELAY = "iot/2410010075/aktuator/relay";
const char* TOPIC_PWM   = "iot/2410010075/aktuator/pwm";

// --- Pin Hardware ---
#define DHT_PIN        4     // Pin data DHT22
#define DHT_TYPE       DHT22
#define RELAY_PIN      26    // GPIO 26 untuk Relay
#define LED_PWM_PIN    2     // GPIO 2 untuk LED PWM
#define PWM_FREQ       5000  // Frekuensi PWM 5 kHz
#define PWM_RESOLUTION 8     // Resolusi 8-bit (0-255)

// Catatan: Jika modul relay kamu Active-LOW, ubah RELAY_ON menjadi LOW dan RELAY_OFF menjadi HIGH
const int RELAY_ON  = HIGH;
const int RELAY_OFF = LOW;

WiFiClient espClient;
PubSubClient mqttClient(espClient);
DHT dht(DHT_PIN, DHT_TYPE);

unsigned long lastTempPublish = 0;
const unsigned long PUBLISH_INTERVAL = 3000; // Kirim data setiap 3 detik

void setupWiFi() {
  delay(10);
  Serial.println();
  Serial.print("Menghubungkan ke Wi-Fi: ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi terhubung! IP: ");
  Serial.println(WiFi.localIP());
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  message.trim();

  Serial.print("Pesan masuk [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(message);

  // Kontrol Relay pada GPIO 26
  if (String(topic) == TOPIC_RELAY) {
    if (message.equalsIgnoreCase("ON") || message == "1" || message.equalsIgnoreCase("true")) {
      digitalWrite(RELAY_PIN, RELAY_ON);
      Serial.println("Relay -> ON (GPIO 26)");
    } else if (message.equalsIgnoreCase("OFF") || message == "0" || message.equalsIgnoreCase("false")) {
      digitalWrite(RELAY_PIN, RELAY_OFF);
      Serial.println("Relay -> OFF (GPIO 26)");
    }
  }

  // Kontrol kecerahan LED PWM pada GPIO 2 (0-255)
  if (String(topic) == TOPIC_PWM) {
    int dutyCycle = message.toInt();
    dutyCycle = constrain(dutyCycle, 0, 255);
    ledcWrite(LED_PWM_PIN, dutyCycle);
    Serial.print("PWM LED (GPIO 2) -> ");
    Serial.println(dutyCycle);
  }
}

void reconnectMQTT() {
  while (!mqttClient.connected()) {
    Serial.print("Menghubungkan ke MQTT Broker...");
    String clientId = "ESP32-2410010075-" + String(random(0xffff), HEX);

    if (mqttClient.connect(clientId.c_str())) {
      Serial.println(" terhubung!");
      mqttClient.subscribe(TOPIC_RELAY);
      mqttClient.subscribe(TOPIC_PWM);
      Serial.println("Subscribed ke topik relay & pwm.");
    } else {
      Serial.print(" gagal, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" coba lagi dalam 3 detik...");
      delay(3000);
    }
  }
}

void publishTemperature() {
  float tempC = dht.readTemperature();

  if (isnan(tempC)) {
    Serial.println("Gagal membaca data dari sensor DHT22!");
    return;
  }

  char payload[16];
  dtostrf(tempC, 4, 2, payload); // Format 2 angka di belakang koma

  if (mqttClient.publish(TOPIC_SUHU, payload)) {
    Serial.print("Publish suhu ke ");
    Serial.print(TOPIC_SUHU);
    Serial.print(": ");
    Serial.print(payload);
    Serial.println(" °C");
  } else {
    Serial.println("Gagal publish data suhu.");
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);

  // Inisialisasi PWM pada GPIO 2
  ledcAttach(LED_PWM_PIN, PWM_FREQ, PWM_RESOLUTION);
  ledcWrite(LED_PWM_PIN, 0);

  dht.begin();
  setupWiFi();

  mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
}

void loop() {
  if (!mqttClient.connected()) {
    reconnectMQTT();
  }
  mqttClient.loop();

  unsigned long now = millis();
  if (now - lastTempPublish >= PUBLISH_INTERVAL) {
    lastTempPublish = now;
    publishTemperature();
  }
}
