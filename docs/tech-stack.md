# Project Technology Stack

## 1. Core Frameworks
- **Qt 6.6+**: Main framework for UI and event handling.
- **Qt Quick / QML**: For the fluid camera grid interface.
- **Qt Multimedia**: Primary module for media playback and RTSP stream handling.

## 2. Network & Streaming Strategy (CRITICAL)
- **Architecture**: App is a Client (Monitor), receiving video over LAN.
- **Camera Source**: Raspberry Pi 3B+ acting as an RTSP server.
- **Protocol**: RTSP (Real-Time Streaming Protocol).
- **Backend**: Use Qt's built-in `QMediaPlayer` (which uses GStreamer backend on Linux) to decode and render the RTSP stream. Do NOT use OpenCV for pure streaming to save CPU, unless computer vision processing is explicitly requested.

## 3. Development Environment
- **OS**: Linux Mint 22.3 (Ubuntu-based).
- **Build System**: CMake 3.20+.
- **Compiler**: GCC / G++.
