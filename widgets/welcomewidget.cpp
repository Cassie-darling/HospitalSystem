#include "welcomewidget.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace {
QPushButton *createEntryButton(const QString &text, const QString &objectName, QWidget *parent)
{
    auto *button = new QPushButton(text, parent);
    button->setObjectName(objectName);
    button->setMinimumSize(190, 150);
    button->setCursor(Qt::PointingHandCursor);
    button->setStyleSheet(QStringLiteral(
        "QPushButton { background:#ffffff; border:1px solid #cdd8e6; border-radius:10px;"
        " font-size:18px; color:#22364d; }"
        "QPushButton:hover { border-color:#2d6cdf; color:#2d6cdf; background:#f5f9ff; }"));
    return button;
}
}

WelcomeWidget::WelcomeWidget(QWidget *parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("welcomePage"));

    auto *title = new QLabel(QStringLiteral("欢迎使用医院诊疗信息管理系统"), this);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(QStringLiteral("font-size:26px; font-weight:bold; color:#1f3a5f; margin-top:20px;"));

    m_userLabel = new QLabel(QStringLiteral("当前用户：-"), this);
    m_userLabel->setAlignment(Qt::AlignCenter);
    m_userLabel->setStyleSheet(QStringLiteral("color:#6b7c93; font-size:14px;"));

    auto *btnDepartment = createEntryButton(QStringLiteral("科室管理"), QStringLiteral("btnDepartmentManage"), this);
    auto *btnDoctor = createEntryButton(QStringLiteral("医生管理"), QStringLiteral("btnDoctorManage"), this);
    auto *btnPatient = createEntryButton(QStringLiteral("患者管理"), QStringLiteral("btnPatientManage"), this);
    auto *btnHistory = createEntryButton(QStringLiteral("操作记录"), QStringLiteral("btnHistory"), this);

    auto *buttonRow = new QHBoxLayout;
    buttonRow->setSpacing(24);
    buttonRow->addStretch();
    buttonRow->addWidget(btnDepartment);
    buttonRow->addWidget(btnDoctor);
    buttonRow->addWidget(btnPatient);
    buttonRow->addWidget(btnHistory);
    buttonRow->addStretch();

    auto *developer = new QLabel(QStringLiteral("开发者：许龙奇    学号：2024414290337    班级：24软件3班"), this);
    developer->setAlignment(Qt::AlignCenter);
    developer->setStyleSheet(QStringLiteral("color:#9aa6b5; margin-bottom:16px;"));

    auto *layout = new QVBoxLayout(this);
    layout->addStretch();
    layout->addWidget(title);
    layout->addWidget(m_userLabel);
    layout->addSpacing(40);
    layout->addLayout(buttonRow);
    layout->addSpacing(50);
    layout->addWidget(developer);
    layout->addStretch();

    connect(btnDepartment, &QPushButton::clicked, this, &WelcomeWidget::departmentRequested);
    connect(btnDoctor, &QPushButton::clicked, this, &WelcomeWidget::doctorRequested);
    connect(btnPatient, &QPushButton::clicked, this, &WelcomeWidget::patientRequested);
    connect(btnHistory, &QPushButton::clicked, this, &WelcomeWidget::historyRequested);
}

void WelcomeWidget::setUserInfo(const QString &fullName, const QString &username)
{
    m_userLabel->setText(QStringLiteral("当前用户：%1（%2）").arg(fullName, username));
}
