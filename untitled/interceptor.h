#ifndef INTERCEPTOR_H
#define INTERCEPTOR_H
#include <QGraphicsPixmapItem> // DEĞİŞTİ
#include <QObject>
#include "player.h"

class Interceptor : public QObject, public QGraphicsPixmapItem { // DEĞİŞTİ
    Q_OBJECT
public:
    Interceptor(Player *targetPlayer, QGraphicsItem *parent = nullptr);
    void aimAt(double targetX, double targetY);
public slots:
    void shoot();
private:
    Player *target;
};
#endif
