#ifndef PLAYER_H
#define PLAYER_H

#include <QGraphicsPixmapItem> // DEĞİŞTİ: Artık Polygon değil, Pixmap
#include <QGraphicsRectItem>
#include <QObject>
#include <QKeyEvent>
#include <QTimer>
#include <deque>

struct TelemetryData {
    double x, y, dx, dy;
};

class Player : public QObject, public QGraphicsPixmapItem { // DEĞİŞTİ
    Q_OBJECT
public:
    Player(QGraphicsItem * parent = nullptr);
    void keyPressEvent(QKeyEvent * event);
    void keyReleaseEvent(QKeyEvent * event);

    int health;
    void takeDamage(int damage);

    const std::deque<TelemetryData>& getHistory() const { return positionHistory; }

public slots:
    void move();

private:
    bool upPressed, downPressed, leftPressed, rightPressed, spacePressed;
    int shootCooldown;
    double lastX, lastY;

    QGraphicsRectItem *bgHealth;
    QGraphicsRectItem *fgHealth;

    std::deque<TelemetryData> positionHistory;
    const int MAX_HISTORY = 300;
    QTimer *timer;
};

#endif
