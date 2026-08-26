#ifndef MONITOR_H
#define MONITOR_H

#include <Arduino.h>

enum SystemState
{
    NORMAL,
    WARNING,
    ALARM
};


class Monitor
{
private:

    SystemState state;

    float vibrationWarning;
    float vibrationAlarm;

    float gyroWarning;
    float gyroAlarm;

    unsigned long warningTime;
    unsigned long alarmTime;

    unsigned long warningStart;
    unsigned long alarmStart;

    bool warningTiming;
    bool alarmTiming;

public:

    Monitor();

    void update(
        float dynamicAcceleration,
        float gyroMagnitude,
        unsigned long currentTime
    );

    SystemState getState();

    const char* getStateName();
};

#endif