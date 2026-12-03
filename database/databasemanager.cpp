#include "databasemanager.h"

#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace {
const char *kConnectionName = "hospital_connection";
}

DatabaseManager &DatabaseManager::instance()
{
    static DatabaseManager manager;
    return manager;
}

bool DatabaseManager::open(const QString &dbPath, QString *error)
{
    if (m_db.isOpen())
        close();

    const QFileInfo info(dbPath);
    if (!QDir().mkpath(info.absolutePath())) {
        if (error)
            *error = QStringLiteral("无法创建数据库目录：%1").arg(info.absolutePath());
        return false;
    }

    m_db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QString::fromLatin1(kConnectionName));
    m_db.setDatabaseName(dbPath);
    if (!m_db.open()) {
        if (error)
            *error = m_db.lastError().text();
        return false;
    }

    m_path = dbPath;
    QSqlQuery pragma(m_db);
    pragma.exec(QStringLiteral("PRAGMA foreign_keys = ON"));
    return true;
}

void DatabaseManager::close()
{
    if (m_db.isOpen())
        m_db.close();
}

QSqlDatabase DatabaseManager::database() const
{
    return m_db;
}

QString DatabaseManager::databasePath() const
{
    return m_path;
}

bool DatabaseManager::isOpen() const
{
    return m_db.isOpen();
}

