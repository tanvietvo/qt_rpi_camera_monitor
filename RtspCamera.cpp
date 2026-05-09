#include "RtspCamera.h"
#include <QDebug>

RtspCamera::RtspCamera(QObject* parent)
    : QObject(parent)
    , m_player(new QMediaPlayer(this))
    , m_status(Disconnected)
    , m_reconnectAttempts(0)
{
    // Keep the C++ object in sync with the internal QMediaPlayer state
    connect(m_player, &QMediaPlayer::mediaStatusChanged, this, &RtspCamera::handleMediaStatusChanged);
    connect(m_player, &QMediaPlayer::playbackStateChanged, this, &RtspCamera::handlePlaybackStateChanged);
    connect(m_player, &QMediaPlayer::errorOccurred, this, &RtspCamera::handleErrorOccurred);

    // Reconnect timer for transient network failures. Single-shot so we
    // control the retry schedule explicitly.
    m_reconnectTimer.setInterval(m_reconnectIntervalMs);
    m_reconnectTimer.setSingleShot(true);
    connect(&m_reconnectTimer, &QTimer::timeout, this, &RtspCamera::attemptReconnect);
}

QObject* RtspCamera::videoOutput() const
{
    return m_videoOutput;
}

void RtspCamera::setVideoOutput(QObject* output)
{
    if (m_videoOutput == output)
        return;

    m_videoOutput = output;
    m_player->setVideoOutput(m_videoOutput);
    emit videoOutputChanged();
}

QString RtspCamera::streamUrl() const
{
    return m_streamUrl.toString();
}

void RtspCamera::setStreamUrl(const QString& url)
{
    QUrl newUrl = QUrl::fromUserInput(url);
    if (newUrl == m_streamUrl)
        return;
    m_streamUrl = newUrl;
    emit streamUrlChanged();
}

RtspCamera::Status RtspCamera::status() const
{
    return m_status;
}

QString RtspCamera::errorMessage() const
{
    return m_errorMessage;
}

void RtspCamera::start()
{
    if (m_streamUrl.isEmpty()) {
        setError(QStringLiteral("Stream URL is empty"));
        return;
    }

    // Reset reconnect state when user explicitly starts.
    m_reconnectTimer.stop();
    m_reconnectAttempts = 0;

    if (!m_errorMessage.isEmpty()) {
        m_errorMessage.clear();
        emit errorMessageChanged();
    }

    setStatus(Connecting);
    m_player->setSource(m_streamUrl);
    m_player->play();
}

void RtspCamera::stop()
{
    m_reconnectTimer.stop();
    m_player->stop();
    setStatus(Disconnected);
}

void RtspCamera::handleMediaStatusChanged(QMediaPlayer::MediaStatus /*status*/)
{
    // We primarily observe playback state for UI-level 'Live' reporting.
    // This hook is kept for future buffering/metadata handling if needed.
}

void RtspCamera::handlePlaybackStateChanged(QMediaPlayer::PlaybackState state)
{
    if (state == QMediaPlayer::PlayingState) {
        // Playback started — consider the stream Live and reset reconnects.
        setStatus(Live);
        m_reconnectAttempts = 0;
    } else if (state == QMediaPlayer::PausedState) {
        // Paused often means still connected; treat as Live for the UI.
        setStatus(Live);
    } else if (state == QMediaPlayer::StoppedState) {
        // Stopped can be transient for network sources — try to recover.
        if (m_status == Live || m_status == Connecting) {
            setStatus(Disconnected);
            if (!m_reconnectTimer.isActive())
                m_reconnectTimer.start();
        } else {
            setStatus(Disconnected);
        }
    }
}

void RtspCamera::handleErrorOccurred(QMediaPlayer::Error /*error*/, const QString &errorString)
{
    // Surface a concise error to QML and attempt reconnects for transient faults.
    setError(errorString);
    setStatus(Error);
    if (!m_reconnectTimer.isActive())
        m_reconnectTimer.start();
}

void RtspCamera::attemptReconnect()
{
    if (m_reconnectAttempts < m_maxReconnectAttempts) {
        ++m_reconnectAttempts;
        setStatus(Connecting);
        m_player->setSource(m_streamUrl);
        m_player->play();
    } else {
        setError(QStringLiteral("Failed to reconnect after %1 attempts").arg(m_reconnectAttempts));
        setStatus(Error);
    }
}

void RtspCamera::setStatus(Status s)
{
    if (m_status == s)
        return;
    m_status = s;
    emit statusChanged();
}

void RtspCamera::setError(const QString& msg)
{
    if (m_errorMessage == msg)
        return;
    m_errorMessage = msg;
    emit errorMessageChanged();
}
