#ifndef DOCTORMODEL_H
#define DOCTORMODEL_H

#include <QSqlRelationalTableModel>

// 医生信息模型：通过 QSqlRelationalTableModel 关联科室表
class DoctorModel : public QSqlRelationalTableModel
{
    Q_OBJECT
public:
    explicit DoctorModel(QObject *parent = nullptr, QSqlDatabase db = QSqlDatabase());

    void configure();
    void refresh();
    bool applyKeyword(const QString &keyword);
};

#endif // DOCTORMODEL_H
