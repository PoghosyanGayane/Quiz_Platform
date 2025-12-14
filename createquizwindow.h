#ifndef CREATEQUIZWINDOW_H
#define CREATEQUIZWINDOW_H

#include <QWidget>
#include <QList>

class QString;
class QLineEdit;
class QPushButton;
class QRadioButton;
class QCheckBox;
class QButtonGroup;
class QVBoxLayout;
class QHBoxLayout;
class QLabel;
class QGroupBox;
class QComboBox;

class CreateQuizWindow : public QWidget
{
    Q_OBJECT
public:
    explicit CreateQuizWindow(const QString &owner, QWidget *parent = nullptr);

private slots:
    void addOption();
    void nextQuestion();
    void saveQuiz();
    void onNextBtnClicked();
    void detectQuestionType(const QString &newType);


private:
    void setupWindow();
    void createWidgets();
    void createQuestionArea();
    void setupLayouts();
    void connectSignals();

    //void clearLayout(QLayout* layout);
    void clearOptions();

    QString quizOwner;
    QString quizTitle;
    QString quizCategory;

    QString currQuestionType;

    // Title/category
    QLabel *titleLbl;
    QLineEdit *titleEdt;
    QLabel *categoryLbl;
    QLineEdit *categoryEdt;
    QPushButton *nextBtn;
    QPushButton *editBtn;

    // Question area
    QWidget *questionArea;
    QLabel *questionLbl;
    QLineEdit *questionText;
    QGroupBox *questionType;
    QRadioButton *MCrb;
    QRadioButton *SArb;
    QRadioButton *CBrb;

    QVBoxLayout *optionsLayout;
    QPushButton *addOptionBtn;
    QPushButton *nextQuestionBtn;
    QPushButton *saveQuizBtn;

    QButtonGroup *optionsGroup; // only for radio buttons

    QList<QLineEdit*> optionEdits;

    QVBoxLayout * qLayout;
    QComboBox *comboBox;
    QHBoxLayout *qButtonsLayout;
    QHBoxLayout *mainLayout;
    QHBoxLayout *topBtns;
    QVBoxLayout *center;

    // Question storage
    QList<QString> questionsTexts;
    QList<QString> questionsTypes;
    QList<QString> questionsAnswers;

    // Layout
};

#endif // CREATEQUIZWINDOW_H

