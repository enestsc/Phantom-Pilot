#ifndef ENEMY_H
#define ENEMY_H

#include <QGraphicsRectItem>
#include <QObject>
#include <QTimer>

class Enemy : public QObject, public QGraphicsRectItem
{
    Q_OBJECT
public:
    Enemy(QGraphicsItem *parent = nullptr);

public slots:
    void move(); // Düşmanın aşağı doğru hareketini sağlayacak fonksiyon
};

#endif // ENEMY_H
