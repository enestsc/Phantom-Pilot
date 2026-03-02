#ifndef SCORE_H
#define SCORE_H
#include <QGraphicsTextItem>

class Score : public QGraphicsTextItem {
public:
    Score(QGraphicsItem * parent = nullptr);
    void decreaseHealth(int damage);
    int getHealth();
private:
    int health;
};
#endif
