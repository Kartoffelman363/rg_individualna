#include "mainwindow.h"

#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow){
	ui->setupUi(this);
}

MainWindow::~MainWindow(){
    delete ui;
}

void MainWindow::on_pushButtonNaloziObjekt_clicked(){
    ui->widget->setFocus();   // give keyboard focus back to the 3D view (otherwise WASD goes to the button)
}
