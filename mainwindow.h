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

public slots:
	void on_pushButtonPocisti_clicked() const;

private:
	Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
