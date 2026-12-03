#include "mainwindow.h"
#include "database/databasemanager.h"
#include "widgets/departmentwidget.h"
#include "widgets/doctorwidget.h"
#include "widgets/historywidget.h"
#include "widgets/loginwidget.h"
#include "widgets/patientwidget.h"
#include "widgets/welcomewidget.h"

#include <QAction>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QStackedWidget>
#include <QStatusBar>
#include <QToolBar>
#include <QVBoxLayout>

namespace {
enum PageIndex {
    PageLogin = 0,
    PageWelcome = 1,
    PageDepartment = 2,
    PageDoctor = 3,
    PagePatient = 4,
    PageHistory = 5
};
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("医院诊疗信息管理系统 - 许龙奇 2024414290337"));
    resize(1080, 720);
    setMinimumSize(900, 600);

    m_stack = new QStackedWidget(this);
    m_stack->setObjectName(QStringLiteral("mainStack"));

    m_login = new LoginWidget(this);
    m_welcome = new WelcomeWidget(this);
    m_department = new DepartmentWidget(this);
    m_doctor = new DoctorWidget(this);
    m_patient = new PatientWidget(this);
    m_history = new HistoryWidget(this);

    m_stack->addWidget(m_login);
    m_stack->addWidget(m_welcome);
    m_stack->addWidget(m_department);
    m_stack->addWidget(m_doctor);
    m_stack->addWidget(m_patient);
    m_stack->addWidget(m_history);
    setCentralWidget(m_stack);

    buildToolBar();

    m_dbLabel = new QLabel(this);
    const QString dbName = QFileInfo(DatabaseManager::instance().databasePath()).fileName();
    m_dbLabel->setText(QStringLiteral("数据库：已连接（%1）").arg(dbName));
    m_dbLabel->setStyleSheet(QStringLiteral("color:#1e7e34;"));
    auto *developer = new QLabel(QStringLiteral("开发者：许龙奇    学号：2024414290337    班级：24软件3班"), this);
    developer->setStyleSheet(QStringLiteral("color:#4a5a70;"));
    statusBar()->addPermanentWidget(m_dbLabel);
    statusBar()->addPermanentWidget(developer);

    setStyleSheet(QStringLiteral(
        "QMainWindow { background:#f3f6fb; }"
        "QPushButton { padding:6px 14px; }"
        "QToolBar { background:#ffffff; border-bottom:1px solid #d9e2ee; spacing:6px; padding:4px 8px; }"
        "QToolBar QToolButton { padding:6px 12px; border-radius:4px; }"
        "QToolBar QToolButton:hover { background:#e8f0fd; }"
        "QToolBar QToolButton:disabled { color:#a9b4c2; }"));

    connect(m_login, &LoginWidget::loginSucceeded, this, &MainWindow::handleLogin);
    connect(m_welcome, &WelcomeWidget::departmentRequested, this, &MainWindow::showDepartment);
    connect(m_welcome, &WelcomeWidget::doctorRequested, this, &MainWindow::showDoctor);
    connect(m_welcome, &WelcomeWidget::patientRequested, this, &MainWindow::showPatient);
    connect(m_welcome, &WelcomeWidget::historyRequested, this, &MainWindow::showHistory);

    setNavigationEnabled(false);
    showLogin();
}

