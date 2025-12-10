#ifndef GAME_HPP
#define GAME_HPP

#include <QObject>
#include <QTimer>
#include <QString>
#include <QRandomGenerator>
#include <QList>
#include "ball.hpp"

class Game : public QObject
{
    Q_OBJECT

public:
    QTimer *spawnTimer;
    QTimer *clickTimer;
    QTimer *colorTimer;

    int score;
    QString currentColor;

    explicit Game(QObject *parent = nullptr);
    void startGame();
    void stopGameLogic();

    QString getCurrentColor() const { return currentColor; }

    Ball *createBall(QWidget *parent, int x, int y, int destroyInterval);

private slots:
    void spawnBall();
    void endGame();

public slots:
    void changeTargetColor();
    void handleBallClick();
    void handleBallClickTest(const QString &clickedColor);

signals:
    void scoreChanged(int newScore);
    void targetColorChanged(const QString &color);
    void gameOver(const QString &message);

private:
    QString generateRandomColor();
    QList<Ball*> activeBalls;
};

#endif // GAME_HPP
