# ESPHome Configuration for Environmental Sensor

This project uses an **ESP32-C3** microcontroller along with three environmental sensors to monitor temperature, humidity, CO2, TVOCs, and pressure. The data is displayed on a small OLED screen using the **SSD1306** driver.

## Bits and pieces needed

- **ESP32-C3 Super Mini**: The main microcontroller.
- **BME280**: For temperature, humidity, and pressure readings.
- **SGP30**: For measuring CO2 and Total Volatile Organic Compounds (TVOCs).
- **SH1106 OLED Display**: To display the sensor data.
- **Breadboard & Jumper wires**: For prototyping the circuit.

## Wiring

![Photo of wiring on breadboard](./ESP32_wiring.jpg)

- **ESP32-C3 to Sensors:**
  - **BME280** (I2C interface):
    - **SDA** (Green) to **Pin 8**
    - **SCK** (Orange) to **Pin 9**
  - **SGP30** (I2C interface):
    - **SDA** (Green) to **Pin 8**
    - **SCK** (Orange) to **Pin 9**
  - **SH1106 Display** (I2C interface):
    - **SDA** (Green) to **Pin 8**
    - **SCK** (Orange) to **Pin 9**
- **Power:**
  - **3.3V** power to the devices.
  - **5V** power to the ESP32-C3.

### Pinout

| Component | Pin | Description |
|-----------|-----|-------------|
| ESP32-C3  | 8   | I2C SDA     |
| ESP32-C3  | 9   | I2C SCK     |
| ESP32-C3  | 3.3V | Power (3.3V)|
| ESP32-C3  | 5V  | Power (5V)  |
