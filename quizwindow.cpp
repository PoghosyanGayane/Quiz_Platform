#include "quizwindow.h"
#include "common.h"

#include <QtSql>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QDebug>

QString QuizWindow::getQuizName()
{
    QSqlQuery q;
    q.prepare("SELECT quizName FROM Quizzes WHERE quizID = :id");
    q.bindValue(":id", quizID);

    if (!q.exec()) {
        qDebug() << "Query failed:" << q.lastError().text();
        return QString();
    }

    if (q.next()) {
        return q.value("quizName").toString();
    }

    return QString();
}

QuizWindow::QuizWindow(int quizId, QString userLogin, QWidget *parent)
    : QWidget(parent)
    , quizID(quizId)
    , userLogin(userLogin)
{
    // Window Setup
    setWindowTitle("Quiz App — Complete Quiz");
    resize(Common::DEFAULT_WIDTH, Common::DEFAULT_HEIGHT);
    setStyleSheet(Common::WINDOW_STYLE);

    // Widget Creation
    QLabel *welcomeLbl = new QLabel("Start quiz " + getQuizName());
    welcomeLbl->setStyleSheet(Common::TEXT_STYLE);

    finishBtn = new QPushButton("Finish", this);
    finishBtn->setStyleSheet(Common::BUTTON_STYLE);
    closeBtn = new QPushButton("Close", this);
    closeBtn->setStyleSheet(Common::BUTTON_STYLE);

    mainLayout = new QVBoxLayout(this);
    questionsLayout = new QVBoxLayout();

    // Layout Setup
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    questionsLayout->setSpacing(25);

    mainLayout->addWidget(welcomeLbl);
    mainLayout->addWidget(finishBtn, 0, Qt::AlignCenter);
    mainLayout->addLayout(questionsLayout);
    mainLayout->addWidget(finishBtn, 0, Qt::AlignCenter);
    mainLayout->addWidget(closeBtn, 0, Qt::AlignCenter);

    // Connections
    connect(finishBtn, &QPushButton::clicked, this, &QuizWindow::onFinishClicked);
    connect(closeBtn, &QPushButton::clicked, this, &QuizWindow::onCloseClicked);

    // Functionality
    loadQuestions();
}

void QuizWindow::loadQuestions()
{
    QSqlQuery q;
    q.prepare("SELECT * FROM Questions WHERE quizID = :id ORDER BY questionID");
    q.bindValue(":id", quizID);

    if (!q.exec()) {
        qDebug() << "Failed to load questions:" << q.lastError().text();
        return;
    }

    int id = -1;

    while (q.next()) {
        id++;
        Question ques;
        ques.id = q.value("questionID").toInt();
        ques.text = q.value("questionText").toString();
        ques.type = q.value("questionType").toString();

        QVBoxLayout *questionLayout = new QVBoxLayout();
        questionLayout->setSpacing(10);
        questionLayout->setContentsMargins(10, 10, 10, 10);

        // Parse question text
        QStringList parts = ques.text.split("---", Qt::SkipEmptyParts);
        if (parts.isEmpty()) continue;

        QLabel *QuestionText = new QLabel(parts[0]);
        QuestionText->setWordWrap(true);
        QuestionText->setStyleSheet(Common::TEXT_STYLE_G4);
        questionLayout->addWidget(QuestionText);

        // Option widgets
        if (ques.type == "MC") {

            QButtonGroup *optionsGroup = new QButtonGroup(this);
            optionsGroup->setExclusive(true);        // normal radio behavior

            for (int i = 1; i < parts.size(); ++i) {
                QRadioButton *rb = new QRadioButton(parts[i]);
                // rb->setStyleSheet("background: transparent;");
                questionLayout->addWidget(rb);
                optionsGroup->addButton(rb);

                connect(rb, &QRadioButton::toggled, this,
                        [this, rb, id, i](bool checked) {
                            if (checked) {
                                userAnswers[id] = QString::number(i - 1);
                                qDebug() << "MC Answer:" << id << "=" << userAnswers[id];
                            }
                        });
            }
        }

        else if (ques.type == "CB") {

            QButtonGroup *optionsGroup = new QButtonGroup(this);
            optionsGroup->setExclusive(false);       // multiple checkboxes allowed

            for (int i = 1; i < parts.size(); ++i) {
                QCheckBox *cb = new QCheckBox(parts[i]);
                questionLayout->addWidget(cb);
                optionsGroup->addButton(cb);

                answers[id] = "";
                connect(cb, &QRadioButton::toggled, this,
                        [this, cb, id, i](bool checked) {
                            if (checked) {
                                userAnswers[id] += QString::number(i - 1)+",";
                                qDebug() << "CB Answer:" << id << "=" << userAnswers[id];
                            }
                        });
            }

        }

        else if (ques.type == "SA") {

            QLineEdit *answerEdt = new QLineEdit();
            answerEdt->setPlaceholderText("Type your answer...");
            questionLayout->addWidget(answerEdt);
            connect(answerEdt, &QLineEdit::textChanged, this,
                    [this, id](const QString &text) {
                        userAnswers[id] = text.trimmed();
                        qDebug() << "SA Answer:" << id << "=" << userAnswers[id];
                    });
        }

        answers[id] = q.value("Answer").toString();

        questionsLayout->addLayout(questionLayout);
        questionsLayout->addSpacing(20);
        questionBlocks.append(questionLayout);
    }
}

