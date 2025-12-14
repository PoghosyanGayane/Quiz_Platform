#include <QApplication>
#include <QSqlDatabase>
#include <QtSql>
#include <QDebug>
#include "firstwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("QuizDB");

    if (!db.open()) {
        qDebug() << "Connection failed:" << db.lastError().text();
        return -1;
    }

    FirstWindow w;
    w.show();

    return a.exec();
}
