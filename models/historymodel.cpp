#include "historymodel.h"
#include "database/databasemanager.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <utility>

HistoryModel::HistoryModel(QObject *parent)
    : QSqlQueryModel(parent)
{
}

void HistoryModel::refresh(const QString &keyword)
{
    QString sql = QStringLiteral(
        "SELECT h.TIMESTAMP AS 时间, "
        "       IFNULL(u.FULLNAME, '未知用户') AS 用户, "
        "       IFNULL(u.USERNAME, '-') AS 账号, "
        "       h.EVENT AS 操作内容 "
        "FROM History h "
        "LEFT JOIN \"User\" u ON u.ID = h.USER_ID ");

    QSqlQuery query(DatabaseManager::instance().database());
    if (!keyword.trimmed().isEmpty()) {
        QString escaped = keyword.trimmed();
        escaped.replace(QLatin1Char('\''), QStringLiteral("''"));
        sql += QStringLiteral("WHERE h.EVENT LIKE '%1' OR u.USERNAME LIKE '%1' OR u.FULLNAME LIKE '%1' ")
                   .arg(QStringLiteral("'%") + escaped + QStringLiteral("%'"));
    }
    sql += QStringLiteral("ORDER BY h.TIMESTAMP DESC, h.ID DESC");

    query.prepare(sql);
    query.exec();
    setQuery(std::move(query));
    setHeaderData(0, Qt::Horizontal, QStringLiteral("时间"));
    setHeaderData(1, Qt::Horizontal, QStringLiteral("用户"));
    setHeaderData(2, Qt::Horizontal, QStringLiteral("账号"));
    setHeaderData(3, Qt::Horizontal, QStringLiteral("操作内容"));
}
