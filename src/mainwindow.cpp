#include "mainwindow.hpp"
#include "game.hpp"
#include <QApplication>
#include <QRandomGenerator>
#include <QMessageBox>
#include "ball.hpp"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent)
{
    setFixedSize(800, 600);

    game = new Game(this);

    label = new QLabel("Click on the red ball", this);
    label->setGeometry(350, 50, 200, 30);

    scoreLabel = new QLabel("Score: 0", this);
    scoreLabel->setGeometry(10, 10, 100, 30);

    connect(game, &Game::scoreChanged, this, &MainWindow::updateScore);
    connect(game, &Game::targetColorChanged, this, &MainWindow::updateTargetColor);
    connect(game, &Game::gameOver, this, &MainWindow::handleGameOver);
    connect(game->spawnTimer, &QTimer::timeout, this, &MainWindow::spawnBallInWindow);

    game->startGame();
}

MainWindow::~MainWindow()
{
}

void MainWindow::updateScore(int newScore)
{
    scoreLabel->setText("Score: " + QString::number(newScore));
}

void MainWindow::updateTargetColor(const QString &color)
{
    label->setText("Click on the " + color + " ball");
}

void MainWindow::spawnBallInWindow()
{
    int randomX = QRandomGenerator::global()->bounded(750);
    int randomYOffset = QRandomGenerator::global()->bounded(451);
    int randomY = 100 + randomYOffset;

    int destroyInterval = QRandomGenerator::global()->bounded(2501) + 500;

    Ball *ball = game->createBall(this, randomX, randomY, destroyInterval);

    connect(ball, &Ball::clicked, game, &Game::handleBallClick);
}

void MainWindow::handleGameOver(const QString &message)
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Game Over",
                                    message + " Score: " + scoreLabel->text().split(": ").last() + "\nStart New Game?",
                                    QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        game->startGame();
    } else {
        QApplication::quit();
    }
}
