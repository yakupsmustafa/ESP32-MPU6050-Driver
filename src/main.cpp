#include <Arduino.h>
#include "MPU6050.h"

MPU6050 imu;

void setup()
{
    MPU6050Status status = imu.begin(21, 22); // SDA pin 21, SCL pin 22
    if (status == MPU6050Status::OK)
    {
        Serial.println("\nMPU6050 baslatildi.");

        Serial.println("Gyro kalibrasyonu yapiliyor...");
        imu.calibrateGyro();

        Serial.println("Accel kalibrasyonu yapiliyor...");
        Serial.println("Lutfen sensoru duz zeminde tutun.");
        imu.calibrateAccel();

        Serial.println("Accel kalibrasyonu tamamlandi.");
        Serial.println("Kalibrasyon tamamlandi.");
    }
    else
    {
        Serial.print("MPU6050 hatasi: ");

        switch (status)
        {
            case MPU6050Status::I2CError:
                Serial.println("I2C hatasi");
                break;

            case MPU6050Status::DeviceNotFound:
                Serial.println("MPU6050 bulunamadi");
                break;

            default:
                Serial.println("Bilinmeyen hata");
                break;
        }

        while (true);
    }   
}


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