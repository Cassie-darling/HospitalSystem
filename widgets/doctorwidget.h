#ifndef DOCTORWIDGET_H
#define DOCTORWIDGET_H

#include <QWidget>

class QLineEdit;
class QLabel;
class QTableView;
class DoctorModel;

class DoctorWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DoctorWidget(QWidget *parent = nullptr);

    void setCurrentUser(const QString &userId);
    void refresh();

public slots:
    void applyFilter();
    void resetFilter();
    void addDoctor();
    void editDoctor();
    void deleteDoctor();

private:
    QString selectedDoctorId() const;
    void updateStatus();

    DoctorModel *m_model = nullptr;
    QTableView *m_table = nullptr;
    QLineEdit *m_editSearch = nullptr;
    QLabel *m_status = nullptr;
    QString m_userId;
};

#endif // DOCTORWIDGET_H
