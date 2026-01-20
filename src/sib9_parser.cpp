#include "sib9_parser.h"
#include <cstring>
#include <iostream>

// GPS时间起点：1980-01-06 00:00:00 UTC
// GPS与UTC的闰秒偏移（截至2024年为18秒，需要根据实际情况更新）
const int GPS_UTC_LEAP_SECONDS = 18;

bool SIB9Parser::parseSIB9Time(const uint8_t* sib9_data, size_t length, GPSTime& gps_time) {
    // 这里简化实现，实际需要完整的ASN.1解码
    // 假设SIB9数据格式为：[year(2)][month(1)][day(1)][hour(1)][minute(1)][second(1)][nanosecond(4)]
    if (length < 11) {
        std::cerr << "SIB9 data too short" << std::endl;
        return false;
    }
    
    // 解析时间字段（大端序）
    gps_time.year = (sib9_data[0] << 8) | sib9_data[1];
    gps_time.month = sib9_data[2];
    gps_time.day = sib9_data[3];
    gps_time.hour = sib9_data[4];
    gps_time.minute = sib9_data[5];
    gps_time.second = sib9_data[6];
    gps_time.nanosecond = (sib9_data[7] << 24) | (sib9_data[8] << 16) | 
                         (sib9_data[9] << 8) | sib9_data[10];
    
    return true;
}

time_t SIB9Parser::gpsTimeToUnixTime(const GPSTime& gps_time) {
    struct tm tm_time = {0};
    tm_time.tm_year = gps_time.year - 1900;
    tm_time.tm_mon = gps_time.month - 1;
    tm_time.tm_mday = gps_time.day;
    tm_time.tm_hour = gps_time.hour;
    tm_time.tm_min = gps_time.minute;
    tm_time.tm_sec = gps_time.second;
    tm_time.tm_isdst = 0;
    
    time_t unix_time = mktime(&tm_time);
    // 减去GPS闰秒偏移
    unix_time -= GPS_UTC_LEAP_SECONDS;
    
    return unix_time;
}

void SIB9Parser::convertToPTPTime(const GPSTime& gps_time, uint64_t& seconds, uint32_t& nanoseconds) {
    time_t unix_seconds = gpsTimeToUnixTime(gps_time);
    seconds = static_cast<uint64_t>(unix_seconds);
    nanoseconds = gps_time.nanosecond;
}

bool SIB9Parser::parseASN1SIB9(const uint8_t* data, size_t length, GPSTime& gps_time) {
    // 实际应用中需要完整的ASN.1解码器
    // 这里使用简化版本
    return parseSIB9Time(data, length, gps_time);
}