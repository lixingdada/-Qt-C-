#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //初始化得分
    score=0;
    tempScore=0;

    // 初始化游戏状态
    isPaused = false;
    gameSaved =false;
    specialAbility=0;

    //生成第一个方块

    // 创建随机数生成器
    QRandomGenerator generator;
    // 使用当前时间毫秒值作为种子
    generator.seed(static_cast<quint64>(QDateTime::currentMSecsSinceEpoch()));
    // 生成范围内的随机数
    int randomValue = generator.bounded(1,8);

    currentBlocks.push_back(new Block(randomValue, allPoint2,score));
    currentBlocks.back()->createBlock();
}

MainWindow::~MainWindow()
{
    delete ui;
    for (auto block : currentBlocks)
    {
        delete block;
    }
}

void MainWindow::paintEvent(QPaintEvent * event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setBrush(QColor(224, 234, 244));
    painter.drawRect(QRect(0,0, 360, 120));

    //画网格线
    painter.setPen(Qt::lightGray);
    for(int i=150;i<720;i+=30)
    {
        painter.drawLine(0, i, 360, i);
    }
    for(int j=0;j<720;j+=30)
    {
        painter.drawLine(j, 120, j, 720);
    }

    //画分界线
    painter.setPen(Qt::black);
    painter.drawLine(0, 120, 360, 120);

    //画上界面
    painter.setFont(QFont("微软雅黑", 45));
    painter.drawText(100,80,"下");
    painter.drawText(190,80,"落");
    painter.drawText(280,80,"区");

    //绘制得分和特殊能力值
    painter.setPen(Qt::black);
    painter.setFont(QFont("微软雅黑", 14));
    QString scoreText = "分数:" + QString::number(score);
    QString specialAbilityText = "能力:" + QString::number(specialAbility);
    painter.drawText(1, 40, scoreText);
    painter.drawText(1, 90, specialAbilityText);

    //画方块
    for (auto block : currentBlocks)
    {
        //设置颜色
        painter.setBrush(block->color);

        //为了使方块从中间下落，初始加120像素
        block->drawBlock(painter, 120, 0);
    }

    //检查方块是否到达底层或碰撞停止
    if (checkCollision1()||currentBlocks.back()->isAtBottom())
    {
        //停止下落计时器
        currentBlocks.back()->fallTimer->stop();

        bool gameOver=checkGameOver();

        //只有正在下落的方块停止且判断游戏是否结束后才填加它此时的点进allPoint2
        allPoint2.append(currentBlocks.back()->myPoint);

        //检查满行
        checkFullRows();

        //删除满行
        removeFullRows();

        //如果游戏结束，弹出提示框
        if (gameOver)
        {
            //结束画笔
            painter.end();

            //游戏正常结束时保存分数
            saveScore(score);

            QMessageBox::information(this, "游戏结束", "游戏结束！你的得分是：" + QString::number(score));

            // 关闭游戏窗口
            close();
        }
        //生成新的方块
        generateNewBlock();
    }
    update();   //重新绘制窗口
}

//按键处理
void MainWindow::keyPressEvent(QKeyEvent *event)
{
    //按空格键可以暂停游戏
    if (event->key() == Qt::Key_Space)
    {
        isPaused = true;
        if (isPaused)
        {
            // 如果游戏暂停，停止所有方块的计时器
            for (auto block : currentBlocks)
            {
                block->fallTimer->stop();
            }
        }

        //调用暂停游戏的函数
        pauseGame();
    }

    //在允许情况下按左移键向左移动方块
    else if (!checkCollision2()&&event->key() == Qt::Key_Left)
    {
        currentBlocks.back()->moveLeft();
    }

    //在允许情况下按右移键向右移动方块
    else if (!checkCollision3()&&event->key() == Qt::Key_Right)
    {
        currentBlocks.back()->moveRight();
    }

    //按向下键加速下落
    else if (event->key() == Qt::Key_Down)
    {
        currentBlocks.back()->fallSpeed = 100; // 加速下落
        currentBlocks.back()->fallTimer->start(currentBlocks.back()->fallSpeed);   //重启定时器
    }

    //按向上键旋转方块
    else if (event->key() == Qt::Key_Up)
    {
        //旋转功能在Block中，其中包含了判断是否可以旋转的函数
        currentBlocks.back()->rotateBlock();
    }

    //能力够的话按换行键会消除最下面一行，但不会得分
    else if (specialAbility>0 && (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter))
    {
        tempScore-=100;   //使用能力会变动临时分数
        currentBlocks.back()->fallTimer->stop();   //停止定时器
        removeBottomRow();   // 消去最下面的一行
        currentBlocks.back()->fallTimer->start(currentBlocks.back()->fallSpeed);   //重启定时器
    }
    else    // 其他按键按了没用
    {
        ;
    }

    //重新绘制窗口
    update();
}

