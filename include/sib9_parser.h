#ifndef SIB9_PARSER_H
#define SIB9_PARSER_H

#include <cstdint>
#include <string>
#include "platform.h"

struct GPSTime {
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint32_t nanosecond;
};

class SIB9Parser {
public:
    /**
     * 从SIB9消息中解析GPS时间
     * @param sib9_data SIB9的原始数据（ASN.1编码）
     * @param length 数据长度
     * @return 解析成功返回true，否则返回false
     */
    static bool parseSIB9Time(const uint8_t* sib9_data, size_t length, GPSTime& gps_time);
    
    /**
     * 将GPS时间转换为PTP时间戳格式
     * PTP使用seconds和nanoseconds表示
     */
    static void convertToPTPTime(const GPSTime& gps_time, uint64_t& seconds, uint32_t& nanoseconds);
    
private:
    /**
     * GPS时间转Unix时间戳（考虑GPS闰秒偏移）
     */
    static time_t gpsTimeToUnixTime(const GPSTime& gps_time);
    
    /**
     * 解析ASN.1编码的SIB9消息
     */
    static bool parseASN1SIB9(const uint8_t* data, size_t length, GPSTime& gps_time);
};

#endif // SIB9_PARSER_H