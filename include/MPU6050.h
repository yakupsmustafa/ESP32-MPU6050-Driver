#ifndef MPU6050_H
#define MPU6050_H

#include <Arduino.h>
#include <Wire.h>

enum class MPU6050Status
{
    OK,
    I2CError,
    DeviceNotFound,
};


class MPU6050
{
public:

    MPU6050();
    MPU6050Status begin(uint8_t sdaPin, uint8_t sclPin, uint8_t address = 0x68);
    void readAccel();
    void readGyro();
    void calibrateGyro();
    void calibrateAccel();
    void calculateRoll();
    void calculatePitch();
    MPU6050Status update();
    // void readTemperature();

    int16_t getAccelX();
    int16_t getAccelY();
    int16_t getAccelZ();
    int16_t getGyroX();
    int16_t getGyroY();
    int16_t getGyroZ();
    float getRoll();
    float getPitch();
    // float getTemperature();

private:

    bool writeRegister(uint8_t reg, uint8_t value);
    bool readRegister(uint8_t reg, uint8_t &value);
    bool readRegisters(uint8_t reg, uint8_t *buffer, uint8_t length);
    uint8_t mpuAddress; // MPU6050 I2C adresi

    int16_t accelX;
    int16_t accelY;
    int16_t accelZ;
    int16_t gyroX;
    int16_t gyroY;
    int16_t gyroZ;
    float gyroXOffset;
    float gyroYOffset;
    float gyroZOffset;
    float accelXOffset;
    float accelYOffset;
    float accelZOffset;
    float roll;
    float pitch;
    float gyroRoll;
    float gyroPitch;
    // float temperature;


    unsigned long previousTime;
};

#endif