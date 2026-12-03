#ifndef PATIENTMODEL_H
#define PATIENTMODEL_H

#include <QSqlTableModel>

// 患者信息模型：继承 QSqlTableModel，统一表头与刷新行为
class PatientModel : public QSqlTableModel
{
    Q_OBJECT
public:
    explicit PatientModel(QObject *parent = nullptr, QSqlDatabase db = QSqlDatabase());

    void configure();
    void refresh();
    bool applyKeyword(const QString &keyword);

    enum Column {
        ColId = 0,
        ColIdCard = 1,
        ColName = 2,
        ColSex = 3,
        ColDob = 4,
        ColHeight = 5,
        ColWeight = 6,
        ColMobile = 7,
        ColAge = 8,
        ColCreated = 9
    };
};

#endif // PATIENTMODEL_H
