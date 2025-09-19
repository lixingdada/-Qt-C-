#include "block.h"

Block::Block(int type, povector& allPoints,int score)
{
    //初始化方块类型
    this->type = type;

    //点集实时转移
    allPoint1=allPoints;

    //初始不在底部
    isBottom=false;

    // 初始化定时器
    fallTimer = new QTimer(this);
    QObject::connect(fallTimer, &QTimer::timeout, this, &Block::autoFallBlock);
    fallSpeed = setSpeed(score);     // 设置下落速度，单位为毫秒
    fallTimer->start(fallSpeed);   // 启动定时器
}

//创建不同类型的方块
void Block::createBlock()
{
    switch(Block::type)
    {
       //T型
    case 1 :
    {
        //这里的坐标顺序与后面操作有关
        myPoint = {QPoint(0, 0), QPoint(1, 0), QPoint(2, 0), QPoint(1, 1)};
        color = QColor(255, 128, 128);   //浅红色
        break;
    }

        //O型
    case 2 :
    {
        myPoint = {QPoint(0, 0), QPoint(1, 0), QPoint(0, 1), QPoint(1, 1)};
        color = QColor(255, 255, 150);   //浅黄色
        break;
    }

        //S型
    case 3 :
    {
        myPoint = {QPoint(0, 1), QPoint(1, 0), QPoint(1, 1), QPoint(2, 0)};
        color = QColor(173, 255, 195);   //浅绿色
        break;
    }

        //Z型
    case 4 :
    {
        myPoint = {QPoint(0, 0), QPoint(1, 0), QPoint(1, 1), QPoint(2, 1)};
        color = QColor(173, 216, 230);   //浅蓝色
        break;
    }

        //L型
    case 5 :
    {
        myPoint = {QPoint(0, 0), QPoint(0, 1), QPoint(0, 2), QPoint(1, 2)};
        color = QColor(175, 238, 238);    //浅青色
        break;
    }

        //J型
    case 6 :
    {
        myPoint = {QPoint(1, 0), QPoint(1, 1), QPoint(1, 2), QPoint(0, 2)};
        color = QColor(186, 147, 211);   //浅紫色
        break;
    }

        //I型
    case 7 :
    {
        myPoint = {QPoint(0, 0), QPoint(0, 1), QPoint(0, 2), QPoint(0, 3)};
        color = QColor(Qt::lightGray);    //浅灰色
        break;
    }

    default :
    {
        break;
    }
    }
}

//画出方块
void Block::drawBlock(QPainter &painter,int x,int y)
{
    //历遍一个俄罗斯方块的所有点绘图
    for (int i = 0; i < myPoint.size(); i++)
    {
        QPoint point = myPoint[i];
        painter.drawRect(QRect(x+point.x()*30, y+point.y()*30, 30, 30));
    }
}

//左移方块
void Block::moveLeft()
{
    bool valid = true;   //检测移动是否合法

    for (QPoint &point : myPoint)
    {
        if (point.x() == -4)     //为了使方块从中间下落，初始加了120像素，水平方向是12*30，这里从而是-4
        {
            valid = false;
            break;
        }
    }

    if (valid)      //合法才能移动方块，下同
    {
        for (QPoint &point : myPoint)
        {
            point.setX(point.x() - 1);
        }
    }
}

//右移方块
void Block::moveRight()
{
    bool valid = true;

    for (QPoint &point : myPoint)
    {
        if (point.x() == 7)    //为了使方块从中间下落，初始加了120像素，水平方向是12*30，这里从而调整
        {
            valid = false;
            break;
        }
    }

    if (valid)
    {
        for (QPoint &point : myPoint)
        {
            point.setX(point.x() + 1);
        }
    }
}

