#include "doctorwidget.h"
#include "dialogs/doctordialog.h"
#include "models/doctormodel.h"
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

DoctorWidget::DoctorWidget(QWidget *parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("doctorPage"));

    auto *title = new QLabel(QStringLiteral("医生管理"), this);
    title->setStyleSheet(QStringLiteral("font-size:20px; font-weight:bold; color:#1f3a5f;"));

    m_editSearch = new QLineEdit(this);
    m_editSearch->setObjectName(QStringLiteral("editDoctorSearch"));
    m_editSearch->setPlaceholderText(QStringLiteral("按姓名 / 工号查询"));
    m_editSearch->setClearButtonEnabled(true);
    m_editSearch->setMinimumWidth(240);

    auto *btnSearch = new QPushButton(QStringLiteral("查询"), this);
    btnSearch->setObjectName(QStringLiteral("btnSearchDoctor"));
    auto *btnReset = new QPushButton(QStringLiteral("重置"), this);
    btnReset->setObjectName(QStringLiteral("btnResetDoctor"));
    auto *btnAdd = new QPushButton(QStringLiteral("添加"), this);
    btnAdd->setObjectName(QStringLiteral("btnAddDoctor"));
    auto *btnEdit = new QPushButton(QStringLiteral("修改"), this);
    btnEdit->setObjectName(QStringLiteral("btnEditDoctor"));
    auto *btnDelete = new QPushButton(QStringLiteral("删除"), this);
    btnDelete->setObjectName(QStringLiteral("btnDeleteDoctor"));
    auto *btnRefresh = new QPushButton(QStringLiteral("刷新"), this);
    btnRefresh->setObjectName(QStringLiteral("btnRefreshDoctor"));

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

    m_model = new DoctorModel(this, DatabaseManager::instance().database());
    m_model->refresh();

    m_table = new QTableView(this);
    m_table->setObjectName(QStringLiteral("tableDoctor"));
    m_table->setModel(m_model);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->setColumnWidth(0, 130);
    m_table->setColumnWidth(1, 160);
    m_table->setColumnWidth(2, 140);
    m_table->setColumnWidth(3, 180);
    m_table->setStyleSheet(QStringLiteral(
        "QTableView { border:1px solid #cdd8e6; gridline-color:#e3e9f2; background:white; }"
        "QHeaderView::section { background:#eef3fa; padding:6px; border:none; border-right:1px solid #dde5ef; }"
        "QTableView::item:selected { background:#dbe8ff; color:#17243a; }"));

    m_status = new QLabel(this);
    m_status->setObjectName(QStringLiteral("labelDoctorStatus"));
    m_status->setStyleSheet(QStringLiteral("color:#5c6b7f;"));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->addWidget(title);
    layout->addSpacing(12);
    layout->addLayout(toolbar);
    layout->addSpacing(8);
    layout->addWidget(m_table, 1);
    layout->addWidget(m_status);

    connect(btnSearch, &QPushButton::clicked, this, &DoctorWidget::applyFilter);
    connect(btnReset, &QPushButton::clicked, this, &DoctorWidget::resetFilter);
    connect(btnAdd, &QPushButton::clicked, this, &DoctorWidget::addDoctor);
    connect(btnEdit, &QPushButton::clicked, this, &DoctorWidget::editDoctor);
    connect(btnDelete, &QPushButton::clicked, this, &DoctorWidget::deleteDoctor);
    connect(btnRefresh, &QPushButton::clicked, this, &DoctorWidget::refresh);
    connect(m_editSearch, &QLineEdit::returnPressed, this, &DoctorWidget::applyFilter);
    connect(m_table, &QTableView::doubleClicked, this, &DoctorWidget::editDoctor);

    updateStatus();
}

void DoctorWidget::setCurrentUser(const QString &userId)
{
    m_userId = userId;
}

void DoctorWidget::refresh()
{
    m_editSearch->clear();
    m_model->refresh();
    updateStatus();
}

void DoctorWidget::applyFilter()
{
    m_model->applyKeyword(m_editSearch->text());
    updateStatus();
}

void DoctorWidget::resetFilter()
{
    m_editSearch->clear();
    m_model->refresh();
    updateStatus();
}

void DoctorWidget::updateStatus()
{
    const int count = m_model->rowCount();
    if (m_editSearch->text().trimmed().isEmpty()) {
        m_status->setStyleSheet(QStringLiteral("color:#5c6b7f;"));
        m_status->setText(QStringLiteral("共有 %1 名医生").arg(count));
    } else if (count == 0) {
        m_status->setStyleSheet(QStringLiteral("color:#c0392b;"));
        m_status->setText(QStringLiteral("未找到符合条件的医生记录。"));
    } else {
        m_status->setStyleSheet(QStringLiteral("color:#1e7e34;"));
        m_status->setText(QStringLiteral("查询到 %1 名医生").arg(count));
    }
}

QString DoctorWidget::selectedDoctorId() const
{
    const QModelIndex index = m_table->currentIndex();
    if (!index.isValid())
        return QString();
    return m_model->record(index.row()).value(QStringLiteral("ID")).toString();
}

void DoctorWidget::addDoctor()
{
    QSqlQuery countQuery(DatabaseManager::instance().database());
    if (countQuery.exec(QStringLiteral("SELECT COUNT(*) FROM Department")) && countQuery.next()
        && countQuery.value(0).toInt() == 0) {
        QMessageBox::warning(this, QStringLiteral("添加医生"),
                             QStringLiteral("系统中还没有科室信息，请先在“科室管理”中添加科室。"));
        return;
    }

    DoctorDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    DatabaseManager::instance().logEvent(m_userId, QStringLiteral("新增医生：%1").arg(dialog.doctorName()));
    refresh();
    m_status->setText(QStringLiteral("已新增医生：%1").arg(dialog.doctorName()));
}

void DoctorWidget::editDoctor()
{
    const QString id = selectedDoctorId();
    if (id.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("修改医生"), QStringLiteral("请先在表格中选择要修改的医生记录。"));
        return;
    }

    DoctorDialog dialog(id, this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    DatabaseManager::instance().logEvent(m_userId, QStringLiteral("修改医生：%1").arg(dialog.doctorName()));
    refresh();
    m_status->setText(QStringLiteral("已修改医生：%1").arg(dialog.doctorName()));
}

void DoctorWidget::deleteDoctor()
{
    const QString id = selectedDoctorId();
    if (id.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("删除医生"), QStringLiteral("请先在表格中选择要删除的医生记录。"));
        return;
    }

    const QString name = m_model->record(m_table->currentIndex().row()).value(QStringLiteral("NAME")).toString();
    const auto answer = QMessageBox::question(
        this, QStringLiteral("删除确认"),
        QStringLiteral("确定要删除医生“%1”（工号：%2）吗？").arg(name, id),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("DELETE FROM Doctor WHERE ID = ?"));
    query.addBindValue(id);
    if (!query.exec()) {
        QMessageBox::critical(this, QStringLiteral("删除失败"),
                              QStringLiteral("数据库删除失败：%1").arg(query.lastError().text()));
        return;
    }

    DatabaseManager::instance().logEvent(m_userId, QStringLiteral("删除医生：%1（%2）").arg(name, id));
    refresh();
    m_status->setText(QStringLiteral("已删除医生：%1").arg(name));
}
