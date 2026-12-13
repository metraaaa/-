#pragma once
#include "AppException.h"

class InputException : public AppException 
{
private:
    char invalidField[FIELD_NAME_LEN];

public:
    InputException(int errCode, const char* field, const char* msg) : AppException(errCode, msg) 
    {
        strncpy_s(invalidField, FIELD_NAME_LEN, field ? field : "Поле", _TRUNCATE);
    }

    const char* getInvalidField() const noexcept;
    const char* what() const noexcept override;
};
