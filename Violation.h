#pragma once
#include <iostream>
#include <fstream>
#include <cstdint>
#include "String.h"
#include "InputValidator.h"
#include "FileException.h"

class Violation 
{
protected:
    String protocolId;
    String date;
    String passportId;
    String articleCode;

public:
    Violation() = default;

    Violation(const String& protId, const String& dt, const String& passId, const String& artCode) 
    {
        setProtocolId(protId);
        setDate(dt);
        setPassportId(passId);
        setArticleCode(artCode);
    }

    virtual ~Violation() = default;

    const String& getProtocolId() const;
    const String& getDate() const;
    const String& getPassportId() const;
    const String& getArticleCode() const;

    void setProtocolId(const String& val);
    void setDate(const String& val);
    void setPassportId(const String& val);
    void setArticleCode(const String& val);

    virtual uint8_t getTypeTag() const = 0;
    virtual String getTypeName() const = 0;
    virtual double getDebt() const = 0;
    virtual bool isPaid() const = 0;
    virtual void setPaid(bool status) = 0;
    virtual Violation* clone() const = 0;

    // Виртуальные методы для 3 видов потоков
    virtual void printConsole(std::ostream& os) const;
    virtual void readConsole(std::istream& is);

    virtual void writeText(std::ofstream& ofs) const;
    virtual void readText(std::ifstream& ifs);

    virtual void writeBinary(std::fstream& fs) const;
    virtual void readBinary(std::fstream& fs);

    // Операторы сравнения
    bool operator<(const Violation& other) const;
    bool operator>(const Violation& other) const;
    bool operator==(const Violation& other) const;
    bool operator!=(const Violation& other) const;

    // Перегрузка операторов ввода-вывода для консоли, текстового и бинарного файлов
    friend std::ostream& operator<<(std::ostream& os, const Violation& v);
    friend std::istream& operator>>(std::istream& is, Violation& v);

    friend std::ofstream& operator<<(std::ofstream& ofs, const Violation& v);
    friend std::ifstream& operator>>(std::ifstream& ifs, Violation& v);

    friend std::fstream& operator<<(std::fstream& fs, const Violation& v);
    friend std::fstream& operator>>(std::fstream& fs, Violation& v);
};

struct ViolationPtrLess {
    bool operator()(const Violation* a, const Violation* b) const;
};
