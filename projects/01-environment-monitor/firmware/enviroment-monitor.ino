
#include <WiFi.h>
#include <Wire.h>
#include <DHT.h>
#include <U8g2lib.h>
#include <WebServer.h>
#include <ArduinoMqttClient.h>


// =====================================
// MQTT CONFIGURATION
// =====================================

WiFiClient mqttNetwork;
MqttClient mqttClient(mqttNetwork);

const char MQTT_BROKER[] = "broker.hivemq.com";
const int MQTT_PORT = 1883;

const char MQTT_CLIENT_ID[] =
  "vicenziops-esp32c3-sim-9274";

const char MQTT_TOPIC[] =
  "vicenziops/home-lab-iot/env-monitor/telemetry";

unsigned long lastMqttPublish = 0;
unsigned long lastMqttReconnectAttempt = 0;

const unsigned long MQTT_PUBLISH_INTERVAL = 5000;
const unsigned long MQTT_RECONNECT_INTERVAL = 10000;

// =====================================
// VICENZIOPS - HOME LAB IoT
// Environmental Monitoring
// =====================================

// WiFi configuration
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// Hardware pins
#define DHT_PIN 3
#define DHT_TYPE DHT22

#define OLED_SDA 5
#define OLED_SCL 4

// Hardware objects
DHT dht(DHT_PIN, DHT_TYPE);

U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(
  U8G2_R0,
  U8X8_PIN_NONE
);

// HTTP server on port 80
WebServer server(80);

// Sensor data
float temperature = NAN;
float humidity = NAN;
bool sensorOK = false;

unsigned long lastSensorRead = 0;
const unsigned long SENSOR_INTERVAL = 2500;

// =====================================
// HTML PAGE
// =====================================

const char HTML_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">

  <title>VicenziOps | Home Lab IoT</title>

  <style>
    body {
      background: #101820;
      color: white;
      font-family: Arial, sans-serif;
      margin: 0;
      padding: 30px;
      text-align: center;
    }

    h1 { color: #56d6c2; }

    .card {
      background: #202c38;
      padding: 25px;
      margin: 15px auto;
      border-radius: 12px;
      max-width: 350px;
    }

    .value {
      font-size: 36px;
      font-weight: bold;
      margin: 10px;
    }

    .label { color: #aab7c4; }

    #status { color: #56d6c2; }
  </style>
</head>

<body>

  <h1>VICENZIOPS</h1>
  <p>Home Lab - Environmental Monitoring</p>

  <div class="card">
    <p class="label">Temperature</p>
    <div class="value" id="temperature">-- °C</div>

    <p class="label">Humidity</p>
    <div class="value" id="humidity">-- %</div>
  </div>

  <div class="card">
    <p class="label">Device Status</p>
    <p id="status">Loading...</p>
    <p id="ip">IP: --</p>
    <p id="rssi">RSSI: --</p>
  </div>

  <p class="label">Automatic update every 2.5 seconds</p>

  <script>
    async function updateData() {
      try {
        const response = await fetch('/api/telemetry');

        if (!response.ok) {
          throw new Error('HTTP error');
        }

        const data = await response.json();

        document.getElementById('temperature').textContent =
          data.temperature_c.toFixed(1) + ' °C';

        document.getElementById('humidity').textContent =
          data.humidity_pct.toFixed(1) + ' %';

        document.getElementById('status').textContent =
          data.sensor_ok && data.wifi_connected
            ? 'ONLINE'
            : 'CHECK DEVICE';

        document.getElementById('ip').textContent =
          'IP: ' + data.ip;

        document.getElementById('rssi').textContent =
          'RSSI: ' + data.rssi + ' dBm';

      } catch (error) {

        document.getElementById('status').textContent =
          'CONNECTION ERROR';
      }
    }

    updateData();
    setInterval(updateData, 2500);
  </script>

</body>
</html>
)rawliteral";

// =====================================
// HTTP HANDLERS
// =====================================

// Main web page
void handleRoot() {

  server.send_P(200, "text/html", HTML_PAGE);
}

// Sensor telemetry endpoint
void handleTelemetry() {

  bool wifiConnected = WiFi.status() == WL_CONNECTED;

  String ip = wifiConnected
    ? WiFi.localIP().toString()
    : "";

  String json = "{";

  json += "\"sensor_ok\":";
  json += (sensorOK ? "true" : "false");

  json += ",\"temperature_c\":";
  json += String(sensorOK ? temperature : 0.0, 1);

  json += ",\"humidity_pct\":";
  json += String(sensorOK ? humidity : 0.0, 1);

  json += ",\"wifi_connected\":";
  json += (wifiConnected ? "true" : "false");

  json += ",\"ip\":\"";
  json += ip;
  json += "\"";

  json += ",\"rssi\":";
  json += wifiConnected ? String(WiFi.RSSI()) : "0";

  json += "}";

  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);

  Serial.println("HTTP request: /api/telemetry");
  Serial.println(json);
}

