#ifndef PTP_MULTICAST_SENDER_H
#define PTP_MULTICAST_SENDER_H

#include <cstdint>
#include <string>

class PTPMulticastSender {
public:
    PTPMulticastSender(const std::string& multicast_addr = "224.0.1.129",
                      int event_port = 319,
                      int general_port = 320);
    
    ~PTPMulticastSender();
    
    bool initialize();
    bool sendSyncMessage(uint64_t seconds, uint32_t nanoseconds);
    bool sendFollowUpMessage(uint64_t seconds, uint32_t nanoseconds);
    bool sendAnnounceMessage(uint64_t seconds, uint32_t nanoseconds);
    
private:
    std::string multicast_addr_;
    int event_port_;
    int general_port_;
    int event_socket_;
    int general_socket_;
    
    bool createSocket(int& socket_fd, int port);
    bool sendPTPMessage(int socket_fd, const void* message, size_t length);
};

#endif // PTP_MULTICAST_SENDER_H