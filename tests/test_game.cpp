#include "test_game.hpp"
#include "ball.hpp"
#include <QSignalSpy>
#include <QDebug>

void TestGame::testInitialState()
{
    game = new Game(this);
    game->startGame();

    QCOMPARE(game->score, 0);
    QVERIFY(game->spawnTimer->isActive());
    QVERIFY(game->clickTimer->isActive());
    QVERIFY(game->colorTimer->isActive());

    QVERIFY(!game->getCurrentColor().isEmpty());

    delete game;
}

void TestGame::testScoreIncrement_data()
{
    QTest::addColumn<QString>("target");
    QTest::addColumn<QString>("clicked");
    QTest::addColumn<int>("expectedScore");

    QTest::newRow("success_red") << "red" << "red" << 1;
    QTest::newRow("success_blue") << "blue" << "blue" << 1;
}

void TestGame::testScoreIncrement()
{
    QFETCH(QString, target);
    QFETCH(QString, clicked);

    game = new Game(this);
    game->startGame();

    game->currentColor = target;
    game->score = 0;

    QSignalSpy spy(game, &Game::scoreChanged);

    game->handleBallClickTest(clicked);

    QCOMPARE(game->score, 1);
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.at(0).at(0).toInt(), 1);

    QVERIFY(game->clickTimer->isActive());

    delete game;
}

void TestGame::testColorChange()
{
    game = new Game(this);
    game->startGame();

    QString initialColor = game->getCurrentColor();

    QSignalSpy spy(game, &Game::targetColorChanged);

    game->changeTargetColor();

    QString newColor = game->getCurrentColor();

    QVERIFY(newColor == "red" || newColor == "blue" || newColor == "green");
    QCOMPARE(spy.count(), 1);

    delete game;
}

void TestGame::testGameOverOnWrongClick()
{
    game = new Game(this);
    game->startGame();

    game->currentColor = "red";

    QSignalSpy gameOverSpy(game, &Game::gameOver);
    QVERIFY(game->spawnTimer->isActive());

    game->handleBallClickTest("blue");

    QCOMPARE(gameOverSpy.count(), 1);
    QVERIFY(!game->spawnTimer->isActive());
    QVERIFY(!game->clickTimer->isActive());
    QVERIFY(!game->colorTimer->isActive());

    delete game;
}

void TestGame::testGameOverOnTimeout_data()
{
    QTest::addColumn<int>("timeoutMsec");
    QTest::addColumn<QString>("expectedMessage");
    QTest::newRow("timeout") << 100 << "You ran out of time!";
}

void TestGame::testGameOverOnTimeout()
{
    QFETCH(int, timeoutMsec);

    game = new Game(this);
    game->startGame();

    QSignalSpy gameOverSpy(game, &Game::gameOver);

    game->clickTimer->setInterval(timeoutMsec);
    game->clickTimer->start();

    QTest::qWait(timeoutMsec + 50);

    QCOMPARE(gameOverSpy.count(), 1);
    QCOMPARE(gameOverSpy.at(0).at(0).toString(), "You ran out of time!");

    QVERIFY(!game->spawnTimer->isActive());
    QVERIFY(!game->clickTimer->isActive());
    QVERIFY(!game->colorTimer->isActive());

    delete game;
}

QTEST_MAIN(TestGame)
#include "test_game.moc"
