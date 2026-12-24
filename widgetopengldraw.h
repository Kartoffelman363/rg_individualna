#ifndef WIDGETOPENGLDRAW_H
#define WIDGETOPENGLDRAW_H
#include <QOpenGLWidget>
#include <QOpenGLFunctions_3_3_Core>

#include <glm/glm.hpp>
#include <vector>

#include "krivulje.h"

class WidgetOpenGLDraw : public QOpenGLWidget{
    Q_OBJECT
public:
    explicit WidgetOpenGLDraw(QWidget* parent);

	~WidgetOpenGLDraw() override;
	void pocisti();
public slots:
    void nastaviOs(int i);
private:
	void PrevediSencilnike();
	void printProgramInfoLog(GLuint obj) const;
	void printShaderInfoLog(GLuint obj) const;

	glm::vec3 zaslonVScena(QPointF p) const;
	int najblizjaTocka(QPointF p, float marza) const;

    QOpenGLFunctions_3_3_Core* gl{};
	unsigned int id_sencilni_program{};

	QPointF miskaKlikPos;

	//Lomljenka
	std::vector<glm::vec3> lomljenka;
	GLuint id_VAO_lomljenka{};
	GLuint id_VBO_lomljenka{};
	GLuint id_VAO_os{};
	GLuint id_VBO_os{};
	Os os = Os::Y;
	bool sprememba = false;
	const float marzaIzbireTocke = 10.0f;
	void posodobiLomljenka();
protected:
    void paintGL() override;

    void initializeGL() override;
    void resizeGL(int w, int h) override;

    void mousePressEvent(QMouseEvent *event)override;
    //void mouseReleaseEvent(QMouseEvent *event)override;
    //void mouseDoubleClickEvent(QMouseEvent *event)override;
    // v UI editor mouse tracking nastavi na true! focus policy na strong!
    void mouseMoveEvent(QMouseEvent *event)override;
    //virtual void wheelEvent(QWheelEvent *event)override;
    void keyPressEvent(QKeyEvent *event)override;
    //virtual void keyReleaseEvent(QKeyEvent *event)override;
signals:
	void lomljenkaSpremenjena(const std::vector<glm::vec3>& tocke);

public slots:

};

#endif // WIDGETOPENGLDRAW_H
