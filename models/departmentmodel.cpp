#include "departmentmodel.h"

DepartmentModel::DepartmentModel(QObject *parent, QSqlDatabase db)
    : QSqlTableModel(parent, db)
{
    configure();
}

void DepartmentModel::configure()
{
    setTable(QStringLiteral("Department"));
    setEditStrategy(QSqlTableModel::OnManualSubmit);
    setSort(0, Qt::AscendingOrder);
}

void DepartmentModel::refresh()
{
    select();
    setHeaderData(0, Qt::Horizontal, QStringLiteral("科室编号"));
    setHeaderData(1, Qt::Horizontal, QStringLiteral("科室名称"));
}
