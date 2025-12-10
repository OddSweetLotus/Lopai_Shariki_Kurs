#include "game.hpp"
#include <QApplication>
#include <QDebug>
#include <QRandomGenerator>

Game::Game(QObject *parent)
    : QObject(parent), score(0)
{
    spawnTimer = new QTimer(this);
    connect(spawnTimer, &QTimer::timeout, this, &Game::spawnBall);

    clickTimer = new QTimer(this);
    connect(clickTimer, &QTimer::timeout, this, &Game::endGame);

    colorTimer = new QTimer(this);
    connect(colorTimer, &QTimer::timeout, this, &Game::changeTargetColor);

    currentColor = generateRandomColor();
}

void Game::startGame()
{
    stopGameLogic();

    score = 0;
    emit scoreChanged(score);

    currentColor = generateRandomColor();
    emit targetColorChanged(currentColor);

    spawnTimer->start(300);
    colorTimer->start(5000);
    clickTimer->start(2000);
}

void Game::stopGameLogic()
{
    spawnTimer->stop();
    colorTimer->stop();
    clickTimer->stop();

    for (Ball *ball : activeBalls) {
        if (ball) {
            ball->deleteLater();
        }
    }
    activeBalls.clear();
}

QString Game::generateRandomColor()
{
    int randColor = QRandomGenerator::global()->bounded(3);
    if (randColor == 0) return "red";
    else if (randColor == 1) return "blue";
    else return "green";
}

void Game::changeTargetColor()
{
    currentColor = generateRandomColor();
    emit targetColorChanged(currentColor);
}

void Game::spawnBall()
{

}

Ball *Game::createBall(QWidget *parent, int x, int y, int destroyInterval)
{
    Ball *ball = new Ball(parent);

    QString ballColor = generateRandomColor();

    ball->setColor(ballColor);
    ball->setPosition(x, y);

    connect(ball, &QObject::destroyed, this, [this, ball](){
        activeBalls.removeOne(ball);
    });

    ball->startDestroyTimer(destroyInterval);
    activeBalls.append(ball);

    return ball;
}

void Game::handleBallClick()
{
    Ball *clickedBall = qobject_cast<Ball*>(sender());

    if (!clickedBall) return;

    QString clickedColor = clickedBall->getColor();

    if (clickedColor == currentColor) {
        score++;
        emit scoreChanged(score);

        clickTimer->start(2000);
    } else {
        stopGameLogic();
        emit gameOver("Wrong color clicked!");
    }

    if (clickedBall) {
        clickedBall->deleteLater();
    }
}

void Game::handleBallClickTest(const QString &clickedColor)
{
    if (clickedColor == currentColor) {
        score++;
        emit scoreChanged(score);

        clickTimer->start(2000);
    } else {
        stopGameLogic();
        emit gameOver("Wrong color clicked!");
    }
}

void Game::endGame()
{
    stopGameLogic();
    emit gameOver("You ran out of time!");
}
