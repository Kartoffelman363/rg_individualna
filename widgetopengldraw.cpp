#include "widgetopengldraw.h"
#include <iostream>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <QOpenGLFunctions_3_3_Core>
#include <QtGlobal>
#if QT_VERSION >= 0x060000
#include <QOpenGLVersionFunctionsFactory>
#endif

#include <QApplication>
#include <QFile>
#include <QMouseEvent>

#include "helper.h"
#include "krivulje.h"

void WidgetOpenGLDraw::posodobiLomljenka() {
	sprememba = true;
	emit lomljenkaSpremenjena(lomljenka);
}

WidgetOpenGLDraw::WidgetOpenGLDraw(QWidget *parent) : QOpenGLWidget(parent) {
	setFocusPolicy(Qt::StrongFocus);
}

WidgetOpenGLDraw::~WidgetOpenGLDraw() {
	//počisti stanje
    gl->glDeleteVertexArrays(1,&id_VAO_lomljenka);
	gl->glDeleteBuffers(1,&id_VBO_lomljenka);
	gl->glDeleteVertexArrays(1,&id_VAO_os);
	gl->glDeleteBuffers(1,&id_VBO_os);
	gl->glDeleteProgram(id_sencilni_program);
}

void WidgetOpenGLDraw::pocisti() {
	lomljenka.clear();
	posodobiLomljenka();
	update();
}

void WidgetOpenGLDraw::nastaviOs(int i) {
	os = static_cast<Os>(i);
	update();
}

void WidgetOpenGLDraw::printProgramInfoLog(const GLuint obj) const {
    int infoLogLength = 0;
    gl->glGetProgramiv(obj, GL_INFO_LOG_LENGTH, &infoLogLength);
    if (infoLogLength > 0) {
        const std::unique_ptr<char[]> infoLog(new char[infoLogLength]);
        int charsWritten = 0;
        gl->glGetProgramInfoLog(obj, infoLogLength, &charsWritten, infoLog.get());
        std::cerr << infoLog.get() << std::endl;
    }
}

void WidgetOpenGLDraw::printShaderInfoLog(const GLuint obj) const {
    int infoLogLength = 0;
    gl->glGetShaderiv(obj, GL_INFO_LOG_LENGTH, &infoLogLength);
    if (infoLogLength > 0) {
		const std::unique_ptr<char[]> infoLog(new char[infoLogLength]);
		int charsWritten = 0;
        gl->glGetShaderInfoLog(obj, infoLogLength, &charsWritten, infoLog.get());
        std::cerr << infoLog.get() << std::endl;
	}
}

void WidgetOpenGLDraw::PrevediSencilnike() {
    id_sencilni_program = gl->glCreateProgram();

	{  // vhod v senčilnik oglišč je in_Pos, izhod pa gl_Position (rezervirana beseda)
        const auto vs = gl->glCreateShader(GL_VERTEX_SHADER);
		const auto vss = Helper::PreberiDatoteko(":/shaders/vsencilnik.vert");
        std::cout << vss <<std::endl;
		const auto vssc = vss.c_str();
        gl->glShaderSource(vs, 1, &vssc, nullptr);
        gl->glCompileShader(vs);
		printShaderInfoLog(vs);
        gl->glAttachShader(id_sencilni_program, vs);
	}

	{  // out_Color je barva, ki bo prišla do zaslona
        const auto fs = gl->glCreateShader(GL_FRAGMENT_SHADER);
        const auto fss = Helper::PreberiDatoteko(":/shaders/fsencilnik.frag");
        std::cout << fss << std::endl;
		const auto fssc = fss.c_str();
        gl->glShaderSource(fs, 1, &fssc, nullptr);
        gl->glCompileShader(fs);
		printShaderInfoLog(fs);
        gl->glAttachShader(id_sencilni_program, fs);
	}

    gl->glLinkProgram(id_sencilni_program);
	printProgramInfoLog(id_sencilni_program);
}

void WidgetOpenGLDraw::initializeGL() {
	// naložimo funkcije za OpenGL
    std::cout << "OpenGL context version: "<< context()->format().majorVersion() <<"." <<context()->format().minorVersion()<<std::endl;

//  ali uporabljate najnovejši QT6 ali 5
#if QT_VERSION >= 0x060000
    gl=QOpenGLVersionFunctionsFactory::get<QOpenGLFunctions_3_3_Core>(context());
#else
    gl=context()->versionFunctions<QOpenGLFunctions_3_3_Core>();
#endif

    if (!gl) {
        std::cerr << "Could not obtain required OpenGL context version";
        QApplication::exit(1);
    }

    std::cout << gl->glGetString(GL_VENDOR) << std::endl;
    std::cout << gl->glGetString(GL_VERSION) << std::endl;
    std::cout << gl->glGetString(GL_RENDERER) << std::endl;

	PrevediSencilnike();

	gl->glGenVertexArrays(1, &id_VAO_lomljenka);
	gl->glGenBuffers(1, &id_VBO_lomljenka);
	gl->glBindVertexArray(id_VAO_lomljenka);
	gl->glBindBuffer(GL_ARRAY_BUFFER, id_VBO_lomljenka);
	gl->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), nullptr);
	gl->glEnableVertexAttribArray(0);
	gl->glBindVertexArray(0);

	const glm::vec3 osi[] = {
		{-1, 0, 0}, {1, 0, 0}, // x
		{0, -1, 0}, {0, 1, 0}, // y
		{0,  0, 0} // z
	};
	gl->glGenVertexArrays(1, &id_VAO_os);
	gl->glGenBuffers(1, &id_VBO_os);
	gl->glBindVertexArray(id_VAO_os);
	gl->glBindBuffer(GL_ARRAY_BUFFER, id_VBO_os);
	gl->glBufferData(GL_ARRAY_BUFFER, sizeof(osi), osi, GL_STATIC_DRAW);
	gl->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), nullptr);
	gl->glEnableVertexAttribArray(0);
	gl->glBindVertexArray(0);

	gl->glEnable(GL_DEPTH_TEST);

	const unsigned int err = gl->glGetError();
	if (err != 0) {
		std::cerr << "OpenGL init napaka: " << err << std::endl;
	}
}

