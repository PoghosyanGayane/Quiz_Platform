#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QWidget>
#include <QLabel>


class QLineEdit;
//class QLabel;


class LoginWindow : public QWidget
{
    Q_OBJECT

public:
    LoginWindow(QWidget *parent = nullptr);

private slots:
    void tryLogin();

private:
    QLineEdit *loginEdit;
    QLineEdit *passEdit;
    QLabel *warning;
    bool checkCredentials(const QString &login, const QString &pass);
};

#endif // LOGINWINDOW_H
