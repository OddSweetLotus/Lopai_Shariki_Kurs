#include "ball.hpp"
#include <QRandomGenerator>
#include <QMouseEvent>
#include <QPainter>
#include <QStyleOption>
#include <QStyle>
#include <QTimer>

Ball::Ball(QWidget *parent)
    : QWidget(parent), destroyTimer(nullptr)
{
    setAttribute(Qt::WA_StyledBackground, true);
}

void Ball::setColor(const QString &color)
{
    this->currentColor = color;

    setStyleSheet(
        "background-color: " + color + ";"
        "border-radius: 25px;"
        );
}

QString Ball::getColor() const
{
    return currentColor;
}

void Ball::setPosition(int x, int y)
{
    setGeometry(x, y, 50, 50);
    show();
}

void Ball::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        if (destroyTimer) {
            destroyTimer->stop();
        }
        emit clicked();
    }
    QWidget::mousePressEvent(event);
}

void Ball::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QStyleOption opt;
    opt.initFrom(this);

    QPainter p(this);

    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);
}

void Ball::startDestroyTimer(int msec)
{
    if (!destroyTimer) {
        destroyTimer = new QTimer(this);
        connect(destroyTimer, &QTimer::timeout, this, &Ball::selfDestruct);
    }
    destroyTimer->start(msec);
}

void Ball::selfDestruct()
{
    this->deleteLater();
}
