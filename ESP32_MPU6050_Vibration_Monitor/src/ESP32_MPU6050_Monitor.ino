#include <math.h>

#include "MPU6050.h"
#include "Filter.h"
#include "Monitor.h"


// ========================================
// LEDs
// ========================================

#define LED_NORMAL   25
#define LED_WARNING  26
#define LED_ALARM    27


// ========================================
// Timing
// ========================================

const unsigned long SAMPLE_INTERVAL = 10;

unsigned long previousSampleTime = 0;


// ========================================
// Filter configuration
// ========================================

const int FILTER_SIZE = 5;


// Storage for filters

float axStorage[FILTER_SIZE];
float ayStorage[FILTER_SIZE];
float azStorage[FILTER_SIZE];

float gxStorage[FILTER_SIZE];
float gyStorage[FILTER_SIZE];
float gzStorage[FILTER_SIZE];


// Filter objects

MovingAverage filterAx(axStorage, FILTER_SIZE);

MovingAverage filterAy(ayStorage, FILTER_SIZE);

MovingAverage filterAz(azStorage, FILTER_SIZE);

MovingAverage filterGx(gxStorage, FILTER_SIZE);

MovingAverage filterGy(gyStorage, FILTER_SIZE);

MovingAverage filterGz(gzStorage, FILTER_SIZE);


// ========================================
// Objects
// ========================================

MPU6050 mpu;

Monitor monitor;


// ========================================
// LED control
// ========================================

void updateLEDs()
{
    SystemState state = monitor.getState();


    digitalWrite(LED_NORMAL, LOW);

    digitalWrite(LED_WARNING, LOW);

    digitalWrite(LED_ALARM, LOW);


    switch (state)
    {
        case NORMAL:

            digitalWrite(LED_NORMAL, HIGH);

            break;


        case WARNING:

            digitalWrite(LED_WARNING, HIGH);

            break;


        case ALARM:

            digitalWrite(LED_ALARM, HIGH);

            break;
    }
}


// ========================================
// Setup
// ========================================

void setup()
{
    Serial.begin(115200);


    // LEDs

    pinMode(LED_NORMAL, OUTPUT);

    pinMode(LED_WARNING, OUTPUT);

    pinMode(LED_ALARM, OUTPUT);


    // Turn LEDs off

    digitalWrite(LED_NORMAL, LOW);

    digitalWrite(LED_WARNING, LOW);

    digitalWrite(LED_ALARM, LOW);


    // MPU6050

    if (!mpu.begin())
    {
        Serial.println("MPU6050 ERROR");

        while (true)
        {
            delay(1000);
        }
    }


    Serial.println("================================");
    Serial.println("ESP32 MPU6050 MONITOR");
    Serial.println("================================");
}


// ========================================
// Main loop
// ========================================

void loop()
{
    unsigned long currentTime = millis();


    if (currentTime - previousSampleTime < SAMPLE_INTERVAL)
    {
        return;
    }


    previousSampleTime = currentTime;


    // ====================================
    // Raw sensor data
    // ====================================

    int16_t axRaw;
    int16_t ayRaw;
    int16_t azRaw;

    int16_t temperatureRaw;

    int16_t gxRaw;
    int16_t gyRaw;
    int16_t gzRaw;


    if (!mpu.read(
            axRaw,
            ayRaw,
            azRaw,
            temperatureRaw,
            gxRaw,
            gyRaw,
            gzRaw))
    {
        Serial.println("MPU6050 READ ERROR");

        return;
    }


    // ====================================
    // Convert units
    // ====================================

    float ax = mpu.accelToG(axRaw);

    float ay = mpu.accelToG(ayRaw);

    float az = mpu.accelToG(azRaw);


    float gx = mpu.gyroToDegPerSec(gxRaw);

    float gy = mpu.gyroToDegPerSec(gyRaw);

    float gz = mpu.gyroToDegPerSec(gzRaw);


    float temperature =
        mpu.temperatureToC(temperatureRaw);


    // ====================================
    // Filtering
    // ====================================

    float filteredAx = filterAx.update(ax);

    float filteredAy = filterAy.update(ay);

    float filteredAz = filterAz.update(az);


    float filteredGx = filterGx.update(gx);

    float filteredGy = filterGy.update(gy);

    float filteredGz = filterGz.update(gz);


    // ====================================
    // Acceleration magnitude
    // ====================================

    float accelerationMagnitude =
        sqrt(
            filteredAx * filteredAx +
            filteredAy * filteredAy +
            filteredAz * filteredAz
        );


    // ====================================
    // Dynamic acceleration
    // ====================================

    float dynamicAcceleration =
        fabs(accelerationMagnitude - 1.0);


    // ====================================
    // Gyroscope magnitude
    // ====================================

    float gyroMagnitude =
        sqrt(
            filteredGx * filteredGx +
            filteredGy * filteredGy +
            filteredGz * filteredGz
        );


    // ====================================
    // Monitoring
    // ====================================

    monitor.update(
        dynamicAcceleration,
        gyroMagnitude,
        currentTime
    );


    // ====================================
    // LEDs
    // ====================================

    updateLEDs();


    // ====================================
    // Serial output
    // ====================================

    Serial.print("ACC: ");

    Serial.print(filteredAx, 2);

    Serial.print(", ");

    Serial.print(filteredAy, 2);

    Serial.print(", ");

    Serial.print(filteredAz, 2);

    Serial.print(" g");


    Serial.print(" | DYNAMIC: ");

    Serial.print(dynamicAcceleration, 3);

    Serial.print(" g");


    Serial.print(" | GYRO: ");

    Serial.print(filteredGx, 1);

    Serial.print(", ");

    Serial.print(filteredGy, 1);

    Serial.print(", ");

    Serial.print(filteredGz, 1);

    Serial.print(" deg/s");


    Serial.print(" | TEMP: ");

    Serial.print(temperature, 2);

    Serial.print(" C");


    Serial.print(" | STATE: ");

    Serial.println(monitor.getStateName());
}