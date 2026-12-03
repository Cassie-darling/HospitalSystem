#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>

class QLineEdit;

class LoginWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LoginWidget(QWidget *parent = nullptr);

public slots:
    void attemptLogin();
    void openRegister();

signals:
    void loginSucceeded(const QString &userId, const QString &fullName, const QString &username);

private:
    QLineEdit *m_editUsername = nullptr;
    QLineEdit *m_editPassword = nullptr;
};

#endif // LOGINWIDGET_H
