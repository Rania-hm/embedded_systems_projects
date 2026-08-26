#include "Monitor.h"


Monitor::Monitor()
{
    state = NORMAL;

    vibrationWarning = 0.20;
    vibrationAlarm   = 0.50;

    gyroWarning = 100.0;
    gyroAlarm   = 200.0;

    warningTime = 100;
    alarmTime   = 200;

    warningStart = 0;
    alarmStart = 0;

    warningTiming = false;
    alarmTiming = false;
}


void Monitor::update(
    float dynamicAcceleration,
    float gyroMagnitude,
    unsigned long currentTime
)
{
    bool warningCondition =
        dynamicAcceleration >= vibrationWarning ||
        gyroMagnitude >= gyroWarning;


    bool alarmCondition =
        dynamicAcceleration >= vibrationAlarm ||
        gyroMagnitude >= gyroAlarm;


    // ==============================
    // Alarm
    // ==============================

    if (alarmCondition)
    {
        if (!alarmTiming)
        {
            alarmTiming = true;

            alarmStart = currentTime;
        }


        if (currentTime - alarmStart >= alarmTime)
        {
            state = ALARM;
        }
    }
    else
    {
        alarmTiming = false;

        alarmStart = 0;
    }


    // ==============================
    // Warning
    // ==============================

    if (warningCondition && !alarmCondition)
    {
        if (!warningTiming)
        {
            warningTiming = true;

            warningStart = currentTime;
        }


        if (currentTime - warningStart >= warningTime)
        {
            state = WARNING;
        }
    }
    else
    {
        warningTiming = false;

        warningStart = 0;
    }


    // ==============================
    // Normal
    // ==============================

    if (!warningCondition && !alarmCondition)
    {
        state = NORMAL;
    }
}


SystemState Monitor::getState()
{
    return state;
}


const char* Monitor::getStateName()
{
    switch (state)
    {
        case NORMAL:
            return "NORMAL";

        case WARNING:
            return "WARNING";

        case ALARM:
            return "ALARM";
    }

    return "UNKNOWN";
}