#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <chrono>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Inicializar el lienzo de dibujo
    scene = new QGraphicsScene(this);
    ui->areaDibujo->setScene(scene);

    // Aplicar estilo
    this->setStyleSheet(
        "QMainWindow { background-color: #C0C0C0; }"

        /* 1. Letra y formato*/
        "QWidget { font-family: 'MS Sans Serif', Arial; font-size: 10px; color: black; }"

        "QGroupBox { "
        "border-top: 2px solid white; border-left: 2px solid white; "
        "border-bottom: 2px solid #808080; border-right: 2px solid #808080; "
        "margin-top: 22px; " /* Espacio para que quepa la barra azul */
        "}"

        /* 2. Titulos azules */
        "QGroupBox::title { "
        "subcontrol-origin: margin; subcontrol-position: top left; "
        "background-color: #000080; color: white; font-weight: bold; "
        "padding: 3px 10px; margin-left: 2px; "
        "}"

        "QSpinBox, QListWidget, QGraphicsView { "
        "background-color: white; color: black; "
        "border-top: 2px solid #808080; border-left: 2px solid #808080; "
        "border-bottom: 2px solid white; border-right: 2px solid white; "
        "}"

        "QSpinBox::up-button, QSpinBox::down-button { "
        "background-color: #C0C0C0; "
        "border-top: 2px solid white; border-left: 2px solid white; "
        "border-bottom: 2px solid #808080; border-right: 2px solid #808080; "
        "width: 16px; "
        "}"
        "QSpinBox::up-button:pressed, QSpinBox::down-button:pressed { "
        "border-top: 2px solid #808080; border-left: 2px solid #808080; "
        "border-bottom: 2px solid white; border-right: 2px solid white; "
        "}"
        "QSpinBox::up-arrow { image: none; border-left: 3px solid transparent; border-right: 3px solid transparent; border-bottom: 4px solid black; width: 0px; height: 0px; }"
        "QSpinBox::down-arrow { image: none; border-left: 3px solid transparent; border-right: 3px solid transparent; border-top: 4px solid black; width: 0px; height: 0px; }"

        "QPushButton { "
        "background-color: #C0C0C0; color: black; "
        "border-top: 2px solid white; border-left: 2px solid white; "
        "border-bottom: 2px solid #808080; border-right: 2px solid #808080; "
        "padding: 5px; "
        "}"

        "QPushButton:pressed { "
        "border-top: 2px solid #808080; border-left: 2px solid #808080; "
        "border-bottom: 2px solid white; border-right: 2px solid white; "
        "}"

        "QScrollBar:vertical { background: #C0C0C0; width: 16px; margin: 16px 0 16px 0; }"
        "QScrollBar::handle:vertical { background: #C0C0C0; border-top: 2px solid white; border-left: 2px solid white; border-bottom: 2px solid #808080; border-right: 2px solid #808080; min-height: 20px; }"
        "QScrollBar::add-line:vertical { background: #C0C0C0; border-top: 2px solid white; border-left: 2px solid white; border-bottom: 2px solid #808080; border-right: 2px solid #808080; height: 16px; subcontrol-position: bottom; subcontrol-origin: margin; }"
        "QScrollBar::sub-line:vertical { background: #C0C0C0; border-top: 2px solid white; border-left: 2px solid white; border-bottom: 2px solid #808080; border-right: 2px solid #808080; height: 16px; subcontrol-position: top; subcontrol-origin: margin; }"

        "QScrollBar:horizontal { background: #C0C0C0; height: 16px; margin: 0 16px 0 16px; }"
        "QScrollBar::handle:horizontal { background: #C0C0C0; border-top: 2px solid white; border-left: 2px solid white; border-bottom: 2px solid #808080; border-right: 2px solid #808080; min-width: 20px; }"
        "QScrollBar::add-line:horizontal { background: #C0C0C0; border-top: 2px solid white; border-left: 2px solid white; border-bottom: 2px solid #808080; border-right: 2px solid #808080; width: 16px; subcontrol-position: right; subcontrol-origin: margin; }"
        "QScrollBar::sub-line:horizontal { background: #C0C0C0; border-top: 2px solid white; border-left: 2px solid white; border-bottom: 2px solid #808080; border-right: 2px solid #808080; width: 16px; subcontrol-position: left; subcontrol-origin: margin; }"
        );

    // Titulo de la ventana
    this->setWindowTitle("Proyecto ADA - Optimizacion de Empaquetamiento");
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

    // Hacer que la lista baje automaticamente hasta el ultimo elemento
    ui->listaPiezas->scrollToBottom();

    // 4. Aumentar el ID para la próxima pieza
    contadorId++;
}

