#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <pidcontroller/pid.h>
#include "./lib/controllerbackend.h"

int main(int argc, char *argv[])
{
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);

    QApplication app(argc, argv);

    ControllerBackend controllerBackend(50, "Zsdnw82iuw");

    QQmlApplicationEngine engine;

    const QUrl url(QStringLiteral("qrc:/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);

    engine.rootContext()->setContextProperty("plant", &controllerBackend);

    pid _pid;

    QObject::connect(&controllerBackend, &ControllerBackend::outputBytesChanged,
                     &_pid, &pid::get);

    QObject::connect(&_pid, &pid::setInput,
                     &controllerBackend, &ControllerBackend::setInput);

    QObject::connect(&_pid, &pid::setReference,
                     &controllerBackend, &ControllerBackend::setReferenceSignal);

    engine.load(url);


    return app.exec();
}
