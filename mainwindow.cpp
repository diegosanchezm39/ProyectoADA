#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Inicializar el lienzo de dibujo
    scene = new QGraphicsScene(this);
    ui->areaDibujo->setScene(scene);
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

    // Clonar la lista y ordenar de mayor a menor area
    std::vector<Pieza> piezasOrdenadas = piezasDemandadas;
    std::sort(piezasOrdenadas.begin(), piezasOrdenadas.end(), [](const Pieza& a, const Pieza& b) {
        return a.area() > b.area();
    });

    std::vector<Placa2D> placasUsadas;
    int areaTotalPiezas = 0;

    // Ejecutar la heuristica (First Fit)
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

    // Calcular resultados numericos para la interfaz
    int cantidadPlacas = placasUsadas.size();
    long long areaTotalPlacas = (long long)cantidadPlacas * anchoPlaca * altoPlaca;
    double porcentajeDesperdicio = 100.0 * (1.0 - ((double)areaTotalPiezas / areaTotalPlacas));

    // Mostrar en las etiquetas
    ui->lblPlacas->setText(QString("Placas utilizadas: %1").arg(cantidadPlacas));
    ui->lblDesperdicio->setText(QString("Desperdicio: %1 %").arg(porcentajeDesperdicio, 0, 'f', 2));

    // Mandar a renderizar la distribucion
    dibujarPlacas(placasUsadas);

    // LIMPIEZA: Esto evita que los datos se acumulen en la siguiente ejecucion
    piezasDemandadas.clear();
    ui->listaPiezas->clear();

}

void MainWindow::dibujarPlacas(const std::vector<Placa2D>& placasUsadas)
{
    // Limpiar dibujos anteriores
    scene->clear();

    // Espacio visual entre cada placa en la pantalla
    int offsetX = 0;
    const int separacion = 50;

    for (const auto& placa : placasUsadas) {
        // 1. Dibujar el contorno rojo de la placa base
        scene->addRect(offsetX, 0, placa.anchoMax, placa.altoMax, QPen(Qt::red, 3));

        // 2. Dibujar cada pieza dentro de esta placa
        for (const auto& pieza : placa.piezasUbicadas) {
            // Generar un color aleatorio para cada pieza
            QColor colorAleatorio = QColor::fromHsl(rand() % 360, 200, 150);

            // Dibujar el rectangulo relleno
            scene->addRect(offsetX + pieza.x, pieza.y, pieza.w, pieza.h,
                           QPen(Qt::black, 1), QBrush(colorAleatorio));

            // Opcional: Escribir el ID de la pieza en el centro
            QGraphicsTextItem *texto = scene->addText(QString::number(pieza.id));
            texto->setPos(offsetX + pieza.x + (pieza.w / 2) - 10, pieza.y + (pieza.h / 2) - 10);
        }

        // Mover el offset X para dibujar la siguiente placa a la derecha
        offsetX += placa.anchoMax + separacion;
    }
}
