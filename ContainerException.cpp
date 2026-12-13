#include "ContainerException.h"
#include <cstdio>

const char* ContainerException::getContainerName() const noexcept 
{
    return containerName;
}

const char* ContainerException::what() const noexcept 
{
    snprintf(fullWhat, sizeof(fullWhat), "[Ошибка контейнера | Код %d | %s]: %s", code, containerName, message);
    return fullWhat;
}
