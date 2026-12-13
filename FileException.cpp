#include "FileException.h"
#include <cstdio>

const char* FileException::getFileName() const noexcept 
{
    return fileName;
}

const char* FileException::what() const noexcept 
{
    snprintf(fullWhat, sizeof(fullWhat), "[Ошибка файла | Код %d | %s]: %s", code, fileName, message);
    return fullWhat;
}
