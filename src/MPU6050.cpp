#include "MPU6050.h"
constexpr uint8_t PWR_MGMT_1 = 0x6B;
constexpr uint8_t ACCEL_XOUT_H = 0x3B;
constexpr uint8_t GYRO_XOUT_H = 0x43;
#include <math.h>


void MPU6050::writeRegister(uint8_t reg, uint8_t value)
{
    Wire.beginTransmission(mpuAdres);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

void MPU6050::readRegisters(uint8_t reg, uint8_t *buffer, uint8_t length)
{
    Wire.beginTransmission(mpuAdres);
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom(mpuAdres, length);

    for (uint8_t i = 0; i < length; i++)
{
        if (Wire.available())
        {
            buffer[i] = Wire.read();
        }
}
}

bool MPU6050::begin(uint8_t sda, uint8_t scl, uint8_t adres)
{
    mpuAdres = adres;
    Wire.begin(sda, scl);

    writeRegister(PWR_MGMT_1, 0x00);

    delay(100);
    previousTime = micros();

    readAccel();
    calculateRoll();
    calculatePitch();

    gyroRoll = roll;
    gyroPitch = pitch;

    return true;
}

void MPU6050::readAccel()
{
    uint8_t buffer[6];

    readRegisters(ACCEL_XOUT_H, buffer, 6);

    accelX = ((buffer[0] << 8) | buffer[1]) - accelXOffset;
    accelY = ((buffer[2] << 8) | buffer[3]) - accelYOffset;
    accelZ = ((buffer[4] << 8) | buffer[5]) - accelZOffset;
}

void MPU6050::readGyro()
{
    uint8_t buffer[6];

    readRegisters(GYRO_XOUT_H, buffer, 6);

    gyroX = ((buffer[0] << 8) | buffer[1]) - gyroXOffset;
    gyroY = ((buffer[2] << 8) | buffer[3]) - gyroYOffset;
    gyroZ = ((buffer[4] << 8) | buffer[5]) - gyroZOffset;
}

void MPU6050::calibrateGyro()
{
    long sumX = 0;
    long sumY = 0;
    long sumZ = 0;

    const int samples = 1000;

    for (int i = 0; i < samples; i++)
    {
        readGyro();

        sumX += gyroX;
        sumY += gyroY;
        sumZ += gyroZ;

        delay(2);
    }

    gyroXOffset = (float)sumX / samples;
    gyroYOffset = (float)sumY / samples;
    gyroZOffset = (float)sumZ / samples;
}

void MPU6050::calibrateAccel()
{
    long sumX = 0;
    long sumY = 0;
    long sumZ = 0;

    const int samples = 1000;

    for (int i = 0; i < samples; i++)
    {
        readAccel();

        sumX += accelX;
        sumY += accelY;
        sumZ += accelZ;

        delay(2);
    }

    accelXOffset = (float)sumX / samples;
    accelYOffset = (float)sumY / samples;
    accelZOffset = (float)sumZ / samples - 16384.0f;
}

void MPU6050::calculateRoll()
{
    roll = atan2((float)accelY, (float)accelZ) * 180.0 / PI;
}

void MPU6050::calculatePitch()
{
    pitch = atan2(
                (float)-accelX,
                sqrt(
                    (float)accelY * accelY +
                    (float)accelZ * accelZ
                )
            ) * 180.0 / PI;
}

// void MPU6050::readTemperature()
// {
//     uint8_t buffer[2];

//     readRegisters(0x41, buffer, 2);

//     int16_t rawTemp = (buffer[0] << 8) | buffer[1];
//     temperature = (rawTemp / 340.0f) + 36.53f;
// }


void MPU6050::update()
{
    unsigned long currentTime = micros();

    float dt = (currentTime - previousTime) / 1000000.0f;

    previousTime = currentTime;

    readGyro();
    float gyroX_dps = (float)gyroX / 131.0f;
    float gyroY_dps = (float)gyroY / 131.0f;

    gyroRoll += gyroX_dps * dt;
    gyroPitch += gyroY_dps * dt;

    readAccel();
    calculateRoll();
    calculatePitch();
    // readTemperature();

    gyroRoll = 0.98f * gyroRoll + 0.02f * roll;
    gyroPitch = 0.98f * gyroPitch + 0.02f * pitch;
}

int16_t MPU6050::getAccelX()
{
    return accelX;
}

int16_t MPU6050::getAccelY()
{
    return accelY;
}

int16_t MPU6050::getAccelZ()
{
    return accelZ;
}

int16_t MPU6050::getGyroX()
{
    return gyroX;
}

int16_t MPU6050::getGyroY()
{
    return gyroY;
}

int16_t MPU6050::getGyroZ()
{
    return gyroZ;
}

float MPU6050::getRoll()
{
    return gyroRoll;
}
float MPU6050::getPitch()
{
    return gyroPitch;
}
// float MPU6050::getTemperature()
// {
//     return temperature;
// }