void MainWindow::buildToolBar()
{
    auto *toolBar = addToolBar(QStringLiteral("导航"));
    toolBar->setObjectName(QStringLiteral("mainToolBar"));
    toolBar->setMovable(false);
    toolBar->setToolButtonStyle(Qt::ToolButtonTextOnly);

    m_actBack = toolBar->addAction(QStringLiteral("← 返回"));
    m_actBack->setObjectName(QStringLiteral("actBack"));
    m_actHome = toolBar->addAction(QStringLiteral("首页"));
    m_actHome->setObjectName(QStringLiteral("actHome"));
    toolBar->addSeparator();
    m_actDepartment = toolBar->addAction(QStringLiteral("科室管理"));
    m_actDepartment->setObjectName(QStringLiteral("actDepartment"));
    m_actDoctor = toolBar->addAction(QStringLiteral("医生管理"));
    m_actDoctor->setObjectName(QStringLiteral("actDoctor"));
    m_actPatient = toolBar->addAction(QStringLiteral("患者管理"));
    m_actPatient->setObjectName(QStringLiteral("actPatient"));
    m_actHistory = toolBar->addAction(QStringLiteral("操作记录"));
    m_actHistory->setObjectName(QStringLiteral("actHistory"));
    toolBar->addSeparator();
    m_actLogout = toolBar->addAction(QStringLiteral("退出登录"));
    m_actLogout->setObjectName(QStringLiteral("actLogout"));

    auto *spacer = new QWidget(this);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    toolBar->addWidget(spacer);

    m_userLabel = new QLabel(QStringLiteral("当前用户：未登录"), this);
    m_userLabel->setObjectName(QStringLiteral("labelCurrentUser"));
    m_userLabel->setStyleSheet(QStringLiteral("color:#2d6cdf; padding-right:10px;"));
    toolBar->addWidget(m_userLabel);

    connect(m_actBack, &QAction::triggered, this, &MainWindow::goBack);
    connect(m_actHome, &QAction::triggered, this, &MainWindow::showWelcome);
    connect(m_actDepartment, &QAction::triggered, this, &MainWindow::showDepartment);
    connect(m_actDoctor, &QAction::triggered, this, &MainWindow::showDoctor);
    connect(m_actPatient, &QAction::triggered, this, &MainWindow::showPatient);
    connect(m_actHistory, &QAction::triggered, this, &MainWindow::showHistory);
    connect(m_actLogout, &QAction::triggered, this, &MainWindow::logout);
}

void MainWindow::setNavigationEnabled(bool enabled)
{
    for (QAction *action : {m_actBack, m_actHome, m_actDepartment, m_actDoctor,
                            m_actPatient, m_actHistory, m_actLogout}) {
        action->setEnabled(enabled);
    }
}

void MainWindow::handleLogin(const QString &userId, const QString &fullName, const QString &username)
{
    m_userId = userId;
    m_userName = fullName;
    m_username = username;
    m_loggedIn = true;

    m_welcome->setUserInfo(fullName, username);
    m_userLabel->setText(QStringLiteral("当前用户：%1（%2）").arg(fullName, username));
    m_patient->setCurrentUser(userId, fullName);
    m_doctor->setCurrentUser(userId);
    m_department->setCurrentUser(userId);

    DatabaseManager::instance().logEvent(userId, QStringLiteral("登录系统"));
    setNavigationEnabled(true);
    showWelcome();
    statusBar()->showMessage(QStringLiteral("登录成功，欢迎 %1").arg(fullName), 4000);
}

void MainWindow::showLogin()
{
    m_stack->setCurrentIndex(PageLogin);
    m_userLabel->setText(QStringLiteral("当前用户：未登录"));
    m_loggedIn = false;
    setNavigationEnabled(false);
}

void MainWindow::showWelcome()
{
    if (!m_loggedIn) {
        showLogin();
        return;
    }
    m_welcome->setUserInfo(m_userName, m_username);
    m_stack->setCurrentIndex(PageWelcome);
}

void MainWindow::showDepartment()
{
    if (!m_loggedIn)
        return;
    m_department->refresh();
    m_stack->setCurrentIndex(PageDepartment);
}

void MainWindow::showDoctor()
{
    if (!m_loggedIn)
        return;
    m_doctor->refresh();
    m_stack->setCurrentIndex(PageDoctor);
}

void MainWindow::showPatient()
{
    if (!m_loggedIn)
        return;
    m_patient->refresh();
    m_stack->setCurrentIndex(PagePatient);
}

void MainWindow::showHistory()
{
    if (!m_loggedIn)
        return;
    m_history->refresh();
    m_stack->setCurrentIndex(PageHistory);
}

void MainWindow::goBack()
{
    if (!m_loggedIn) {
        showLogin();
        return;
    }
    if (m_stack->currentIndex() == PageWelcome)
        return;
    showWelcome();
}

void MainWindow::logout()
{
    if (!m_loggedIn)
        return;
    const auto answer = QMessageBox::question(this, QStringLiteral("退出登录"),
                                              QStringLiteral("确定要退出当前账号吗？"),
                                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    DatabaseManager::instance().logEvent(m_userId, QStringLiteral("退出系统"));
    m_userId.clear();
    m_userName.clear();
    m_username.clear();
    showLogin();
    statusBar()->showMessage(QStringLiteral("已退出登录"), 3000);
}
