#ifndef DEPARTMENTMODEL_H
#define DEPARTMENTMODEL_H

#include <QSqlTableModel>

class DepartmentModel : public QSqlTableModel
{
    Q_OBJECT
public:
    explicit DepartmentModel(QObject *parent = nullptr, QSqlDatabase db = QSqlDatabase());

    void configure();
    void refresh();
};

#endif // DEPARTMENTMODEL_H
