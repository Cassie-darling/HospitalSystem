#include "doctordialog.h"
#include "database/databasemanager.h"

#include <QComboBox>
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

DoctorDialog::DoctorDialog(QWidget *parent)
    : QDialog(parent)
{
    buildUi();
}

DoctorDialog::DoctorDialog(const QString &doctorId, QWidget *parent)
    : QDialog(parent), m_doctorId(doctorId)
{
    buildUi();
    loadRecord();
}

QString DoctorDialog::doctorName() const
{
    return m_editName ? m_editName->text().trimmed() : QString();
}

void DoctorDialog::buildUi()
{
    setObjectName(QStringLiteral("doctorDialog"));
    setWindowTitle(m_doctorId.isEmpty() ? QStringLiteral("添加医生信息") : QStringLiteral("编辑医生信息"));
    setMinimumWidth(360);

    m_editEmployeeNo = new QLineEdit(this);
    m_editEmployeeNo->setObjectName(QStringLiteral("editEmployeeNo"));
    m_editName = new QLineEdit(this);
    m_editName->setObjectName(QStringLiteral("editDoctorName"));
    m_comboDepartment = new QComboBox(this);
    m_comboDepartment->setObjectName(QStringLiteral("comboDepartment"));
    loadDepartments();

    auto *form = new QFormLayout;
    form->addRow(QStringLiteral("医生ID："), new QLabel(m_doctorId.isEmpty() ? QStringLiteral("（自动生成）") : m_doctorId, this));
    form->addRow(QStringLiteral("工号："), m_editEmployeeNo);
    form->addRow(QStringLiteral("姓名："), m_editName);
    form->addRow(QStringLiteral("所属科室："), m_comboDepartment);

    auto *buttons = new QDialogButtonBox(this);
    auto *btnSave = buttons->addButton(QStringLiteral("保存"), QDialogButtonBox::AcceptRole);
    btnSave->setObjectName(QStringLiteral("btnSave"));
    auto *btnCancel = buttons->addButton(QStringLiteral("取消"), QDialogButtonBox::RejectRole);
    btnCancel->setObjectName(QStringLiteral("btnCancel"));
    connect(btnSave, &QPushButton::clicked, this, &DoctorDialog::save);
    connect(btnCancel, &QPushButton::clicked, this, &DoctorDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
}

void DoctorDialog::loadDepartments()
{
    QSqlQuery query(DatabaseManager::instance().database());
    if (query.exec(QStringLiteral("SELECT ID, NAME FROM Department ORDER BY ID"))) {
        while (query.next())
            m_comboDepartment->addItem(query.value(1).toString(), query.value(0));
    }
}

void DoctorDialog::loadRecord()
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("SELECT * FROM Doctor WHERE ID = ?"));
    query.addBindValue(m_doctorId);
    if (!query.exec() || !query.next())
        return;

    m_editEmployeeNo->setText(query.value(QStringLiteral("EMPLOYEE_NO")).toString());
    m_editName->setText(query.value(QStringLiteral("NAME")).toString());
    const int index = m_comboDepartment->findData(query.value(QStringLiteral("DEPARTMENT_ID")));
    if (index >= 0)
        m_comboDepartment->setCurrentIndex(index);
}

bool DoctorDialog::employeeNoExists(const QString &employeeNo) const
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("SELECT COUNT(*) FROM Doctor WHERE EMPLOYEE_NO = ? AND ID <> ?"));
    query.addBindValue(employeeNo);
    query.addBindValue(m_doctorId);
    if (query.exec() && query.next())
        return query.value(0).toInt() > 0;
    return false;
}

bool DoctorDialog::validate(QString *error) const
{
    const QString employeeNo = m_editEmployeeNo->text().trimmed();
    if (employeeNo.isEmpty()) {
        *error = QStringLiteral("工号不能为空。");
        return false;
    }
    if (m_editName->text().trimmed().isEmpty()) {
        *error = QStringLiteral("姓名不能为空。");
        return false;
    }
    if (m_comboDepartment->currentData().toString().isEmpty()) {
        *error = QStringLiteral("请先添加并选择所属科室。");
        return false;
    }
    if (employeeNoExists(employeeNo)) {
        *error = QStringLiteral("工号 %1 已存在，不能重复。").arg(employeeNo);
        return false;
    }
    return true;
}

void DoctorDialog::save()
{
    QString error;
    if (!validate(&error)) {
        QMessageBox::warning(this, QStringLiteral("输入有误"), error);
        return;
    }

    QSqlQuery query(DatabaseManager::instance().database());
    if (m_doctorId.isEmpty()) {
        const QString newId = QStringLiteral("DOC%1").arg(QDateTime::currentDateTime().toString("yyMMddHHmmss"));
        query.prepare(QStringLiteral("INSERT INTO Doctor(ID, EMPLOYEE_NO, NAME, DEPARTMENT_ID) VALUES(?, ?, ?, ?)"));
        query.addBindValue(newId);
        query.addBindValue(m_editEmployeeNo->text().trimmed());
        query.addBindValue(m_editName->text().trimmed());
        query.addBindValue(m_comboDepartment->currentData());
        m_doctorId = newId;
    } else {
        query.prepare(QStringLiteral("UPDATE Doctor SET EMPLOYEE_NO = ?, NAME = ?, DEPARTMENT_ID = ? WHERE ID = ?"));
        query.addBindValue(m_editEmployeeNo->text().trimmed());
        query.addBindValue(m_editName->text().trimmed());
        query.addBindValue(m_comboDepartment->currentData());
        query.addBindValue(m_doctorId);
    }

    if (!query.exec()) {
        QMessageBox::critical(this, QStringLiteral("保存失败"),
                              QStringLiteral("数据库写入失败：%1").arg(query.lastError().text()));
        return;
    }
    accept();
}
