#include "mainwindow.h"
#include <QGridLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QMessageBox>
#include <cstdlib>
#include <ctime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // 随机数
    srand(time(NULL));

    player1Starts = true; // 第一局玩家先
    playerTurn = true;

    initUI();
}

MainWindow::~MainWindow()
{
}

void MainWindow::initUI()
{
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    statusLabel = new QLabel(this);
    statusLabel->setAlignment(Qt::AlignCenter);
    QFont font;
    font.setPointSize(14);
    statusLabel->setFont(font);
    mainLayout->addWidget(statusLabel);
    updateStatusLabel();

    QGridLayout *gridLayout = new QGridLayout();

    // 初始化二维数组
    buttons.resize(3);
    board.resize(3);

    for (int i = 0; i < 3; ++i) {
        buttons[i].resize(3);
        board[i].resize(3);
        for (int j = 0; j < 3; ++j) {
            board[i][j] = 0; // 0代表空
            QPushButton *btn = new QPushButton("");
            btn->setFixedSize(80, 80);
            QFont btnFont;
            btnFont.setPointSize(24);
            btn->setFont(btnFont);

            connect(btn, SIGNAL(clicked()), this, SLOT(onButtonClicked()));

            gridLayout->addWidget(btn, i, j);
            buttons[i][j] = btn;
        }
    }
    mainLayout->addLayout(gridLayout);

    clearButton = new QPushButton("Clear", this);
    clearButton->setFixedHeight(40);
    //  SIGNAL/SLOT 宏
    connect(clearButton, SIGNAL(clicked()), this, SLOT(onClearClicked()));
    mainLayout->addWidget(clearButton);

    setCentralWidget(centralWidget);
    setWindowTitle("Крестики-нолики 3x3");
}

void MainWindow::updateStatusLabel()
{
    if (playerTurn) {
        statusLabel->setText("Player1 (X) - Ваш ход");
    } else {
        statusLabel->setText("Player2 (O) - Ход компьютера");
    }
}

void MainWindow::onButtonClicked()
{
    if (!playerTurn) return;

    QPushButton *clickedBtn = qobject_cast<QPushButton*>(sender());
    if (!clickedBtn) return;

    // 找坐标
    int row = -1, col = -1;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (buttons[i][j] == clickedBtn) {
                row = i;
                col = j;
            }
        }
    }

    // 如果不为空，不能下
    if (board[row][col] != 0) return;

    // 玩家落子
    board[row][col] = 1; // 1代表玩家X
    buttons[row][col]->setText("X");

    if (checkWin(1)) {
        QMessageBox::information(this, "Игра окончена", "Player1 (X) победил!");
        resetGame();
        return;
    }
    if (isBoardFull()) {
        QMessageBox::information(this, "Игра окончена", "Ничья!");
        resetGame();
        return;
    }

    // 电脑
    playerTurn = false;
    updateStatusLabel();

    computerMove();
}

void MainWindow::computerMove()
{
    // 1. 进攻：电脑能不能赢
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == 0) {
                board[i][j] = 2; // 假设电脑下这里
                if (checkWin(2)) {
                    // 能赢，就下这里
                    buttons[i][j]->setText("O");
                    QMessageBox::information(this, "Игра окончена", "Computer (O) победил!");
                    resetGame();
                    return;
                }
                board[i][j] = 0;
            }
        }
    }

    // 2. 防守：看看玩家能不能赢，堵住电脑
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == 0) {
                board[i][j] = 1; // 假设玩家下这里
                if (checkWin(1)) {
                    // 玩家能赢，电脑堵住
                    board[i][j] = 2; // 改为电脑下
                    buttons[i][j]->setText("O");

                    if (isBoardFull()) {
                        QMessageBox::information(this, "Игра окончена", "Ничья!");
                        resetGame();
                    } else {
                        playerTurn = true;
                        updateStatusLabel();
                    }
                    return;
                }
                board[i][j] = 0;
            }
        }
    }

    // 3. 随机下棋
    QVector<int> emptyRows;
    QVector<int> emptyCols;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == 0) {
                emptyRows.append(i);
                emptyCols.append(j);
            }
        }
    }

    if (!emptyRows.isEmpty()) {
        int index = rand() % emptyRows.size();
        int r = emptyRows[index];
        int c = emptyCols[index];

        board[r][c] = 2;
        buttons[r][c]->setText("O");

        if (isBoardFull()) {
            QMessageBox::information(this, "Игра окончена", "Ничья!");
            resetGame();
        } else {
            playerTurn = true;
            updateStatusLabel();
        }
    }
}

bool MainWindow::checkWin(int player)
{
    // 检查行
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) return true;
    }
    // 检查列
    for (int j = 0; j < 3; ++j) {
        if (board[0][j] == player && board[1][j] == player && board[2][j] == player) return true;
    }
    // 检查对角线
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return true;

    return false;
}

bool MainWindow::isBoardFull()
{
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == 0) return false;
        }
    }
    return true;
}

void MainWindow::onClearClicked()
{
    resetGame();
}

void MainWindow::resetGame()
{
    // 清空棋盘
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            board[i][j] = 0;
            buttons[i][j]->setText("");
        }
    }

    // 点Clear，换人先
    player1Starts = !player1Starts;
    playerTurn = player1Starts;

    updateStatusLabel();

    // 如果轮到电脑先走，立刻执行
    if (!playerTurn) {
        computerMove();
    }
}