# C++ to QML Integration Strategy (RTSP Focus)

## 1. Streaming Object Architecture
- Create a C++ class named `RtspCamera` inheriting from `QObject`.
- Inside `RtspCamera`, encapsulate a `QMediaPlayer`.
- Expose a `videoSink` property (type `QVideoSink*`) to QML using `Q_PROPERTY`.

## 2. QML Rendering
- In QML, use the `VideoOutput` element.
- Bind the `videoSink` property of the `VideoOutput` to the `videoSink` property exposed by the C++ `RtspCamera` class.
- Avoid manual `QImage` conversion and signaling frame-by-frame. Let Qt Multimedia handle the hardware-accelerated rendering pipe.

## 3. State Management
- `RtspCamera` must expose properties for UI state: `status` (Connecting, Live, Disconnected, Error), `streamUrl` (QString), and `errorMessage` (QString).
- Implement an auto-reconnect mechanism in C++ if the RTSP stream drops (e.g., using QTimer).
