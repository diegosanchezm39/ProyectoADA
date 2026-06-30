#include "mainwindow.h"
#include "./ui_mainwindow.h"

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

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnAgregar_clicked()
{
    // 1. Extraer los valores que se colocaron
    int w = ui->spinAnchoPieza->value();
    int h = ui->spinAltoPieza->value();

    // Validacion: No podemos agregar piezas de tamaño cero
    if (w <= 0 || h <= 0) {
        return;
    }

    // 2. Guardar en nuestra estructura logica de C++
    Pieza nuevaPieza = {contadorId, w, h};
    piezasDemandadas.push_back(nuevaPieza);

    // 3. Mostrar la pieza visualmente en la lista de la interfaz
    QString textoItem = QString("Pieza %1: %2 x %3").arg(contadorId).arg(w).arg(h);
    ui->listaPiezas->addItem(textoItem);

    // 4. Aumentar el ID para la próxima pieza
    contadorId++;
}

void MainWindow::on_btnEjecutarFFD_clicked()
{
    if (piezasDemandadas.empty()) return; // No hay nada que empacar

    int anchoPlaca = ui->spinAnchoPlaca->value();
    int altoPlaca = ui->spinAltoPlaca->value();

    if (anchoPlaca <= 0 || altoPlaca <= 0) return;

    // 1. Clonar la lista y ordenar de mayor a menor area
    std::vector<Pieza> piezasOrdenadas = piezasDemandadas;
    std::sort(piezasOrdenadas.begin(), piezasOrdenadas.end(), [](const Pieza& a, const Pieza& b) {
        return a.area() > b.area();
    });

    std::vector<Placa2D> placasUsadas;
    int areaTotalPiezas = 0;

    // 2. Ejecutar la heuristica (First Fit)
    for (const auto& pieza : piezasOrdenadas) {
        bool ubicada = false;
        int posX = 0, posY = 0;
        areaTotalPiezas += pieza.area();

        // Intentar en las placas ya abiertas
        for (auto& placa : placasUsadas) {
            if (placa.cabePieza(pieza.id, pieza.ancho, pieza.alto, posX, posY)) {
                placa.piezasUbicadas.push_back({pieza.id, posX, posY, pieza.ancho, pieza.alto});
                ubicada = true;
                break;
            }
        }

        // Si no entra en ninguna, abrir nueva placa
        if (!ubicada) {
            Placa2D nuevaPlaca{anchoPlaca, altoPlaca, {}};
            nuevaPlaca.piezasUbicadas.push_back({pieza.id, 0, 0, pieza.ancho, pieza.alto});
            placasUsadas.push_back(nuevaPlaca);
        }
    }

    // 3. Calcular resultados numericos para la interfaz
    int cantidadPlacas = placasUsadas.size();
    long long areaTotalPlacas = (long long)cantidadPlacas * anchoPlaca * altoPlaca;
    double porcentajeDesperdicio = 100.0 * (1.0 - ((double)areaTotalPiezas / areaTotalPlacas));

    // 4. Mostrar en las etiquetas
    ui->lblPlacas->setText(QString("Placas utilizadas: %1").arg(cantidadPlacas));
    ui->lblDesperdicio->setText(QString("Desperdicio: %1 %").arg(porcentajeDesperdicio, 0, 'f', 2));

    // LIMPIEZA: Esto evita que los datos se acumulen en la siguiente ejecucion
    piezasDemandadas.clear();
    ui->listaPiezas->clear();
}

