#include "signupwindow.h"
#include "common.h"

#include <QSqlQuery>
#include <QMessageBox>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>


SignupWindow::SignupWindow(QWidget *parent)
    : QWidget(parent)
{

    // Window Setup
    setWindowTitle("Quiz App — Sign Up");
    resize(Common::DEFAULT_WIDTH, Common::DEFAULT_HEIGHT);
    setStyleSheet(Common::WINDOW_STYLE);

    //Widget Creation
    loginEdit = new QLineEdit();
    loginEdit->setPlaceholderText("Enter your login");
    loginEdit->setMinimumHeight(40);

    nameEdit = new QLineEdit();
    nameEdit->setPlaceholderText("Enter your full name");
    nameEdit->setMinimumHeight(40);
    nameEdit->hide();

    passEdit = new QLineEdit();
    passEdit->setPlaceholderText("Enter your password");
    passEdit->setEchoMode(QLineEdit::Password);
    passEdit->setMinimumHeight(40);
    passEdit->hide();

    QPushButton *nextBtn = new QPushButton("Next Step");
    nextBtn->setStyleSheet(Common::BUTTON_STYLE);

    QPushButton *signupBtn = new QPushButton("Create Account");
    signupBtn->setStyleSheet(Common::BUTTON_STYLE);
    signupBtn->hide();

    QLabel *warning = new QLabel("Account with this login already exists");
    warning->setStyleSheet("color: red;");
    warning->setAlignment(Qt::AlignCenter);
    warning->hide();


    // Layout Placement
    QVBoxLayout *layout = new QVBoxLayout();
    layout->setAlignment(Qt::AlignCenter);

    layout->addStretch();
    layout->addWidget(loginEdit);
    layout->addWidget(nextBtn);
    layout->addWidget(nameEdit);
    layout->addWidget(passEdit);
    layout->addWidget(signupBtn);
    layout->addWidget(warning);
    layout->addStretch();


    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    mainLayout->addStretch();
    mainLayout->addLayout(layout);
    mainLayout->addStretch();


    // Connections
    connect(nextBtn, &QPushButton::clicked, this, [=]() {
        if (isValidUserLogin()) {
            warning->hide();
            nameEdit->show();
            passEdit->show();
            signupBtn->show();
            nextBtn->hide();
            loginEdit->setEnabled(false);

        } else {
            warning->show();
        }
    });

    connect(signupBtn, &QPushButton::clicked,
            this, &SignupWindow::createAccount);
}

bool SignupWindow::isValidUserLogin()
{
    QString login = loginEdit->text();
    if (login.isEmpty()) {
        QMessageBox::warning(this, "Error", "Fields cannot be empty");
        return false;
    }

    QSqlQuery q;
    q.prepare("SELECT UserLogin FROM users WHERE UserLogin = :u");
    q.bindValue(":u", login);
    q.exec();

    return !q.next(); // returns false if a record exists
}


void SignupWindow::createAccount()
{
    QString login = loginEdit->text();
    QString pass = passEdit->text();
    QString name = nameEdit->text();


    if (login.isEmpty() || name.isEmpty()) {
        QMessageBox::warning(this, "Error", "Fields cannot be empty");
        return;
    }

    QSqlQuery q;
    q.prepare("INSERT INTO users (UserLogin, UserName, Passcode) VALUES (:u, :n, :p)");
    q.bindValue(":u", login);
    q.bindValue(":n", name);
    q.bindValue(":p", pass);


    if (q.exec()) {
        QMessageBox::information(this, "Success", "Account created!");
        close();
    } else { // from my code logic these part should never work
        QMessageBox::warning(this, "Error", "User already exists!");
    }
}
