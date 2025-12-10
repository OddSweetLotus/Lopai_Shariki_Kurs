#ifndef TEST_GAME_HPP
#define TEST_GAME_HPP

#include <QObject>
#include <QtTest>
#include "game.hpp"

class TestGame : public QObject
{
    Q_OBJECT

private slots:
    void testInitialState();
    void testScoreIncrement_data();
    void testScoreIncrement();
    void testColorChange();
    void testGameOverOnWrongClick();
    void testGameOverOnTimeout_data();
    void testGameOverOnTimeout();

private:
    Game *game;
};

#endif // TEST_GAME_HPP
