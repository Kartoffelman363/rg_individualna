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

void WidgetPredogled::resizeGL(const int w, const int h) {
	gl->glViewport(0, 0, w, h);
}

void WidgetPredogled::paintGL() {
    gl->glClearColor(0.2f, 0.2f, 0.2f, 1);
	gl->glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	if (mrezaSpremenjena) {
		std::vector<glm::vec3> c = vzorciLomljenko(tocke, 0.0f, float(tocke.size()) - 1.0f, 0.1f);
		std::vector<Oglisce> V;
		std::vector<unsigned int> I;
		zgradiVrtenino(c, Os::Y, 0.0f, 360.0f, 10.0f, V, I);

		gl->glBindVertexArray(id_VAO_vrtenina);
		gl->glBindBuffer(GL_ARRAY_BUFFER, id_VBO_vrtenina);
		gl->glBufferData(GL_ARRAY_BUFFER, V.size() * sizeof(Oglisce), V.data(), GL_DYNAMIC_DRAW);
		gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, id_EBO_vrtenina);
		gl->glBufferData(GL_ELEMENT_ARRAY_BUFFER, I.size() * sizeof(unsigned int), I.data(), GL_DYNAMIC_DRAW);
		stIndeksov = static_cast<GLsizei>(I.size());
		mrezaSpremenjena = false;
	}

	gl->glUseProgram(id_sencilni_program);
	const glm::mat4 P = glm::perspective(glm::radians(45.f), static_cast<float>(width()) / height(), 0.1f, 100.f);
	const glm::mat4 Vm = glm::lookAt(glm::vec3(0, 1, 3), glm::vec3(0), glm::vec3(0, 1, 0));
	glm::mat4 PVM = P * Vm;
	gl->glUniformMatrix4fv(gl->glGetUniformLocation(id_sencilni_program, "PVM"), 1, GL_FALSE, glm::value_ptr(PVM));
	gl->glUniform1i(gl->glGetUniformLocation(id_sencilni_program, "vir_barve"), 2);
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
	gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, id_EBO_vrtenina);   // dokler je VAO vezan!
	gl->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Oglisce), (void*)offsetof(Oglisce, pos));
	gl->glEnableVertexAttribArray(0);
	gl->glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Oglisce), (void*)offsetof(Oglisce, norm));
	gl->glEnableVertexAttribArray(1);
	gl->glBindVertexArray(0);

	gl->glEnable(GL_DEPTH_TEST);

	const unsigned int err = gl->glGetError();
	if (err != 0) {
		std::cerr << "OpenGL init napaka: " << err << std::endl;
	}
}
