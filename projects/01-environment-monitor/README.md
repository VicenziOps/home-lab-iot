# 01 - IoT Environmental Monitoring Station

**Estação de monitoramento ambiental utilizando ESP32-C3, sensor DHT22 e display OLED.**

## 1. Project Overview | Visão Geral

This project aims to develop a compact IoT device capable of collecting environmental data, displaying measurements locally, and transmitting information over a Wi-Fi network.

O projeto tem como objetivo desenvolver um dispositivo IoT compacto capaz de coletar dados ambientais, apresentar medições localmente e transmitir informações através de uma rede Wi-Fi.

## 2. Objectives | Objetivos

- Monitor temperature and humidity.
- Display real-time measurements on an OLED screen.
- Establish Wi-Fi connectivity.
- Develop a mechanism for transmitting sensor data.
- Integrate collected information into a monitoring dashboard.

## 3. Hardware Requirements | Hardware

| Component | Description |
|---|---|
| ESP32-C3 SuperMini | Main microcontroller |
| DHT22 / AM2302 | Temperature and humidity sensor |
| OLED 0.96" SSD1315 | 128x64 I2C display |
| USB-C cable | Power and programming |

## 4. System Architecture | Arquitetura

The ESP32-C3 will act as the central processing unit, collecting sensor measurements and managing communication with the display and network.

Planned architecture:

```text
       DHT22 SENSOR
             |
             v
          ESP32-C3
          /      \
         v        v
      OLED      Wi-Fi
                   |
                   v
                HTTP/MQTT
                   |
                   v
              Monitoring
               Dashboard
```

## 5. Technologies | Tecnologias

- Embedded Systems
- ESP32-C3
- Arduino IDE
- C/C++
- I2C Communication
- Wi-Fi
- HTTP / MQTT
- Grafana
- InfluxDB

## 6. Development Phases | Etapas de Desenvolvimento

- [ ] Hardware assembly
- [ ] ESP32-C3 initial configuration
- [ ] DHT22 sensor integration
- [ ] OLED display integration
- [ ] Wi-Fi connectivity
- [ ] Data transmission
- [ ] Dashboard integration
- [ ] Testing and documentation

## 7. Testing and Results | Testes e Resultados

Testing procedures, measurements, screenshots, and observations will be documented as development progresses.

Os procedimentos de teste, medições, capturas de tela e observações serão registrados conforme o desenvolvimento avançar.

## 8. Project Status | Status

**Current status:** In Development

- Initial circuit simulated successfully.
- DHT22 sensor readings validated.
- OLED display integration validated in simulation.
- Wi-Fi connectivity established.
- HTTP server initialized on port 80.

Physical hardware validation is pending.
HTTP endpoint request validation is pending.

---

**Author:** VicenziOps

Part of the Home Lab IoT & Network Monitoring project.

## 9. Simulation Results | Resultados da Simulação

### Test 01 — Initial Sensor Reading

**Status:** Passed

- DHT22 sensor successfully initialized.
- Temperature and humidity measurements received.
- OLED display updated successfully.
- Serial Monitor displayed sensor readings.

### Test 02 — Dynamic Sensor Variation

**Status:** Passed

| Parameter | Simulated Value |
|---|---:|
| Temperature | 80.0 °C |
| Humidity | 0.0% |

**Expected behavior:**
The OLED display and Serial Monitor must automatically reflect changes made to the virtual sensor.

**Result:** Successful. Both interfaces displayed the updated values.

**Environment:** Wokwi ESP32-C3 Simulator.

**Note:** These results represent virtual simulation tests, not physical hardware validation.

## 10. Simulation Environment

The project was developed and tested using the Wokwi online simulator.

