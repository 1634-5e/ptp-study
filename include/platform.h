#ifndef PLATFORM_H
#define PLATFORM_H

#include <cstdint>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #include <windows.h>
    #include <io.h>
    #include <time.h>
    
    // Windows doesn't have these functions
    #define close closesocket
    #define sleep(x) Sleep((x) * 1000)
    
    // Define ssize_t for Windows
    #ifdef _WIN64
        typedef int64_t ssize_t;
    #else
        typedef int32_t ssize_t;
    #endif
    
    // localtime_r equivalent for Windows
    inline struct tm* localtime_r(const time_t* timep, struct tm* result) {
        if (localtime_s(result, timep) != 0) {
            return nullptr;
        }
        return result;
    }
    
    // Initialize Winsock
    class WinsockInitializer {
    public:
        WinsockInitializer() {
            WSADATA wsaData;
            WSAStartup(MAKEWORD(2, 2), &wsaData);
        }
        ~WinsockInitializer() {
            WSACleanup();
        }
    };
    static WinsockInitializer winsockInit;
    
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <cstring>
    #include <ctime>
#endif

#endif // PLATFORM_H