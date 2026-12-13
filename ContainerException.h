#pragma once
#include "AppException.h"

class ContainerException : public AppException 
{
private:
    char containerName[FIELD_NAME_LEN];

public:
    ContainerException(int errCode, const char* contName, const char* msg) : AppException(errCode, msg) 
    {
        strncpy_s(containerName, FIELD_NAME_LEN, contName ? contName : "Контейнер", _TRUNCATE);
    }

    const char* getContainerName() const noexcept;
    const char* what() const noexcept override;
};
