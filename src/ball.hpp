#ifndef BALL_HPP
#define BALL_HPP

#include <QWidget>
#include <QString>
#include <QMouseEvent>
#include <QPainter>
#include <QRadialGradient>
#include <QTimer>

class Ball : public QWidget
{
    Q_OBJECT

public:
    explicit Ball(QWidget *parent = nullptr);
    void setColor(const QString &color);
    QString getColor() const;

    void setPosition(int x, int y);
    void startDestroyTimer(int msec);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

signals:
    void clicked();

private slots:
    void selfDestruct();

private:
    QString currentColor;
    QTimer *destroyTimer;
};

#endif // BALL_HPP
