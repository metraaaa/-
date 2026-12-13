#include "AppException.h"
#include <cstdio>

int AppException::getCode() const noexcept 
{
    return code;
}

const char* AppException::getMessage() const noexcept 
{
    return message;
}

const char* AppException::what() const noexcept 
{
    snprintf(fullWhat, sizeof(fullWhat), "[Код %d] %s", code, message);
    return fullWhat;
}
