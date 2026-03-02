#ifndef BULLET_H
#define BULLET_H

#include <QGraphicsRectItem>
#include <QObject>
#include <QTimer>

class Bullet : public QObject, public QGraphicsRectItem
{
    Q_OBJECT
public:
    Bullet(QGraphicsItem *parent = nullptr);

public slots:
    void move(); // Merminin kendi kendine yukarı gitmesini sağlayacak fonksiyon
};

#endif // BULLET_H
