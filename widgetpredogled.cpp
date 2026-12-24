//
// Created by Aljaž Roglič on 24. 12. 2026.
//

#include "widgetpredogled.h"

#include <iostream>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <QOpenGLFunctions_3_3_Core>
#include <QtGlobal>
#if QT_VERSION >= 0x060000
#include <QOpenGLVersionFunctionsFactory>
#endif

#include <QtWidgets/QApplication>
#include <cstddef>
#include <QMouseEvent>

#include "helper.h"
#include "krivulje.h"

WidgetPredogled::WidgetPredogled(QWidget* parent) : QOpenGLWidget(parent) {
	setFocusPolicy(Qt::StrongFocus);
}

WidgetPredogled::~WidgetPredogled() {
	//počisti stanje
	gl->glDeleteVertexArrays(1,&id_VAO_vrtenina);
	gl->glDeleteBuffers(1,&id_VBO_vrtenina);
	gl->glDeleteBuffers(1,&id_EBO_vrtenina);
	gl->glDeleteProgram(id_sencilni_program);
}

void WidgetPredogled::nastaviTocke(const std::vector<glm::vec3>& t) {
    tocke = t;
    mrezaSpremenjena = true;
    update();
}
void WidgetPredogled::nastaviOs(int v) {
	os = static_cast<Os>(v);
	mrezaSpremenjena = true;
	update();
}
void WidgetPredogled::nastaviThMin(const double v) {
	thMin = static_cast<float>(v);
	mrezaSpremenjena = true;
	update();
}
void WidgetPredogled::nastaviThMax(const double v) {
	thMax = static_cast<float>(v);
	mrezaSpremenjena = true;
	update();
}
void WidgetPredogled::nastaviDTh(const double v) {
	dth = static_cast<float>(v);
	mrezaSpremenjena = true;
	update();
}
void WidgetPredogled::nastaviUMin(const double v) {
	uMin = static_cast<float>(v);
	mrezaSpremenjena = true;
	update();
}
void WidgetPredogled::nastaviUMax(const double v) {
	uMax = static_cast<float>(v);
	mrezaSpremenjena = true;
	update();
}
void WidgetPredogled::nastaviDU(const double v) {
	du = static_cast<float>(v);
	mrezaSpremenjena = true;
	update();
}

void WidgetPredogled::printProgramInfoLog(const GLuint obj) const {
	int infoLogLength = 0;
	gl->glGetProgramiv(obj, GL_INFO_LOG_LENGTH, &infoLogLength);
	if (infoLogLength > 0) {
		const std::unique_ptr<char[]> infoLog(new char[infoLogLength]);
		int charsWritten = 0;
		gl->glGetProgramInfoLog(obj, infoLogLength, &charsWritten, infoLog.get());
		std::cerr << infoLog.get() << std::endl;
	}
}

void WidgetPredogled::printShaderInfoLog(const GLuint obj) const {
	int infoLogLength = 0;
	gl->glGetShaderiv(obj, GL_INFO_LOG_LENGTH, &infoLogLength);
	if (infoLogLength > 0) {
		const std::unique_ptr<char[]> infoLog(new char[infoLogLength]);
		int charsWritten = 0;
		gl->glGetShaderInfoLog(obj, infoLogLength, &charsWritten, infoLog.get());
		std::cerr << infoLog.get() << std::endl;
	}
}

