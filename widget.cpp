#include "widget.h"
#include "ui_widget.h"

#include <QPainter>



Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    //定时器
    timer = new QTimer();
    //信号槽
    connect(timer , SIGNAL(timeout()),this,SLOT(timeout()));
    resize(600,375);

    QRectF rect(300,180,nodeWidth,nodeHight);
    snake.append(rect);
    addTop();
    addTop();

    addNewReword();
}





Widget::~Widget()
{
    delete ui;
}





//控制方向
void Widget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_Up:
        if(MoveFlag != DIR_DOWN)
            MoveFlag = DIR_UP;
        break;
    case Qt::Key_Down:
        if(MoveFlag != DIR_UP)
        MoveFlag = DIR_DOWN;
        break;
    case Qt::Key_Right:
        if(MoveFlag != DIR_LEFT)
        MoveFlag = DIR_RIGHT;
        break;
    case Qt::Key_Left:
        if(MoveFlag != DIR_RIGHT)
        MoveFlag = DIR_LEFT;
        break;
    case Qt::Key_Space:
        if(gameStart == false){
            gameStart = true;
            //启动定时器
            timer->start(100);
        }else {
            gameStart = false;
            timer->stop();
        }

        break;
    default:

        break;
    }
}




void Widget::timeout()
{
    int count = 1;
    if(snake[0].intersects(reward)){
        count++;
        addNewReword();
    }
    while(count--){
    switch (MoveFlag) {
    case DIR_UP:
        addTop();
        break;
    case DIR_DOWN:
        addDown();
        break;
    case DIR_LEFT:
        addLeft();
        break;
    case DIR_RIGHT:
        addRight();
        break;
    default:
        break;
    }
    }
    deleteLast();

    update();
}





void Widget::addTop(){
    QPointF leftTop;
    QPointF rightBotom;

    if(snake[0].y()-nodeHight<0){
        leftTop = QPoint(snake[0].x(),this->height()-nodeHight);
        rightBotom = QPoint(snake[0].x()+nodeWidth,this->height());
    }else{
        leftTop = QPointF(snake[0].x(),snake[0].y()-nodeHight);
        rightBotom = snake[0].topRight();
    }
    snake.insert(0,QRectF(leftTop,rightBotom));
}


void Widget::addDown(){
    QPointF leftTop;
    QPointF rightBotom;

    if(snake[0].y()+nodeHight*2>this->height()){
        leftTop = QPoint(snake[0].x(),0);
        rightBotom = QPoint(snake[0].x()+nodeWidth,nodeHight);
    }else{
        leftTop = snake[0].bottomLeft();
        rightBotom = snake[0].bottomRight()+QPoint(0,nodeHight) ;
    }
    snake.insert(0,QRectF(leftTop,rightBotom));
}


void Widget::addLeft(){
    QPointF leftTop;
    QPointF rightBotom;

    if(snake[0].x()-nodeHight<0){
        leftTop = QPoint(this->width()-nodeWidth,snake[0].y());
    }else{
        leftTop = snake[0].topLeft()-QPoint(nodeWidth,0);
    }

    rightBotom = leftTop+QPoint(nodeWidth,nodeHight);

    snake.insert(0,QRectF(leftTop,rightBotom));
}

void Widget::addRight(){
    QPointF leftTop;
    QPointF rightBotom;

    if(snake[0].x()+nodeHight*2>this->width()){
        leftTop = QPoint(0,snake[0].y());
    }else{
        leftTop = snake[0].topRight();
    }

    rightBotom = leftTop+QPoint(nodeWidth,nodeHight);

    snake.insert(0,QRectF(leftTop,rightBotom));
}





void Widget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    QPen pen;
    QBrush brush;
   //背景图片

    painter.drawPixmap(0,0,600,375,QPixmap(":/snake.jpg"));
    pen.setColor(Qt::black);
    brush.setColor(Qt::darkMagenta);
    brush.setStyle(Qt::SolidPattern);
    painter.setPen(pen);
    painter.setBrush(brush);

    for (int i = 0; i < snake.length(); i++) {
        painter.drawRect(snake[i]);
    }


    pen.setColor(Qt::red);
    brush.setColor(Qt::red);
    brush.setStyle(Qt::SolidPattern);
    painter.setPen(pen);
    painter.setBrush(brush);

    painter.drawEllipse(reward);

    if(checkContact()){
        QFont font("g");
        timer->stop();
    }
}

void Widget::deleteLast()
{
    snake.removeLast();
}

void Widget::addNewReword()
{
    reward = QRectF(
        rand()%(this->width()/20)*20,
        rand()%(this->height()/20)*20,
        nodeWidth,
        nodeHight);
}

bool Widget::checkContact()
{
    for(int i =1;i<snake.length();i++){
        if(snake[0]==snake[i]){
            return true;
        }
    }
    return false;
}












