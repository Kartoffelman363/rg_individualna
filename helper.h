//
// Created by Aljaž Roglič on 24. 12. 2026.
//

#ifndef INDIVIDUALNA_HELPER_H
#define INDIVIDUALNA_HELPER_H
#include <string>
#include <QtCore/qstring.h>

class Helper {
public:
    static std::string PreberiDatoteko(const QString& filename);
};

#endif //INDIVIDUALNA_HELPER_H
