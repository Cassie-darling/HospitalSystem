#include "mainwindow.h"
#include "database/databasemanager.h"

#include <QApplication>
#include <QDir>
#include <QMessageBox>
#include <QStandardPaths>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QApplication::setApplicationName(QStringLiteral("HospitalSystem"));
    QApplication::setOrganizationName(QStringLiteral("DGUT"));

    // 数据库默认放在可执行文件同级的 data 目录，可用环境变量 HOSPITAL_DB_PATH 覆盖（便于异常测试）
    QString dbPath = qEnvironmentVariable("HOSPITAL_DB_PATH");
    if (dbPath.isEmpty()) {
        dbPath = QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("data/hospital.db"));
    }

    QString error;
    if (!DatabaseManager::instance().open(dbPath, &error)) {
        QMessageBox::critical(nullptr, QStringLiteral("数据库连接失败"),
                              QStringLiteral("无法连接数据库，程序即将退出。\n\n数据库：%1\n错误信息：%2")
                                  .arg(dbPath, error));
        return 1;
    }

    if (!DatabaseManager::instance().initializeSchema(&error)) {
        QMessageBox::critical(nullptr, QStringLiteral("数据库初始化失败"),
                              QStringLiteral("创建数据表或写入初始数据时出错。\n\n错误信息：%1").arg(error));
        return 1;
    }

    MainWindow w;
    w.show();
    return a.exec();
}
