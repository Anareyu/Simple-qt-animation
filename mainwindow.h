#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsItemGroup>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class Wheel : public QGraphicsItemGroup {
public:
    Wheel();
    void rotate(double degrees);
};

class Headlight: public QGraphicsItemGroup{
public:
    Headlight();
    void flash(int phase);
    double scale_light=1;
    double sc=0.005;
};

class Car : public QGraphicsItemGroup {
public:
    Car();
    Wheel* frontWheel;
    Wheel* rearWheel;
    Headlight* fara;

    double speed = 2.0;

    void advance(int phase);
    double x = 0;
    double y = 420;

};

class Cloud : public QGraphicsItemGroup{
public:
    Cloud();
    void advance(int phase);

    double x = 100;
    double y = 60;
    double speed = 1;
};


class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    Cloud *cloud;

private slots:

    void on_pb_switch_clicked();

    void on_pb_rain_clicked();

private:
    Ui::MainWindow *ui;
    QGraphicsScene *scene;
    Car *car;
    QTimer *timer;

    QTimer *rainTimer;
    bool isRaining = false;
    void toggleRain();
    QGraphicsRectItem *sky;

    bool isFlip = false;

protected:
    void mouseDoubleClickEvent(QMouseEvent *);
};




class RainDrop : public QGraphicsLineItem {
public:
    RainDrop(double x, double y);
    void advance(int phase) override;
};
#endif // MAINWINDOW_H