//生成新方块
void MainWindow::generateNewBlock()
{
    // 创建随机数生成器
    QRandomGenerator generator;
    generator.seed(static_cast<quint64>(QDateTime::currentMSecsSinceEpoch()));

    // 生成新的方块类型
    int randomValue = generator.bounded(1, 8);

    // 初始化新的方块并将其添加到列表
    currentBlocks.push_back(new Block(randomValue, allPoint2,score));
    currentBlocks.back()->createBlock();

    currentBlocks.back()->fallTimer->start(currentBlocks.back()->fallSpeed);   //重启定时器
}

//下落判断
bool MainWindow::checkCollision1()
{
    //把下落方块的点和已有方块的点逐个对比，下同
    Block* fallingBlock = currentBlocks.back();
    for (QPoint& pointInFallingBlock : fallingBlock->myPoint)
    {
        for (QPoint& pointInAllPoints : allPoint2)
        {
            if (pointInFallingBlock.x() == pointInAllPoints.x()&&pointInFallingBlock.y()+1 == pointInAllPoints.y())
            {
                return true; //发现碰撞
            }
        }
    }
    return false; //没有碰撞
}

//左移判断
bool MainWindow::checkCollision2()
{
    Block* fallingBlock = currentBlocks.back();
    for (QPoint& pointInFallingBlock : fallingBlock->myPoint)
    {
        for (QPoint& pointInAllPoints : allPoint2)
        {
            if (pointInFallingBlock.x()-1 == pointInAllPoints.x()&&pointInFallingBlock.y() == pointInAllPoints.y())
            {
                return true;   //发现碰撞
            }
        }
    }
    return false;   //没有碰撞
}

//右移判断
bool MainWindow::checkCollision3()
{
    Block* fallingBlock = currentBlocks.back();
    for (QPoint& pointInFallingBlock : fallingBlock->myPoint)
    {
        for (QPoint& pointInAllPoints : allPoint2)
        {
            if (pointInFallingBlock.x()+1 == pointInAllPoints.x()&&pointInFallingBlock.y() == pointInAllPoints.y())
            {
                return true; //发现碰撞
            }
        }
    }
    return false;   //没有碰撞
}

//检查满行
void MainWindow::checkFullRows()
{
    // 从最后一行开始向前遍历，直到第四行（前四行非游戏区域）
    for (int row = 23; row >=4; row--)
    {
        bool isFull = true;     //假设当前行是满的

        //遍历当前行的每一列（索引从-4开始，因为初始加了120像素，为了使方块从中间下落）
        for (int col = -4; col < 8; col++)
        {
            bool hasBlock = false;      //标记当前列是否有方块，假设没有
            // 遍历所有方块点，检查是否有方块在当前行和列上
            for (auto& point : allPoint2)
            {
                if (point.x() == col && point.y() == row)
                {
                    hasBlock = true;     //发现方块
                    break;
                }
            }
            if (!hasBlock)     //如果当前列没有方块，则当前行不是满行
            {
                isFull = false;
                break;
            }
        }

        if (isFull)
        {
            fullRows.push_back(row);   //记录满行
        }
    }
}

