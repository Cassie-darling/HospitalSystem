#include "registerdialog.h"
#include "database/databasemanager.h"

#include <QDateTime>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QVBoxLayout>
#include <QVariant>

RegisterDialog::RegisterDialog(QWidget *parent)
    : QDialog(parent)
{
    setObjectName(QStringLiteral("registerDialog"));
    setWindowTitle(QStringLiteral("注册新用户"));
    setMinimumWidth(360);

    m_editFullName = new QLineEdit(this);
    m_editFullName->setObjectName(QStringLiteral("editFullName"));
    m_editUsername = new QLineEdit(this);
    m_editUsername->setObjectName(QStringLiteral("editUsernameReg"));
    m_editPassword = new QLineEdit(this);
    m_editPassword->setObjectName(QStringLiteral("editPasswordReg"));
    m_editPassword->setEchoMode(QLineEdit::Password);
    m_editConfirm = new QLineEdit(this);
    m_editConfirm->setObjectName(QStringLiteral("editConfirmReg"));
    m_editConfirm->setEchoMode(QLineEdit::Password);

    auto *form = new QFormLayout;
    form->addRow(QStringLiteral("姓名："), m_editFullName);
    form->addRow(QStringLiteral("用户名："), m_editUsername);
    form->addRow(QStringLiteral("密码："), m_editPassword);
    form->addRow(QStringLiteral("确认密码："), m_editConfirm);

    auto *buttons = new QDialogButtonBox(this);
    auto *btnSave = buttons->addButton(QStringLiteral("注册"), QDialogButtonBox::AcceptRole);
    btnSave->setObjectName(QStringLiteral("btnSave"));
    auto *btnCancel = buttons->addButton(QStringLiteral("取消"), QDialogButtonBox::RejectRole);
    btnCancel->setObjectName(QStringLiteral("btnCancel"));
    connect(btnSave, &QPushButton::clicked, this, &RegisterDialog::save);
    connect(btnCancel, &QPushButton::clicked, this, &RegisterDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
}

void RegisterDialog::save()
{
    const QString fullName = m_editFullName->text().trimmed();
    const QString username = m_editUsername->text().trimmed();
    const QString password = m_editPassword->text();
    if (fullName.isEmpty() || username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("输入有误"), QStringLiteral("姓名、用户名和密码均不能为空。"));
        return;
    }
    if (password != m_editConfirm->text()) {
        QMessageBox::warning(this, QStringLiteral("输入有误"), QStringLiteral("两次输入的密码不一致。"));
        return;
    }

    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("SELECT COUNT(*) FROM \"User\" WHERE USERNAME = ?"));
    query.addBindValue(username);
    if (query.exec() && query.next() && query.value(0).toInt() > 0) {
        QMessageBox::warning(this, QStringLiteral("注册失败"),
                             QStringLiteral("用户名 %1 已被占用，请更换。").arg(username));
        return;
    }

    const QString id = QStringLiteral("U%1").arg(QDateTime::currentDateTime().toString("yyMMddHHmmss"));
    query.prepare(QStringLiteral("INSERT INTO \"User\"(ID, FULLNAME, USERNAME, PASSWORD) VALUES(?, ?, ?, ?)"));
    query.addBindValue(id);
    query.addBindValue(fullName);
    query.addBindValue(username);
    query.addBindValue(password);
    if (!query.exec()) {
        QMessageBox::critical(this, QStringLiteral("注册失败"),
                              QStringLiteral("数据库写入失败：%1").arg(query.lastError().text()));
        return;
    }

    QMessageBox::information(this, QStringLiteral("注册成功"), QStringLiteral("账号已创建，请使用新账号登录。"));
    accept();
}
