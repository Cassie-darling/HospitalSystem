#ifndef PATIENTDIALOG_H
#define PATIENTDIALOG_H

#include <QDialog>

class QLineEdit;
class QComboBox;
class QDateEdit;
class QDoubleSpinBox;

// 患者信息编辑对话框：新增与修改共用
class PatientDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PatientDialog(QWidget *parent = nullptr);
    PatientDialog(const QString &patientId, QWidget *parent);

    QString patientId() const { return m_patientId; }
    QString patientName() const;

private slots:
    void save();

private:
    void buildUi();
    void loadRecord();
    bool validate(QString *error) const;
    bool idCardExists(const QString &idCard) const;

    QString m_patientId;
    QLineEdit *m_editId = nullptr;
    QLineEdit *m_editName = nullptr;
    QLineEdit *m_editIdCard = nullptr;
    QComboBox *m_comboSex = nullptr;
    QDateEdit *m_dateDob = nullptr;
    QDoubleSpinBox *m_spinHeight = nullptr;
    QDoubleSpinBox *m_spinWeight = nullptr;
    QLineEdit *m_editMobile = nullptr;
};

#endif // PATIENTDIALOG_H
