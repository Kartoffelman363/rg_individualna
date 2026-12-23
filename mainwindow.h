#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "glm/vec3.hpp"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow{
	Q_OBJECT

public:
	explicit MainWindow(QWidget *parent = 0);
	~MainWindow() override;

private slots:
	void on_pushButtonNaloziObjekt_clicked();

private:
	Ui::MainWindow *ui;

    float obj_offset = 0.f;
	int obj_color_idx = 0;
};

#endif // MAINWINDOW_H
