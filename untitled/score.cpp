#include "score.h"
#include <QFont>

Score::Score(QGraphicsItem *parent): QGraphicsTextItem(parent) {
    health = 100;
    setPlainText(QString("HEALTH: ") + QString::number(health));
    setDefaultTextColor(Qt::red);
    setFont(QFont("times", 16));
}

void Score::decreaseHealth(int damage) {
    health -= damage;
    if(health < 0) health = 0;
    setPlainText(QString("HEALTH: ") + QString::number(health));
}

int Score::getHealth() { return health; }
