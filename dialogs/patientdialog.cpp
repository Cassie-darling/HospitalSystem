#include "patientdialog.h"
#include "database/databasemanager.h"

#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDateTime>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QSqlError>
#include <QSqlQuery>
#include <QVBoxLayout>
#include <QVariant>

PatientDialog::PatientDialog(QWidget *parent)
    : QDialog(parent)
{
    buildUi();
}

PatientDialog::PatientDialog(const QString &patientId, QWidget *parent)
    : QDialog(parent), m_patientId(patientId)
{
    buildUi();
    loadRecord();
}

QString PatientDialog::patientName() const
{
    return m_editName ? m_editName->text().trimmed() : QString();
}

void PatientDialog::buildUi()
{
    setObjectName(QStringLiteral("patientDialog"));
    setWindowTitle(m_patientId.isEmpty() ? QStringLiteral("添加患者信息") : QStringLiteral("编辑患者信息"));
    setMinimumWidth(400);

    m_editId = new QLineEdit(this);
    m_editId->setObjectName(QStringLiteral("editPatientId"));
    m_editId->setPlaceholderText(QStringLiteral("留空则自动生成"));
    m_editName = new QLineEdit(this);
    m_editName->setObjectName(QStringLiteral("editPatientName"));
    m_editIdCard = new QLineEdit(this);
    m_editIdCard->setObjectName(QStringLiteral("editPatientIdCard"));
    m_editIdCard->setPlaceholderText(QStringLiteral("15 或 18 位身份证号"));
    m_comboSex = new QComboBox(this);
    m_comboSex->setObjectName(QStringLiteral("comboSex"));
    m_comboSex->addItem(QStringLiteral("男"), 1);
    m_comboSex->addItem(QStringLiteral("女"), 0);
    m_dateDob = new QDateEdit(QDate(2000, 1, 1), this);
    m_dateDob->setObjectName(QStringLiteral("dateDob"));
    m_dateDob->setCalendarPopup(true);
    m_dateDob->setDisplayFormat(QStringLiteral("yyyy-MM-dd"));
    m_spinHeight = new QDoubleSpinBox(this);
    m_spinHeight->setObjectName(QStringLiteral("spinHeight"));
    m_spinHeight->setRange(0, 300);
    m_spinHeight->setDecimals(1);
    m_spinHeight->setSuffix(QStringLiteral(" cm"));
    m_spinWeight = new QDoubleSpinBox(this);
    m_spinWeight->setObjectName(QStringLiteral("spinWeight"));
    m_spinWeight->setRange(0, 500);
    m_spinWeight->setDecimals(1);
    m_spinWeight->setSuffix(QStringLiteral(" kg"));
    m_editMobile = new QLineEdit(this);
    m_editMobile->setObjectName(QStringLiteral("editMobile"));
    m_editMobile->setPlaceholderText(QStringLiteral("11 位手机号"));

    auto *form = new QFormLayout;
    form->addRow(QStringLiteral("患者ID："), m_editId);
    form->addRow(QStringLiteral("姓名："), m_editName);
    form->addRow(QStringLiteral("身份证："), m_editIdCard);
    form->addRow(QStringLiteral("性别："), m_comboSex);
    form->addRow(QStringLiteral("出生日期："), m_dateDob);
    form->addRow(QStringLiteral("身高："), m_spinHeight);
    form->addRow(QStringLiteral("体重："), m_spinWeight);
    form->addRow(QStringLiteral("手机号："), m_editMobile);

    auto *buttons = new QDialogButtonBox(this);
    auto *btnSave = buttons->addButton(QStringLiteral("保存"), QDialogButtonBox::AcceptRole);
    btnSave->setObjectName(QStringLiteral("btnSave"));
    auto *btnCancel = buttons->addButton(QStringLiteral("取消"), QDialogButtonBox::RejectRole);
    btnCancel->setObjectName(QStringLiteral("btnCancel"));
    connect(btnSave, &QPushButton::clicked, this, &PatientDialog::save);
    connect(btnCancel, &QPushButton::clicked, this, &PatientDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
}

void PatientDialog::loadRecord()
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("SELECT * FROM Patient WHERE ID = ?"));
    query.addBindValue(m_patientId);
    if (!query.exec() || !query.next())
        return;

    m_editId->setText(query.value(QStringLiteral("ID")).toString());
    m_editId->setReadOnly(true);
    m_editName->setText(query.value(QStringLiteral("NAME")).toString());
    m_editIdCard->setText(query.value(QStringLiteral("ID_CARD")).toString());
    m_comboSex->setCurrentIndex(m_comboSex->findData(query.value(QStringLiteral("SEX")).toInt()));
    const QDate dob = QDate::fromString(query.value(QStringLiteral("DOB")).toString(), QStringLiteral("yyyy-MM-dd"));
    if (dob.isValid())
        m_dateDob->setDate(dob);
    m_spinHeight->setValue(query.value(QStringLiteral("HEIGHT")).toDouble());
    m_spinWeight->setValue(query.value(QStringLiteral("WEIGHT")).toDouble());
    m_editMobile->setText(query.value(QStringLiteral("MOBILEPHONE")).toString());
}

