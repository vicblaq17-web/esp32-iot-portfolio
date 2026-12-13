# 01 · Smart Weather Station
An ESP32 reads temperature and humidity, shows them on an LCD, and sends them to the cloud over MQTT every 10 seconds.

Simulated in Wokwi: https://wokwi.com/projects/483329623001640961



![Simulation running, with the MQTT message received on HiveMQ](Screenshot_20261213-105907.jpg)



## What it does
- Reads a DHT22 sensor every 2 seconds
- Shows the values on a 16x2 LCD
- Publishes JSON to a public MQTT broker every 10 seconds
- Reconnects to Wi-Fi and MQTT if the connection drops

## Parts
ESP32 DevKit, DHT22, 16x2 LCD (I2C)

## Wiring
| Part | Pin | ESP32 |
|------|-----|-------|
| DHT22 | SDA (data) | GPIO 15 |
| DHT22 | VCC | 3V3 |
| DHT22 | GND | GND |
| LCD | SDA | GPIO 21 |
| LCD | SCL | GPIO 22 |
| LCD | VCC | 5V |
| LCD | GND | GND |

## MQTT
- Broker: broker.hivemq.com (public)
- Topic: `vicblaq17/weather/data`
- Message: `{"temp":24.0,"humidity":40}`

## How to run
Open the Wokwi link and press Play. Change the DHT22 values to see the LCD and the MQTT messages update.

## What I learned
- How to wire a DHT22 and an I2C LCD to an ESP32.
- How MQTT carries data to the cloud, and why a connection can drop when the simulation runs slowly.
- How to fix a build error by reading the error message. Mine was one stray letter on line 1.

## Limits
This is a simulation. A real build needs a physical ESP32, DHT22 and LCD. The broker is public, so don't send private data.
