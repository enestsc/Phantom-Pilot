#include "interceptorbullet.h"
#include <QTimer>
#include <QGraphicsScene>
#include <cmath>
#include "player.h"
#include "mainwindow.h"

extern MainWindow * w;

InterceptorBullet::InterceptorBullet(double angle, QColor color, QGraphicsItem *parent)
    : QObject(), QGraphicsRectItem(parent), m_angle(angle) // QObject eklendi
{
    setRect(0, 0, 8, 4);
    setBrush(color); // YENİ: Gelen rengi mermiye boya!
    setPen(Qt::NoPen);

    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &InterceptorBullet::move);
    timer->start(16);
}

void InterceptorBullet::move() {
    QList<QGraphicsItem *> colliding_items = collidingItems();
    for (int i = 0, n = colliding_items.size(); i < n; ++i) {
        // Eğer çarptığımız şey uçağımız ise
        Player *player = dynamic_cast<Player*>(colliding_items[i]);
        if (player) {
            scene()->removeItem(this);
            delete this;

            w->player->takeDamage(10); // Uçağa direkt hasar ver!

            if(w->player->health <= 0) {
                w->gameOver();
            }
            return;
        }
    }

    int speed = 8;
    double rad = m_angle * M_PI / 180.0;
    double dx = speed * std::cos(rad);
    double dy = speed * std::sin(rad);

    setPos(x() + dx, y() + dy);

    // YENİ SAHNE SINIRLARI (1200 ve 800)
    if (x() < 0 || x() > 1200 || y() < 0 || y() > 800) {
        scene()->removeItem(this);
        delete this;
    }
}
