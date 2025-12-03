#include "mycombobox.h"

#include <QMouseEvent>


mycombobox::mycombobox(QWidget *parent) : QComboBox(parent)
{

}

void mycombobox::mousePressEvent(QMouseEvent *e)
{
    if(e->button() == Qt::LeftButton)
    {
        emit oncomboboxclicked();
    }
    QComboBox::mousePressEvent(e);
}
