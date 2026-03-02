#include "bullet.h"
#include <QGraphicsScene>
#include "enemy.h" // Merminin düşmanı tanıması için ekledik

Bullet::Bullet(QGraphicsItem *parent) : QGraphicsRectItem(parent) {
    // 1. Merminin şeklini çiz (Genişlik: 4 piksel, Yükseklik: 15 piksel)
    setRect(0, 0, 4, 15);

    // 2. Merminin kendi oyun döngüsünü başlat (Saniyede 60 kez move fonksiyonunu çağırır)
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Bullet::move);
    timer->start(16);
}

void Bullet::move() {

    // --- 1. ÇARPIŞMA ALGILAMA (COLLISION DETECTION) ---
    // Mermiye o an temas eden tüm objelerin listesini al
    QList<QGraphicsItem *> colliding_items = collidingItems();

    // Listeyi döngüyle kontrol et
    for (int i = 0, n = colliding_items.size(); i < n; ++i) {
        // Eğer çarptığımız obje bir "Enemy" (Düşman) ise:
        // C++'ın dynamic_cast özelliği ile objenin tipini kontrol ediyoruz
        Enemy *enemy = dynamic_cast<Enemy*>(colliding_items[i]);

        if (enemy) { // Eğer cast başarılıysa, çarptığımız şey gerçekten düşmandır
            // İkisini de sahneden kaldır
            scene()->removeItem(enemy);
            scene()->removeItem(this);

            // İkisini de bellekten tamamen sil
            delete enemy;
            delete this;

            // KRİTİK NOKTA: Mermi silindiği için kodun devamını okumamalı!
            // Eğer return demezsek, silinmiş mermiyi hareket ettirmeye çalışır ve oyun ÇÖKER.
            return;
        }
    }

    // Mermiyi yukarı doğru hareket ettir (Y ekseninde eksi yöne)
    int speed = 15; // Uçaktan daha hızlı olmalı
    setPos(x(), y() - speed);

    // 3. BELLEK YÖNETİMİ (Kritik!): Mermi ekranın en üstünden dışarı çıkarsa
    if (pos().y() + rect().height() < 0) {
        // Önce mermiyi sahneden (oyun dünyasından) kaldır
        scene()->removeItem(this);
        // Sonra C++ belleğinden (RAM) tamamen sil
        delete this;
    }
}
