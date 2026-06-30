#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>
#include <QString>

struct Pieza {
    int id;
    int ancho;
    int alto;
    int area() const { return ancho * alto; }
};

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

private slots:
    void on_btnAgregar_clicked();

    void on_btnEjecutarFFD_clicked();

private:
    Ui::MainWindow *ui;

    std::vector<Pieza> piezasDemandadas;
    int contadorId = 1;
};
#endif // MAINWINDOW_H