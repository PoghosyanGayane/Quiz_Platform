#include "createquizwindow.h"
#include "common.h"

#include <QtSql>
#include <QMessageBox>
#include <QDebug>

#include <QWidget>
#include <QList>
#include <QString>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QCheckBox>
#include <QButtonGroup>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QComboBox>

CreateQuizWindow::CreateQuizWindow(const QString &owner, QWidget *parent)
    : QWidget(parent), quizOwner(owner)
{
    setupWindow();
    createWidgets();
    createQuestionArea();
    setupLayouts();
    connectSignals();
}

void CreateQuizWindow::setupWindow() {
    setWindowTitle("Quiz App — Create a Quiz");
    resize(Common::DEFAULT_WIDTH, Common::DEFAULT_HEIGHT);
    setStyleSheet(Common::WINDOW_STYLE);
}

void CreateQuizWindow::createWidgets() {
    titleLbl = new QLabel("Quiz Title:");
    titleEdt = new QLineEdit();

    categoryLbl = new QLabel("Category:");
    categoryEdt = new QLineEdit();

    nextBtn = new QPushButton("Save and Next");
    nextBtn->setStyleSheet(Common::BUTTON_STYLE);

    editBtn = new QPushButton("Edit Title");
    editBtn->setStyleSheet(Common::BUTTON_STYLE);
    editBtn->setDisabled(true);

    mainLayout = new QHBoxLayout();
    center = new QVBoxLayout();
    optionsLayout = new QVBoxLayout();
    setLayout(mainLayout);

    currQuestionType = "MC";

    optionsGroup = new QButtonGroup();
}

void CreateQuizWindow::createQuestionArea() {
    questionArea = new QWidget();
    qLayout = new QVBoxLayout(questionArea);

    comboBox = new QComboBox();
    comboBox->addItem("Multiple Choice");
    comboBox->addItem("Short Answer");
    comboBox->addItem("Checkbox");

    questionLbl = new QLabel("Question:");
    questionText = new QLineEdit();

    addOptionBtn = new QPushButton("Add Option");
    addOptionBtn->setStyleSheet(Common::BUTTON_STYLE);

    nextQuestionBtn = new QPushButton("Next Question");
    nextQuestionBtn->setStyleSheet(Common::BUTTON_STYLE);

    saveQuizBtn = new QPushButton("Save Quiz");
    saveQuizBtn->setStyleSheet(Common::BUTTON_STYLE);

    qLayout->addWidget(comboBox);
    qLayout->addWidget(questionLbl);
    qLayout->addWidget(questionText);
    qLayout->addLayout(optionsLayout);
    qLayout->addWidget(addOptionBtn);

    qButtonsLayout = new QHBoxLayout();
    qButtonsLayout->addWidget(nextQuestionBtn);
    qButtonsLayout->addWidget(saveQuizBtn);
    qLayout->addLayout(qButtonsLayout);

    questionArea->hide();
}

void CreateQuizWindow::setupLayouts() {
    mainLayout->addStretch();
    mainLayout->addLayout(center);
    mainLayout->addStretch();

    center->addStretch();
    center->addWidget(titleLbl);
    center->addWidget(titleEdt);
    center->addWidget(categoryLbl);
    center->addWidget(categoryEdt);

    topBtns = new QHBoxLayout();
    topBtns->addWidget(editBtn);
    topBtns->addWidget(nextBtn);
    center->addLayout(topBtns);

    center->addWidget(questionArea);
    center->addStretch();
}

void CreateQuizWindow::connectSignals() {
    connect(nextBtn, &QPushButton::clicked, this, &CreateQuizWindow::onNextBtnClicked);
    connect(comboBox, &QComboBox::currentTextChanged, this, &CreateQuizWindow::detectQuestionType);
    connect(addOptionBtn, &QPushButton::clicked, this, &CreateQuizWindow::addOption);
    connect(nextQuestionBtn, &QPushButton::clicked, this, &CreateQuizWindow::nextQuestion);
    connect(saveQuizBtn, &QPushButton::clicked, this, &CreateQuizWindow::saveQuiz);
}

void CreateQuizWindow::onNextBtnClicked()
{
    quizTitle = titleEdt->text();
    quizCategory = categoryEdt->text();

    titleEdt->setReadOnly(true);
    categoryEdt->setReadOnly(true);

    nextBtn->setDisabled(true);
    editBtn->setEnabled(true);

    questionArea->show();
}