// Health check endpoint
void handleHealth() {

  bool wifiConnected = WiFi.status() == WL_CONNECTED;

  unsigned long uptimeSeconds = millis() / 1000UL;

  String json = "{";

  json += "\"status\":\"";
  json += (sensorOK && wifiConnected) ? "ok" : "degraded";
  json += "\",";

  json += "\"device\":\"vicenziops-esp32c3-01\",";

  json += "\"uptime_seconds\":";
  json += String(uptimeSeconds);

  json += ",\"sensor_ok\":";
  json += (sensorOK ? "true" : "false");

  json += ",\"wifi_connected\":";
  json += (wifiConnected ? "true" : "false");

  json += "}";

  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);

  Serial.println("HTTP request: /api/health");
  Serial.println(json);
}

// Invalid route handler
void handleNotFound() {

  server.send(404, "text/plain", "Endpoint not found");
}

// =====================================
// WIFI CONNECTION
// =====================================

void connectWiFi() {

  Serial.println("Connecting to WiFi...");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

  unsigned long start = millis();

  while (
    WiFi.status() != WL_CONNECTED &&
    millis() - start < 30000
  ) {
    Serial.print(".");
    delay(500);
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("WiFi connected!");

    Serial.print("IP: ");
    Serial.println(WiFi.localIP());

    Serial.print("RSSI: ");
    Serial.println(WiFi.RSSI());

  } else {

    Serial.println("WiFi connection failed!");
  }

} // FIM de connectWiFi()


// =====================================
// MQTT CONNECTION
// =====================================

bool connectMQTT() {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[MQTT] WiFi unavailable.");
    return false;
  }

  if (mqttClient.connected()) {
    return true;
  }

  lastMqttReconnectAttempt = millis();

  Serial.println("[MQTT] Connecting to broker...");

  mqttClient.setId(MQTT_CLIENT_ID);

  if (!mqttClient.connect(MQTT_BROKER, MQTT_PORT)) {

    Serial.print("[MQTT] Connection failed. Code: ");
    Serial.println(mqttClient.connectError());

    return false;
  }

  Serial.println("[MQTT] Connected successfully!");

  Serial.print("[MQTT] Broker: ");
  Serial.println(MQTT_BROKER);

  Serial.print("[MQTT] Topic: ");
  Serial.println(MQTT_TOPIC);

  return true;
}

// =====================================
// READ SENSOR
// =====================================

void readSensor() {

  // Register the attempt time, including failures
  lastSensorRead = millis();

  float newHumidity = dht.readHumidity();
  float newTemperature = dht.readTemperature();

  if (isnan(newHumidity) || isnan(newTemperature)) {

    sensorOK = false;

    Serial.println("DHT22 reading failed!");

    return;
  }

  humidity = newHumidity;
  temperature = newTemperature;

  sensorOK = true;

  Serial.print("Temperature: ");
  Serial.print(temperature, 1);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity, 1);
  Serial.println(" %");
}

