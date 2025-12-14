#ifndef SIGNUPWINDOW_H
#define SIGNUPWINDOW_H

#include <QWidget>

class QLineEdit;

class SignupWindow : public QWidget
{
    Q_OBJECT

public:
    SignupWindow(QWidget *parent = nullptr);

private:
    bool isValidUserLogin();

private slots:
    void createAccount();

private:
    QLineEdit *loginEdit;
    QLineEdit *nameEdit;
    QLineEdit *passEdit;
};

#endif // SIGNUPWINDOW_H
