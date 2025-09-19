#ifndef STARTWINDOW_H
#define STARTWINDOW_H
#include <QWidget>
#include <QPushButton>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QVector>
#include <QPixmap>
#include <QImage>
#include <QMediaPlayer>
#include <QMediaPlaylist>
#include "mainwindow.h"
#include "block.h"

class StartWindow : public QWidget
{
    Q_OBJECT;

public:
    StartWindow(QWidget *parent = nullptr);

public slots:

    //新游戏按钮的点击处理函数
    void newGameButtonClicked();

    //历史排行按钮的点击处理函数
    void historyButtonClicked();

    //清除历史排行按钮的点击处理函数
    void clearHistoryButtonClicked();

    //游戏帮助按钮的点击处理函数
    void gameHelpButtonClicked();

    //音乐播放设置按钮的点击处理函数
    void musicPlayerButtonClicked();

public:
    QMediaPlayer *player;  //定义音乐播放器

};
#endif // STARTWINDOW_H
