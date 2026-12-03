#include "doctormodel.h"

#include <QSqlRelation>

DoctorModel::DoctorModel(QObject *parent, QSqlDatabase db)
    : QSqlRelationalTableModel(parent, db)
{
    configure();
}

void DoctorModel::configure()
{
    setTable(QStringLiteral("Doctor"));
    setEditStrategy(QSqlTableModel::OnManualSubmit);
    setRelation(3, QSqlRelation(QStringLiteral("Department"), QStringLiteral("ID"), QStringLiteral("NAME")));
    setSort(0, Qt::AscendingOrder);
}

void DoctorModel::refresh()
{
    setFilter(QString());
    select();
    setHeaderData(0, Qt::Horizontal, QStringLiteral("医生ID"));
    setHeaderData(1, Qt::Horizontal, QStringLiteral("工号"));
    setHeaderData(2, Qt::Horizontal, QStringLiteral("姓名"));
    setHeaderData(3, Qt::Horizontal, QStringLiteral("所属科室"));
}

bool DoctorModel::applyKeyword(const QString &keyword)
{
    const QString trimmed = keyword.trimmed();
    if (trimmed.isEmpty()) {
        setFilter(QString());
    } else {
        QString escaped = trimmed;
        escaped.replace(QLatin1Char('\''), QStringLiteral("''"));
        const QString pattern = QStringLiteral("'%") + escaped + QStringLiteral("%'");
        setFilter(QStringLiteral("Doctor.NAME LIKE %1 OR Doctor.EMPLOYEE_NO LIKE %1").arg(pattern));
    }
    return select();
}
