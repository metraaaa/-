#include "InputException.h"
#include <cstdio>

const char* InputException::getInvalidField() const noexcept 
{
    return invalidField;
}

const char* InputException::what() const noexcept 
{
    snprintf(fullWhat, sizeof(fullWhat), "[Ошибка ввода | Код %d | %s]: %s",code, invalidField, message);
    return fullWhat;
}
