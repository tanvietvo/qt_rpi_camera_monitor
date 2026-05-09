#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QtQml>
#include "RtspCamera.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // Register the C++ `RtspCamera` type with QML so Main.qml can create
    // and bind to camera instances declaratively. Registering in the same
    // module namespace keeps the QML imports consistent.
    qmlRegisterType<RtspCamera>("qt_rpi_camera_monitor", 1, 0, "RtspCamera");

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.load(QUrl(QStringLiteral("qrc:/qt/qml/qt_rpi_camera_monitor/Main.qml")));

    return QCoreApplication::exec();
}