**Wokwi Project:** [Open Simulation](https://wokwi.com/projects/484580312237039617))

The simulation validates:
- DHT22 sensor readings.
- OLED display communication.
- Dynamic temperature and humidity updates.
- Serial Monitor output.

Physical hardware validation is pending.


## 11. HTTP Server Implementation

**Status:** Implemented in simulation; endpoint validation pending.

The ESP32-C3 firmware now includes an HTTP server running on port 80.

### Available Routes

| Route | Method | Description |
|---|---|---|
| `/` | GET | Environmental monitoring web page |
| `/api/telemetry` | GET | Sensor and connectivity data in JSON format |

### Telemetry Data

The JSON endpoint provides:

- Temperature
- Humidity
- Sensor status
- Wi-Fi connectivity
- IP address
- RSSI value

### Simulation Results

- Wi-Fi connection established.
- HTTP server successfully started.
- Port 80 initialized.
- HTTP routes registered.
- OLED updated with device information.

**Environment:** Wokwi ESP32-C3 Simulator.

**Note:** External HTTP request validation is pending due to Wokwi public gateway limitations.
Physical hardware validation is also pending.

## 12. Simulation Evidence | Evidências da Simulação

All tests documented below were performed using the Wokwi ESP32-C3 simulator.

### Test 01 — Initial Sensor Readings

**Status:** Passed

Initial validation of temperature and humidity readings, OLED visualization, and Serial Monitor output.

![Initial readings](screenshots/initial-readings.png.png)

### Test 02 — Dynamic Sensor Variation

**Status:** Passed

The virtual sensor values were modified during execution to validate dynamic updates.

Test parameters:
- Temperature: 80.0 °C
- Humidity: 0.0%

Both the OLED display and Serial Monitor reflected the changes.

![Dynamic sensor test](screenshots/dynamic-test.png.webp)

### Test 03 — Wi-Fi Connectivity

**Status:** Passed

- SSID: Wokwi-GUEST
- IP Address: 10.10.0.2

Wi-Fi connectivity was successfully established and verified through the Serial Monitor.

### Test 04 — HTTP Server Initialization

**Status:** Passed — Server startup

- HTTP server initialized on port 80.
- Main route `/` registered.
- Telemetry endpoint `/api/telemetry` registered.
- Device status displayed on OLED.

External HTTP request validation is pending due to Wokwi public gateway limitations.

![HTTP server initialization](screenshots/http-server-started.png.png)

### Simulation Environment

**Platform:** Wokwi ESP32-C3 Simulator

**Simulation:** [Open Wokwi Project](https://wokwi.com/projects/484580312237039617)

**Note:** Simulation results do not replace physical hardware validation. The SSD1315 display controller will also require validation with the physical device.

## 13. Source Code | Código-fonte

The ESP32-C3 firmware is available in this repository:

- [Environmental Monitoring Firmware](firmware/environment-monitor.ino)

The firmware includes:

- DHT22 temperature and humidity acquisition.
- OLED data visualization.
- Wi-Fi connectivity.
- Automatic sensor updates.
- HTTP server initialization.
- JSON telemetry endpoint.

**Simulation:** [Open Wokwi Project](https://wokwi.com/projects/484588049490399233)

**Current limitations:**
- External HTTP request validation is pending.
- Physical hardware validation is pending.
- SSD1315 compatibility must be verified with the physical display.

## 14. HTTP API & Health Monitoring

**Status:** Implemented in simulation. External request validation pending.

The ESP32-C3 firmware implements an HTTP server on port 80.

### Available Endpoints

| Endpoint | Method | Description |
|---|---|---|
| `/` | GET | Environmental monitoring web page |
| `/api/telemetry` | GET | Temperature, humidity and network information |
| `/api/health` | GET | Device health and uptime information |

### Health Check Response

Example JSON response:

```json
{
  "status": "ok",
  "device": "vicenziops-esp32c3-01",
  "uptime_seconds": 120,
  "sensor_ok": true,
  "wifi_connected": true
}
```

### Implementation

- HTTP server initialized on port 80.
- Three GET routes registered.
- JSON responses implemented.
- Device uptime tracking implemented.
- Sensor and Wi-Fi status included in health monitoring.
- HTTP 404 response for unknown routes.

### Validation

The firmware compiled and the HTTP server started successfully in Wokwi.

Actual HTTP request and response validation is pending.
Physical hardware validation is also pending.

## 15. MQTT Integration | Integração MQTT

**Status:** Successfully tested in simulation.

The ESP32-C3 firmware implements MQTT communication using the ArduinoMqttClient library.

### Architecture

- Publisher: ESP32-C3.
- Broker: HiveMQ Public MQTT Broker.
- Subscriber: HiveMQ Web Client.
- Protocol: MQTT over TCP.
- QoS: 0.

### MQTT Topic

`vicenziops/home-lab-iot/env-monitor/telemetry`

### Published Telemetry

The device periodically publishes JSON messages containing:

- Device identifier.
- Temperature.
- Humidity.
- Sensor operational status.

### Test Results

- Successfully connected to the MQTT broker.
- Successfully published telemetry messages.
- Successfully subscribed to the configured topic.
- Received multiple messages in real time.
- Validated the JSON payload structure.

### Evidence

![MQTT Publish Subscribe Test](screenshots/mqtt-publish-subscribe.png)

**Environment:** Wokwi Simulator + HiveMQ Public Broker.

**Security note:** Only simulated environmental measurements were transmitted. No private network information or credentials were published.

Physical hardware validation is pending.
