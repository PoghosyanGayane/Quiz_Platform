#include "homewindow.h"
#include "createquizwindow.h"
#include "common.h"
#include "quizlistwindow.h"

HomeWindow::HomeWindow(const QString& userLogin, QWidget *parent)
    : userLogin(userLogin), QWidget(parent)
{
    // Window Setup
    setWindowTitle("Quiz App — Home");
    resize(Common::DEFAULT_WIDTH, Common::DEFAULT_HEIGHT);
    setStyleSheet(Common::WINDOW_STYLE);


    //Widget Creation
    QLabel *welcomeLabel = new QLabel("Welcome to the Quiz Platform!");
    welcomeLabel->setStyleSheet(Common::TEXT_STYLE);

    QPushButton *selectQuiz = new QPushButton("Select Quiz");
    selectQuiz->setStyleSheet(Common::BUTTON_STYLE);

    QPushButton *createQuizBtn = new QPushButton("Create Quiz");
    createQuizBtn->setStyleSheet(Common::BUTTON_STYLE);

    QPushButton *logoutBtn = new QPushButton("Logout");
    logoutBtn->setStyleSheet(Common::BUTTON_STYLE);


    //Layout Placement
    auto *layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);

    layout->addWidget(welcomeLabel);
    layout->addWidget(selectQuiz);
    layout->addWidget(createQuizBtn);
    layout->addWidget(logoutBtn);


    //Signal-Slot Connections
    connect(createQuizBtn, &QPushButton::clicked, this, &HomeWindow::openCreateQuiz);
    connect(logoutBtn, &QPushButton::clicked, this, &HomeWindow::openSignup);
    connect(selectQuiz, &QPushButton::clicked, this, &HomeWindow::openQuizList);

}

void HomeWindow::openQuizList(){
    QuizListWindow *qlw = new QuizListWindow(userLogin);
    qlw->show();
}

void HomeWindow::openSignup(){
    close();
}

void HomeWindow::openCreateQuiz(){
    CreateQuizWindow *cqw = new CreateQuizWindow(userLogin);
    cqw->show();
}
