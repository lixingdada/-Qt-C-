#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPaintEvent>
#include <QPainter>
#include <vector>
#include <QRandomGenerator>
#include <QDateTime>
#include <QMessageBox>
#include <QPushButton>
#include <QTextStream>
#include "block.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    //调用KeyPressEvent函数
    void keyPressEvent(QKeyEvent *event) override;

    //生成新方块
    void generateNewBlock();

    //下移碰撞检测
    bool checkCollision1();

    //左移碰撞检测
    bool checkCollision2();

    //右移碰撞检测
    bool checkCollision3();

    //检查满行
    void checkFullRows();

    //删除满行
    void removeFullRows();

    //检查游戏结束
    bool checkGameOver();

    //暂停游戏
    void pauseGame();

    //保存分数
    void saveScore(int score);

    //消除最下面一行
    void removeBottomRow();

protected:
    //画出方块
    void paintEvent(QPaintEvent *event) override;

private:
    Ui::MainWindow *ui;

public:
    std::vector<Block*> currentBlocks; // 前活动的方块的容器
    povector allPoint2;    //记录所有存在的点
    int score;     //分数统计
    int tempScore;  //临时分数
    bool isPaused; // 游戏是否暂停
    std::vector<int> fullRows; //存储所有已检测到的满行
    int specialAbility;   //特殊能力
    bool gameSaved;
};
#endif


