#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QTimer> // Timer için eklendi
#include "score.h"
#include "interceptor.h"
#include "player.h" // Uçak sınıfını buraya eklemeliyiz

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    Player *player; // KRİTİK DÜZELTME: Uçağı her yerden erişilebilir yaptık
    Interceptor *t1, *t2, *t3, *t4; // 4 Komando
    QTimer *aiCommanderTimer;
    bool isGameRunning = true;

    void gameOver();

public slots:
    void spawnEnemy();
    void askCommanderAI(); // KRİTİK DÜZELTME: Fonksiyonu sisteme tanıttık

private:
    Ui::MainWindow *ui;
    QGraphicsScene *scene;
    QGraphicsView *view;
};

#endif // MAINWINDOW_H