void CreateQuizWindow::detectQuestionType(const QString &newType)
{
    if (newType == "Multiple Choice") {
        currQuestionType = "MC";
        clearOptions();
        qDebug() << currQuestionType;
        //optionsLayout->show();
        addOptionBtn->show();
        optionsGroup->setExclusive(true);

    } else if (newType == "Short Answer") {
        currQuestionType = "SA";
        clearOptions();
        qDebug() << currQuestionType;
        // optionsLayout->hide();
        addOptionBtn->hide();
        addOption();
    } else if (newType == "Checkbox") {
        currQuestionType = "CB";
        qDebug() << currQuestionType;
        clearOptions();

        //optionsLayout->show();
        addOptionBtn->show();
        optionsGroup->setExclusive(false);
    }
}

void CreateQuizWindow::addOption() {
    QLineEdit *opt = new QLineEdit(this);
    opt->setPlaceholderText("Option " + QString::number(optionEdits.size() + 1));
    optionEdits.append(opt);

    if (currQuestionType == "MC") {
        QRadioButton *rb = new QRadioButton(this);
        optionsGroup->addButton(rb);

        QHBoxLayout *l = new QHBoxLayout();
        l->addWidget(rb);
        l->addWidget(opt);

        optionsLayout->addLayout(l);
    }
    else if (currQuestionType == "CB") {
        QCheckBox *cb = new QCheckBox(this);
        optionsGroup->addButton(cb);

        QHBoxLayout *l = new QHBoxLayout();
        l->addWidget(cb);
        l->addWidget(opt);

        optionsLayout->addLayout(l);
    }
    else if ( currQuestionType == "SA") {
        opt->setPlaceholderText("Short Answer");
        optionsLayout->addWidget(opt);
    }
}

void CreateQuizWindow::nextQuestion() {
    questionsTypes.append(currQuestionType);

    QString currQuestionText = questionText->text();
    QString currAnswer = "";

    if (currQuestionType == "SA"){
        for (QLineEdit *edit : optionEdits) {
            QString text = edit->text();
            currAnswer.append(text);
        }
    }
    else{
        for (QLineEdit *edit : optionEdits) {
            QString text = edit->text();
            currQuestionText.append(" ---- ").append(text);

        }

        QList<QAbstractButton*> buttons = optionsGroup->buttons();
        for (int i = 0; i < buttons.size(); ++i) {
            QAbstractButton* button = buttons[i];
            if (button->isChecked()){
                currAnswer.append(QString::number(i) + ",");
            }
        }

        for (QAbstractButton* btn : buttons) {
            optionsGroup->removeButton(btn); // remove from the group
            delete btn;                       // delete the widget if you want
        }

    }
    // qDebug() << currQuestionText << " ........... " << currAnswer;

    questionsTexts.append(currQuestionText);
    questionsAnswers.append(currAnswer);

    for (QLineEdit *edit : optionEdits) {
        delete edit;
    }
    optionEdits.clear();
    questionText->clear();
}

void CreateQuizWindow::clearOptions() {
    QList<QAbstractButton*> buttons = optionsGroup->buttons();

    for (QAbstractButton* btn : buttons) {
        optionsGroup->removeButton(btn); // remove from the group
        delete btn;                       // delete the widget if you want
    }
    for (QLineEdit *edit : optionEdits) {
        delete edit;
    }
    optionEdits.clear();
}

void CreateQuizWindow::saveQuiz() {
    if (questionsTexts.isEmpty()) {
        QMessageBox::warning(this, "No questions",
                             "Add at least one question before saving.");
        return;
    }

    QSqlQuery q;
    q.prepare("INSERT INTO Quizzes (quizName, madeby, category) "
              "VALUES (:n, :m, :c)");
    q.bindValue(":n", quizTitle);
    q.bindValue(":m", quizOwner);
    q.bindValue(":c", quizCategory);

    if (!q.exec()) {
        qDebug() << "Insert failed:" << q.lastError();
        return;
    }

    int quizID = -1;
    QSqlQuery queryID;
    queryID.exec("SELECT quizID, quizName FROM Quizzes");

    int manualRowCount = 0;
    while (queryID.next()) {
        manualRowCount++;
    }
    quizID = manualRowCount;

    QSqlQuery q2;
    for (int i = 0; i < questionsTexts.size(); i++) {
        q2.prepare("INSERT INTO Questions "
                   "(quizID, questionID, questionType, questionText, Answer) "
                   "VALUES (:q, :q2, :t, :txt, :a)");
        q2.bindValue(":q", quizID);
        q2.bindValue(":q2", i+1);
        q2.bindValue(":t", questionsTypes[i]);
        q2.bindValue(":txt", questionsTexts[i]);
        q2.bindValue(":a", questionsAnswers[i]);

        if (!q2.exec()) {
            qDebug() << quizID << "this is quiz ID" ;
            qDebug() << "Question insert failed:" << q2.lastError();
            return;
        }
    }

    QMessageBox::information(this, "Saved", "Quiz saved successfully!");
    close();
}
