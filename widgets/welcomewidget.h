#ifndef WELCOMEWIDGET_H
#define WELCOMEWIDGET_H

#include <QWidget>

class QLabel;

class WelcomeWidget : public QWidget
{
    Q_OBJECT
public:
    explicit WelcomeWidget(QWidget *parent = nullptr);

    void setUserInfo(const QString &fullName, const QString &username);

signals:
    void departmentRequested();
    void doctorRequested();
    void patientRequested();
    void historyRequested();

private:
    QLabel *m_userLabel = nullptr;
};

#endif // WELCOMEWIDGET_H
