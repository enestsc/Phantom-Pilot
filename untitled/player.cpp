#include "player.h"
#include "bullet.h"
#include <QGraphicsScene>
#include "mainwindow.h"
#include <cmath> // atan2 için gerekli

extern MainWindow * w;

Player::Player(QGraphicsItem *parent) : QGraphicsPixmapItem(parent) {
    // 1. RESMİ YÜKLE VE AYARLA
    QPixmap image(":/player.png");
    image = image.scaled(60, 60, Qt::KeepAspectRatio); // Uçağı 60x60 yaptık
    setPixmap(image);
    setTransformOriginPoint(30, 30); // Merkezden dönebilmesi için origin noktasını tam ortası yaptık

    upPressed = false;
    downPressed = false;
    leftPressed = false;
    rightPressed = false;
    spacePressed = false;
    shootCooldown = 0;

    lastX = 600;
    lastY = 400;
    health = 100;

    // Can barı koordinatlarını resme göre ortaladık (X'i 5 yaptık)
    bgHealth = new QGraphicsRectItem(5, -10, 50, 5, this);
    bgHealth->setBrush(Qt::red);
    bgHealth->setPen(Qt::NoPen);

    fgHealth = new QGraphicsRectItem(5, -10, 50, 5, this);
    fgHealth->setBrush(Qt::green);
    fgHealth->setPen(Qt::NoPen);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Player::move);
    timer->start(16);
}

void Player::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_W) upPressed = true;
    if (event->key() == Qt::Key_S) downPressed = true;
    if (event->key() == Qt::Key_A) leftPressed = true;
    if (event->key() == Qt::Key_D) rightPressed = true;
    if (event->key() == Qt::Key_Space) spacePressed = true;
}

void Player::keyReleaseEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_W) upPressed = false;
    if (event->key() == Qt::Key_S) downPressed = false;
    if (event->key() == Qt::Key_A) leftPressed = false;
    if (event->key() == Qt::Key_D) rightPressed = false;
    if (event->key() == Qt::Key_Space) spacePressed = false;
}

void Player::move() {
    if (w && !w->isGameRunning) return;
    int speed = 5;
    double dx = 0;
    double dy = 0;

    if (leftPressed && x() > 0) { dx -= speed; }
    if (rightPressed && x() < 1140) { dx += speed; } // Resim 60px olduğu için 1200-60
    if (upPressed && y() > 0) { dy -= speed; }
    if (downPressed && y() < 740) { dy += speed; }   // 800-60

    setPos(x() + dx, y() + dy);

    // YENİ: Uçağın gittiği yöne doğru burnunu çevirmesi
    if (dx != 0 || dy != 0) {
        double angle = std::atan2(dy, dx) * 180.0 / M_PI;
        setRotation(angle + 90); // +90 çünkü resmin ucu varsayılan olarak yukarı bakıyor
    }

    if (shootCooldown > 0) shootCooldown--;

    if (spacePressed && shootCooldown <= 0) {
        Bullet *bullet = new Bullet();
        // Mermi burnundan çıksın diye merkeze hizaladık
        bullet->setPos(x() + 28, y() - 15);
        bullet->setBrush(Qt::red);
        bullet->setPen(Qt::NoPen);
        scene()->addItem(bullet);
        shootCooldown = 15;
    }

    double currentX = x();
    double currentY = y();
    double tel_dx = currentX - lastX;
    double tel_dy = currentY - lastY;

    TelemetryData currentData = {currentX, currentY, tel_dx, tel_dy};
    positionHistory.push_back(currentData);

    if (positionHistory.size() > MAX_HISTORY) {
        positionHistory.pop_front();
    }

    lastX = currentX;
    lastY = currentY;
}

void Player::takeDamage(int damage) {
    health -= damage;
    if (health < 0) health = 0;
    fgHealth->setRect(5, -10, (health / 100.0) * 50.0, 5);
}
