#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "enemy.h"
#include <QApplication>
#include <QMessageBox>
#include <QTcpSocket>
#include <QJsonObject>
#include <QJsonDocument>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 1200, 800);

    view = new QGraphicsView(scene, this);
    view->setRenderHint(QPainter::Antialiasing);
    view->setBackgroundBrush(Qt::black);
    view->setFixedSize(1200, 800);
    setCentralWidget(view);

    player = new Player();
    player->setPos(600, 400);
    scene->addItem(player);
    scene->setFocusItem(player);

    // Taretleri Yerleştir (Resim oldukları için renklerini sildik)
    t1 = new Interceptor(player); t1->setPos(40, 40); scene->addItem(t1);
    t2 = new Interceptor(player); t2->setPos(1100, 40); scene->addItem(t2);
    t3 = new Interceptor(player); t3->setPos(40, 700); scene->addItem(t3);
    t4 = new Interceptor(player); t4->setPos(1100, 700); scene->addItem(t4);
    t1 = new Interceptor(player); t1->setPos(40, 40); scene->addItem(t1);
    t1->bulletColor = Qt::red; // Kırmızı (Blinky)

    t2 = new Interceptor(player); t2->setPos(1100, 40); scene->addItem(t2);
    t2->bulletColor = Qt::magenta; // Pembe (Pinky)

    t3 = new Interceptor(player); t3->setPos(40, 700); scene->addItem(t3);
    t3->bulletColor = Qt::cyan; // Mavi (Inky)

    t4 = new Interceptor(player); t4->setPos(1100, 700); scene->addItem(t4);
    t4->bulletColor = QColor(255, 165, 0); // Turuncu (Clyde)

    // --- ARTAN ZORLUK VE ZAMANLAYICILAR --- (Çift yazılan kod düzeltildi)
    int initialShootSpeed = 2000;

    QTimer *shootTimer = new QTimer(this);
    connect(shootTimer, &QTimer::timeout, t1, &Interceptor::shoot);
    connect(shootTimer, &QTimer::timeout, t2, &Interceptor::shoot);
    connect(shootTimer, &QTimer::timeout, t3, &Interceptor::shoot);
    connect(shootTimer, &QTimer::timeout, t4, &Interceptor::shoot);
    shootTimer->start(initialShootSpeed);

    // QTimer *difficultyTimer = new QTimer(this);
    // connect(difficultyTimer, &QTimer::timeout, this, [=]() mutable {
    //     if (initialShootSpeed > 400) {
    //         initialShootSpeed -= 200;
    //         shootTimer->setInterval(initialShootSpeed);
    //     }
    // });
    // difficultyTimer->start(5000);

    aiCommanderTimer = new QTimer(this);
    connect(aiCommanderTimer, &QTimer::timeout, this, &MainWindow::askCommanderAI);
    aiCommanderTimer->start(50);

    player->setFlag(QGraphicsItem::ItemIsFocusable);
    view->setFocusPolicy(Qt::StrongFocus);
    view->setFocus();
    player->setFocus();

    resize(1220, 820);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::spawnEnemy() {
    Enemy *enemy = new Enemy();
    scene->addItem(enemy);
}

void MainWindow::gameOver() {
    if (!isGameRunning) return;
    isGameRunning = false;
    QMessageBox::information(this, "Simülasyon Bitti", "İHA İmha Edildi! Batarya sizi vurdu.");
    qApp->exit();
}

void MainWindow::askCommanderAI() {
    if(!isGameRunning) return;

    const auto& history = player->getHistory();
    if (history.empty()) return;
    const auto& lastData = history.back();

    QTcpSocket socket;
    socket.connectToHost("127.0.0.1", 12345);

    if (socket.waitForConnected(10)) {
        QJsonObject json;
        json["target_x"] = lastData.x;
        json["target_y"] = lastData.y;
        json["target_dx"] = lastData.dx;
        json["target_dy"] = lastData.dy;

        socket.write(QJsonDocument(json).toJson());
        socket.waitForBytesWritten(10);

        if (socket.waitForReadyRead(10)) {
            QByteArray responseData = socket.readAll();
            QJsonDocument responseDoc = QJsonDocument::fromJson(responseData);
            QJsonObject res = responseDoc.object();

            t1->aimAt(res["t1_x"].toDouble(), res["t1_y"].toDouble());
            t2->aimAt(res["t2_x"].toDouble(), res["t2_y"].toDouble());
            t3->aimAt(res["t3_x"].toDouble(), res["t3_y"].toDouble());
            t4->aimAt(res["t4_x"].toDouble(), res["t4_y"].toDouble());
        }
        socket.close();
    }
}
