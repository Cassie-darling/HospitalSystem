#ifndef DOCTORDIALOG_H
#define DOCTORDIALOG_H

#include <QDialog>

class QLineEdit;
class QComboBox;

class DoctorDialog : public QDialog
{
    Q_OBJECT
public:
    explicit DoctorDialog(QWidget *parent = nullptr);
    DoctorDialog(const QString &doctorId, QWidget *parent);

    QString doctorId() const { return m_doctorId; }
    QString doctorName() const;

private slots:
    void save();

private:
    void buildUi();
    void loadDepartments();
    void loadRecord();
    bool validate(QString *error) const;
    bool employeeNoExists(const QString &employeeNo) const;

    QString m_doctorId;
    QLineEdit *m_editEmployeeNo = nullptr;
    QLineEdit *m_editName = nullptr;
    QComboBox *m_comboDepartment = nullptr;
};

#endif // DOCTORDIALOG_H
