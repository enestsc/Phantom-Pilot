#ifndef INTERCEPTORBULLET_H
#define INTERCEPTORBULLET_H

#include <QGraphicsRectItem>
#include <QObject>
#include <QTimer>

class InterceptorBullet : public QObject, public QGraphicsRectItem
{
    Q_OBJECT
public:
    // Mermiye hangi açıyla gideceğini kurucu fonksiyonda söylüyoruz
    InterceptorBullet(double angle, QGraphicsItem *parent = nullptr);

public slots:
    void move();

private:
    double m_angle; // Merminin rotası
};

#endif // INTERCEPTORBULLET_H
