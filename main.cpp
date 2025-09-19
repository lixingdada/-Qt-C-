#include "mainwindow.h"
#include "startwindow.h"
#include <QApplication>
#include <QDebug>
#include <QMediaPlayer>
#include <QMediaPlaylist>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    StartWindow startWindow;

    //设置主界面大小
    startWindow.setFixedSize(990,600);
    startWindow.setWindowTitle("俄罗斯方块");

    // 加载图片文件
    QPixmap background("1.jpg");

    //创建一个新的调色板并设置背景画刷
    QPalette palette;
    palette.setBrush(QPalette::Background, background);

    //将调色板应用到窗口
    startWindow.setPalette(palette);

    startWindow.show();
    return a.exec();
}




