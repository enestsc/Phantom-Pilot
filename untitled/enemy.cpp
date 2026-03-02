#include "enemy.h"
#include <QTimer>
#include <QGraphicsScene>
#include <QRandomGenerator> // Rastgele sayı üretmek için

Enemy::Enemy(QGraphicsItem *parent) : QGraphicsRectItem(parent) {
    // 1. Ekranın genişliği 800. Düşman 0 ile 700 arasında rastgele bir X konumunda doğsun
    int random_x = QRandomGenerator::global()->bounded(0, 700);
    setPos(random_x, 0); // Y koordinatı 0 (Ekranın en üstü)

    // 2. Düşmanın şeklini çiz (30x30 boyutunda bir kare)
    setRect(0, 0, 30, 30);
    setBrush(Qt::blue); // Düşmanlarımız mavi olsun
    setPen(Qt::NoPen);

    // 3. Düşmanın oyun döngüsünü başlat (Hareket)
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Enemy::move);
    timer->start(50); // Mermilerden biraz daha yavaş hareket etsinler (50ms)
}

void Enemy::move() {
    // Düşmanı aşağı doğru hareket ettir (Y ekseninde artı yöne)
    int speed = 5;
    setPos(x(), y() + speed);

    // BELLEK YÖNETİMİ: Düşman ekranın en altına ulaştıysa (600)
    if (pos().y() > 600) {
        scene()->removeItem(this);
        delete this;
    }
}
