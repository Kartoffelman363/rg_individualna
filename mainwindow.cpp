#include "mainwindow.h"

#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow){
	ui->setupUi(this);
    connect(ui->lomljenkaWidget, &WidgetOpenGLDraw::lomljenkaSpremenjena,
        ui->predogledWidget, &WidgetPredogled::nastaviTocke);
    connect(ui->comboBoxOs, &QComboBox::currentIndexChanged, ui->lomljenkaWidget, &WidgetOpenGLDraw::nastaviOs);
    connect(ui->comboBoxOs, &QComboBox::currentIndexChanged, ui->predogledWidget, &WidgetPredogled::nastaviOs);
    connect(ui->doubleSpinBoxThMin, &QDoubleSpinBox::valueChanged, ui->predogledWidget, &WidgetPredogled::nastaviThMin);
    connect(ui->doubleSpinBoxThMax, &QDoubleSpinBox::valueChanged, ui->predogledWidget, &WidgetPredogled::nastaviThMax);
    connect(ui->doubleSpinBoxDTh,   &QDoubleSpinBox::valueChanged, ui->predogledWidget, &WidgetPredogled::nastaviDTh);
    connect(ui->doubleSpinBoxUMin,  &QDoubleSpinBox::valueChanged, ui->predogledWidget, &WidgetPredogled::nastaviUMin);
    connect(ui->doubleSpinBoxUMax,  &QDoubleSpinBox::valueChanged, ui->predogledWidget, &WidgetPredogled::nastaviUMax);
    connect(ui->doubleSpinBoxDU,    &QDoubleSpinBox::valueChanged, ui->predogledWidget, &WidgetPredogled::nastaviDU);

    ui->lomljenkaWidget->nastaviOs(ui->comboBoxOs->currentIndex());
    ui->predogledWidget->nastaviOs(ui->comboBoxOs->currentIndex());
    ui->predogledWidget->nastaviThMin(ui->doubleSpinBoxThMin->value());
    ui->predogledWidget->nastaviThMax(ui->doubleSpinBoxThMax->value());
    ui->predogledWidget->nastaviDTh(ui->doubleSpinBoxDTh->value());
    ui->predogledWidget->nastaviUMin(ui->doubleSpinBoxUMin->value());
    ui->predogledWidget->nastaviUMax(ui->doubleSpinBoxUMax->value());
    ui->predogledWidget->nastaviDU(ui->doubleSpinBoxDU->value());
}

MainWindow::~MainWindow(){
    delete ui;
}

void MainWindow::on_pushButtonPocisti_clicked() const {
    ui->lomljenkaWidget->pocisti();
}
