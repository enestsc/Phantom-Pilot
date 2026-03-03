#include "interceptor.h"
#include "interceptorbullet.h"
#include "mainwindow.h"
#include <QGraphicsScene>
#include <cmath>

extern MainWindow * w;

Interceptor::Interceptor(Player *targetPlayer, QGraphicsItem *parent)
    : QObject(), QGraphicsPixmapItem(parent), target(targetPlayer) {

    // RESMİ YÜKLE
    QPixmap image(":/turret.png");
    image = image.scaled(80, 80, Qt::KeepAspectRatio); // Taretleri 80x80 yaptık
    setPixmap(image);

    // Dönüş ekseni tam ortası (namlu dibi)
    setTransformOriginPoint(40, 40);
}

void Interceptor::aimAt(double targetX, double targetY) {
    if (!w->isGameRunning) return;
    double angle_deg = std::atan2(targetY - y(), targetX - x()) * 180.0 / M_PI;
    setRotation(angle_deg);
}

void Interceptor::shoot() {
    if (w && w->isGameRunning) {
        InterceptorBullet *bullet = new InterceptorBullet(rotation(), bulletColor);
        // Merminin namlu ucundan çıkması için matematik (Yarıçap kadar ilerlet)
        double rad = rotation() * M_PI / 180.0;
        double radius = 40;

        double spawnX = x() + 40 + (radius * std::cos(rad));
        double spawnY = y() + 40 + (radius * std::sin(rad));

        bullet->setPos(spawnX, spawnY);
        scene()->addItem(bullet);
    }
}
