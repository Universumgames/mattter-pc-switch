//
// Created by Tom Arlt on 26.02.26.
//

#include "CppTime.hpp"

#include "MatterManager.hpp"


bool CppTime::initialized() {
    return getCurrentUTCTime() < 1700000000; // Nov 14 2023, if the time is before this, we assume it hasn't been set yet
}

time_t CppTime::getCurrentUTCTime() {
    time_t now;
    time(&now);
    return now;
    // return MatterManager::getInstance()->getCurrentTime();
}

time_t CppTime::getUptime() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec;
}

CppTime::TimeData CppTime::getCurrentTimeData() {
    time_t now = getCurrentUTCTime();
    struct tm timeinfo;
    localtime_r(&now, &timeinfo);

    TimeData data;
    data.year = timeinfo.tm_year + 1900;
    data.month = timeinfo.tm_mon + 1;
    data.day = timeinfo.tm_mday;
    data.hour = timeinfo.tm_hour;
    data.minute = timeinfo.tm_min;
    data.second = timeinfo.tm_sec;

    return data;
}

std::string CppTime::TimeData::toString() const {
    char buffer[20];
    snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d %02d:%02d:%02d",
             year, month, day, hour, minute, second);
    return std::string(buffer);
}