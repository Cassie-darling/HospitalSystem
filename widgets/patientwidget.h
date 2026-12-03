#ifndef PATIENTWIDGET_H
#define PATIENTWIDGET_H

#include <QWidget>

class QLineEdit;
class QLabel;
class QTableView;
class PatientModel;

class PatientWidget : public QWidget
{
    Q_OBJECT
public:
    explicit PatientWidget(QWidget *parent = nullptr);

    void setCurrentUser(const QString &userId, const QString &userName);
    void refresh();

public slots:
    void applyFilter();
    void resetFilter();
    void addPatient();
    void editPatient();
    void deletePatient();

private:
    QString selectedPatientId() const;
    void updateStatus();

    PatientModel *m_model = nullptr;
    QTableView *m_table = nullptr;
    QLineEdit *m_editSearch = nullptr;
    QLabel *m_status = nullptr;
    QString m_userId;
    QString m_userName;
};

#endif // PATIENTWIDGET_H
