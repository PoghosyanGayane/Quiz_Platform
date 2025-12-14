#include "firstwindow.h"
#include "loginwindow.h"
#include "signupwindow.h"

#include "common.h"

#include <QPushButton>
#include <QVBoxLayout>

FirstWindow::FirstWindow(QWidget *parent)
    : QWidget(parent)
{
    // Window Setup
    setWindowTitle("Quiz App — Welcome");
    resize(Common::DEFAULT_WIDTH, Common::DEFAULT_HEIGHT);
    setStyleSheet(Common::WINDOW_STYLE);


    // Widget Creation
    QPushButton *loginBtn = new QPushButton("Login");
    loginBtn->setStyleSheet(Common::BUTTON_STYLE);
    loginBtn->setFixedHeight(60);
    loginBtn->setFixedWidth(300);

    QPushButton *signupBtn = new QPushButton("Sign Up");
    signupBtn->setStyleSheet(Common::BUTTON_STYLE);
    signupBtn->setFixedHeight(60);
    loginBtn->setFixedWidth(300);


    // Layout Placement
    QVBoxLayout *layout = new QVBoxLayout();
    layout->addStretch();
    layout->addWidget(loginBtn);
    layout->addSpacing(20);
    layout->addWidget(signupBtn);
    layout->addStretch();

    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    mainLayout->addStretch();
    mainLayout->addLayout(layout);
    mainLayout->addStretch();


    // Connections
    connect(loginBtn, &QPushButton::clicked, this, &FirstWindow::openLogin);
    connect(signupBtn, &QPushButton::clicked, this, &FirstWindow::openSignup);
}


void FirstWindow::openLogin()
{
    LoginWindow *l = new LoginWindow();
    l->show();
}

void FirstWindow::openSignup()
{
    SignupWindow *s = new SignupWindow();
    s->show();
}
