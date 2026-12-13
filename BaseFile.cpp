#include "BaseFile.h"

void BaseFile::checkStreamOpen(const std::ios& stream, int errCode, const char* msg) const {
    if (!stream.good()) {
        throw FileException(errCode, fileName.c_str(), msg);
    }
}

const String& BaseFile::getFileName() const {
    return fileName;
}

void BaseFile::setFileName(const String& fName) {
    fileName = fName;
}

bool BaseFile::exists() const {
    std::ifstream ifs(fileName.c_str());
    return ifs.is_open();
}