//删除满行
void MainWindow::removeFullRows()
{
    // 消除所有记录的满行
    while (!fullRows.empty())
    {
        int row = fullRows.back();
        fullRows.pop_back(); // 从列表中移除最后一个元素

        //更新分数和能力
        score += 10; // 每消除一行得10分
        tempScore+=10;
        specialAbility=(tempScore/100);

        // 更新方块位置
        for (Block* block : currentBlocks)
        {
            for (QPoint& point : block->myPoint)
            {
                if (point.y() == row)
                {
                    point = QPoint(-100, -100); //标记为无效点
                }
                else if (point.y() < row)
                {
                    point.setY(point.y() + 1);   //将上面的所有点的纵坐标加1
                }
                else{}
            }
        }

        //更新allPoint2中的点
        for (auto it = allPoint2.begin(); it != allPoint2.end();)
        {
            if (it->y() == row)
            {
                it = allPoint2.erase(it);    //删除当前行的所有点,此时会自动迭代
            }
            else if (it->y() < row)
            {
                it->setY(it->y() + 1);   //将上面的所有点的纵坐标加1
                ++it;    //手动增加迭代器以继续检查下一个点
            }
            else
            {
                ++it;
            }
        }
        update(); // 重新绘制窗口
    }
}

//检查游戏结束
bool MainWindow::checkGameOver()
{
    // 判断游戏是否结束
    for (auto& point : allPoint2)
    {
        if (point.y() <= 3)
        {
            return true;
        }
    }
    return false;
}

//暂停游戏
void MainWindow::pauseGame()
{
    if (isPaused)
    {
        QMessageBox msgBox;
        msgBox.setWindowTitle("游戏暂停");
        msgBox.setText("请选择");

        // 创建自定义按钮
        QPushButton *continueButton = msgBox.addButton("继续", QMessageBox::RejectRole);   //方便叉掉时的信号管理，自动继续
        QPushButton *resetButton = msgBox.addButton("重置", QMessageBox::AcceptRole);

        msgBox.exec();

        // 检查哪个按钮被点击
        if (msgBox.clickedButton() == continueButton)
        {
            // 继续游戏
            isPaused = false;

            currentBlocks.back()->fallTimer->start(currentBlocks.back()->fallSpeed);   //重启定时器
        }
        else if (msgBox.clickedButton() == resetButton)
        {
            // 重置游戏
            score = 0;       //清空得分
            tempScore = 0;
            specialAbility=(tempScore/100);
            allPoint2.clear();          //删点

            for (auto block : currentBlocks)     //删方块
            {
                delete block;
            }
            currentBlocks.clear();

            generateNewBlock();        //重新下落方块
        }
        else
        {
            ;
        }
    }
}

//使用能力删除底行
void MainWindow::removeBottomRow()
{
    // 更新方块位置
    for (Block* block : currentBlocks)
    {
        for (QPoint& point : block->myPoint)
        {
            if (point.y() == 23)
            {
                point = QPoint(-100, -100); //标记为无效点
            }
            else if (point.y() < 23)
            {
                point.setY(point.y() + 1);   //将上面的所有点的纵坐标加1
            }
            else{}
        }
    }

    //更新allPoint2中的点
    for (auto it = allPoint2.begin(); it != allPoint2.end();)
    {
        if (it->y() == 23)
        {
            it = allPoint2.erase(it);    //删除当前行的所有点
        }
        else if (it->y() < 23)
        {
            it->setY(it->y() + 1);   //将上面的所有点的纵坐标加1
            ++it;    //手动增加迭代器以继续检查下一个点
        }
        else
        {
            ++it;
        }
    }

    //更新能力
    specialAbility=(tempScore/100);
}

//游戏结束时保存分数
void MainWindow::saveScore(int score)
{
    if (gameSaved)
    {
        return; //已经保存过，直接返回，避免重复保存
    }

    QFile file("scores.txt");
    if (file.open(QIODevice::Append | QIODevice::Text))
    {
        QTextStream out(&file);
        out << score << "\n";    //将分数追加到文件
        file.close();
    }

    gameSaved = true;   //表示已保存过分数
}


