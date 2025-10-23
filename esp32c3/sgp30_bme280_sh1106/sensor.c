#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <Adafruit_SGP30.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// I2C Addresses
#define BME280_ADDRESS 0x76
#define SGP30_ADDRESS 0x58
#define OLED_ADDRESS 0x3C

// Pin Definitions
#define SDA_PIN 8
#define SCL_PIN 9

// Create sensor objects
Adafruit_BME280 bme;  // BME280 sensor
Adafruit_SGP30 sgp30; // SGP30 sensor

// Create OLED display object
Adafruit_SSD1306 display(128, 64, &Wire, -1); // OLED display with 128x64 resolution

// Wifi credentials (for use with ESP32)
const char* ssid = "";
const char* password = "";

void setup() {
  // Start Serial Monitor for logging
  Serial.begin(115200);

  // Initialize I2C communication
  Wire.begin(SDA_PIN, SCL_PIN);

  // Connect to Wi-Fi (for ESP32 OTA and API)
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("WiFi connected");

  // Initialize the BME280 sensor
  if (!bme.begin(BME280_ADDRESS)) {
    Serial.println("Could not find a valid BME280 sensor!");
    while (1);
  }

  // Initialize the SGP30 sensor
  if (!sgp30.begin(SGP30_ADDRESS)) {
    Serial.println("Could not find a valid SGP30 sensor!");
    while (1);
  }

  // Initialize OLED display
  if (!display.begin(SSD1306_I2C_ADDRESS, OLED_ADDRESS)) {
    Serial.println("Failed to initialize OLED display");
    while (1);
  }
  display.display();
  delay(2000);  // Wait for 2 seconds to allow the display to initialize
}

void loop() {
  // Read BME280 sensor data
  float temperature = bme.readTemperature();  // Temperature in Celsius
  float humidity = bme.readHumidity();        // Humidity percentage
  float pressure = bme.readPressure() / 100.0F;  // Pressure in hPa

  // Read SGP30 sensor data
  uint16_t eco2 = 0;
  uint16_t tvoc = 0;
  if (sgp30.IAQmeasure()) {
    eco2 = sgp30.eCO2;  // eCO2 in ppm
    tvoc = sgp30.TVOC;  // TVOC in ppb
  }

  // Display sensor data on OLED screen
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("Temp: ");
  display.print(temperature);
  display.print(" C");

  display.setCursor(0, 12);
  display.print("Humd: ");
  display.print(humidity);
  display.print(" %");

  display.setCursor(0, 24);
  display.print("Pres: ");
  display.print(pressure);
  display.print(" hPa");

  display.setCursor(0, 36);
  display.print("Tvoc: ");
  display.print(tvoc);
  display.print(" ppb");

  display.setCursor(0, 48);
  display.print("Co2 : ");
  display.print(eco2);
  display.print(" ppm");

  display.display();

  // Wait 1 second before updating again
  delay(1000);
}
