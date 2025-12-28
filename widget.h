#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QKeyEvent>
#include <QTimer>


/*
    1. 案件处理
    2. 使用定时器
        2.1 关联信号槽
        2.2 启动定时器
        2.3 实现对应的超时处理函数
    3. 渲染


*/

enum Dirct{
    DIR_LEFT,
    DIR_RIGHT,
    DIR_UP,
    DIR_DOWN
};

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

protected:
    void addTop();
    void addDown();
    void addRight();
    void addLeft();
    //按键处理
    void keyPressEvent(QKeyEvent *event);
    void paintEvent(QPaintEvent *event);
    void deleteLast();
    void addNewReword();
    bool checkContact();


private:
    Ui::Widget *ui;
    int MoveFlag= DIR_UP;
    bool gameStart = false;
    //定时器
    QTimer *timer;

    QList <QRectF> snake;

    int nodeWidth = 20;
    int nodeHight = 20;
    QRectF reward;


protected slots:
    void timeout();



};
#endif // WIDGET_H
