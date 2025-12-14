#include "loginwindow.h"
#include "homewindow.h"
#include "common.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QVariant>
#include <QMessageBox>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>

LoginWindow::LoginWindow(QWidget *parent)
    : QWidget(parent)
{
    // Window Setup
    setWindowTitle("Quiz App — Login");
    resize(Common::DEFAULT_WIDTH, Common::DEFAULT_HEIGHT);
    setStyleSheet(Common::WINDOW_STYLE);


    //Widget Creation
    QLabel* loginLbl = new QLabel("Please enter your userlogin");
    loginLbl->setStyleSheet("background: transparent;");
    loginLbl->setFixedHeight(20);

    loginEdit = new QLineEdit();
    loginEdit->setMinimumHeight(40);

    QLabel* passLbl = new QLabel("Please enter your password");
    passLbl->setStyleSheet("background: transparent;");
    passLbl->setFixedHeight(20);

    passEdit = new QLineEdit();
    passEdit->setMinimumHeight(40);
    passEdit->setEchoMode(QLineEdit::Password);

    QPushButton *loginBtn = new QPushButton("Login");
    loginBtn->setStyleSheet(Common::BUTTON_STYLE);

    warning = new QLabel("Wrong login or password");
    warning->setStyleSheet("color: red; background: transparent;");
    warning->setAlignment(Qt::AlignCenter);
    warning->setFixedHeight(20);
    warning->hide();


    // Layout Placement
    QVBoxLayout *layout = new QVBoxLayout;
    layout->addStretch();
    layout->addWidget(loginLbl);
    layout->addWidget(loginEdit);
    layout->addWidget(passLbl);
    layout->addWidget(passEdit);
    layout->addWidget(warning);
    layout->addWidget(loginBtn);
    layout->addStretch();

    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    mainLayout->addStretch();
    mainLayout->addLayout(layout);
    mainLayout->addStretch();

    // Connections
    connect(loginBtn, &QPushButton::clicked, this, &LoginWindow::tryLogin);
}

bool LoginWindow::checkCredentials(const QString &login, const QString &pass)
{
    QSqlQuery q;
    q.prepare("SELECT * FROM users WHERE UserLogin = :u AND Passcode = :p");
    q.bindValue(":u", login);
    q.bindValue(":p", pass);

    q.exec();
    return q.next();
}

void LoginWindow::tryLogin()
{
    QString userLogin = loginEdit->text();
    QString userPass = passEdit->text();
    if (checkCredentials(userLogin, userPass)) {
        QMessageBox::information(this, "Success", "Login successful!");
        close();
        HomeWindow *home = new HomeWindow(userLogin);
        home->show();

    } else {
        warning->show();
    }
}
