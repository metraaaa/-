#pragma once 
#include <iostream> 
#include <iomanip> 
#include <cstring> 
#include <locale> 
#include <fstream>
#include <vector>
#include "FileException.h"

using namespace std;

const int MAX_INPUT_LEN = 512;

class String 
{
    char* data;
    int length;
public:
    String()
    {
        length = 0;
        data = new char[1];
        data[0] = '\0';
    }
    String(const char* str)
    {
        if (str == nullptr)
        {
            length = 0;
            data = new char[1];
            data[0] = '\0';
        }
        else
        {
            length = (int)strlen(str);
            data = new char[length + 1];
            strcpy_s(data, length + 1, str);
        }
    }
    String(const String& other);
    ~String()
    {
        delete[] data;
    }

    // Операторы присваивания
    String& operator=(const String& other);
    String& operator=(const char* str);

    // Арифметические (внутри класса)
    String operator+(const String& other) const;
    String operator+(const char* other) const;
    String operator-(const String& other) const;
    String operator-(const char* other) const;

    String& operator+=(const String& other);
    String& operator+=(const char* str);

    // Инкремент / декремент
    String& operator++();
    String operator++(int);
    String& operator--();
    String operator--(int);

    // Сравнения (внутри класса)
    bool operator<(const String& other) const;
    bool operator>(const String& other) const;
    bool operator>=(const String& other) const;
    bool operator<=(const String& other) const;
    bool operator==(const String& other) const;
    bool operator!=(const String& other) const;

    // Доступ
    char& operator[](int index);
    const char& operator[](int index) const;

    // Подстрока
    String operator()(int start, int len) const;

    int getLength() const { return length; }

    // Дружественные функции
    friend ostream& operator<<(ostream& os, const String& s);
    friend istream& operator>>(istream& is, String& s);

    friend String operator+(const char* left, const String& right);
    friend String operator-(const char* left, const String& right);

    friend bool operator<(const char* left, const String& right);
    friend bool operator>(const char* left, const String& right);
    friend bool operator==(const char* left, const String& right);

    const char* c_str() const;
    bool empty() const;
    bool contains(const String& sub) const;

    std::vector<String> split(char delimiter = ';') const;

    
    friend std::fstream& operator>>(std::fstream& fs, String& s);
    
    friend std::ifstream& operator>>(std::ifstream& ifs, String& s);

    void writeBinary(std::fstream& fs) const;
};
