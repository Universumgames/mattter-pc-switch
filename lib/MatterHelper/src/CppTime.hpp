#pragma once
#include <ctime>
#include <string>

class CppTime {
public:

    /// Checks if the time has been initialized. This is done by checking if the current time is before a certain timestamp (Nov 14 2023). If it is, we assume that the time has not been set yet.
    static bool initialized();

    // Get current UTC time in seconds
    static time_t getCurrentUTCTime();

    static time_t getUptime();

    struct TimeData {
        int year;
        char month;
        char day;
        char hour;
        char minute;
        char second;

        std::string toString() const;
    };

    static TimeData getCurrentTimeData();
};
