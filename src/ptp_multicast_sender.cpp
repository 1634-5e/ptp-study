#include "ptp_multicast_sender.h"
#include "platform.h"
#include <iostream>

PTPMulticastSender::PTPMulticastSender(const std::string& multicast_addr, int event_port, int general_port)
    : multicast_addr_(multicast_addr), event_port_(event_port), general_port_(general_port),
      event_socket_(-1), general_socket_(-1) {}

PTPMulticastSender::~PTPMulticastSender() {
    if (event_socket_ != -1) close(event_socket_);
    if (general_socket_ != -1) close(general_socket_);
}

bool PTPMulticastSender::initialize() {
    return createSocket(event_socket_, event_port_) && createSocket(general_socket_, general_port_);
}

bool PTPMulticastSender::createSocket(int& socket_fd, int port) {
    socket_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (socket_fd < 0) {
        std::cerr << "Failed to create socket" << std::endl;
        return false;
    }
    
    // 设置组播TTL
    unsigned char ttl = 1;
    if (setsockopt(socket_fd, IPPROTO_IP, IP_MULTICAST_TTL, reinterpret_cast<const char*>(&ttl), sizeof(ttl)) < 0) {
        std::cerr << "Failed to set multicast TTL" << std::endl;
        close(socket_fd);
        socket_fd = -1;
        return false;
    }
    
    return true;
}

bool PTPMulticastSender::sendPTPMessage(int socket_fd, const void* message, size_t length) {
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(event_port_);
    addr.sin_addr.s_addr = inet_addr(multicast_addr_.c_str());
    
    ssize_t sent = sendto(socket_fd, static_cast<const char*>(message), static_cast<int>(length), 0,
                         (struct sockaddr*)&addr, sizeof(addr));
    return sent == static_cast<ssize_t>(length);
}

// 简化版本：发送基本的PTP消息
bool PTPMulticastSender::sendSyncMessage(uint64_t seconds, uint32_t nanoseconds) {
    // 创建简单的PTP Sync消息（44字节）
    uint8_t buffer[44] = {0};
    buffer[0] = 0x00; // Sync message type
    buffer[1] = 0x02; // PTP version 2.0
    buffer[2] = 0x00;
    buffer[3] = 0x2C; // Length = 44
    
    // 填充时间戳（简化）
    for (int i = 0; i < 6; i++) {
        buffer[32 + i] = (seconds >> (40 - i * 8)) & 0xFF;
    }
    for (int i = 0; i < 4; i++) {
        buffer[38 + i] = (nanoseconds >> (24 - i * 8)) & 0xFF;
    }
    
    return sendPTPMessage(event_socket_, buffer, sizeof(buffer));
}

bool PTPMulticastSender::sendFollowUpMessage(uint64_t seconds, uint32_t nanoseconds) {
    uint8_t buffer[44] = {0};
    buffer[0] = 0x08; // Follow_Up message type
    buffer[1] = 0x02; // PTP version 2.0
    buffer[2] = 0x00;
    buffer[3] = 0x2C; // Length = 44
    
    for (int i = 0; i < 6; i++) {
        buffer[32 + i] = (seconds >> (40 - i * 8)) & 0xFF;
    }
    for (int i = 0; i < 4; i++) {
        buffer[38 + i] = (nanoseconds >> (24 - i * 8)) & 0xFF;
    }
    
    return sendPTPMessage(general_socket_, buffer, sizeof(buffer));
}

bool PTPMulticastSender::sendAnnounceMessage(uint64_t seconds, uint32_t nanoseconds) {
    uint8_t buffer[60] = {0};
    buffer[0] = 0x0B; // Announce message type
    buffer[1] = 0x02; // PTP version 2.0
    buffer[2] = 0x00;
    buffer[3] = 0x3C; // Length = 60
    
    for (int i = 0; i < 6; i++) {
        buffer[32 + i] = (seconds >> (40 - i * 8)) & 0xFF;
    }
    for (int i = 0; i < 4; i++) {
        buffer[38 + i] = (nanoseconds >> (24 - i * 8)) & 0xFF;
    }
    
    return sendPTPMessage(general_socket_, buffer, sizeof(buffer));
}