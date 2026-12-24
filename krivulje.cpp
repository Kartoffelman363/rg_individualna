//
// Created by Aljaž Roglič on 24. 12. 2026.
//

#include "krivulje.h"
#include <cmath>
#include <algorithm>
#include <glm/ext.hpp>

static glm::vec3 tockaLomljenke(const std::vector<glm::vec3>& P, float u) {
    const int n = static_cast<int>(P.size());
    int i = static_cast<int>(std::floor(u));
    i = std::clamp(i, 0, n - 2);
    const float t = u - static_cast<float>(i);
    return (1.0f - t) * P[i] + t * P[i + 1];
}

std::vector<glm::vec3> vzorciLomljenko(const std::vector<glm::vec3>& P, float uMin, float uMax, float du) {
    std::vector<glm::vec3> c;
    if (P.size() < 2 || du <= 0.0f) {
        return c;
    }

    const float uKonec = static_cast<float>(P.size() - 1);
    uMin = std::clamp(uMin, 0.0f, uKonec);
    uMax = std::clamp(uMax, 0.0f, uKonec);
    if (uMax <= uMin) {
        return c;
    }

    const int L = static_cast<int>(std::ceil((uMax - uMin) / du - napaka_pri_deljenju));
    c.reserve(L + 1);
    for (int l = 0; l <= L; ++l) {
        const float u = std::min(uMin + l * du, uMax);
        c.push_back(tockaLomljenke(P, u));
    }
    return c;
}

glm::mat3 rotacija(const Os os, const float kot) {
    const float c = std::cos(kot), s = std::sin(kot);
    switch (os) {
        case Os::X:
            return {1, 0, 0, 0, c, s, 0, -s, c};
        case Os::Y:
            return {c, 0, -s, 0, 1, 0, s, 0, c};
        case Os::Z:
            return {c, s, 0, -s, c, 0, 0, 0, 1};
        default:
            return glm::mat3(1);
    }
}

void zgradiVrtenino(const std::vector<glm::vec3>& c, const Os os, const float thMin, const float thMax, const float dth, std::vector<Oglisce>& V, std::vector<GLuint>& I) {
    V.clear();
    I.clear();
    const int L = static_cast<int>(c.size());
    if (L < 2 || dth <= 0.0f || thMax <= thMin) {
        return;
    }

    const int K = static_cast<int>(std::ceil((thMax - thMin) / dth - 1e-4f));

    // mreza tock
    V.reserve((K + 1) * L);
    for (int k = 0; k <= K; ++k) {
        const float th = std::min(thMin + k * dth, thMax);
        const glm::mat3 R = rotacija(os, glm::radians(th));
        for (int l = 0; l < L; ++l)
            V.push_back({ R * c[l], glm::vec3(0.0f) });
    }

    // trikotniki
    I.reserve(K * (L - 1) * 6);
    for (int k = 0; k < K; ++k) {
        for (int l = 0; l < L - 1; ++l) {
            const unsigned int a = k * L + l;
            const unsigned int b = (k + 1) * L + l;
            const unsigned int cc = (k + 1) * L + l + 1;
            const unsigned int d = k * L + l + 1;
            I.insert(I.end(), { a, b, cc,   a, cc, d });
        }
    }

    // normale
    for (size_t t = 0; t < I.size(); t += 3) {
        Oglisce& A = V[I[t]];
        Oglisce& B = V[I[t + 1]];
        Oglisce& C = V[I[t + 2]];
        const glm::vec3 n = glm::cross(B.pos - A.pos, C.pos - A.pos);
        A.norm += n;  B.norm += n;  C.norm += n;
    }
    for (Oglisce& v : V) {
        const float len = glm::length(v.norm);
        v.norm = (len > 0.00000001f) ? v.norm / len : glm::vec3(0.0f);
    }
}
