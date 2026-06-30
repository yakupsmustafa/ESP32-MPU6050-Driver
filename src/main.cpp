#include <Arduino.h>
#include "MPU6050.h"

MPU6050 imu;

void setup()
{
    Serial.begin(115200);

    if (imu.begin(21,22))
{
        Serial.println("\nMPU6050 baslatildi.");

        Serial.println("Gyro kalibrasyonu yapiliyor...");
        imu.calibrateGyro();
 
        Serial.println("Accel kalibrasyonu yapiliyor...");
        Serial.println("Lutfen sensoru duz zeminde tutun.");
        imu.calibrateAccel();

        Serial.println("Accel kalibrasyonu tamamlandi.");

        Serial.println("Kalibrasyon tamamlandi.");
}}


void loop()
{
    imu.update();

    Serial.print("Roll: ");
    Serial.print(imu.getRoll());

    Serial.print("   Pitch: ");
    Serial.println(imu.getPitch());

    // Serial.print("Temperature: ");
    // Serial.println(imu.getTemperature());
    delay(10);
}