# System Architecture — IoT Environmental Monitoring

## 1. Overview

This document describes the planned architecture of the IoT Environmental Monitoring Station.

The system uses an ESP32-C3 microcontroller to collect environmental measurements, display information locally, and transmit telemetry over a Wi-Fi network.

## 2. System Components

| Component | Responsibility |
|---|---|
| ESP32-C3 SuperMini | Main processing unit |
| DHT22 / AM2302 | Temperature and humidity measurements |
| OLED SSD1315 | Local data visualization |
| Wi-Fi | Wireless network connectivity |
| MQTT Broker | Telemetry message distribution |
| InfluxDB | Time-series data storage |
| Grafana | Data visualization and monitoring |

## 3. Architecture Diagram

```mermaid
flowchart TD
    A[DHT22 Sensor] -->|Temperature / Humidity| B[ESP32-C3]
    B -->|I2C| C[OLED Display]
    B -->|Wi-Fi| D[Local Network]
    D --> E[Mosquitto MQTT Broker]
    E --> F[InfluxDB]
    F --> G[Grafana Dashboard]
```

## 4. Data Flow

1. The DHT22 collects temperature and humidity measurements.
2. The ESP32-C3 reads and processes the sensor data.
3. Measurements are displayed on the OLED screen through I2C communication.
4. The ESP32-C3 connects to the local Wi-Fi network.
5. Telemetry data is transmitted to the local MQTT broker.
6. InfluxDB stores the received measurements.
7. Grafana presents historical data and monitoring indicators.

## 5. Communication Protocols

| Protocol | Purpose |
|---|---|
| I2C | Communication between ESP32-C3 and OLED |
| GPIO | Reading DHT22 sensor data |
| Wi-Fi | Wireless connectivity |
| MQTT | Telemetry message exchange |

## 6. Planned Development Phases

### Phase 1 — Hardware Validation
- Assemble ESP32-C3 and peripherals.
- Validate sensor readings.
- Test OLED communication.
- Confirm Wi-Fi connectivity.

### Phase 2 — Firmware Development
- Implement sensor reading.
- Display measurements locally.
- Implement error handling.
- Organize telemetry data.

### Phase 3 — Network Integration
- Configure MQTT communication.
- Connect to the local broker.
- Validate message delivery.

### Phase 4 — Monitoring
- Configure InfluxDB.
- Build Grafana dashboards.
- Analyze historical measurements.

## 7. Security Considerations

- Keep Wi-Fi credentials outside public source code.
- Avoid exposing MQTT services to the public internet.
- Restrict access to monitoring services.
- Use local network communication for initial experiments.

## 8. Current Status

**Status:** Planning

The hardware has been acquired. Physical assembly, firmware implementation, and system validation are pending.

---

**Project:** Home Lab IoT & Network Monitoring  
**Repository:** VicenziOps/home-lab-iot  
**Author:** VicenziOps
