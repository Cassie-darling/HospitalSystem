#ifndef HISTORYMODEL_H
#define HISTORYMODEL_H

#include <QSqlQueryModel>

// 操作记录模型：使用 QSqlQueryModel 完成通用查询（多表连接）
class HistoryModel : public QSqlQueryModel
{
    Q_OBJECT
public:
    explicit HistoryModel(QObject *parent = nullptr);

    void refresh(const QString &keyword = QString());
};

#endif // HISTORYMODEL_H
