#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
    QImage image;
    double angle;
    int radius;

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
    void updateImage();

private:
    Ui::MainWindow *ui;

public slots:
    void angleChanged(int v);
    void radiusChanged(int v);
};
#endif // MAINWINDOW_H
