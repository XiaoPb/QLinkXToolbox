
#include "QLinkQmlInitialize.h"
#include <husapp.h>
#include <QQmlEngine>
#include <QQmlContext>
#include <QtGui/QFontDatabase>

// 包含控制器头文件
#include "QLinkSerialController.h"
#include "QLinkBluetoothController.h"
#include "RemixIcon.h"

void QLinkQmlInitialize(QQmlApplicationEngine* engine)
{
    // 注册QML模块路径
    engine->addImportPath("qrc:/qt/qml");
    
    // 初始化HusApp
    HusApp::initialize(engine);
    
    // 设置QML模块导入路径
    engine->addImportPath(QStringLiteral("qrc:/"));

    // 注册QML类型
    qmlRegisterType<QLinkSerialController>("GLinkXToolbox", 1, 0, "QLinkSerialController");
    qmlRegisterType<QLinkBluetoothController>("GLinkXToolbox", 1, 0, "QLinkBluetoothController");
    qmlRegisterType<RemixIcon>("GLinkXToolbox", 1, 0, "RemixIcon");

    QFontDatabase::addApplicationFont(":/GLinkXToolbox/fonts/remixicon.ttf");
}