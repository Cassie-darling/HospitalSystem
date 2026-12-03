#ifndef DEPARTMENTDIALOG_H
#define DEPARTMENTDIALOG_H

#include <QDialog>

class QLineEdit;

class DepartmentDialog : public QDialog
{
    Q_OBJECT
public:
    explicit DepartmentDialog(QWidget *parent = nullptr);
    DepartmentDialog(const QString &departmentId, const QString &name, QWidget *parent);

    QString departmentId() const { return m_departmentId; }
    QString departmentName() const;

private slots:
    void save();

private:
    void buildUi();

    QString m_departmentId;
    QLineEdit *m_editName = nullptr;
};

#endif // DEPARTMENTDIALOG_H
