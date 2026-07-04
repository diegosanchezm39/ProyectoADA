#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>
#include <QString>
#include <QGraphicsScene>
#include <QGraphicsRectItem>

// Estructura logica de nuestras piezas
struct Pieza {
    int id;
    int ancho;
    int alto;
    int area() const { return ancho * alto; }
};

//Logica matematica del empaquetamiento 2D
struct Rectangulo {
    int id;
    int x, y, w, h;

    // Verifica si dos rectangulos se intersectan en el plano cartesiano
    bool chocaCon(const Rectangulo& otro) const {
        if (x >= otro.x + otro.w || otro.x >= x + w) return false;
        if (y >= otro.y + otro.h || otro.y >= y + h) return false;
        return true;
    }
};

struct Placa2D {
    int anchoMax;
    int altoMax;
    std::vector<Rectangulo> piezasUbicadas;

    // Escaneo Bottom-Left heuristico para encontrar el primer espacio libre
    bool cabePieza(int id, int w, int h, int& posX, int& posY) {
        for (int y = 0; y <= altoMax - h; ++y) {
            for (int x = 0; x <= anchoMax - w; ++x) {
                Rectangulo candidato{id, x, y, w, h};
                bool colision = false;

                for (const auto& p : piezasUbicadas) {
                    if (candidato.chocaCon(p)) {
                        colision = true;
                        // Optimizacion: si choca, saltamos hasta el borde derecho de esa pieza
                        x = p.x + p.w - 1;
                        break;
                    }
                }

                if (!colision) {
                    posX = x;
                    posY = y;
                    return true;
                }
            }
        }
        return false;
    }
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

    void on_btnEjecutarBacktracking_clicked();

    void on_btnLimpiar_clicked();

    void on_btnGenerarAleatorios_clicked();

private:
    Ui::MainWindow *ui;

    std::vector<Pieza> piezasDemandadas;
    int contadorId = 1;

    QGraphicsScene *scene;

    // Funcion auxiliar para dibujar
    void dibujarPlacas(const std::vector<Placa2D>& placasUsadas);

    // Variables y funcion para el Backtracking
    int mejorSolucionBacktracking;
    std::vector<Placa2D> mejoresPlacasBacktracking;

    void resolverBacktracking(int indicePieza, std::vector<Placa2D>& placasActuales, int anchoPlaca, int altoPlaca, const std::vector<Pieza>& piezas);
};

#endif // MAINWINDOW_H