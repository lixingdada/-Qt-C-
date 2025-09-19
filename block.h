#ifndef CLOCK_H
#define CLOCK_H
#include <QPainter>
#include <QPoint>
#include <QKeyEvent>
#include <QTimer>
#include <QObject>
#include <QRandomGenerator>
#include <QDateTime>

typedef  QVector<QPoint> povector;

class Block: public QObject
{
    Q_OBJECT;
public:
    int type;   //方块类型
    povector myPoint;  //点集
    int fallSpeed;   //下落速度
    QTimer * fallTimer;   //计时器
    bool isBottom;  //是否到底
    QColor color;   //添加颜色
    povector allPoint1;  //记录已经存在的点

public:
    Block(){}
    Block(int type, povector& allPoints,int score);

    ~Block()
    {
        delete fallTimer;    // 释放定时器内存
    }

    //创建方块
    void createBlock();

    //画出方块
    void drawBlock(QPainter &painter,int x,int y);

    //旋转方块
    void rotateBlock();

    //自动下落
    void autoFallBlock();

    //左移
    void moveLeft();

    //右移
    void moveRight();

    //是否在底部
    bool isAtBottom();

    // 旋转碰撞检测
    bool checkCollision4(povector& points);

    //设置下落速度
    int setSpeed(int score);
};

#endif