bool DatabaseManager::initializeSchema(QString *error)
{
    if (!m_db.isOpen()) {
        if (error)
            *error = QStringLiteral("数据库尚未打开");
        return false;
    }

    const QStringList statements = {
        QStringLiteral("CREATE TABLE IF NOT EXISTS Department ("
                       "ID TEXT PRIMARY KEY,"
                       "NAME TEXT NOT NULL)"),
        QStringLiteral("CREATE TABLE IF NOT EXISTS Doctor ("
                       "ID TEXT PRIMARY KEY,"
                       "EMPLOYEE_NO TEXT NOT NULL UNIQUE,"
                       "NAME TEXT NOT NULL,"
                       "DEPARTMENT_ID TEXT,"
                       "FOREIGN KEY (DEPARTMENT_ID) REFERENCES Department(ID))"),
        QStringLiteral("CREATE TABLE IF NOT EXISTS Patient ("
                       "ID TEXT PRIMARY KEY,"
                       "ID_CARD TEXT NOT NULL UNIQUE,"
                       "NAME TEXT NOT NULL,"
                       "SEX INTEGER NOT NULL DEFAULT 0,"
                       "DOB TEXT,"
                       "HEIGHT REAL,"
                       "WEIGHT REAL,"
                       "MOBILEPHONE TEXT,"
                       "AGE INTEGER,"
                       "CREATEDTIMESTAMP TEXT)"),
        QStringLiteral("CREATE TABLE IF NOT EXISTS User ("
                       "ID TEXT PRIMARY KEY,"
                       "FULLNAME TEXT NOT NULL,"
                       "USERNAME TEXT NOT NULL UNIQUE,"
                       "PASSWORD TEXT NOT NULL)"),
        QStringLiteral("CREATE TABLE IF NOT EXISTS History ("
                       "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                       "USER_ID TEXT,"
                       "EVENT TEXT NOT NULL,"
                       "TIMESTAMP TEXT NOT NULL,"
                       "FOREIGN KEY (USER_ID) REFERENCES User(ID))")
    };

    for (const QString &sql : statements) {
        QSqlQuery query(m_db);
        if (!query.exec(sql)) {
            if (error)
                *error = query.lastError().text();
            return false;
        }
    }

    // 仅在首次运行时写入初始数据，避免覆盖用户数据
    QSqlQuery countQuery(m_db);
    if (countQuery.exec(QStringLiteral("SELECT COUNT(*) FROM User")) && countQuery.next()) {
        if (countQuery.value(0).toInt() > 0)
            return true;
    }

    const QString now = currentTimestamp();
    struct SeedRow {
        const char *sql;
    };
    const QList<QPair<QString, QVariantList>> seeds = {
        {QStringLiteral("INSERT INTO Department(ID, NAME) VALUES(?, ?)"), {QStringLiteral("D001"), QStringLiteral("内科")}},
        {QStringLiteral("INSERT INTO Department(ID, NAME) VALUES(?, ?)"), {QStringLiteral("D002"), QStringLiteral("外科")}},
        {QStringLiteral("INSERT INTO Department(ID, NAME) VALUES(?, ?)"), {QStringLiteral("D003"), QStringLiteral("儿科")}},
        {QStringLiteral("INSERT INTO Department(ID, NAME) VALUES(?, ?)"), {QStringLiteral("D004"), QStringLiteral("妇产科")}},
        {QStringLiteral("INSERT INTO Department(ID, NAME) VALUES(?, ?)"), {QStringLiteral("D005"), QStringLiteral("骨科")}},
        {QStringLiteral("INSERT INTO Doctor(ID, EMPLOYEE_NO, NAME, DEPARTMENT_ID) VALUES(?, ?, ?, ?)"),
         {QStringLiteral("DOC001"), QStringLiteral("EMP1001"), QStringLiteral("张伟"), QStringLiteral("D001")}},
        {QStringLiteral("INSERT INTO Doctor(ID, EMPLOYEE_NO, NAME, DEPARTMENT_ID) VALUES(?, ?, ?, ?)"),
         {QStringLiteral("DOC002"), QStringLiteral("EMP1002"), QStringLiteral("李娜"), QStringLiteral("D002")}},
        {QStringLiteral("INSERT INTO Doctor(ID, EMPLOYEE_NO, NAME, DEPARTMENT_ID) VALUES(?, ?, ?, ?)"),
         {QStringLiteral("DOC003"), QStringLiteral("EMP1003"), QStringLiteral("王强"), QStringLiteral("D003")}},
        {QStringLiteral("INSERT INTO Patient(ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE, CREATEDTIMESTAMP) "
                        "VALUES(?, ?, ?, ?, ?, ?, ?, ?, ?, ?)"),
         {QStringLiteral("P0001"), QStringLiteral("441900199001011234"), QStringLiteral("张三"), 1,
          QStringLiteral("1990-01-01"), 175.5, 70.2, QStringLiteral("13800138001"), 36, now}},
        {QStringLiteral("INSERT INTO Patient(ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE, CREATEDTIMESTAMP) "
                        "VALUES(?, ?, ?, ?, ?, ?, ?, ?, ?, ?)"),
         {QStringLiteral("P0002"), QStringLiteral("441900199205202345"), QStringLiteral("李四"), 0,
          QStringLiteral("1992-05-20"), 162.0, 52.5, QStringLiteral("13800138002"), 34, now}},
        {QStringLiteral("INSERT INTO Patient(ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE, CREATEDTIMESTAMP) "
                        "VALUES(?, ?, ?, ?, ?, ?, ?, ?, ?, ?)"),
         {QStringLiteral("P0003"), QStringLiteral("441900201003153456"), QStringLiteral("王五"), 1,
          QStringLiteral("2010-03-15"), 150.0, 40.0, QStringLiteral("13800138003"), 16, now}},
        {QStringLiteral("INSERT INTO User(ID, FULLNAME, USERNAME, PASSWORD) VALUES(?, ?, ?, ?)"),
         {QStringLiteral("U0001"), QStringLiteral("系统管理员"), QStringLiteral("admin"), QStringLiteral("123456")}},
        {QStringLiteral("INSERT INTO User(ID, FULLNAME, USERNAME, PASSWORD) VALUES(?, ?, ?, ?)"),
         {QStringLiteral("U0002"), QStringLiteral("门诊医生"), QStringLiteral("doctor"), QStringLiteral("123456")}}
    };

    m_db.transaction();
    for (const auto &seed : seeds) {
        QSqlQuery query(m_db);
        if (!query.prepare(seed.first)) {
            if (error)
                *error = query.lastError().text();
            m_db.rollback();
            return false;
        }
        for (const QVariant &value : seed.second)
            query.addBindValue(value);
        if (!query.exec()) {
            if (error)
                *error = query.lastError().text();
            m_db.rollback();
            return false;
        }
    }
    m_db.commit();
    return true;
}

bool DatabaseManager::logEvent(const QString &userId, const QString &event)
{
    if (!m_db.isOpen())
        return false;

    QSqlQuery query(m_db);
    query.prepare(QStringLiteral("INSERT INTO History(USER_ID, EVENT, TIMESTAMP) VALUES(?, ?, ?)"));
    query.addBindValue(userId);
    query.addBindValue(event);
    query.addBindValue(currentTimestamp());
    return query.exec();
}

QString DatabaseManager::currentTimestamp()
{
    return QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss"));
}
