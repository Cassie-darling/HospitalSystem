#include "patientmodel.h"

PatientModel::PatientModel(QObject *parent, QSqlDatabase db)
    : QSqlTableModel(parent, db)
{
    configure();
}

void PatientModel::configure()
{
    setTable(QStringLiteral("Patient"));
    setEditStrategy(QSqlTableModel::OnManualSubmit);
    setSort(ColId, Qt::AscendingOrder);
}

void PatientModel::refresh()
{
    setFilter(QString());
    select();
    setHeaderData(ColId, Qt::Horizontal, QStringLiteral("患者ID"));
    setHeaderData(ColIdCard, Qt::Horizontal, QStringLiteral("身份证号"));
    setHeaderData(ColName, Qt::Horizontal, QStringLiteral("姓名"));
    setHeaderData(ColSex, Qt::Horizontal, QStringLiteral("性别"));
    setHeaderData(ColDob, Qt::Horizontal, QStringLiteral("出生日期"));
    setHeaderData(ColHeight, Qt::Horizontal, QStringLiteral("身高(cm)"));
    setHeaderData(ColWeight, Qt::Horizontal, QStringLiteral("体重(kg)"));
    setHeaderData(ColMobile, Qt::Horizontal, QStringLiteral("手机号"));
    setHeaderData(ColAge, Qt::Horizontal, QStringLiteral("年龄"));
    setHeaderData(ColCreated, Qt::Horizontal, QStringLiteral("创建时间"));
}

bool PatientModel::applyKeyword(const QString &keyword)
{
    const QString trimmed = keyword.trimmed();
    if (trimmed.isEmpty()) {
        setFilter(QString());
    } else {
        QString escaped = trimmed;
        escaped.replace(QLatin1Char('\''), QStringLiteral("''"));
        const QString pattern = QStringLiteral("'%") + escaped + QStringLiteral("%'");
        setFilter(QStringLiteral("NAME LIKE %1 OR ID_CARD LIKE %1 OR MOBILEPHONE LIKE %1").arg(pattern));
    }
    return select();
}
