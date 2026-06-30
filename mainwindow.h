#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include <QPushButton>
#include <QLabel>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    void onButtonClicked();
    void onClearClicked();

private:
    QVector<QVector<QPushButton*> > buttons; // 3x3
    QVector<QVector<int> > board;            // 0: 空, 1: 玩家(X), 2: 电脑(O)

    QLabel *statusLabel;
    QPushButton *clearButton;

    bool playerTurn;      // true: 玩家, false: 电脑
    bool player1Starts;

    void initUI();
    void updateStatusLabel();
    bool checkWin(int player);
    bool isBoardFull();
    void computerMove();
    void resetGame();
};

#endif // MAINWINDOW_H