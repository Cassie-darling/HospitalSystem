#ifndef HISTORYWIDGET_H
#define HISTORYWIDGET_H

#include <QWidget>

class QLineEdit;
class QLabel;
class QTableView;
class HistoryModel;

class HistoryWidget : public QWidget
{
    Q_OBJECT
public:
    explicit HistoryWidget(QWidget *parent = nullptr);

    void refresh();

public slots:
    void applyFilter();
    void resetFilter();

private:
    void updateStatus();

    HistoryModel *m_model = nullptr;
    QTableView *m_table = nullptr;
    QLineEdit *m_editSearch = nullptr;
    QLabel *m_status = nullptr;
};

#endif // HISTORYWIDGET_H
