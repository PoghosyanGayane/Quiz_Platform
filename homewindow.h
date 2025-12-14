#ifndef HOMEWINDOW_H
#define HOMEWINDOW_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>

class HomeWindow : public QWidget
{
    Q_OBJECT
public:
    explicit HomeWindow(const QString& userLogin, QWidget *parent = nullptr);
private:
    void openSignup();
    void openCreateQuiz();
    void openQuizList();

    QString userLogin;
};

#endif // HOMEWINDOW_H
