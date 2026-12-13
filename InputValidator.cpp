#include "InputValidator.h"
#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdio>
#include <sstream>
#include <locale>
bool InputValidator::isEnglishLetter(unsigned char ch) 
{
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

bool InputValidator::isRussianLetter(unsigned char ch) 
{
    return (ch >= 192 && ch <= 255) || ch == 168 || ch == 184;
}

int InputValidator::parseInt(const String& raw, const char* fieldName, int minVal, int maxVal) 
{
    if (raw.empty()) 
    {
        throw InputException(1, fieldName, "Пустой ввод. Ожидается целое число.");
    }
    std::string s(raw.c_str());
    size_t pos = 0;
    int val = 0;
    try {
        val = std::stoi(s, &pos);
    }
    catch (const std::invalid_argument&) 
    {
        throw InputException(2, fieldName, "Введенное значение не является целым числом.");
    }
    catch (const std::out_of_range&) 
    {
        throw InputException(3, fieldName, "Число выходит за пределы типа int.");
    }

    while (pos < s.size() && (s[pos] == ' ' || s[pos] == '\t')) ++pos;
    if (pos != s.size()) 
    {
        throw InputException(2, fieldName, "Число содержит посторонние символы.");
    }

    if (val < minVal || val > maxVal) 
    {
        char buf[ERR_MSG_LEN];
        snprintf(buf, ERR_MSG_LEN, "Значение должно быть в диапазоне [%d; %d].", minVal, maxVal);
        throw InputException(4, fieldName, buf);
    }
    return val;
}

double InputValidator::parseDouble(const String& raw, const char* fieldName, double minVal, double maxVal) {
    if (raw.empty()) {
        throw InputException(5, fieldName, "Пустой ввод. Ожидается вещественное число.");
    }
    std::string s(raw.c_str());
    for (char& c : s) {
        if (c == ',') c = '.';
    }

    std::istringstream iss(s);
    iss.imbue(std::locale::classic());

    double val = 0.0;
    if (!(iss >> val)) {
        throw InputException(6, fieldName, "Введенное значение не является числом.");
    }

    // Проверяем, что после числа нет посторонних символов (например "40.00abc")
    char leftover = '\0';
    if (iss >> leftover) {
        throw InputException(6, fieldName, "Число содержит посторонние символы.");
    }

    if (val < minVal || val > maxVal) {
        char buf[ERR_MSG_LEN];
        snprintf(buf, ERR_MSG_LEN, "Значение должно быть в диапазоне [%.2f; %.2f].", minVal, maxVal);
        throw InputException(8, fieldName, buf);
    }
    return val;
}

String InputValidator::validateLettersOnly(const String& raw, const char* fieldName, bool allowSpaces) 
{
    if (raw.empty()) 
    {
        throw InputException(9, fieldName, "Строка не может быть пустой.");
    }
    bool hasRus = false;
    bool hasEng = false;
    bool hasLetter = false;

    for (int i = 0; i < raw.getLength(); ++i) 
    {
        unsigned char ch = static_cast<unsigned char>(raw[i]);
        if (isRussianLetter(ch)) 
        {
            hasRus = true;
            hasLetter = true;
        }
        else if (isEnglishLetter(ch)) 
        {
            hasEng = true;
            hasLetter = true;
        }
        else if (allowSpaces && (ch == ' ' || ch == '-')) 
        {
            continue;
        }
        else 
        {
            throw InputException(10, fieldName, "Допускаются только буквы (без цифр и символов).");
        }
    }

    if (!hasLetter) 
    {
        throw InputException(11, fieldName, "Поле должно содержать хотя бы одну букву.");
    }
    if (hasRus && hasEng) 
    {
        throw InputException(12, fieldName, "Запрещено смешивать русские и английские буквы.");
    }
    return raw;
}

String InputValidator::validateDate(const String& raw, const char* fieldName) 
{
    if (raw.getLength() != 10 || raw[4] != '-' || raw[7] != '-') 
    {
        throw InputException(13, fieldName, "Неверный формат даты. Требуется ГГГГ-ММ-ДД.");
    }

    int year = parseInt(raw(0, 4), "Год даты", 1900, 2100);
    int month = parseInt(raw(5, 2), "Месяц даты", 1, 12);

    int daysInMonth[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (isLeap) daysInMonth[2] = 29;

    int day = parseInt(raw(8, 2), "День даты", 1, daysInMonth[month]);
    (void)day;
    return raw;
}

String InputValidator::validateNonEmpty(const String& raw, const char* fieldName) 
{
    if (raw.empty()) 
    {
        throw InputException(14, fieldName, "Поле не может быть пустым.");
    }
    if (raw.contains(";")) 
    {
        throw InputException(15, fieldName, "Символ ';' запрещен для ввода.");
    }
    return raw;
}

int InputValidator::readInt(const char* prompt, const char* fieldName, int minVal, int maxVal) 
{
    while (true) 
    {
        try 
        {
            std::cout << prompt;
            String raw;
            std::cin >> raw;
            return parseInt(raw, fieldName, minVal, maxVal);
        }
        catch (const InputException& ex) 
        {
            std::cout << ex.what() << " Повторите ввод.\n";
        }
    }
}

double InputValidator::readDouble(const char* prompt, const char* fieldName, double minVal, double maxVal) 
{
    while (true) 
    {
        try {
            std::cout << prompt;
            String raw;
            std::cin >> raw;
            return parseDouble(raw, fieldName, minVal, maxVal);
        }
        catch (const InputException& ex) 
        {
            std::cout << ex.what() << " Повторите ввод.\n";
        }
    }
}

String InputValidator::readLettersOnly(const char* prompt, const char* fieldName, bool allowSpaces) 
{
    while (true) 
    {
        try 
        {
            std::cout << prompt;
            String raw;
            std::cin >> raw;
            return validateLettersOnly(raw, fieldName, allowSpaces);
        }
        catch (const InputException& ex) 
        {
            std::cout << ex.what() << " Повторите ввод.\n";
        }
    }
}

String InputValidator::readDate(const char* prompt, const char* fieldName) 
{
    while (true) 
    {
        try 
        {
            std::cout << prompt;
            String raw;
            std::cin >> raw;
            return validateDate(raw, fieldName);
        }
        catch (const InputException& ex) 
        {
            std::cout << ex.what() << " Повторите ввод.\n";
        }
    }
}

String InputValidator::readNonEmpty(const char* prompt, const char* fieldName) 
{
    while (true) 
    {
        try 
        {
            std::cout << prompt;
            String raw;
            std::cin >> raw;
            return validateNonEmpty(raw, fieldName);
        }
        catch (const InputException& ex) 
        {
            std::cout << ex.what() << " Повторите ввод.\n";
        }
    }
}

bool InputValidator::readBool(const char* prompt, const char* fieldName) 
{
    return readInt(prompt, fieldName, 0, 1) == 1;
}
