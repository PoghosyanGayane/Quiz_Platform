#ifndef QUIZLISTWINDOW_H
#define QUIZLISTWINDOW_H

#include <QWidget>
#include <QListWidget>
#include <QLabel>
#include <QPushButton>

class QuizItemWidget : public QWidget
{
    Q_OBJECT
public:
    explicit QuizItemWidget(const QString &quizName, int quizId, QWidget *parent = nullptr);

signals:
    void startQuiz(int quizId);

private:
    int quizID;
    QLabel *nameLabel;
    QPushButton *startButton;
};

class QuizListWindow : public QWidget
{
    Q_OBJECT

public:
    explicit QuizListWindow(const QString &owner, QWidget *parent = nullptr);

private slots:
    void onStartQuiz(int id);

private:
    QListWidget *list;

    QString userLogin;
    void loadQuizzes();
};

#endif // QUIZLISTWINDOW_H
