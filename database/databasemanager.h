#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>

// 单例数据库管理器：负责连接、建表、写入操作日志
class DatabaseManager
{
public:
    static DatabaseManager &instance();

    bool open(const QString &dbPath, QString *error = nullptr);
    void close();

    QSqlDatabase database() const;
    QString databasePath() const;
    bool isOpen() const;

    bool initializeSchema(QString *error = nullptr);
    bool logEvent(const QString &userId, const QString &event);

    static QString currentTimestamp();

private:
    DatabaseManager() = default;
    Q_DISABLE_COPY(DatabaseManager)

    QSqlDatabase m_db;
    QString m_path;
};

#endif // DATABASEMANAGER_H
