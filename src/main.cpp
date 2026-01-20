#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <iomanip>
#include "sib9_parser.h"
#include "ptp_multicast_sender.h"
#include "platform.h"

class SIB9ToPTPConverter {
private:
    PTPMulticastSender ptp_sender_;
    bool running_;
    
public:
    SIB9ToPTPConverter() : ptp_sender_(), running_(false) {}
    
    bool initialize() {
        if (!ptp_sender_.initialize()) {
            std::cerr << "Failed to initialize PTP multicast sender" << std::endl;
            return false;
        }
        return true;
    }
    
    void start() {
        running_ = true;
        // 模拟从5G基站接收SIB9数据
        simulateSIB9Reception();
    }
    
    void stop() {
        running_ = false;
    }
    
private:
    void simulateSIB9Reception() {
        // 这里模拟接收SIB9数据
        // 实际应用中应该从真实的5G基站接口接收数据
        while (running_) {
            // 创建模拟的SIB9数据
            std::vector<uint8_t> sib9_data = createMockSIB9Data();
            
            GPSTime gps_time;
            if (SIB9Parser::parseSIB9Time(sib9_data.data(), sib9_data.size(), gps_time)) {
                uint64_t ptp_seconds;
                uint32_t ptp_nanoseconds;
                SIB9Parser::convertToPTPTime(gps_time, ptp_seconds, ptp_nanoseconds);
                
                // 发送PTP同步消息
                if (ptp_sender_.sendSyncMessage(ptp_seconds, ptp_nanoseconds)) {
                    std::cout << "Sent PTP Sync message" << std::endl;
                }
                
                // 发送Follow_Up消息
                if (ptp_sender_.sendFollowUpMessage(ptp_seconds, ptp_nanoseconds)) {
                    std::cout << "Sent PTP Follow_Up message" << std::endl;
                }
                
                // 定期发送Announce消息
                static int announce_counter = 0;
                if (++announce_counter % 8 == 0) { // 每8次发送一次Announce
                    ptp_sender_.sendAnnounceMessage(ptp_seconds, ptp_nanoseconds);
                    std::cout << "Sent PTP Announce message" << std::endl;
                }
            }
            
            // 每秒发送一次（实际PTP频率可能更高）
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }
    
    std::vector<uint8_t> createMockSIB9Data() {
        // 创建模拟的SIB9数据（当前时间）
        auto now = std::chrono::system_clock::now();
        auto time_t_now = std::chrono::system_clock::to_time_t(now);
        auto nanoseconds = std::chrono::duration_cast<std::chrono::nanoseconds>(
            now.time_since_epoch() % std::chrono::seconds(1)).count();
        
        struct tm tm_time;
        localtime_r(&time_t_now, &tm_time);
        
        std::vector<uint8_t> data(11);
        data[0] = (tm_time.tm_year + 1900) >> 8;
        data[1] = (tm_time.tm_year + 1900) & 0xFF;
        data[2] = tm_time.tm_mon + 1;
        data[3] = tm_time.tm_mday;
        data[4] = tm_time.tm_hour;
        data[5] = tm_time.tm_min;
        data[6] = tm_time.tm_sec;
        data[7] = (nanoseconds >> 24) & 0xFF;
        data[8] = (nanoseconds >> 16) & 0xFF;
        data[9] = (nanoseconds >> 8) & 0xFF;
        data[10] = nanoseconds & 0xFF;
        
        return data;
    }
};

int main() {
    std::cout << "5G SIB9 to PTP Time Synchronization Converter" << std::endl;
    std::cout << "PTP Multicast Address: 224.0.1.129" << std::endl;
    std::cout << "Event Port: 319" << std::endl;
    std::cout << "General Port: 320" << std::endl;
    
    SIB9ToPTPConverter converter;
    if (!converter.initialize()) {
        return -1;
    }
    
    try {
        converter.start();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }
    
    return 0;
}