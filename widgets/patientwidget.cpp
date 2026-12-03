#include "patientwidget.h"
#include "delegates/sexdelegate.h"
#include "dialogs/patientdialog.h"
#include "models/patientmodel.h"
#include "database/databasemanager.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QTableView>
#include <QVBoxLayout>
#include <QVariant>

PatientWidget::PatientWidget(QWidget *parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("patientPage"));

    auto *title = new QLabel(QStringLiteral("患者管理"), this);
    title->setStyleSheet(QStringLiteral("font-size:20px; font-weight:bold; color:#1f3a5f;"));

    m_editSearch = new QLineEdit(this);
    m_editSearch->setObjectName(QStringLiteral("editPatientSearch"));
    m_editSearch->setPlaceholderText(QStringLiteral("按姓名 / 身份证号 / 手机号查询"));
    m_editSearch->setClearButtonEnabled(true);
    m_editSearch->setMinimumWidth(260);

    auto *btnSearch = new QPushButton(QStringLiteral("查询"), this);
    btnSearch->setObjectName(QStringLiteral("btnSearchPatient"));
    auto *btnReset = new QPushButton(QStringLiteral("重置"), this);
    btnReset->setObjectName(QStringLiteral("btnResetPatient"));
    auto *btnAdd = new QPushButton(QStringLiteral("添加"), this);
    btnAdd->setObjectName(QStringLiteral("btnAddPatient"));
    auto *btnEdit = new QPushButton(QStringLiteral("修改"), this);
    btnEdit->setObjectName(QStringLiteral("btnEditPatient"));
    auto *btnDelete = new QPushButton(QStringLiteral("删除"), this);
    btnDelete->setObjectName(QStringLiteral("btnDeletePatient"));
    auto *btnRefresh = new QPushButton(QStringLiteral("刷新"), this);
    btnRefresh->setObjectName(QStringLiteral("btnRefreshPatient"));

    auto *toolbar = new QHBoxLayout;
    toolbar->addWidget(m_editSearch);
    toolbar->addWidget(btnSearch);
    toolbar->addWidget(btnReset);
    toolbar->addSpacing(24);
    toolbar->addWidget(btnAdd);
    toolbar->addWidget(btnEdit);
    toolbar->addWidget(btnDelete);
    toolbar->addWidget(btnRefresh);
    toolbar->addStretch();

    m_model = new PatientModel(this, DatabaseManager::instance().database());
    m_model->refresh();

    m_table = new QTableView(this);
    m_table->setObjectName(QStringLiteral("tablePatient"));
    m_table->setModel(m_model);
    m_table->setItemDelegate(new SexDelegate(this));
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    m_table->setColumnWidth(PatientModel::ColId, 110);
    m_table->setColumnWidth(PatientModel::ColIdCard, 180);
    m_table->setColumnWidth(PatientModel::ColName, 90);
    m_table->setColumnWidth(PatientModel::ColSex, 60);
    m_table->setColumnWidth(PatientModel::ColDob, 110);
    m_table->setColumnWidth(PatientModel::ColHeight, 85);
    m_table->setColumnWidth(PatientModel::ColWeight, 85);
    m_table->setColumnWidth(PatientModel::ColMobile, 130);
    m_table->setColumnWidth(PatientModel::ColAge, 60);
    m_table->setColumnHidden(PatientModel::ColCreated, true);
    m_table->setStyleSheet(QStringLiteral(
        "QTableView { border:1px solid #cdd8e6; gridline-color:#e3e9f2; background:white; }"
        "QHeaderView::section { background:#eef3fa; padding:6px; border:none; border-right:1px solid #dde5ef; }"
        "QTableView::item:selected { background:#dbe8ff; color:#17243a; }"));

    m_status = new QLabel(this);
    m_status->setObjectName(QStringLiteral("labelPatientStatus"));
    m_status->setStyleSheet(QStringLiteral("color:#5c6b7f;"));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->addWidget(title);
    layout->addSpacing(12);
    layout->addLayout(toolbar);
    layout->addSpacing(8);
    layout->addWidget(m_table, 1);
    layout->addWidget(m_status);

    connect(btnSearch, &QPushButton::clicked, this, &PatientWidget::applyFilter);
    connect(btnReset, &QPushButton::clicked, this, &PatientWidget::resetFilter);
    connect(btnAdd, &QPushButton::clicked, this, &PatientWidget::addPatient);
    connect(btnEdit, &QPushButton::clicked, this, &PatientWidget::editPatient);
    connect(btnDelete, &QPushButton::clicked, this, &PatientWidget::deletePatient);
    connect(btnRefresh, &QPushButton::clicked, this, &PatientWidget::refresh);
    connect(m_editSearch, &QLineEdit::returnPressed, this, &PatientWidget::applyFilter);
    connect(m_table, &QTableView::doubleClicked, this, &PatientWidget::editPatient);

    updateStatus();
}

