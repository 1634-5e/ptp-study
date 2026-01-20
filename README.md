# 5G SIB9 to PTP Time Synchronization Converter

A C++ application that extracts time from 5G base station SIB9 signals and broadcasts PTP (Precision Time Protocol) synchronization messages via UDP multicast.

## Features

- ✅ Parse GPS time from 5G SIB9 system information blocks
- ✅ Convert GPS time to PTP-compatible timestamp format
- ✅ Broadcast PTP Sync, Follow_Up, and Announce messages via UDP multicast
- ✅ Cross-platform support (Windows, Linux, macOS)
- ✅ Modern CMake build system
- ✅ Real-time time synchronization

## Building

### Linux/macOS

```bash
./build.sh
```

### Windows

```batch
build.bat
```

### Manual Build

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Usage

The application will automatically:
1. Parse simulated SIB9 data (replace with real 5G interface in production)
2. Extract GPS time information
3. Convert to PTP timestamp format
4. Broadcast PTP messages to multicast address `224.0.1.129`

### PTP Configuration
- **Multicast Address**: `224.0.1.129`
- **Event Port**: `319`
- **General Port**: `320`

## Project Structure

```
cmake-project/
├── CMakeLists.txt          # Main CMake configuration
├── include/                # Public headers
│   ├── sib9_parser.h       # SIB9 time parsing module
│   └── ptp_multicast_sender.h # PTP multicast sender module
├── src/                    # Source files
│   ├── main.cpp            # Main application
│   ├── sib9_parser.cpp     # SIB9 parsing implementation
│   └── ptp_multicast_sender.cpp # PTP sending implementation
├── build.sh                # Linux/macOS build script
├── build.bat               # Windows build script
└── README.md               # This file
```

## Integration Notes

- Replace the `createMockSIB9Data()` function with real 5G SIB9 data source
- Adjust GPS-UTC leap second offset based on current standards
- Consider network latency compensation for high-precision applications
- Ensure proper firewall configuration for UDP ports 319 and 320

## License

MIT License