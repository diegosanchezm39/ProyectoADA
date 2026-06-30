#include "mainwindow.h"
#include "./ui_mainwindow.h"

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

    // Validación: No podemos agregar piezas de tamaño cero
    if (w <= 0 || h <= 0) {
        return;
    }

    // 2. Guardar en nuestra estructura lógica de C++
    Pieza nuevaPieza = {contadorId, w, h};
    piezasDemandadas.push_back(nuevaPieza);

    // 3. Mostrar la pieza visualmente en la lista de la interfaz
    QString textoItem = QString("Pieza %1: %2 x %3").arg(contadorId).arg(w).arg(h);
    ui->listaPiezas->addItem(textoItem);

    // 4. Aumentar el ID para la próxima pieza
    contadorId++;
}

