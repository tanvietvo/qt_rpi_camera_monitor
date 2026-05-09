/*
 * RtspCamera.h
 *
 * A small QObject wrapper around QMediaPlayer to present an RTSP stream
 * to QML via a QML VideoOutput object. Exposes a simple `status` state machine
 * (Connecting, Live, Disconnected, Error) and an optional auto-reconnect
 * mechanism to improve UX on flaky networks.
 *
 * Why: Letting QML provide the VideoOutput object keeps rendering on the
 * native multimedia path without the wrapper needing to own scene objects.
 */

#pragma once

#include <QObject>
#include <QUrl>
#include <QTimer>
#include <QMediaPlayer>

class RtspCamera : public QObject
{
    Q_OBJECT

    // QML assigns its VideoOutput here so the player can render into it.
    Q_PROPERTY(QObject* videoOutput READ videoOutput WRITE setVideoOutput NOTIFY videoOutputChanged)

    // Configurable RTSP source URL (string for easy QML binding).
    Q_PROPERTY(QString streamUrl READ streamUrl WRITE setStreamUrl NOTIFY streamUrlChanged)

    // Network / playback state for UI (connecting, live, error...).
    Q_PROPERTY(Status status READ status NOTIFY statusChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)

public:
    enum Status {
        Disconnected = 0,
        Connecting,
        Live,
        Error
    };
    Q_ENUM(Status)

    explicit RtspCamera(QObject* parent = nullptr);
    ~RtspCamera() override = default;

    QObject* videoOutput() const;
    void setVideoOutput(QObject* output);
    QString streamUrl() const;
    void setStreamUrl(const QString& url);
    Status status() const;
    QString errorMessage() const;

    // Controls for QML (start/stop the stream)
    Q_INVOKABLE void start();
    Q_INVOKABLE void stop();

signals:
    void videoOutputChanged();
    void streamUrlChanged();
    void statusChanged();
    void errorMessageChanged();

private slots:
    void handleMediaStatusChanged(QMediaPlayer::MediaStatus status);
    void handlePlaybackStateChanged(QMediaPlayer::PlaybackState state);
    void handleErrorOccurred(QMediaPlayer::Error error, const QString &errorString);
    void attemptReconnect();

private:
    void setStatus(Status s);
    void setError(const QString& msg);

    QMediaPlayer* m_player;
    QObject* m_videoOutput = nullptr;
    QUrl m_streamUrl;
    Status m_status;
    QString m_errorMessage;
    QTimer m_reconnectTimer;
    int m_reconnectAttempts;
    const int m_maxReconnectAttempts = 5;
    const int m_reconnectIntervalMs = 3000; // ms between reconnect attempts
};
