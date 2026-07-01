#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "imageAlgorithms.cpp"
#include "QImage"

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->sldrAngle, SIGNAL(valueChanged(int)), this, SLOT(angleChanged(int)));
    connect(ui->sldrRadius, SIGNAL(valueChanged(int)), this, SLOT(radiusChanged(int)));
    this->angle = 0.0;
    this->radius = 100;
    updateImage();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updateImage()
{
    image = QImage(ui->lblImage->width(), ui->lblImage->height(), QImage::Format_RGB32);
    image.fill(0);
    int a = ui->lblImage->width()/2;
    int b = ui->lblImage->height()/2;
    int x = a + std::round((double)radius * cos(angle));
    int y = b + std::round((double)radius * sin(angle));
    Point start = {a, b};
    Point end = {x, y};
    Line line = Line(start, end);
    Circle circle = Circle(start, radius);
    image.setPixel(start.first, start.second, 0xFFFFFFFF);
    Point point;
    while((point = line.nextPoint())!=end)
    {
        image.setPixel(point.first, point.second, 0xFFFFFFFF);
    }
    image.setPixel(end.first, end.second, 0xFFFFFFFF);
    end = {a+radius, b};
    while((point = circle.nextPoint())!=end)
    {
        image.setPixel(point.first, point.second, 0xFFFFFFFF);
    }
    image.setPixel(end.first, end.second, 0xFFFFFFFF);
    ui->lblImage->setPixmap(QPixmap::fromImage(image));
}

void MainWindow::radiusChanged(int v)
{
    this->radius = v;
    updateImage();
}

void MainWindow::angleChanged(int v)
{
    this->angle = 2.0*M_PI*(double)v/360.0;
    updateImage();
}