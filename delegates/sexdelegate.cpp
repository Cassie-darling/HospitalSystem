#include "sexdelegate.h"

#include <QApplication>
#include <QComboBox>
#include <QPainter>

SexDelegate::SexDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

QWidget *SexDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                                   const QModelIndex &index) const
{
    if (index.column() != 3)
        return QStyledItemDelegate::createEditor(parent, option, index);

    auto *combo = new QComboBox(parent);
    combo->addItem(QStringLiteral("男"), 1);
    combo->addItem(QStringLiteral("女"), 0);
    return combo;
}

void SexDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    if (index.column() != 3) {
        QStyledItemDelegate::setEditorData(editor, index);
        return;
    }
    auto *combo = qobject_cast<QComboBox *>(editor);
    if (!combo)
        return;
    const int value = index.data(Qt::EditRole).toInt();
    combo->setCurrentIndex(combo->findData(value));
}

void SexDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                               const QModelIndex &index) const
{
    if (index.column() != 3) {
        QStyledItemDelegate::setModelData(editor, model, index);
        return;
    }
    auto *combo = qobject_cast<QComboBox *>(editor);
    if (!combo)
        return;
    model->setData(index, combo->currentData(), Qt::EditRole);
}

void SexDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                        const QModelIndex &index) const
{
    if (index.column() != 3) {
        QStyledItemDelegate::paint(painter, option, index);
        return;
    }

    QStyleOptionViewItem opt = option;
    initStyleOption(&opt, index);
    const int value = index.data(Qt::DisplayRole).toInt();
    opt.text = (value == 1) ? QStringLiteral("男") : QStringLiteral("女");

    const QWidget *widget = opt.widget;
    QStyle *style = widget ? widget->style() : QApplication::style();
    style->drawControl(QStyle::CE_ItemViewItem, &opt, painter, widget);
}
