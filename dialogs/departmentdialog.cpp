#include "departmentdialog.h"
#include "database/databasemanager.h"

#include <QDateTime>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QVBoxLayout>
#include <QVariant>

DepartmentDialog::DepartmentDialog(QWidget *parent)
    : QDialog(parent)
{
    buildUi();
}

DepartmentDialog::DepartmentDialog(const QString &departmentId, const QString &name, QWidget *parent)
    : QDialog(parent), m_departmentId(departmentId)
{
    buildUi();
    m_editName->setText(name);
}

QString DepartmentDialog::departmentName() const
{
    return m_editName->text().trimmed();
}

void DepartmentDialog::buildUi()
{
    setObjectName(QStringLiteral("departmentDialog"));
    setWindowTitle(m_departmentId.isEmpty() ? QStringLiteral("添加科室") : QStringLiteral("编辑科室"));
    setMinimumWidth(320);

    m_editName = new QLineEdit(this);
    m_editName->setObjectName(QStringLiteral("editDepartmentName"));
    m_editName->setPlaceholderText(QStringLiteral("请输入科室名称"));

    auto *form = new QFormLayout;
    form->addRow(QStringLiteral("科室编号："),
                 new QLabel(m_departmentId.isEmpty() ? QStringLiteral("（自动生成）") : m_departmentId, this));
    form->addRow(QStringLiteral("科室名称："), m_editName);

    auto *buttons = new QDialogButtonBox(this);
    auto *btnSave = buttons->addButton(QStringLiteral("保存"), QDialogButtonBox::AcceptRole);
    btnSave->setObjectName(QStringLiteral("btnSave"));
    auto *btnCancel = buttons->addButton(QStringLiteral("取消"), QDialogButtonBox::RejectRole);
    btnCancel->setObjectName(QStringLiteral("btnCancel"));
    connect(btnSave, &QPushButton::clicked, this, &DepartmentDialog::save);
    connect(btnCancel, &QPushButton::clicked, this, &DepartmentDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
}

void DepartmentDialog::save()
{
    const QString name = m_editName->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("输入有误"), QStringLiteral("科室名称不能为空。"));
        return;
    }

    QSqlQuery query(DatabaseManager::instance().database());
    if (m_departmentId.isEmpty()) {
        const QString newId = QStringLiteral("D%1").arg(QDateTime::currentDateTime().toString("yyMMddHHmmss"));
        query.prepare(QStringLiteral("INSERT INTO Department(ID, NAME) VALUES(?, ?)"));
        query.addBindValue(newId);
        query.addBindValue(name);
    } else {
        query.prepare(QStringLiteral("UPDATE Department SET NAME = ? WHERE ID = ?"));
        query.addBindValue(name);
        query.addBindValue(m_departmentId);
    }

    if (!query.exec()) {
        QMessageBox::critical(this, QStringLiteral("保存失败"),
                              QStringLiteral("数据库写入失败：%1").arg(query.lastError().text()));
        return;
    }
    accept();
}