void PatientWidget::setCurrentUser(const QString &userId, const QString &userName)
{
    m_userId = userId;
    m_userName = userName;
}

void PatientWidget::refresh()
{
    m_editSearch->clear();
    m_model->refresh();
    updateStatus();
}

void PatientWidget::applyFilter()
{
    if (!m_model->applyKeyword(m_editSearch->text())) {
        QMessageBox::critical(this, QStringLiteral("查询失败"),
                              QStringLiteral("执行查询时出错：%1").arg(m_model->lastError().text()));
        return;
    }
    updateStatus();
}

void PatientWidget::resetFilter()
{
    m_editSearch->clear();
    m_model->refresh();
    updateStatus();
}

void PatientWidget::updateStatus()
{
    const int count = m_model->rowCount();
    if (m_editSearch->text().trimmed().isEmpty()) {
        m_status->setStyleSheet(QStringLiteral("color:#5c6b7f;"));
        m_status->setText(QStringLiteral("共有 %1 条患者记录").arg(count));
    } else if (count == 0) {
        m_status->setStyleSheet(QStringLiteral("color:#c0392b;"));
        m_status->setText(QStringLiteral("未找到符合条件的患者记录，请调整查询条件。"));
    } else {
        m_status->setStyleSheet(QStringLiteral("color:#1e7e34;"));
        m_status->setText(QStringLiteral("查询到 %1 条患者记录").arg(count));
    }
}

QString PatientWidget::selectedPatientId() const
{
    const QModelIndex index = m_table->currentIndex();
    if (!index.isValid())
        return QString();
    return m_model->record(index.row()).value(QStringLiteral("ID")).toString();
}

void PatientWidget::addPatient()
{
    PatientDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    DatabaseManager::instance().logEvent(m_userId, QStringLiteral("新增患者：%1").arg(dialog.patientName()));
    refresh();
    updateStatus();
    m_status->setText(QStringLiteral("已新增患者：%1").arg(dialog.patientName()));
}

void PatientWidget::editPatient()
{
    const QString id = selectedPatientId();
    if (id.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("修改患者"), QStringLiteral("请先在表格中选择要修改的患者记录。"));
        return;
    }

    PatientDialog dialog(id, this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    DatabaseManager::instance().logEvent(m_userId, QStringLiteral("修改患者：%1").arg(dialog.patientName()));
    refresh();
    updateStatus();
    m_status->setText(QStringLiteral("已修改患者：%1").arg(dialog.patientName()));
}

void PatientWidget::deletePatient()
{
    const QString id = selectedPatientId();
    if (id.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("删除患者"), QStringLiteral("请先在表格中选择要删除的患者记录。"));
        return;
    }

    const QString name = m_model->record(m_table->currentIndex().row()).value(QStringLiteral("NAME")).toString();
    const auto answer = QMessageBox::question(
        this, QStringLiteral("删除确认"),
        QStringLiteral("确定要删除患者“%1”（ID：%2）吗？\n删除后不可恢复。").arg(name, id),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("DELETE FROM Patient WHERE ID = ?"));
    query.addBindValue(id);
    if (!query.exec()) {
        QMessageBox::critical(this, QStringLiteral("删除失败"),
                              QStringLiteral("数据库删除失败：%1").arg(query.lastError().text()));
        return;
    }

    DatabaseManager::instance().logEvent(m_userId, QStringLiteral("删除患者：%1（%2）").arg(name, id));
    refresh();
    updateStatus();
    m_status->setText(QStringLiteral("已删除患者：%1").arg(name));
}
