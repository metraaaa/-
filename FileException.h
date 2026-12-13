#pragma once
#include "AppException.h"

class FileException : public AppException 
{
private:
    char fileName[FIELD_NAME_LEN];

public:
    FileException(int errCode, const char* file, const char* msg) : AppException(errCode, msg) 
    {
        strncpy_s(fileName, FIELD_NAME_LEN, file ? file : "Τΰιλ", _TRUNCATE);
    }

    const char* getFileName() const noexcept;
    const char* what() const noexcept override;
};