bool PatientDialog::validate(QString *error) const
{
    if (m_editName->text().trimmed().isEmpty()) {
        *error = QStringLiteral("姓名不能为空。");
        return false;
    }
    const QString idCard = m_editIdCard->text().trimmed();
    static const QRegularExpression idPattern(QStringLiteral("^(\\d{15}|\\d{17}[\\dXx])$"));
    if (!idPattern.match(idCard).hasMatch()) {
        *error = QStringLiteral("身份证号格式不正确，应为 15 位或 18 位。");
        return false;
    }
    const QString mobile = m_editMobile->text().trimmed();
    static const QRegularExpression mobilePattern(QStringLiteral("^1\\d{10}$"));
    if (!mobilePattern.match(mobile).hasMatch()) {
        *error = QStringLiteral("手机号格式不正确，应为 11 位数字且以 1 开头。");
        return false;
    }
    if (idCardExists(idCard)) {
        *error = QStringLiteral("身份证号 %1 已存在，不能重复登记。").arg(idCard);
        return false;
    }
    return true;
}

bool PatientDialog::idCardExists(const QString &idCard) const
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("SELECT COUNT(*) FROM Patient WHERE ID_CARD = ? AND ID <> ?"));
    query.addBindValue(idCard);
    query.addBindValue(m_patientId);
    if (query.exec() && query.next())
        return query.value(0).toInt() > 0;
    return false;
}

void PatientDialog::save()
{
    QString error;
    if (!validate(&error)) {
        QMessageBox::warning(this, QStringLiteral("输入有误"), error);
        return;
    }

    QSqlQuery query(DatabaseManager::instance().database());
    const QDate dob = m_dateDob->date();
    const int age = qMax(0, QDate::currentDate().year() - dob.year()
                                - ((QDate::currentDate().month() < dob.month()
                                    || (QDate::currentDate().month() == dob.month()
                                        && QDate::currentDate().day() < dob.day())) ? 1 : 0));

    if (m_patientId.isEmpty()) {
        const QString newId = m_editId->text().trimmed().isEmpty()
                                  ? QStringLiteral("P%1").arg(QDateTime::currentDateTime().toString("yyMMddHHmmss"))
                                  : m_editId->text().trimmed();
        query.prepare(QStringLiteral(
            "INSERT INTO Patient(ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE, CREATEDTIMESTAMP) "
            "VALUES(?, ?, ?, ?, ?, ?, ?, ?, ?, ?)"));
        query.addBindValue(newId);
        query.addBindValue(m_editIdCard->text().trimmed());
        query.addBindValue(m_editName->text().trimmed());
        query.addBindValue(m_comboSex->currentData());
        query.addBindValue(dob.toString(QStringLiteral("yyyy-MM-dd")));
        query.addBindValue(m_spinHeight->value());
        query.addBindValue(m_spinWeight->value());
        query.addBindValue(m_editMobile->text().trimmed());
        query.addBindValue(age);
        query.addBindValue(DatabaseManager::instance().currentTimestamp());
        m_patientId = newId;
    } else {
        query.prepare(QStringLiteral(
            "UPDATE Patient SET ID_CARD = ?, NAME = ?, SEX = ?, DOB = ?, HEIGHT = ?, WEIGHT = ?, "
            "MOBILEPHONE = ?, AGE = ? WHERE ID = ?"));
        query.addBindValue(m_editIdCard->text().trimmed());
        query.addBindValue(m_editName->text().trimmed());
        query.addBindValue(m_comboSex->currentData());
        query.addBindValue(dob.toString(QStringLiteral("yyyy-MM-dd")));
        query.addBindValue(m_spinHeight->value());
        query.addBindValue(m_spinWeight->value());
        query.addBindValue(m_editMobile->text().trimmed());
        query.addBindValue(age);
        query.addBindValue(m_patientId);
    }

    if (!query.exec()) {
        QMessageBox::critical(this, QStringLiteral("保存失败"),
                              QStringLiteral("数据库写入失败：%1").arg(query.lastError().text()));
        return;
    }
    accept();
}