void WidgetOpenGLDraw::resizeGL(const int w, const int h) {
    gl->glViewport(0, 0, w, h);
}

void WidgetOpenGLDraw::paintGL() {
    gl->glClearColor(0.2f, 0.2f, 0.2f, 1);
    gl->glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	const auto locVir = gl->glGetUniformLocation(id_sencilni_program, "vir_barve");
	const auto locBarva = gl->glGetUniformLocation(id_sencilni_program, "solid_color");

    gl->glUseProgram(id_sencilni_program);
	glm::mat4 PVM(1.0f);
	gl->glUniformMatrix4fv(gl->glGetUniformLocation(id_sencilni_program, "PVM"),
						   1, GL_FALSE, glm::value_ptr(PVM));
	gl->glUniform1i(locVir, 4);

	gl->glBindVertexArray(id_VAO_os);
	gl->glUniform3f(locBarva, 0.8f, 0.1f, 0.1f);
	switch (os) {
		case Os::X: gl->glDrawArrays(GL_LINES, 0, 2); break;
		case Os::Y: gl->glDrawArrays(GL_LINES, 2, 2); break;
		case Os::Z:
			gl->glPointSize(6.0f);
			gl->glDrawArrays(GL_POINTS, 4, 1);
			break;
	}

	gl->glBindVertexArray(id_VAO_lomljenka);
	if (sprememba) {
		gl->glBindBuffer(GL_ARRAY_BUFFER, id_VBO_lomljenka);
		gl->glBufferData(GL_ARRAY_BUFFER, lomljenka.size() * sizeof(glm::vec3),
						 lomljenka.data(), GL_DYNAMIC_DRAW);
		sprememba = false;
	}

	gl->glDisable(GL_DEPTH_TEST);
	gl->glUniform3f(locBarva, 1.0f, 1.0f, 1.0f);
	gl->glDrawArrays(GL_LINE_STRIP, 0, static_cast<GLsizei>(lomljenka.size()));
	gl->glPointSize(8.0f);
	gl->glUniform3f(locBarva, 1.0f, 0.0f, 0.0f);
	gl->glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(lomljenka.size()));

    const unsigned int err = gl->glGetError();
	if (err != 0) {
		std::cerr << "OpenGL napaka: " << err << std::endl;
    }
}

glm::vec3 WidgetOpenGLDraw::zaslonVScena(const QPointF p) const {
	const float x = 2.0f * p.x() / width()  - 1.0f;
	const float y = 1.0f - 2.0f * p.y() / height(); // kontra
	return {x, y, 0.0f};
}

int WidgetOpenGLDraw::najblizjaTocka(const QPointF p, const float marza) const {
	int najblizja = -1;
	float dMin = marza;
	for (int i = 0; i < static_cast<int>(lomljenka.size()); ++i) {
		const float xs = (lomljenka[i].x + 1.0f) * 0.5f * static_cast<float>(width());
		const float ys = (1.0f - lomljenka[i].y) * 0.5f * static_cast<float>(height());
		const auto d = static_cast<float>(std::hypot(xs - p.x(), ys - p.y()));
		if (d < dMin) {
			dMin = d; najblizja = i;
		}
	}
	return najblizja;
}

void WidgetOpenGLDraw::mousePressEvent(QMouseEvent* event) {
	miskaKlikPos = event->position();
	const bool shift_pressed = event->modifiers() & Qt::ShiftModifier;
	if (event->button() == Qt::LeftButton) {
		if (shift_pressed) {
			const int i = najblizjaTocka(miskaKlikPos, marzaIzbireTocke);
			if (i >= 0) {
				lomljenka.erase(lomljenka.begin() + i);
			}
		} else {
			lomljenka.push_back(zaslonVScena(miskaKlikPos));
		}
		posodobiLomljenka();
		update();
	}
}

void WidgetOpenGLDraw::mouseMoveEvent(QMouseEvent *event) {
}

void WidgetOpenGLDraw::keyPressEvent(QKeyEvent* event) {
}