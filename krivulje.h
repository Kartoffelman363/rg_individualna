//
// Created by Aljaž Roglič on 24. 12. 2026.
//

#ifndef INDIVIDUALNA_KRIVULJE_H
#define INDIVIDUALNA_KRIVULJE_H

#include <QOpenGLWidget>
#include "glm/glm.hpp"
#include <vector>

constexpr float napaka_pri_deljenju = 0.0001f;

enum class Os {
    X,
    Y,
    Z
};

struct Oglisce { glm::vec3 pos; glm::vec3 norm; };
std::vector<glm::vec3> vzorciLomljenko(const std::vector<glm::vec3>& P, float uMin, float uMax, float du);
glm::mat3 rotacija(Os os, float kot);
void zgradiVrtenino(const std::vector<glm::vec3>& c, Os os, float thMin, float thMax, float dth, std::vector<Oglisce>& V, std::vector<GLuint>& I);

#endif //INDIVIDUALNA_KRIVULJE_H
