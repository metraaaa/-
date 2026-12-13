#pragma once
#include <fstream>
#include "String.h"
#include "FileException.h"

class BaseFile {
protected:
    String fileName;

    void checkStreamOpen(const std::ios& stream, int errCode, const char* msg) const;

public:
    explicit BaseFile(const String& fName) : fileName(fName) {}
    virtual ~BaseFile() = default;

    const String& getFileName() const;
    void setFileName(const String& fName);
    bool exists() const;
};
