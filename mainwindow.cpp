#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QGraphicsRectItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsBlurEffect>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{

    srand(time(0));

    ui->setupUi(this);
    scene = new QGraphicsScene(0, 0, 800, 600, this);
    timer = new QTimer(this);
    ui->graphicsView->setScene(scene);
    scene->setSceneRect(0, 0, 800, 600);


    QGraphicsRectItem *ground = new QGraphicsRectItem(0, 450, 800, 150);
    ground->setBrush(Qt::darkGreen);
    scene->addItem(ground);

    sky = new QGraphicsRectItem(0, 0, 800, 450);
    sky->setBrush(Qt::cyan);
    scene->addItem(sky);

    /*
    QGraphicsRectItem *RainSky = new QGraphicsRectItem(0, 0, 800, 450);
    RainSky->setBrush(Qt::gray);
    */

    car = new Car();
    car->setPos(0, car->y);
    scene->addItem(car);

    connect(timer, SIGNAL(timeout()), scene, SLOT(advance()));

    rainTimer = new QTimer(this);
    connect(rainTimer, &QTimer::timeout, [this]() {

        for(int i = 0; i < 5; ++i) {
            RainDrop *drop = new RainDrop(rand() % 800, -50);
            scene->addItem(drop);
        }
    });
    cloud = new Cloud();
    cloud->setPos(cloud->x, cloud->y);


}

Wheel::Wheel() {

    QGraphicsEllipseItem *tire = new QGraphicsEllipseItem(-20, -20, 40, 40);
    tire->setBrush(Qt::black);
    addToGroup(tire);
    const int segments = 8;
    for(int i = 0; i < segments; ++i) {
        QGraphicsEllipseItem *spoke = new QGraphicsEllipseItem(-15, -15, 30, 30);
        spoke->setStartAngle(i * 45 * 16);
        spoke->setSpanAngle(30 * 16);
        spoke->setBrush(QColor(169, 169, 169));
        addToGroup(spoke);
    }

    QGraphicsEllipseItem *hub = new QGraphicsEllipseItem(-5, -5, 10, 10);
    hub->setBrush(Qt::darkGray);
    addToGroup(hub);

    setTransformOriginPoint(0, 0);
}

void Wheel::rotate(double degrees) {
    setRotation(rotation() + degrees);
}

Headlight::Headlight(){
    QGraphicsEllipseItem *headlight = new QGraphicsEllipseItem(-9, -9, 18, 18);
    headlight->setBrush(Qt::yellow);
    headlight->setPen(Qt::NoPen);
    addToGroup(headlight);

    QGraphicsEllipseItem *headlight_blur = new QGraphicsEllipseItem(-15, -15, 30, 30);
    headlight_blur->setBrush(Qt::yellow);
    headlight_blur->setPen(Qt::NoPen);


    QGraphicsBlurEffect *blurEffect = new QGraphicsBlurEffect;
    blurEffect->setBlurRadius(5);
    headlight_blur->setGraphicsEffect(blurEffect);
    addToGroup(headlight_blur);
}

void Headlight::flash(int phase){
    if (phase){
        if (scale_light>1.2){
            sc=-0.03;
        }
        else if(scale_light<0.8){
            sc=0.03;
        }
        scale_light+=sc;
        setScale(scale_light);
    }
}

Car::Car() {

    QGraphicsRectItem *top = new QGraphicsRectItem(30, -20, 80, 50);
    top->setBrush(Qt::magenta);
    top->setPen(Qt::NoPen);
    addToGroup(top);

    QGraphicsEllipseItem *body = new QGraphicsEllipseItem(0, 0, 140, 90);
    body->setStartAngle(0);
    body->setSpanAngle(180 * 16);
    body->setBrush(Qt::magenta);
    body->setPen(Qt::NoPen);
    addToGroup(body);

    QGraphicsRectItem *window = new QGraphicsRectItem(90,-10,20,20);
    window->setBrush(Qt::yellow);
    window->setPen(Qt::NoPen);
    addToGroup(window);

    int posx1 = 40;
    frontWheel = new Wheel();
    frontWheel->setPos(posx1, 40);
    addToGroup(frontWheel);

    rearWheel = new Wheel();
    rearWheel->setPos(posx1+60, 40);
    addToGroup(rearWheel);

    fara = new Headlight();
    fara->setPos(135,30);
    addToGroup(fara);
}



void Car::advance(int phase) {

    const double wheel_radius = 20.0;

    x += speed;
    if(x > 900) x = -100;
    if(x < -100) x = 900;
    setPos(x, y);

    double distance = speed;
    double length = 2 * M_PI * wheel_radius;
    double angle = (distance / length) * 360;

    frontWheel->rotate(angle);
    rearWheel->rotate(angle);

    fara->flash(phase);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::on_pb_switch_clicked()
{
    if (ui->pb_switch->text() == "Start"){
        timer->start(30);
        ui->pb_switch->setText("Stop");
    }
    else{
        timer->stop();
        ui->pb_switch->setText("Start");
    }
}

RainDrop::RainDrop(double x, double y) {

    setLine(x, y, x, y + 15);
    setPen(QColor(100, 100, 255));


    QGraphicsBlurEffect *blur = new QGraphicsBlurEffect;
    blur->setBlurRadius(3);
    setGraphicsEffect(blur);
}

void RainDrop::advance(int phase) {
    if(phase) {

        setPos(pos().x(), pos().y() + 8);

        if(pos().y() > 600) {
            scene()->removeItem(this);
            delete this;
        }
    }
}

void MainWindow::toggleRain() {
    isRaining = !isRaining;

    if(isRaining) {
        rainTimer->start(100);
        //scene->removeItem(sky);


        scene->addItem(cloud);

        ui->pb_rain->setText("Stop Rain");

    } else {
        scene->removeItem(cloud);


        rainTimer->stop();
        ui->pb_rain->setText("Start Rain");

        for(QGraphicsItem *item : scene->items()) {
            if(dynamic_cast<RainDrop*>(item)) {
                scene->removeItem(item);
                delete item;
            }
        }
    }
}

void MainWindow::mouseDoubleClickEvent(QMouseEvent *){
    isFlip=!isFlip;


    if(isFlip){
        car->speed=-2;
        car->y=rand()%400+100;
    }
    else{
        car->speed=2;
        car->y=420;
    }
    car->setRotation(car->rotation()+180);

}


void MainWindow::on_pb_rain_clicked()
{
    toggleRain();

}

Cloud::Cloud(){
    QGraphicsEllipseItem *cloudBall1 = new QGraphicsEllipseItem(-70, 0, 60, 60);
    cloudBall1->setBrush(QColor(117,117,117));
    cloudBall1->setPen(Qt::NoPen);
    addToGroup(cloudBall1);

    QGraphicsEllipseItem *cloudBall2 = new QGraphicsEllipseItem(20, 0, 60, 60);
    cloudBall2->setBrush(QColor(117,117,117));
    cloudBall2->setPen(Qt::NoPen);
    addToGroup(cloudBall2);

    QGraphicsEllipseItem *cloudBall3 = new QGraphicsEllipseItem(-40, -20, 90, 90);
    cloudBall3->setBrush(QColor(117,117,117));
    cloudBall3->setPen(Qt::NoPen);
    addToGroup(cloudBall3);


}

void Cloud::advance(int phase){
    if (phase){
        x+=speed;
        setPos(x,y);

        if (x > 700)
            speed=-speed;
        else if(x<100){
            speed=-speed;
        }
    }

}

