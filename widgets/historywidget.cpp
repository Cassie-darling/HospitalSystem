#include "historywidget.h"
#include "models/historymodel.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableView>
#include <QVBoxLayout>

HistoryWidget::HistoryWidget(QWidget *parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("historyPage"));

    auto *title = new QLabel(QStringLiteral("操作记录"), this);
    title->setStyleSheet(QStringLiteral("font-size:20px; font-weight:bold; color:#1f3a5f;"));

    m_editSearch = new QLineEdit(this);
    m_editSearch->setObjectName(QStringLiteral("editHistorySearch"));
    m_editSearch->setPlaceholderText(QStringLiteral("按操作内容 / 用户查询"));
    m_editSearch->setClearButtonEnabled(true);
    m_editSearch->setMinimumWidth(260);

    auto *btnSearch = new QPushButton(QStringLiteral("查询"), this);
    btnSearch->setObjectName(QStringLiteral("btnSearchHistory"));
    auto *btnReset = new QPushButton(QStringLiteral("刷新"), this);
    btnReset->setObjectName(QStringLiteral("btnRefreshHistory"));

    auto *toolbar = new QHBoxLayout;
    toolbar->addWidget(m_editSearch);
    toolbar->addWidget(btnSearch);
    toolbar->addWidget(btnReset);
    toolbar->addStretch();

    m_model = new HistoryModel(this);
    m_model->refresh();

    m_table = new QTableView(this);
    m_table->setObjectName(QStringLiteral("tableHistory"));
    m_table->setModel(m_model);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->setColumnWidth(0, 170);
    m_table->setColumnWidth(1, 150);
    m_table->setColumnWidth(2, 120);
    m_table->setStyleSheet(QStringLiteral(
        "QTableView { border:1px solid #cdd8e6; gridline-color:#e3e9f2; background:white; }"
        "QHeaderView::section { background:#eef3fa; padding:6px; border:none; border-right:1px solid #dde5ef; }"
        "QTableView::item:selected { background:#dbe8ff; color:#17243a; }"));

    m_status = new QLabel(this);
    m_status->setObjectName(QStringLiteral("labelHistoryStatus"));
    m_status->setStyleSheet(QStringLiteral("color:#5c6b7f;"));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->addWidget(title);
    layout->addSpacing(12);
    layout->addLayout(toolbar);
    layout->addSpacing(8);
    layout->addWidget(m_table, 1);
    layout->addWidget(m_status);

    connect(btnSearch, &QPushButton::clicked, this, &HistoryWidget::applyFilter);
    connect(btnReset, &QPushButton::clicked, this, &HistoryWidget::resetFilter);
    connect(m_editSearch, &QLineEdit::returnPressed, this, &HistoryWidget::applyFilter);

    updateStatus();
}

void HistoryWidget::refresh()
{
    m_editSearch->clear();
    m_model->refresh();
    updateStatus();
}

void HistoryWidget::applyFilter()
{
    m_model->refresh(m_editSearch->text());
    updateStatus();
}

void HistoryWidget::resetFilter()
{
    refresh();
}

void HistoryWidget::updateStatus()
{
    if (m_editSearch->text().trimmed().isEmpty()) {
        m_status->setStyleSheet(QStringLiteral("color:#5c6b7f;"));
        m_status->setText(QStringLiteral("共有 %1 条操作记录").arg(m_model->rowCount()));
    } else if (m_model->rowCount() == 0) {
        m_status->setStyleSheet(QStringLiteral("color:#c0392b;"));
        m_status->setText(QStringLiteral("未找到符合条件的操作记录。"));
    } else {
        m_status->setStyleSheet(QStringLiteral("color:#1e7e34;"));
        m_status->setText(QStringLiteral("查询到 %1 条操作记录").arg(m_model->rowCount()));
    }
}
