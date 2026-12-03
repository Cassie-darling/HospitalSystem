#include "loginwidget.h"
#include "dialogs/registerdialog.h"
#include "database/databasemanager.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QVBoxLayout>
#include <QVariant>

LoginWidget::LoginWidget(QWidget *parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("loginPage"));

    auto *title = new QLabel(QStringLiteral("欢迎使用医院诊疗信息管理系统"), this);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(QStringLiteral("font-size: 26px; font-weight: bold; color: #1f3a5f; margin: 30px 0 10px 0;"));

    auto *subtitle = new QLabel(QStringLiteral("医院诊疗系统 · 用户信息管理"), this);
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet(QStringLiteral("color: #6b7c93; font-size: 14px;"));

    m_editUsername = new QLineEdit(this);
    m_editUsername->setObjectName(QStringLiteral("editUsername"));
    m_editUsername->setText(QStringLiteral("admin"));
    m_editUsername->setPlaceholderText(QStringLiteral("请输入用户名"));
    m_editPassword = new QLineEdit(this);
    m_editPassword->setObjectName(QStringLiteral("editPassword"));
    m_editPassword->setEchoMode(QLineEdit::Password);
    m_editPassword->setPlaceholderText(QStringLiteral("请输入密码"));

    auto *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setHorizontalSpacing(16);
    form->setVerticalSpacing(14);
    form->addRow(QStringLiteral("用户名："), m_editUsername);
    form->addRow(QStringLiteral("密码："), m_editPassword);

    auto *btnRegister = new QPushButton(QStringLiteral("注册"), this);
    btnRegister->setObjectName(QStringLiteral("btnRegister"));
    auto *btnLogin = new QPushButton(QStringLiteral("登录"), this);
    btnLogin->setObjectName(QStringLiteral("btnLogin"));
    btnLogin->setDefault(true);
    btnLogin->setStyleSheet(QStringLiteral(
        "QPushButton { background:#2d6cdf; color:white; border:none; padding:8px 26px; border-radius:4px; }"
        "QPushButton:hover { background:#2459b8; }"));
    btnRegister->setStyleSheet(QStringLiteral(
        "QPushButton { background:#eef2f8; color:#25364a; border:1px solid #c8d3e3; padding:8px 26px; border-radius:4px; }"));

    auto *buttonRow = new QHBoxLayout;
    buttonRow->addStretch();
    buttonRow->addWidget(btnRegister);
    buttonRow->addWidget(btnLogin);
    buttonRow->addStretch();

    auto *hint = new QLabel(QStringLiteral("默认账号：admin / 123456"), this);
    hint->setAlignment(Qt::AlignCenter);
    hint->setStyleSheet(QStringLiteral("color:#8a97a8; margin-top:18px;"));
    auto *developer = new QLabel(QStringLiteral("开发者：许龙奇    学号：2024414290337"), this);
    developer->setAlignment(Qt::AlignCenter);
    developer->setStyleSheet(QStringLiteral("color:#a0aab8; margin-top:6px;"));

    auto *body = new QVBoxLayout;
    body->setContentsMargins(0, 0, 0, 0);
    body->addWidget(title);
    body->addWidget(subtitle);
    body->addSpacing(28);
    body->addLayout(form);
    body->addSpacing(18);
    body->addLayout(buttonRow);
    body->addWidget(hint);
    body->addWidget(developer);

    auto *card = new QWidget(this);
    card->setMaximumWidth(520);
    card->setLayout(body);
    card->setStyleSheet(QStringLiteral(
        "QWidget { background:white; border-radius:8px; }"
        "QLineEdit { border:1px solid #c8d3e3; border-radius:4px; padding:7px 9px; background:#fbfcfe; }"
        "QLineEdit:focus { border-color:#2d6cdf; }"));

    auto *outer = new QVBoxLayout(this);
    outer->addStretch();
    auto *center = new QHBoxLayout;
    center->addStretch();
    center->addWidget(card);
    center->addStretch();
    outer->addLayout(center);
    outer->addStretch();

    connect(btnLogin, &QPushButton::clicked, this, &LoginWidget::attemptLogin);
    connect(btnRegister, &QPushButton::clicked, this, &LoginWidget::openRegister);
    connect(m_editPassword, &QLineEdit::returnPressed, this, &LoginWidget::attemptLogin);
}

void LoginWidget::attemptLogin()
{
    const QString username = m_editUsername->text().trimmed();
    const QString password = m_editPassword->text();
    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("登录失败"), QStringLiteral("请输入用户名和密码。"));
        return;
    }

    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("SELECT ID, FULLNAME, PASSWORD FROM \"User\" WHERE USERNAME = ?"));
    query.addBindValue(username);
    if (!query.exec()) {
        QMessageBox::critical(this, QStringLiteral("登录失败"),
                              QStringLiteral("查询用户信息失败：%1").arg(query.lastError().text()));
        return;
    }

    if (!query.next()) {
        QMessageBox::warning(this, QStringLiteral("登录失败"),
                             QStringLiteral("用户名“%1”不存在，请先注册。").arg(username));
        return;
    }

    const QString userId = query.value(0).toString();
    const QString fullName = query.value(1).toString();
    const QString stored = query.value(2).toString();
    if (stored != password) {
        QMessageBox::warning(this, QStringLiteral("登录失败"), QStringLiteral("密码错误，请重新输入。"));
        m_editPassword->selectAll();
        m_editPassword->setFocus();
        return;
    }

    m_editPassword->clear();
    emit loginSucceeded(userId, fullName, username);
}

void LoginWidget::openRegister()
{
    RegisterDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted)
        m_editUsername->setFocus();
}
