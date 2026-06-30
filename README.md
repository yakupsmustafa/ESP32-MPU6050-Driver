# ESP32-MPU6050-Driver

A lightweight MPU6050 driver written in C++ for ESP32 using PlatformIO.

## Features

- I2C communication
- Accelerometer driver
- Gyroscope driver
- Gyroscope calibration
- Accelerometer calibration
- Roll calculation
- Pitch calculation
- Complementary filter
- Configurable SDA/SCL pins
- Configurable I2C address (0x68 / 0x69)

## Hardware

- ESP32 DevKit
- MPU6050

Default pins:

| Signal | ESP32 |
|--------|------|
| SDA | GPIO21 |
| SCL | GPIO22 |

## Example

```cpp
#include "MPU6050.h"

MPU6050 imu;

void setup()
{
    imu.begin(21,22);
    imu.calibrateGyro();
    imu.calibrateAccel();
}

void loop()
{
    imu.update();
}
```

## Project Structure

```
include/
src/
platformio.ini
```

## License

MIT License
