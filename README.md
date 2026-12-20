# Smart Automatic Plant Watering System

An automated, Arduino UNO–based irrigation system that monitors soil moisture, ambient temperature, humidity, and reservoir water level in real time. The system activates a submersible DC water pump when the soil drops below a moisture threshold and shuts it off automatically once adequate moisture is restored, provided the tank has sufficient water.

## Key Features

- **Automated Irrigation:** Waters plants only when soil moisture drops below the configured threshold.
- **Dry-Run Protection:** Checks reservoir water level before activating the pump to prevent empty-tank operation.
- **Environmental Sensing:** Tracks ambient temperature and humidity alongside soil conditions.
- **Real-Time Status Display:** Shows live sensor readings and pump state on a 0.96-inch I2C OLED screen.
- **Low-Power Switching:** Uses a TIP122 NPN Darlington transistor to safely drive the DC water pump from an Arduino digital pin.

## Problem Statement

Manual plant watering is prone to irregular schedules, daily time overhead, and water wastage from overwatering—all of which negatively impact plant health and yield.

## Components

| Category | Component | Specification | Qty |
| :--- | :--- | :--- | :---: |
| Controller | Arduino UNO | ATmega328P microcontroller (7V–12V) | 1 |
| Sensor | Soil Moisture Sensor | Analog/digital soil moisture detection (3.3V–5V) | 1 |
| Sensor | JSN-SR04T | Waterproof ultrasonic distance sensor (20–600 cm, 3V–5.5V) | 1 |
| Sensor | DHT11 | Temperature (0–50°C) & Humidity (20–80% RH) sensor (3.3V–5V) | 1 |
| Display | OLED (SSD1306) | 0.96-inch I2C OLED display (3.3V–5V) | 1 |
| Driver | TIP122 | NPN Darlington transistor switch (up to 100V) | 1 |
| Switch | SPDT Slide Switch | ON/OFF control | 1 |
| Power | 9V Battery | 6F22 9V power supply | 1 |
| Actuator | Mini DC Water Pump | 3V–6V submersible DC pump | 1 |

## Pin Configuration

| Component | Module Pin | Arduino UNO Pin |
| :--- | :--- | :--- |
| Soil Moisture Sensor | Signal (S) | `A3` |
| DHT11 Sensor | Data (DAT) | `D2` |
| TIP122 Transistor | Base (B) | `D3` |
| JSN-SR04T | TRIG | `D4` |
| JSN-SR04T | ECHO | `D5` |
| OLED (SSD1306) | SDA / SCL | `A4` / `A5` (I2C) |

## Working Principle

1. **Soil Sensing:** The soil moisture sensor measures current soil dryness via `A3`.
2. **Water Level Check:** The JSN-SR04T waterproof ultrasonic sensor measures the distance to the water surface (`D4`/`D5`) to ensure the reservoir is not empty.
3. **Environmental Monitoring:** The DHT11 sensor records ambient temperature and humidity (`D2`).
4. **Actuation Logic:** The Arduino UNO evaluates the readings against preset thresholds. If the soil is dry and the tank level is safe, it drives the TIP122 transistor (`D3`) to power the mini DC water pump.
5. **Auto Shutoff & Display:** The pump stops automatically once sufficient soil moisture is reached. Real-time sensor values and pump status are shown on the 0.96-inch SSD1306 I2C OLED display.
