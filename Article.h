#pragma once
#include <iostream>
#include <fstream>
#include "String.h"
#include "InputValidator.h"
#include "FileException.h"

class Article 
{
private:
    String code;
    double minFine;
    double maxFine;
    String description;

public:
    Article() : code(""), minFine(0.0), maxFine(0.0), description("") {}

    Article(const String& c, double minF, double maxF, const String& desc)
        : code(""), minFine(0.0), maxFine(0.0), description("") {
        setCode(c);
        setMinFine(minF);
        setMaxFine(maxF);
        setDescription(desc);
    }

    ~Article() = default;

    const String& getCode() const;
    double getMinFine() const;
    double getMaxFine() const;
    const String& getDescription() const;

    void setCode(const String& val);
    void setMinFine(double val);
    void setMaxFine(double val);
    void setDescription(const String& val);

    bool isAmountValid(double amount) const;

    bool operator<(const Article& other) const;
    bool operator>(const Article& other) const;
    bool operator==(const Article& other) const;
    bool operator!=(const Article& other) const;

    // Консольный поток
    friend std::ostream& operator<<(std::ostream& os, const Article& a);
    friend std::istream& operator>>(std::istream& is, Article& a);

    // Текстовый файл
    friend std::ofstream& operator<<(std::ofstream& ofs, const Article& a);
    friend std::ifstream& operator>>(std::ifstream& ifs, Article& a);

    // Бинарный файл
    friend std::fstream& operator<<(std::fstream& fs, const Article& a);
    friend std::fstream& operator>>(std::fstream& fs, Article& a);
};