void MainWindow::on_btnEjecutarFFD_clicked()
{
    if (piezasDemandadas.empty()) return; // No hay nada que empacar

    int anchoPlaca = ui->spinAnchoPlaca->value();
    int altoPlaca = ui->spinAltoPlaca->value();

    if (anchoPlaca <= 0 || altoPlaca <= 0) return;

    auto inicio = std::chrono::high_resolution_clock::now();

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

    auto fin = std::chrono::high_resolution_clock::now();
    auto duracion = std::chrono::duration_cast<std::chrono::milliseconds>(fin - inicio).count();

    ui->lblTiempo->setText(QString("Tiempo de ejecucion: %1 ms").arg(duracion));

    // Calcular resultados numericos para la interfaz
    int cantidadPlacas = placasUsadas.size();
    long long areaTotalPlacas = (long long)cantidadPlacas * anchoPlaca * altoPlaca;
    double porcentajeDesperdicio = 100.0 * (1.0 - ((double)areaTotalPiezas / areaTotalPlacas));

    // Mostrar en las etiquetas
    ui->lblPlacas->setText(QString("Placas utilizadas: %1").arg(cantidadPlacas));
    ui->lblDesperdicio->setText(QString("Desperdicio: %1 %").arg(porcentajeDesperdicio, 0, 'f', 2));

    // Mandar a renderizar la distribucion
    dibujarPlacas(placasUsadas);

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

void MainWindow::resolverBacktracking(int indicePieza, std::vector<Placa2D>& placasActuales, int anchoPlaca, int altoPlaca, const std::vector<Pieza>& piezas)
{
    // 1. Condicion de parada: Ya ubicamos todas las piezas
    if (indicePieza == piezas.size()) {
        if (placasActuales.size() < mejorSolucionBacktracking) {
            mejorSolucionBacktracking = placasActuales.size();
            mejoresPlacasBacktracking = placasActuales;
        }
        return;
    }

    // 2. Poda: Si ya usamos mas placas que la mejor solucion conocida, abortamos esta rama
    if (placasActuales.size() >= mejorSolucionBacktracking) {
        return;
    }

    Pieza piezaActual = piezas[indicePieza];

    // 3. Intentar colocar la pieza en las placas ya abiertas
    for (size_t i = 0; i < placasActuales.size(); ++i) {
        int posX, posY;
        if (placasActuales[i].cabePieza(piezaActual.id, piezaActual.ancho, piezaActual.alto, posX, posY)) {
            // Hacer el movimiento
            placasActuales[i].piezasUbicadas.push_back({piezaActual.id, posX, posY, piezaActual.ancho, piezaActual.alto});

            // Llamada recursiva al siguiente nivel
            resolverBacktracking(indicePieza + 1, placasActuales, anchoPlaca, altoPlaca, piezas);

            // Deshacer el movimiento (El famoso "Backtrack")
            placasActuales[i].piezasUbicadas.pop_back();
        }
    }

    // 4. Intentar abrir una nueva placa (si la poda lo permite)
    if (placasActuales.size() + 1 < mejorSolucionBacktracking) {
        Placa2D nuevaPlaca{anchoPlaca, altoPlaca, {}};
        nuevaPlaca.piezasUbicadas.push_back({piezaActual.id, 0, 0, piezaActual.ancho, piezaActual.alto});
        placasActuales.push_back(nuevaPlaca);

        resolverBacktracking(indicePieza + 1, placasActuales, anchoPlaca, altoPlaca, piezas);

        placasActuales.pop_back(); // Deshacer
    }
}

void MainWindow::on_btnEjecutarBacktracking_clicked()
{
    if (piezasDemandadas.empty()) return;

    int anchoPlaca = ui->spinAnchoPlaca->value();
    int altoPlaca = ui->spinAltoPlaca->value();
    if (anchoPlaca <= 0 || altoPlaca <= 0) return;

    // Iniciar cronometro
    auto inicio = std::chrono::high_resolution_clock::now();

    // Resetear variables globales para una ejecucion limpia
    mejorSolucionBacktracking = 999999;
    mejoresPlacasBacktracking.clear();
    std::vector<Placa2D> placasIniciales;

    // Disparar la recursividad desde la pieza 0
    resolverBacktracking(0, placasIniciales, anchoPlaca, altoPlaca, piezasDemandadas);

    // Detener cronometro
    auto fin = std::chrono::high_resolution_clock::now();
    auto duracion = std::chrono::duration_cast<std::chrono::milliseconds>(fin - inicio).count();

    // Calcular el area total para el desperdicio
    int areaTotalPiezas = 0;
    for (const auto& pieza : piezasDemandadas) {
        areaTotalPiezas += pieza.area();
    }

    int cantidadPlacas = mejoresPlacasBacktracking.size();
    long long areaTotalPlacas = (long long)cantidadPlacas * anchoPlaca * altoPlaca;
    double porcentajeDesperdicio = 100.0 * (1.0 - ((double)areaTotalPiezas / areaTotalPlacas));

    // Mostrar resultados en los Labels
    ui->lblPlacas->setText(QString("Placas utilizadas: %1").arg(cantidadPlacas));
    ui->lblDesperdicio->setText(QString("Desperdicio: %1 %").arg(porcentajeDesperdicio, 0, 'f', 2));
    ui->lblTiempo->setText(QString("Tiempo de ejecucion: %1 ms").arg(duracion));

    // Dibujar el resultado perfecto
    dibujarPlacas(mejoresPlacasBacktracking);

}
void MainWindow::on_btnLimpiar_clicked()
{
    // Limpiamos la memoria logica y la lista visual
    piezasDemandadas.clear();
    ui->listaPiezas->clear();

    // Limpiamos el dibujo de las placas
    scene->clear();

    // Reseteamos las etiquetas a cero
    ui->lblPlacas->setText("Placas utilizadas: 0");
    ui->lblDesperdicio->setText("Desperdicio: 0.00 %");
    ui->lblTiempo->setText("Tiempo de ejecucion: 0 ms");

    // Reiniciar el identificador de las piezas
    contadorId = 1;
}

void MainWindow::on_btnGenerarAleatorios_clicked()
{
    int cantidad = ui->spinCantidadAleatoria->value();
    if (cantidad <= 0) return;

    // 1. Limpiamos listas antes de generar masivamente
    piezasDemandadas.clear();
    ui->listaPiezas->clear();

    // 2. Generar piezas aleatorias
    for (int i = 0; i < cantidad; ++i) {
        // Genera un ancho y alto aleatorio entre 10 y 60
        int w = (rand() % 51) + 10;
        int h = (rand() % 51) + 10;

        Pieza nuevaPieza = {contadorId, w, h};
        piezasDemandadas.push_back(nuevaPieza);

        // Proteccion visual: Si generas un millon de piezas, agregar texto a la lista
        // congelara la interfaz de Qt. Solo listamos visualmente si son menos de 1000.
        if (cantidad <= 1000) {
            QString textoItem = QString("Pieza %1: %2 x %3").arg(contadorId).arg(w).arg(h);
            ui->listaPiezas->addItem(textoItem);
        }

        contadorId++;
    }

    // Mensaje de confirmacion para casos masivos
    if (cantidad > 1000) {
        ui->listaPiezas->addItem(QString("¡Exito! %1 piezas cargadas en memoria interna.").arg(cantidad));
    }
}
