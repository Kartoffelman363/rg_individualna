//
// Created by Aljaž Roglič on 24. 12. 2026.
//

#include <helper.h>
#include <iostream>
#include <QFile>

std::string Helper::PreberiDatoteko(const QString& filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) {
        std::cerr << "Could not open file: " << filename.toStdString() << std::endl;
    }
    std::string src = file.readAll().toStdString();
    // Editors on Windows often save a UTF-8 BOM; GLSL requires #version to be the very first token.
    if (src.rfind("\xEF\xBB\xBF", 0) == 0) src.erase(0, 3);
    return src;
}