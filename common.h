#ifndef COMMON_H
#define COMMON_H

#include <QString>
#include <QWidget>

namespace Common {

inline const int DEFAULT_WIDTH = 900;
inline const int DEFAULT_HEIGHT = 600;

inline QString SMALL_BUTTON_STYLE =
    "QPushButton {"
    "   background-color: #ffffff;"
    "   border: 2px solid #c8b7a6;"
    "   padding: 2px 4px;"
    "   font-size: 16px;"
    "   border-radius: 4px;"
    //"   min-height: 2px;"
    "}"
    "QPushButton:hover {"
    "   background-color: #f5f0eb;"
    "}"
    "QPushButton:pressed {"
    "   background-color: #e4ded7;"
    "   border-color: #b0a090;"
    "}";


inline QString BUTTON_STYLE =
    "QPushButton {"
    "   background-color: #ffffff;"
    "   border: 2px solid #c8b7a6;"
    "   padding: 8px 14px;"
    "   font-size: 20px;"
    "   border-radius: 8px;"
    //"   min-height: 2px;"
    "}"
    "QPushButton:hover {"
    "   background-color: #f5f0eb;"
    "}"
    "QPushButton:pressed {"
    "   background-color: #e4ded7;"
    "   border-color: #b0a090;"
    "}";

inline const QString TEXT_STYLE =
    "background: transparent; "
    "color: black;"
    "font-size: 30px; "
    "font-weight: bold;";

inline const QString TEXT_STYLE_G4 =
    "background: transparent; "
    "color: black;"
    "font-size: 15px; ";

inline const QString WINDOW_STYLE =
    "background: qlineargradient(x1:0, y1:0, x2:1, y2:1, "
    "stop:0 #fefefe, stop:1 #e8e4e1);"
    "color: black;";


inline void applyButtonStyle(QWidget *w) {
    w->setStyleSheet(BUTTON_STYLE);
}

inline QString appTitle() {
    return "Quiz Platform";
}

}

#endif // COMMON_H
