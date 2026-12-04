#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "pomodoromodel.h"
#include "translator.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // Create models
    PomodoroModel model;
    Translator i18n;

    // Load language (env variable or auto-detect)
    QString lang = qgetenv("POMO_LANG");
    if (lang.isEmpty())
        lang = "auto";  // auto-detect from system
    i18n.setChoice(lang);

    // Setup QML engine
    QQmlApplicationEngine engine;

    // Expose models to QML
    engine.rootContext()->setContextProperty("feed", &model);
    engine.rootContext()->setContextProperty("i18n", &i18n);

    // Load QML
    const QUrl url(QStringLiteral("qrc:/qml/Main.qml"));
    engine.load(url);

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
