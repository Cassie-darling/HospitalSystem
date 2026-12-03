#ifndef REGISTERDIALOG_H
#define REGISTERDIALOG_H

#include <QDialog>

class QLineEdit;

class RegisterDialog : public QDialog
{
    Q_OBJECT
public:
    explicit RegisterDialog(QWidget *parent = nullptr);

private slots:
    void save();

private:
    QLineEdit *m_editFullName = nullptr;
    QLineEdit *m_editUsername = nullptr;
    QLineEdit *m_editPassword = nullptr;
    QLineEdit *m_editConfirm = nullptr;
};

#endif // REGISTERDIALOG_H