//旋转方块具体操作
void Block::rotateBlock()
{
    int centerX,centerY,relativeX,relativeY,newX,newY;
    bool valid;          //检测是否可以旋转

    // 保存当前方块的位置
    povector originalPoints = myPoint;
    // 保存旋转后的点集
    povector rotatedPoints = myPoint;

    if (type == 1|| type == 3 || type == 4 || type == 5 || type == 6)  // L, J, T ,Z，S型旋转方式
    {
        centerX = myPoint[1].x();  // 找到方块的中心点
        centerY = myPoint[1].y();

        // 计算旋转后的新坐标
        for (QPoint &point : rotatedPoints)
        {
            // 计算相对于中心点的坐标
            relativeX = point.x() - centerX;
            relativeY = point.y() - centerY;

            // 旋转变换
            if(type!=3)
            {
                newX = relativeY;
                newY = -relativeX;
            }
            else  //S型
            {
                newX = -relativeY;
                newY = relativeX;
            }

            // 更新点的坐标
            point.setX(newX + centerX);
            point.setY(newY + centerY);
        }

        // 检查旋转后的方块是否合法
        valid = true;
        for (QPoint &point : rotatedPoints)
        {
            //为了使方块从中间下落，初始加了120像素，水平方向是12*30，这里从而调整
            if (point.x() < -4 || point.x() > 7 || point.y() > 23 ||checkCollision4(rotatedPoints))
            {
                valid = false;
                break;
            }
        }

        // 如果不合法，恢复到原来的位置
        if (!valid)
        {
            myPoint = originalPoints;
        }
        else
        {
            myPoint = rotatedPoints;
        }
    }
    else if (type == 7)    //I型旋转方式
    {
        centerX = myPoint[2].x();
        centerY = myPoint[2].y();

        // 计算旋转后的新坐标
        for (QPoint &point : rotatedPoints)
        {
            // 计算相对于中心点的坐标
            relativeX = point.x() - centerX;
            relativeY = point.y() - centerY;

            // 旋转变换
            newX = relativeY;
            newY = relativeX;

            // 更新点的坐标
            point.setX(newX + centerX);
            point.setY(newY + centerY);
        }

        // 检查旋转后的方块是否合法
        valid = true;
        for (QPoint &point : rotatedPoints)
        {
            //为了使方块从中间下落，初始加了120像素，水平方向是12*30，这里从而调整
            if (point.x() < -4 || point.x() > 7 || point.y() > 23 ||  checkCollision4(rotatedPoints))
            {
                valid = false;
                break;
            }
        }

        // 如果不合法，恢复到原来的位置
        if (!valid)
        {
            myPoint = originalPoints;
        }
        else
        {
            myPoint = rotatedPoints;
        }
    }
    else  // O 型不需要旋转
    {
        ;
    }
}

//自动下落方块
void Block::autoFallBlock()
{
    bool valid = true;
    for (QPoint &point : myPoint)
    {
        if (point.y() == 23)
        {
            valid = false;
            break;
        }
    }

    //根据下落是否合法判断是否可以继续下落
    if (valid)
    {
        for (QPoint &point : myPoint)
        {
            point.setY(point.y() + 1);
        }
        isBottom=false;
    }
    else
    {
        isBottom=true;
    }
}

//判断方块是否到达底部
bool Block::isAtBottom()
{
    return isBottom;
}

// 旋转碰撞检测
bool Block::checkCollision4(povector& points)
{
    for (QPoint& pointInFallingBlock : points)
    {
        for (QPoint& pointInAllPoints : allPoint1)
        {
            if (pointInFallingBlock == pointInAllPoints)
            {
                return true;  // 发现碰撞
            }
        }
    }
    return false;  // 没有碰撞
}

//设置速度等级
int Block::setSpeed(int score)
{
    //根据分数设置自动下落速度
    if (score <= 100)
    {
        return 1000;
    }
    else if (score <= 200 && score >100)
    {
        return 750;
    }
    else if (score <= 500 && score >200)
    {
        return 500;
    }
    else
    {
        return 250;
    }
}