void QuizWindow::onFinishClicked()
{
    for (int i = 0; i < questionBlocks.size(); ++i){
        QLayout *qLayout = questionBlocks[i];
        QWidget *w = qLayout->itemAt(0)->widget();;
        QString color;

        if (answers[i].contains(",")) {
            QStringList ua = userAnswers[i].split(",", Qt::SkipEmptyParts);
            QStringList ca = answers[i].split(",", Qt::SkipEmptyParts);
            ua.sort(); ca.sort();
            color = (ua == ca) ? "#b6fcb6" : "#fcb6b6";
        } else {
            color = (userAnswers[i] == answers[i]) ? "#b6fcb6" : "#fcb6b6";
        }

        w->setStyleSheet(QString("background-color: %1; border-radius: 5px;").arg(color));

        for (int j = 1; j < qLayout->count(); ++j) {
            QWidget *w = qLayout->itemAt(j)->widget();
            if (!w) continue;

            // Multiple Choice (RadioButton)
            if (auto *rb = qobject_cast<QRadioButton*>(w)) {
                if (answers[i].toInt() == j - 1) {
                    rb->setStyleSheet("background-color: #a6d8a6");
                }
            }

            if (auto *cb = qobject_cast<QCheckBox*>(w)) {
                QStringList correctIndexes = answers[i].split(",", Qt::SkipEmptyParts);
                if (correctIndexes.contains(QString::number(j - 1))) {
                    cb->setStyleSheet("background-color: #a6d8a6");
                }
            }

            if (auto *le = qobject_cast<QLineEdit*>(w)) {
                if (userAnswers[i] == answers[i]) {
                    le->setStyleSheet("background-color: #b6fcb6");
                } else {
                    le->setStyleSheet("background-color: #fcb6b6");
                }
            }

            if (qobject_cast<QLineEdit*>(w) || qobject_cast<QRadioButton*>(w) || qobject_cast<QCheckBox*>(w)) {
                w->setDisabled(true);
            }
        }

    }

    QMessageBox::information(this, "Quiz Finished", " Your anwers have been saved. \n You may now see your mistakes, but you can not resubmit it.");
    finishBtn->setDisabled(true);

    // inserting into database
    QSqlQuery insert;
    insert.prepare("INSERT INTO CompletedQuestions (QuizID, QuestionID, UserLogin, UserAnswer) VALUES (:q, :id, :l, :a)");

    for (auto it = answers.begin(); it != answers.end(); ++it) {
        insert.bindValue(":q", quizID);
        insert.bindValue(":id", it.key() + 1);
        insert.bindValue(":l", userLogin);
        insert.bindValue(":a", it.value());
        insert.exec();
    }
}

void QuizWindow::onCloseClicked(){
    close();
}
