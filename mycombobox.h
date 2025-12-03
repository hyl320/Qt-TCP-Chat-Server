#ifndef MYCOMBOBOX_H
#define MYCOMBOBOX_H

#include <QComboBox>
#include <QWidget>

class mycombobox : public QComboBox
{
    Q_OBJECT
public:
    mycombobox(QWidget *parent);
protected:
    void mousePressEvent(QMouseEvent *e) override;
signals:
    void oncomboboxclicked();
};

#endif // MYCOMBOBOX_H
