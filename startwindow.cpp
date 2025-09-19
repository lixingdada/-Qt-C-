#include "startwindow.h"
#include <QDialog>
#include <QVBoxLayout>
#include <QLabel>
#include <QSlider>

StartWindow::StartWindow(QWidget *parent) : QWidget(parent)
{
    //音乐播放
    player = new QMediaPlayer(this);    //设置播放器
    QMediaPlaylist *playlist = new QMediaPlaylist(player);   //设置播放列表
    playlist->addMedia(QUrl::fromLocalFile("1.mp3"));    //添加音乐
    playlist->setPlaybackMode(QMediaPlaylist::Loop);     //设置为循环播放
    player->setPlaylist(playlist);     //传播放列表
    player->play();    //启动播放器


//游戏帮助按钮:
    //游戏帮助按钮
    QPushButton *gameHelpButton = new QPushButton("游戏帮助", this);
    gameHelpButton->setGeometry(400, 20, 180, 85);

    //调整背景属性，下同
    gameHelpButton->setStyleSheet("background-color: lightGray; color: black; font-size: 30px; font-family: Arial;");

    // 连接游戏帮助按钮的点击信号到槽函数
    connect(gameHelpButton, &QPushButton::clicked, this, &StartWindow::gameHelpButtonClicked);

//新游戏按钮:
    // 创建新游戏按钮
    QPushButton *newGameButton = new QPushButton("新游戏", this);
    newGameButton->setGeometry(400, 140, 180, 85);

    newGameButton->setStyleSheet("background-color: lightGray; color: black; font-size: 30px; font-family: Arial;");

    // 连接新游戏按钮的点击信号到槽函数
    connect(newGameButton, &QPushButton::clicked, this, &StartWindow::newGameButtonClicked);


//历史排行按钮:
    // 创建历史排行按钮
    QPushButton *historyButton = new QPushButton("历史排行", this);
    historyButton->setGeometry(400, 260, 180, 85);

    historyButton->setStyleSheet("background-color: lightGray; color: black; font-size: 30px; font-family: Arial;");

    // 连接历史排行按钮的点击信号到槽函数
    connect(historyButton, &QPushButton::clicked, this, &StartWindow::historyButtonClicked);


//清除历史排行按钮:
    // 创建清除历史排行按钮
    QPushButton *clearHistoryButton = new QPushButton("清除历史排行", this);
    clearHistoryButton->setGeometry(400, 380, 180, 85);

    clearHistoryButton->setStyleSheet("background-color: lightGray; color: black; font-size: 30px; font-family: Arial;");

    // 连接清除历史排行按钮的点击信号到槽函数
    connect(clearHistoryButton, &QPushButton::clicked, this, &StartWindow::clearHistoryButtonClicked);


//音乐播放设置按钮:
    // 创建音乐播放设置按钮
    QPushButton *musicPlayerButton = new QPushButton("音乐播放设置", this);
    musicPlayerButton->setGeometry(400, 500, 180, 85);

    musicPlayerButton->setStyleSheet("background-color: lightGray; color: black; font-size: 30px; font-family: Arial;");

    // 连接音乐播放设置按钮的点击信号到槽函数
    connect(musicPlayerButton, &QPushButton::clicked, this, &StartWindow::musicPlayerButtonClicked);
}

//游戏帮助按钮的点击处理函数
void StartWindow::gameHelpButtonClicked()
{
    QString text="1.点击新游戏可以开始进行一局新的俄罗斯方块游戏\n"
                 "2.点击历史排行可以看见依此最高的10次历史分数\n"
                 "3.点击清除历史排行会删除历史排行数据\n"
                 "4.点击音乐播放设置可以进行音量大小的调节\n"
                 "5.游戏中，可按左右移动键控制方块的左右移动\n"
                 "6.游戏中，可按向下键，加速方块向下移动\n"
                 "7.游戏中，可按向上键，使方块旋转\n"
                 "8.游戏中，按空格键可以暂停游戏，之后可以选择是继续还是重置\n"
                 "9.游戏中，每消一满行可获得10分，每100分可以获得1能力点\n"
                 "10.游戏中，如果有能力点，可以按空格键消去最后一行，但不会获得分数，能力点-1\n"
                 "11.游戏中，分数到达100、200、500时，自然下落速度会提升\n"
                 "12.游戏中，当有方块超出游戏区域进入下落区域时，会结束游戏";

    QMessageBox::information(this, "游戏帮助", text);
}

//新游戏按钮的点击处理函数
void StartWindow::newGameButtonClicked()
{
    this->hide();
    MainWindow* w = new MainWindow();  // 使用指针创建对象
    w->setWindowTitle("俄罗斯方块");
    w->setFixedSize(360, 720);   //设置游戏界面大小
    w->show();
}

//历史排行按钮的点击处理函数
void StartWindow::historyButtonClicked()
{
    QFile file("scores.txt");
    QVector<int> scores;
    bool ok;

    if (file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream in(&file);
        int score;

        // 读取文件中的所有分数
        while (!in.atEnd())
        {
            QString line = in.readLine().trimmed();   //读取一行文本，删去空白字符
            // 尝试将行转换为整数，并用bool指针检查转换是否成功
            score = line.toInt(&ok);
            if (!line.isEmpty() && ok)
            {
                scores.append(score);
            }
        }

        // 对分数进行排序（降序）
        std::sort(scores.begin(), scores.end(), std::greater<int>());

        // 构建只包含前十名的字符串
        QString scoreText = "历史分数（前十位）：\n";
        for (int i = 0; i < std::min(scores.size(), 10); ++i)
        {
            scoreText += "Top"+QString::number(i+1)+":    "+QString::number(scores[i]) + "\n";
        }

        // 显示对话框
        QMessageBox::information(this, "历史排行", scoreText);

        file.close();
    }
    else
    {
        QMessageBox::information(this, "历史排行", "没有历史分数记录。");
    }
}

//清除历史排行按钮的点击处理函数
void StartWindow::clearHistoryButtonClicked()
{
    QFile file("scores.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        // 不写入任何内容，这样文件就被清空了
        file.close();
    }

    QMessageBox::information(this, "清除历史排行", "已清除");
}

void StartWindow::musicPlayerButtonClicked()
{
    QDialog *musicPlayerSettingsDialog = new QDialog(this);     //创建新窗口，一个对话框
    musicPlayerSettingsDialog->setWindowTitle("音量");

    QVBoxLayout *layout = new QVBoxLayout(musicPlayerSettingsDialog);    //设置垂直布局管理器

    QSlider *volumeSlider = new QSlider(Qt::Horizontal, musicPlayerSettingsDialog);  //创建滑动条控件，用于调整音量
    volumeSlider->setRange(0, 100);   // 设置音量范围为0到100
    volumeSlider->setValue(static_cast<int>(player->volume() * 100)); //设置初始音量
    layout->addWidget(volumeSlider);

    // 当滑动条的值改变时，调整音量
    QObject::connect(volumeSlider, &QSlider::valueChanged, [=](int value) {//lambda表达式,会捕获value（从valueChanged信号传递过来的滑动条当前位置值）
        player->setVolume(value);
    });

    musicPlayerSettingsDialog->exec();
}




