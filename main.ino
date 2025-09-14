// Include the required libraries for DS18B20
#include <OneWire.h>
#include <DallasTemperature.h>

// Include the required library for MPU-6050
#include <Wire.h>
#include <MPU6050.h>

// DS18B20 setup
#define ONE_WIRE_BUS 2   // Data wire is connected to Arduino digital pin 2
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// MPU-6050 setup
MPU6050 mpu;             // Create an MPU-6050 object

void setup() {
  // Initialize serial communication
  Serial.begin(9600);

  // Initialize DS18B20 sensor
  sensors.begin();
  Serial.println("DS18B20 Temperature Sensor Ready");

  // Initialize MPU-6050
  Wire.begin();          // Start I2C communication
  mpu.initialize();      // Initialize the MPU-6050 sensor

  // Check if MPU-6050 is connected
  if (mpu.testConnection()) {
    Serial.println("MPU-6050 Connected");
  } else {
    Serial.println("MPU-6050 Connection Failed");
    while (1); // Halt if MPU-6050 is not detected
  }
}

void loop() {
  // ********** DS18B20 Temperature Sensor **********
  // Request temperature readings
  sensors.requestTemperatures();

  // Fetch temperature in Celsius
  float temperatureC = sensors.getTempCByIndex(0);

  // Print temperature to Serial Monitor
  Serial.print("Temperature (Celsius): ");
  Serial.print(temperatureC);
  Serial.println(" °C");

  // ********** MPU-6050 Accelerometer & Gyroscope **********
  // Variables to store sensor readings
  int16_t ax, ay, az;  // Accelerometer values
  int16_t gx, gy, gz;  // Gyroscope values

  // Read accelerometer and gyroscope data
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  // Print accelerometer readings
  Serial.print("Accelerometer: ");
  Serial.print("X=");
  Serial.print(ax);
  Serial.print(" Y=");
  Serial.print(ay);
  Serial.print(" Z=");
  Serial.println(az);

  // Print gyroscope readings
  Serial.print("Gyroscope: ");
  Serial.print("X=");
  Serial.print(gx);
  Serial.print(" Y=");
  Serial.print(gy);
  Serial.print(" Z=");
  Serial.println(gz);

  // Wait for 1 second before next reading
  delay(1000);
}