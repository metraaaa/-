#pragma once
#include <exception>
#include <cstring>

#define ERR_MSG_LEN 80
#define FIELD_NAME_LEN 40

class AppException : public std::exception {
protected:
    int code;
    char message[ERR_MSG_LEN];
    mutable char fullWhat[ERR_MSG_LEN + 64];

public:
    AppException(int errCode, const char* msg) : code(errCode) 
    {
        strncpy_s(message, ERR_MSG_LEN, msg ? msg : "Неизвестная ошибка", _TRUNCATE);
        fullWhat[0] = '\0';
    }

    virtual ~AppException() noexcept = default;

    int getCode() const noexcept;
    const char* getMessage() const noexcept;
    const char* what() const noexcept override;
};