void WidgetPredogled::PrevediSencilnike() {
    id_sencilni_program = gl->glCreateProgram();

	{  // vhod v senčilnik oglišč je in_Pos, izhod pa gl_Position (rezervirana beseda)
        const auto vs = gl->glCreateShader(GL_VERTEX_SHADER);
		const auto vss = Helper::PreberiDatoteko(":/shaders/vvrtenina.vert");
        std::cout << vss <<std::endl;
		const auto vssc = vss.c_str();
        gl->glShaderSource(vs, 1, &vssc, nullptr);
        gl->glCompileShader(vs);
		printShaderInfoLog(vs);
        gl->glAttachShader(id_sencilni_program, vs);
	}

	{  // out_Color je barva, ki bo prišla do zaslona
        const auto fs = gl->glCreateShader(GL_FRAGMENT_SHADER);
        const auto fss = Helper::PreberiDatoteko(":/shaders/fvrtenina.frag");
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

void WidgetPredogled::resizeGL(const int w, const int h) {
	gl->glViewport(0, 0, w, h);
}

void WidgetPredogled::paintGL() {
    gl->glClearColor(0.2f, 0.2f, 0.2f, 1);
	gl->glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	if (mrezaSpremenjena) {
		const std::vector<glm::vec3> c = vzorciLomljenko(tocke, uMin, uMax, du);
		std::vector<Oglisce> V;
		std::vector<unsigned int> I;
		zgradiVrtenino(c, os, thMin, thMax, dth, V, I);

		gl->glBindVertexArray(id_VAO_vrtenina);
		gl->glBindBuffer(GL_ARRAY_BUFFER, id_VBO_vrtenina);
		gl->glBufferData(GL_ARRAY_BUFFER, V.size() * sizeof(Oglisce), V.data(), GL_DYNAMIC_DRAW);
		gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, id_EBO_vrtenina);
		gl->glBufferData(GL_ELEMENT_ARRAY_BUFFER, I.size() * sizeof(unsigned int), I.data(), GL_DYNAMIC_DRAW);
		stIndeksov = static_cast<GLsizei>(I.size());
		mrezaSpremenjena = false;
	}

	gl->glUseProgram(id_sencilni_program);
	const GLuint p = id_sencilni_program;

	glm::mat4 model(1.0f);

	glm::mat4 view(1.0f);
	view = glm::rotate(view, glm::radians(-kamRot.y), glm::vec3(1.0f, 0.0f, 0.0f));
	view = glm::rotate(view, glm::radians(-kamRot.x), glm::vec3(0.0f, 1.0f, 0.0f));
	view = glm::translate(view, -kamPoz);

	glm::mat4 proj = glm::perspective(glm::radians(60.0f), float(width()) / height(), 0.01f, 1000.0f);
	gl->glUniformMatrix4fv(gl->glGetUniformLocation(p, "model"),      1, GL_FALSE, glm::value_ptr(model));
	gl->glUniformMatrix4fv(gl->glGetUniformLocation(p, "view"),       1, GL_FALSE, glm::value_ptr(view));
	gl->glUniformMatrix4fv(gl->glGetUniformLocation(p, "projection"), 1, GL_FALSE, glm::value_ptr(proj));

	// luc
	gl->glUniform3fv(gl->glGetUniformLocation(p, "lightPos"), 1, glm::value_ptr(kamPoz));
	gl->glUniform3fv(gl->glGetUniformLocation(p, "viewPos"),  1, glm::value_ptr(kamPoz));

	gl->glUniform3f(gl->glGetUniformLocation(p, "I_a"), 1.0f, 1.0f, 1.0f);
	gl->glUniform3f(gl->glGetUniformLocation(p, "I_p"), 1.0f, 1.0f, 1.0f);
	gl->glUniform3f(gl->glGetUniformLocation(p, "R_a"), 0.15f, 0.15f, 0.15f);
	gl->glUniform3f(gl->glGetUniformLocation(p, "R_d"), 0.90f, 0.90f, 0.90f);
	gl->glUniform3f(gl->glGetUniformLocation(p, "R_s"), 0.50f, 0.50f, 0.50f);
	gl->glUniform1f(gl->glGetUniformLocation(p, "n_s"), 32.0f);

	gl->glBindVertexArray(id_VAO_vrtenina);
	gl->glDrawElements(GL_TRIANGLES, stIndeksov, GL_UNSIGNED_INT, nullptr);
}

void WidgetPredogled::initializeGL() {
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

	gl->glGenVertexArrays(1, &id_VAO_vrtenina);
	gl->glGenBuffers(1, &id_VBO_vrtenina);
	gl->glGenBuffers(1, &id_EBO_vrtenina);
	gl->glBindVertexArray(id_VAO_vrtenina);
	gl->glBindBuffer(GL_ARRAY_BUFFER, id_VBO_vrtenina);
	gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, id_EBO_vrtenina);
	gl->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Oglisce), reinterpret_cast<void *>(offsetof(Oglisce, pos)));
	gl->glEnableVertexAttribArray(0);
	gl->glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Oglisce), reinterpret_cast<void *>(offsetof(Oglisce, norm)));
	gl->glEnableVertexAttribArray(1);
	gl->glBindVertexArray(0);

	gl->glEnable(GL_DEPTH_TEST);

	const unsigned int err = gl->glGetError();
	if (err != 0) {
		std::cerr << "OpenGL init napaka: " << err << std::endl;
	}
}

static glm::vec3 naprej(const float y, const float p, const float k) {
	return glm::vec3(-std::sin(y) * std::cos(p), std::sin(p), -std::cos(y) * std::cos(p)) * k;
}

static glm::vec3 desno(const float y, const float p, const float k) {
	return glm::vec3(std::cos(y), 0.0f, -std::sin(y)) * k;
}

void WidgetPredogled::mousePressEvent(QMouseEvent* event) {
	miskaKlikPos = event->position();
}

void WidgetPredogled::mouseMoveEvent(QMouseEvent *event) {
	const QPointF diff = event->position() - miskaKlikPos;
	miskaKlikPos = event->position();

	if (event->buttons() & Qt::LeftButton) {
		kamRot.x -= static_cast<float>(diff.x()) * 0.3f;
		kamRot.y -= static_cast<float>(diff.y()) * 0.3f;
		kamRot.y = glm::clamp(kamRot.y, -90.0f, 90.0f);
		update();
	} else if (event->buttons() & Qt::RightButton) {
		const float yaw = glm::radians(kamRot.x);
		const float pitch = glm::radians(kamRot.y);
		kamPoz -= desno(yaw, pitch, static_cast<float>(diff.x()) * 0.01f);
		kamPoz.y += static_cast<float>(diff.y()) * 0.01f;
		update();
	}
}

void WidgetPredogled::keyPressEvent(QKeyEvent* event) {
	constexpr float korak = 0.2f;
	const float yaw = glm::radians(kamRot.x);
	const float pitch = glm::radians(kamRot.y);
	switch (event->key()) {
		case Qt::Key_W: kamPoz += naprej(yaw, pitch, korak); break;
		case Qt::Key_S: kamPoz -= naprej(yaw, pitch, korak); break;
		case Qt::Key_A: kamPoz -= desno(yaw, pitch, korak);  break;
		case Qt::Key_D: kamPoz += desno(yaw, pitch, korak);  break;
		case Qt::Key_Q: kamPoz.y -= korak; break;
		case Qt::Key_E: kamPoz.y += korak; break;
		default: return;
	}
	update();
}