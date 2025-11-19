/**
 * @file main.cpp
 * @brief 应用程序主入口文件
 * 
 * 提供QLinkX Toolbox应用程序的主入口点，
 * 负责初始化应用程序并启动事件循环。
 */


#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include "QLinkQmlInitialize.h"


#include <QDir>
#include <QDebug>
#include <QFileInfo>

void printQmldirContents(const QString &qmldirPath) {
    QFile file(qmldirPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "无法打开 qmldir 文件:" << qmldirPath;
        return;
    }

    qDebug() << "=== qmldir 文件内容 ===";
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty()) {
            qDebug() << "  " << line;
        }
    }
    qDebug() << "=====================";
    file.close();
}

// 递归遍历资源文件（支持 Qt 6）
void traverseResources(const QString &resourcePath) {
    // 构造资源目录（QDir 可直接识别 ":/..." 格式的资源路径）
    QDir dir(resourcePath);
    if (!dir.exists()) {
        qWarning() << "资源路径不存在:" << resourcePath;
        return;
    }

    // 获取目录下所有项（包括文件和子目录，过滤掉 "." 和 ".."）
    QStringList entries = dir.entryList(QDir::AllEntries | QDir::NoDotAndDotDot);

    foreach (const QString &entry, entries) {
        QString fullPath = resourcePath + entry;
        QFileInfo info(fullPath);

        if (info.isDir()) {
            // 子项是目录，递归遍历（注意添加末尾的斜杠）
            traverseResources(fullPath + "/");
        } else {
            // 子项是文件，输出完整资源路径

            qDebug() << "资源文件:" << fullPath;
            if (entry == "qmldir") {
                printQmldirContents(fullPath);
            }
        }
    }
}

/**
 * @brief 应用程序主函数
 * @param argc 命令行参数个数
 * @param argv 命令行参数数组
 * @return 应用程序退出代码
 */
int main(int argc, char *argv[])
{
    // 设置图形API
    QQuickWindow::setGraphicsApi(QSGRendererInterface::OpenGL);
    QQuickWindow::setDefaultAlphaBuffer(true);

    // 创建Qt应用程序实例
    QGuiApplication app(argc, argv);
    app.setOrganizationName("XiaoPb");
    app.setApplicationName("QLinkX Toolbox");
    app.setApplicationDisplayName("QLinkX Toolbox");
    app.setApplicationVersion("0.1.0");

    traverseResources(":/GLinkXToolbox/");

    QQmlApplicationEngine engine;

    QLinkQmlInitialize(&engine);

    const QUrl url = QUrl(QStringLiteral("qrc:/GLinkXToolbox/qml/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
        &app, [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        }, Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
