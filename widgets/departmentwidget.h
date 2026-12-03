#ifndef DEPARTMENTWIDGET_H
#define DEPARTMENTWIDGET_H

#include <QWidget>

class QLabel;
class QTableView;
class DepartmentModel;

class DepartmentWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DepartmentWidget(QWidget *parent = nullptr);

    void setCurrentUser(const QString &userId);
    void refresh();

public slots:
    void addDepartment();
    void editDepartment();
    void deleteDepartment();

private:
    QString selectedDepartmentId() const;

    DepartmentModel *m_model = nullptr;
    QTableView *m_table = nullptr;
    QLabel *m_status = nullptr;
    QString m_userId;
};

#endif // DEPARTMENTWIDGET_H
