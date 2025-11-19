#include <QCoreApplication>
#include <QTest>
#include <QDebug>

// 包含所有测试类
#include "TestQLinkBackendService.h"
#include "TestQLinkDataService.h"

/**
 * @brief 后端服务测试主程序
 * 
 * 运行所有后端服务的单元测试，包括：
 * - QLinkBackendService测试
 * - QLinkDataService测试
 */
int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    
    qDebug() << "===============================================";
    qDebug() << "GLinkX Toolbox - Backend Services Test Suite";
    qDebug() << "===============================================";
    
    int result = 0;
    
    // 运行QLinkBackendService测试
    qDebug() << "\n[1/2] Running QLinkBackendService tests...";
    TestQLinkBackendService testBackendService;
    result += QTest::qExec(&testBackendService, argc, argv);
    
    // 运行QLinkDataService测试
    qDebug() << "\n[2/2] Running QLinkDataService tests...";
    TestQLinkDataService testDataService;
    result += QTest::qExec(&testDataService, argc, argv);
    
    qDebug() << "\n===============================================";
    qDebug() << "Test Suite Summary";
    qDebug() << "===============================================";
    
    if (result == 0) {
        qDebug() << "✅ All tests passed successfully!";
    } else {
        qDebug() << "❌ Some tests failed. Total failures:" << result;
    }
    
    qDebug() << "===============================================";
    
    return result;
}