#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP

#include <QMainWindow>
#include <QTimer>
#include <QLabel>
#include <QRandomGenerator>
#include <QMessageBox>

class Game;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void updateScore(int newScore);
    void updateTargetColor(const QString &color);
    void handleGameOver(const QString &message);
    void spawnBallInWindow();

private:
    Game *game;
    QLabel *label;
    QLabel *scoreLabel;
};

#endif // MAINWINDOW_HPP
