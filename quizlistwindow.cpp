#include "quizlistwindow.h"
#include "quizwindow.h"
#include "common.h"

#include <QtSql>
#include <QVBoxLayout>
#include <QMessageBox>

QuizItemWidget::QuizItemWidget(const QString &quizName, int quizId, QWidget *parent)
    : QWidget(parent)
    , quizID(quizId)
{
    nameLabel = new QLabel(quizName);
    nameLabel->setStyleSheet(Common::TEXT_STYLE);
    startButton = new QPushButton("Start");
    startButton->setStyleSheet(Common::SMALL_BUTTON_STYLE);

    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->addStretch();
    layout->addWidget(nameLabel);
    layout->addStretch();
    layout->addWidget(startButton);
    layout->addStretch();

    connect(startButton, &QPushButton::clicked, this, [this]() {
        emit startQuiz(quizID);
    });
}

QuizListWindow::QuizListWindow(const QString& owner, QWidget *parent)
    : QWidget(parent)
    , userLogin(owner)
{
    // Window Setup
    setWindowTitle("Quiz App — Select Quiz");
    resize(Common::DEFAULT_WIDTH, Common::DEFAULT_HEIGHT);
    setStyleSheet(Common::WINDOW_STYLE);

    list = new QListWidget(this);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(list);

    loadQuizzes();
}

void QuizListWindow::loadQuizzes()
{
    QSqlQuery q("SELECT quizID, quizName FROM Quizzes");

    while (q.next()) {
        int id = q.value("quizID").toInt();
        QString name = q.value("quizName").toString();

        QListWidgetItem *item = new QListWidgetItem(list);
        item->setSizeHint(QSize(300, 60));
        list->setResizeMode(QListView::Adjust);
        list->setUniformItemSizes(false);

        QuizItemWidget *widget = new QuizItemWidget(name, id);

        connect(widget, &QuizItemWidget::startQuiz, this, &QuizListWindow::onStartQuiz);

        list->setItemWidget(item, widget);
    }
}

void QuizListWindow::onStartQuiz(int id)
{
    QSqlQuery q;
    q.prepare(
        "DELETE FROM CompletedQuestions "
        "WHERE quizID = :quizID AND UserLogin = :login"
        );
    q.bindValue(":quizID", id);
    q.bindValue(":login", userLogin);

    if (!q.exec()) {
        qDebug() << "Failed to clear completed questions:"
                 << q.lastError().text();
    }

    QuizWindow *qw = new QuizWindow(id, userLogin);
    qw->show();
}
