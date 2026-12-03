#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QAction;
class QLabel;
class QStackedWidget;
class LoginWidget;
class WelcomeWidget;
class PatientWidget;
class DoctorWidget;
class DepartmentWidget;
class HistoryWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

public slots:
    void showLogin();
    void showWelcome();
    void showDepartment();
    void showDoctor();
    void showPatient();
    void showHistory();
    void logout();

private slots:
    void handleLogin(const QString &userId, const QString &fullName, const QString &username);
    void goBack();

private:
    void buildToolBar();
    void setNavigationEnabled(bool enabled);

    QStackedWidget *m_stack = nullptr;
    LoginWidget *m_login = nullptr;
    WelcomeWidget *m_welcome = nullptr;
    DepartmentWidget *m_department = nullptr;
    DoctorWidget *m_doctor = nullptr;
    PatientWidget *m_patient = nullptr;
    HistoryWidget *m_history = nullptr;

    QAction *m_actBack = nullptr;
    QAction *m_actHome = nullptr;
    QAction *m_actDepartment = nullptr;
    QAction *m_actDoctor = nullptr;
    QAction *m_actPatient = nullptr;
    QAction *m_actHistory = nullptr;
    QAction *m_actLogout = nullptr;
    QLabel *m_userLabel = nullptr;
    QLabel *m_dbLabel = nullptr;

    QString m_userId;
    QString m_userName;
    QString m_username;
    bool m_loggedIn = false;
};

#endif // MAINWINDOW_H
