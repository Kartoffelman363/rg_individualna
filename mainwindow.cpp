#include "mainwindow.h"

#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow){
	ui->setupUi(this);
    connect(ui->lomljenkaWidget, &WidgetOpenGLDraw::lomljenkaSpremenjena,
        ui->predogledWidget, &WidgetPredogled::nastaviTocke);
}

MainWindow::~MainWindow(){
    delete ui;
}