#ifndef QUIZWINDOW_H
#define QUIZWINDOW_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QRadioButton>
#include <QCheckBox>
#include <QLineEdit>
#include <QButtonGroup>
#include <QList>

struct Question {
    int id;
    QString text;
    QString type;  // "MC" = multiple choice, "SA" = short answer, "CB" = checkbox
    QList<QString> options;
    QList<int> correct; // index(es) of correct answers for
};

class QuizWindow : public QWidget
{
    Q_OBJECT
public:
    explicit QuizWindow(int quizId, QString userLogin, QWidget *parent = nullptr);

private:
    QString getQuizName();

    int quizID;
    QString userLogin;

    QList<Question> questions;
    int currentIndex;

    QLabel *questionLabel;
    QVBoxLayout *mainLayout;
    QVBoxLayout *questionsLayout;
    QPushButton *finishBtn;
    QPushButton *closeBtn;

    QList<QWidget*> currentOptionWidgets;
    QButtonGroup *radioGroup;

    QMap<int, QString> answers;
    QMap<int, QString> userAnswers;

    QVector<QVBoxLayout*> questionBlocks;

    void loadQuestions();
    void showCurrentQuestion();
    void clearOptions();

private slots:
    void onFinishClicked();
    void onCloseClicked();

};

#endif
