#include "keyboard_window.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QMovie>
#include <QVBoxLayout>
#include <QDebug>

using biv::KeyBoardWindow;

KeyBoardWindow::KeyBoardWindow(QWidget* parent) : QWidget(parent) {


    const int keyboard_width = 1160;
    const int keyboard_height = 710;
    resize(keyboard_width, keyboard_height);
    setWindowTitle("Суицидальная клавиатура");


    QMovie* pixmap = new QMovie(":/img/suicidal.gif", QByteArray(), this);
    QLabel* image = new QLabel(this);
    image->setFixedSize(200, 200);
    image->setMovie(pixmap);
    pixmap->start();
    image->setScaledContents(true);

    QHBoxLayout* smail_layout = new QHBoxLayout();
    smail_layout->addWidget(image);

    display = new QLineEdit();
    display->setMinimumHeight(80);
    display->setFont(QFont("Roboto", 40));
    display->setReadOnly(true);
    display->setFocusPolicy(Qt::NoFocus);

    keyboard = new KeyBoard(keyboard_width);

    this->setFocusPolicy(Qt::StrongFocus);
    this->setFocus();

    QVBoxLayout* main_layout = new QVBoxLayout(this);
    main_layout->addLayout(smail_layout);
    main_layout->addWidget(display);
    main_layout->addWidget(keyboard);
}

void KeyBoardWindow::keyPressEvent(QKeyEvent* event) {
    const int key = event->key();
    // qDebug() << key;
    if (key == Qt::Key_Tab){
        display->setText(display->text() + QString("    "));
        keyboard->animate_button(key);
        event->accept();
    }else if(key == Qt::Key_Space){
        display->setText(display->text() + QString(" "));
        keyboard->animate_button(key);
        event->accept();
    }else if(key == Qt::Key_CapsLock){
        keyboard->animate_button(key);
        event->accept();
    }
    else if(key == Qt::Key_Backspace){
        if (!(display->text()).isEmpty()){
            display->setText((display->text()).left((display->text()).length()-1));
            keyboard->animate_button(key);
            event->accept();
        }
    }else if(key == Qt::Key_Shift){
        keyboard->animate_button(key);
        keyboard->animate_button(-key);
        event->accept();
    }
    else if(key == Qt::Key_Return){
        display->setText(display->text() + QString("\n"));
        keyboard->animate_button(key);
        event->accept();
    }
    else if (keyboard->is_key_allowed(key)) {
        display->setText(display->text() + keyboard->get_key_text(key));
        keyboard->animate_button(key);
    }
}

