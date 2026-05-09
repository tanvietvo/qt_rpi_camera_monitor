# qt_rpi_camera_monitor

Lightweight Camera Monitor built with Qt 6 (QML + C++) to display RTSP
streams served by Raspberry Pi cameras. The app uses Qt Multimedia
(QMediaPlayer + QVideoSink) for efficient, hardware-accelerated playback.

## Features
- Simple, QML-driven UI with a C++ `RtspCamera` backend
- Uses `QVideoSink` + `VideoOutput` for native rendering
- Auto-reconnect on transient network failures

## Tech Stack
- Qt 6 (Core, Gui, Qml, Quick, Multimedia)
- C++17
- CMake 3.20+
- GStreamer backend on Linux (used by Qt Multimedia)

## Prerequisites (Linux)
- Qt 6 development libraries and tools (Qt 6.5+ recommended)
- CMake (>= 3.20)
- A C++17-capable compiler (g++ / clang++)
- GStreamer and common plugins for RTSP/codec support

On Debian/Ubuntu (example packages — names vary by distribution):

```bash
sudo apt update
sudo apt install build-essential cmake \
  qt6-base-dev qt6-declarative-dev qt6-multimedia-dev \
  gstreamer1.0-plugins-base gstreamer1.0-plugins-good \
  gstreamer1.0-plugins-bad gstreamer1.0-libav
```

Alternatively, install Qt via the official Qt Online Installer and set
`CMAKE_PREFIX_PATH` to your Qt installation when configuring the project.

## Build
From the project root:

```bash
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --parallel
```

If `cmake` cannot find Qt, point it to your Qt install, for example:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/opt/Qt/6.x/gcc_64
```

## Run
After a successful build the executable is `qt_rpi_camera_monitor`.
Run it from the build directory:

```bash
./qt_rpi_camera_monitor
```

In the app UI enter your RTSP URL (e.g. `rtsp://192.168.1.115:8554/cam`)
in the top text field and press **Connect**.

## QML Integration
The project registers the `RtspCamera` C++ type in QML. Example usage:

```qml
import qt_rpi_camera_monitor 1.0
import QtMultimedia 6.5

RtspCamera { id: camera }
VideoOutput { anchors.fill: parent; videoSink: camera.videoSink }
```

`RtspCamera` exposes:
- `videoSink` (QVideoSink*) — bind to `VideoOutput` in QML
- `streamUrl` (QString) — set the RTSP URL
- `start()` / `stop()` invokable methods
- `status` and `errorMessage` properties for UI state

## Files of interest
- `main.cpp` — registers `RtspCamera` with QML and boots the engine
- `RtspCamera.h` / `RtspCamera.cpp` — C++ backend using `QMediaPlayer`
- `Main.qml` — ApplicationWindow UI and VideoOutput binding
- `CMakeLists.txt` — project build


## Raspberry Pi 3B+ (raspi OS) Setup (RTSP Server)
*These steps must be executed on the Raspberry Pi to start broadcasting the video.*

**Step 1: Verify Camera**
Ensure the camera is detected using the new Raspberry Pi OS command:
`rpicam-hello` (It should display a preview or output a success message).

**Step 2: Install MediaMTX (Low-latency RTSP Server)**
```bash
wget https://github.com/bluenviron/mediamtx/releases/download/v1.18.1/mediamtx_v1.18.1_linux_arm64.tar.gz
mkdir mediamtx && cd mediamtx
tar -zxvf ../mediamtx_v1.18.1_linux_arm64.tar.gz
```

**Step 3: Configure mediamtx.yml**
Open the config file and append the following under the paths: section at the very bottom:
```bash
paths:
cam:
    source: rpiCamera
    rpiCameraWidth: 1280
    rpiCameraHeight: 720
    rpiCameraFPS: 30
```

**Step 4: Run the Server**
Execute
```bash
./mediamtx
```
The RTSP stream will now be live at: `rtsp://<RASPBERRY_PI_IP>:8554/cam`

## Docker

The repository includes a `Dockerfile` that builds the app inside an Ubuntu 24.04 image with Qt 6 and GStreamer installed.

Build the image:

```bash
docker build -t qt-rpi-camera-monitor .
```

Run it on a Linux host with X11:

```bash
xhost +SI:localuser:root
docker run --rm -it \
  --network host \
  --device /dev/dri:/dev/dri \
  -e DISPLAY=$DISPLAY \
  -v /tmp/.X11-unix:/tmp/.X11-unix:ro \
  qt-rpi-camera-monitor
```

Remove the temporary X11 permission after you stop the container:

```bash
xhost -SI:localuser:root
```
