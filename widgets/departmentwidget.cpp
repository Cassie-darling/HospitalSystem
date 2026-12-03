#include "departmentwidget.h"
#include "dialogs/departmentdialog.h"
#include "models/departmentmodel.h"
#include "database/databasemanager.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QTableView>
#include <QVBoxLayout>
#include <QVariant>

DepartmentWidget::DepartmentWidget(QWidget *parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("departmentPage"));

    auto *title = new QLabel(QStringLiteral("科室管理"), this);
    title->setStyleSheet(QStringLiteral("font-size:20px; font-weight:bold; color:#1f3a5f;"));

    auto *btnAdd = new QPushButton(QStringLiteral("添加"), this);
    btnAdd->setObjectName(QStringLiteral("btnAddDepartment"));
    auto *btnEdit = new QPushButton(QStringLiteral("修改"), this);
    btnEdit->setObjectName(QStringLiteral("btnEditDepartment"));
    auto *btnDelete = new QPushButton(QStringLiteral("删除"), this);
    btnDelete->setObjectName(QStringLiteral("btnDeleteDepartment"));
    auto *btnRefresh = new QPushButton(QStringLiteral("刷新"), this);
    btnRefresh->setObjectName(QStringLiteral("btnRefreshDepartment"));

    auto *toolbar = new QHBoxLayout;
    toolbar->addWidget(btnAdd);
    toolbar->addWidget(btnEdit);
    toolbar->addWidget(btnDelete);
    toolbar->addWidget(btnRefresh);
    toolbar->addStretch();

    m_model = new DepartmentModel(this, DatabaseManager::instance().database());
    m_model->refresh();

    m_table = new QTableView(this);
    m_table->setObjectName(QStringLiteral("tableDepartment"));
    m_table->setModel(m_model);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->setColumnWidth(0, 160);
    m_table->setColumnWidth(1, 260);
    m_table->setStyleSheet(QStringLiteral(
        "QTableView { border:1px solid #cdd8e6; gridline-color:#e3e9f2; background:white; }"
        "QHeaderView::section { background:#eef3fa; padding:6px; border:none; border-right:1px solid #dde5ef; }"
        "QTableView::item:selected { background:#dbe8ff; color:#17243a; }"));

    m_status = new QLabel(this);
    m_status->setObjectName(QStringLiteral("labelDepartmentStatus"));
    m_status->setStyleSheet(QStringLiteral("color:#5c6b7f;"));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->addWidget(title);
    layout->addSpacing(12);
    layout->addLayout(toolbar);
    layout->addSpacing(8);
    layout->addWidget(m_table, 1);
    layout->addWidget(m_status);

    connect(btnAdd, &QPushButton::clicked, this, &DepartmentWidget::addDepartment);
    connect(btnEdit, &QPushButton::clicked, this, &DepartmentWidget::editDepartment);
    connect(btnDelete, &QPushButton::clicked, this, &DepartmentWidget::deleteDepartment);
    connect(btnRefresh, &QPushButton::clicked, this, &DepartmentWidget::refresh);
    connect(m_table, &QTableView::doubleClicked, this, &DepartmentWidget::editDepartment);

    m_status->setText(QStringLiteral("共有 %1 个科室").arg(m_model->rowCount()));
}

void DepartmentWidget::setCurrentUser(const QString &userId)
{
    m_userId = userId;
}

void DepartmentWidget::refresh()
{
    m_model->refresh();
    m_status->setText(QStringLiteral("共有 %1 个科室").arg(m_model->rowCount()));
}

QString DepartmentWidget::selectedDepartmentId() const
{
    const QModelIndex index = m_table->currentIndex();
    if (!index.isValid())
        return QString();
    return m_model->record(index.row()).value(QStringLiteral("ID")).toString();
}

void DepartmentWidget::addDepartment()
{
    DepartmentDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    DatabaseManager::instance().logEvent(m_userId, QStringLiteral("新增科室：%1").arg(dialog.departmentName()));
    refresh();
    m_status->setText(QStringLiteral("已新增科室：%1").arg(dialog.departmentName()));
}

void DepartmentWidget::editDepartment()
{
    const QString id = selectedDepartmentId();
    if (id.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("修改科室"), QStringLiteral("请先在表格中选择要修改的科室。"));
        return;
    }

    const QString name = m_model->record(m_table->currentIndex().row()).value(QStringLiteral("NAME")).toString();
    DepartmentDialog dialog(id, name, this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    DatabaseManager::instance().logEvent(m_userId, QStringLiteral("修改科室：%1").arg(dialog.departmentName()));
    refresh();
    m_status->setText(QStringLiteral("已修改科室：%1").arg(dialog.departmentName()));
}

void DepartmentWidget::deleteDepartment()
{
    const QString id = selectedDepartmentId();
    if (id.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("删除科室"), QStringLiteral("请先在表格中选择要删除的科室。"));
        return;
    }

    QSqlQuery countQuery(DatabaseManager::instance().database());
    countQuery.prepare(QStringLiteral("SELECT COUNT(*) FROM Doctor WHERE DEPARTMENT_ID = ?"));
    countQuery.addBindValue(id);
    if (countQuery.exec() && countQuery.next() && countQuery.value(0).toInt() > 0) {
        QMessageBox::warning(this, QStringLiteral("无法删除"),
                             QStringLiteral("科室“%1”下仍有 %2 名医生，请先调整医生所属科室后再删除。")
                                 .arg(m_model->record(m_table->currentIndex().row()).value(QStringLiteral("NAME")).toString())
                                 .arg(countQuery.value(0).toInt()));
        return;
    }

    const QString name = m_model->record(m_table->currentIndex().row()).value(QStringLiteral("NAME")).toString();
    const auto answer = QMessageBox::question(
        this, QStringLiteral("删除确认"),
        QStringLiteral("确定要删除科室“%1”吗？").arg(name),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("DELETE FROM Department WHERE ID = ?"));
    query.addBindValue(id);
    if (!query.exec()) {
        QMessageBox::critical(this, QStringLiteral("删除失败"),
                              QStringLiteral("数据库删除失败：%1").arg(query.lastError().text()));
        return;
    }

    DatabaseManager::instance().logEvent(m_userId, QStringLiteral("删除科室：%1（%2）").arg(name, id));
    refresh();
    m_status->setText(QStringLiteral("已删除科室：%1").arg(name));
}
