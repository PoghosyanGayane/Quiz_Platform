#ifndef FIRSTWINDOW_H
#define FIRSTWINDOW_H
#include <QWidget>

class QPushButton;

class FirstWindow : public QWidget
{
    Q_OBJECT

public:
    FirstWindow(QWidget *parent = nullptr);

private slots:
    void openLogin();
    void openSignup();
};

#endif // FIRSTWINDOW_H
