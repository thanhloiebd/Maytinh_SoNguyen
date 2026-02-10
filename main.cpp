#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "calculator.h"
#include "database.h"

int main(int argc, char *argv[])
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif

    QGuiApplication app(argc, argv);

    // Đặt tên ứng dụng cho database path
    app.setOrganizationName("MyCalculator");
    app.setApplicationName("Calculator");

    QQmlApplicationEngine engine;

    // Tạo instance của Calculator và Database
    Calculator calculator;
    Database database;

    // Kết nối signal từ Calculator đến Database
    QObject::connect(&calculator, &Calculator::calculationComplete,
                     &database, &Database::saveCalculation);

    // Expose các object cho QML
    engine.rootContext()->setContextProperty("calculator", &calculator);
    engine.rootContext()->setContextProperty("database", &database);

    const QUrl url(QStringLiteral("qrc:/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
                         if (!obj && url == objUrl)
                             QCoreApplication::exit(-1);
                     }, Qt::QueuedConnection);

    engine.load(url);

    return app.exec();
}