// =====================================
// MQTT TELEMETRY PUBLISH
// =====================================

void publishTelemetry() {

  if (!mqttClient.connected() || !sensorOK) {
    return;
  }

  char payload[160];

  snprintf(
    payload,
    sizeof(payload),
    "{\"device\":\"esp32c3-01\","
    "\"temperature_c\":%.1f,"
    "\"humidity_pct\":%.1f,"
    "\"sensor_ok\":true}",
    temperature,
    humidity
  );

  mqttClient.beginMessage(MQTT_TOPIC);

  mqttClient.print(payload);

  mqttClient.endMessage();

  Serial.println("[MQTT] Telemetry published:");
  Serial.println(payload);

  lastMqttPublish = millis();
}

// =====================================
// UPDATE OLED
// =====================================

void updateOLED() {

  oled.clearBuffer();

  oled.setFont(u8g2_font_6x10_tf);
  oled.drawStr(0, 10, "HOME LAB - IoT");

  oled.setFont(u8g2_font_helvB14_tf);

  if (sensorOK) {

    char tempText[20];

    snprintf(
      tempText,
      sizeof(tempText),
      "%.1f C",
      temperature
    );

    oled.drawStr(0, 30, tempText);

    char humidityText[20];

    snprintf(
      humidityText,
      sizeof(humidityText),
      "%.1f %%",
      humidity
    );

    oled.drawStr(0, 48, humidityText);

  } else {

    oled.drawStr(0, 30, "SENSOR ERROR");
  }

  oled.setFont(u8g2_font_5x8_tf);

  oled.drawStr(
    0,
    62,
    WiFi.isConnected() ? "HTTP: ONLINE" : "WiFi: OFFLINE"
  );

  oled.sendBuffer();
}

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println(" VICENZIOPS - HOME LAB IoT");
  Serial.println(" HTTP ENVIRONMENTAL MONITOR");
  Serial.println("================================");

  // Connect to WiFi
  connectWiFi();
if (WiFi.status() == WL_CONNECTED) {
  connectMQTT();
}
  // Initialize peripherals
  Wire.begin(OLED_SDA, OLED_SCL);

  dht.begin();
  oled.begin();

  // Initial sensor reading
  delay(2000);

  readSensor();
  updateOLED();

  // Register HTTP routes
  server.on("/", HTTP_GET, handleRoot);

  server.on(
    "/api/telemetry",
    HTTP_GET,
    handleTelemetry
  );

  server.on(
    "/api/health",
    HTTP_GET,
    handleHealth
  );

  server.onNotFound(handleNotFound);

  // Start HTTP server
  if (WiFi.status() == WL_CONNECTED) {

    server.begin();

    Serial.println();
    Serial.println("HTTP SERVER STARTED!");
    Serial.println("Port: 80");

    Serial.print("URL: http://");
    Serial.println(WiFi.localIP());

    Serial.println("Endpoint: /api/telemetry");
    Serial.println("Endpoint: /api/health");

  } else {

    Serial.println(
      "HTTP server not started: WiFi unavailable"
    );
  }
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {

  // Process HTTP requests
  if (WiFi.status() == WL_CONNECTED) {

    server.handleClient();

    // Maintain MQTT connection
    if (mqttClient.connected()) {

      mqttClient.poll();

    } else if (
      millis() - lastMqttReconnectAttempt >=
      MQTT_RECONNECT_INTERVAL
    ) {

      Serial.println("[MQTT] Reconnecting...");
      connectMQTT();
    }
  }

  // Read sensor periodically
  if (millis() - lastSensorRead >= SENSOR_INTERVAL) {

    readSensor();
    updateOLED();

    // Publish telemetry every 5 seconds
    if (
      sensorOK &&
      mqttClient.connected() &&
      millis() - lastMqttPublish >= MQTT_PUBLISH_INTERVAL
    ) {

      publishTelemetry();
    }
  }
}
