//
// Created by Aljaž Roglič on 24. 12. 2026.
//

#ifndef INDIVIDUALNA_WIDGETPREDOGLED_H
#define INDIVIDUALNA_WIDGETPREDOGLED_H
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLWidget>

#include <glm/glm.hpp>
#include <vector>

class WidgetPredogled  : public QOpenGLWidget {
    Q_OBJECT
public:
    explicit WidgetPredogled(QWidget* parent);

    ~WidgetPredogled() override;
public slots:
    void nastaviTocke(const std::vector<glm::vec3>& t);

private:
    QOpenGLFunctions_3_3_Core* gl;
	unsigned int id_sencilni_program;
    void PrevediSencilnike();
    void printProgramInfoLog(GLuint obj) const;
    void printShaderInfoLog(GLuint obj) const;

    GLuint id_VAO_vrtenina;
    GLuint id_VBO_vrtenina;

    std::vector<glm::vec3> tocke;
    bool mrezaSpremenjena = false;
    GLuint id_EBO_vrtenina = 0;
    GLsizei stIndeksov = 0;
protected:
    void paintGL() override;

    void initializeGL() override;

    void resizeGL(int w, int h) override;
};

#endif //INDIVIDUALNA_WIDGETPREDOGLED_H
