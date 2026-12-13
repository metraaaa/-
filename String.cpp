#include "String.h"

String::String(const String& other) 
{
    length = other.length;
    data = new char[length + 1];
    strcpy_s(data, length + 1, other.data);
}

String& String::operator=(const String& other) 
{
    if (this != &other) 
    {
        delete[] data;
        length = other.length;
        data = new char[length + 1];
        strcpy_s(data, length + 1, other.data);
    }
    return *this;
}

String& String::operator=(const char* str) 
{
    delete[] data;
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
    return *this;
}

// Сложение
String String::operator+(const String& other) const 
{
    String result;
    result.length = this->length + other.length;
    delete[] result.data;
    result.data = new char[result.length + 1];
    strcpy_s(result.data, result.length + 1, this->data);
    strcat_s(result.data, result.length + 1, other.data);
    return result;
}

String String::operator+(const char* other) const 
{
    return *this + String(other);
}

String operator+(const char* left, const String& right) 
{
    return String(left) + right;
}

String& String::operator+=(const String& other) 
{
    int newLen = length + other.length;
    char* newData = new char[newLen + 1];
    strcpy_s(newData, newLen + 1, data);
    strcat_s(newData, newLen + 1, other.data);
    delete[] data;
    data = newData;
    length = newLen;
    return *this;
}

String& String::operator+=(const char* str) 
{
    return (*this) += String(str);
}

// Вычитание (Удаляет ВСЕ вхождения подстроки)
String String::operator-(const String& other) const 
{
    String result(*this);
    if (other.length == 0 || result.length == 0) return result;

    char* buf = new char[result.length + 1];
    int srcIdx = 0;
    int destIdx = 0;

    while (srcIdx < result.length) 
    {
        if (srcIdx <= result.length - other.length && strncmp(&result.data[srcIdx], other.data, other.length) == 0) 
        {
            srcIdx += other.length; 
        }
        else 
        {
            buf[destIdx++] = result.data[srcIdx++];
        }
    }
    buf[destIdx] = '\0';

    delete[] result.data;
    result.data = new char[destIdx + 1];
    strcpy_s(result.data, destIdx + 1, buf);
    result.length = destIdx;

    delete[] buf;
    return result;
}

String String::operator-(const char* other) const 
{
    return *this - String(other);
}

String operator-(const char* left, const String& right) 
{
    return String(left) - right;
}

// Инкремент / декремент
String& String::operator++() 
{
    *this += "!";
    return *this;
}

String String::operator++(int) 
{
    String tmp(*this);
    ++(*this);
    return tmp;
}

String& String::operator--() 
{
    if (length > 0) 
    {
        char* newData = new char[length];
        strncpy_s(newData, length, data, length - 1);
        newData[length - 1] = '\0';
        delete[] data;
        data = newData;
        --length;
    }
    return *this;
}

String String::operator--(int) 
{
    String tmp(*this);
    --(*this);
    return tmp;
}

// Сравнения
bool String::operator<(const String& other)  const { return strcmp(data, other.data) < 0; }
bool String::operator>(const String& other)  const { return strcmp(data, other.data) > 0; }
bool String::operator>=(const String& other) const { return strcmp(data, other.data) >= 0; }
bool String::operator<=(const String& other) const { return strcmp(data, other.data) <= 0; }
bool String::operator==(const String& other) const { return strcmp(data, other.data) == 0; }
bool String::operator!=(const String& other) const { return strcmp(data, other.data) != 0; }

bool operator<(const char* left, const String& right) { return strcmp(left, right.data) < 0; }
bool operator>(const char* left, const String& right) { return strcmp(left, right.data) > 0; }
bool operator==(const char* left, const String& right) { return strcmp(left, right.data) == 0; }

// Доступ по индексу
char& String::operator[](int index) 
{
    if (index < 0) index = 0;
    if (index >= length) index = length - 1;
    return data[index];
}

const char& String::operator[](int index) const 
{
    if (index < 0) index = 0;
    if (index >= length) index = length - 1;
    return data[index];
}

// Выделение подстроки
String String::operator()(int start, int len) const 
{
    if (start < 0) start = 0;
    if (start >= length || len <= 0) return String();
    if (start + len > length) len = length - start;

    char* buf = new char[len + 1];
    strncpy_s(buf, len + 1, data + start, len);

    String result(buf);
    delete[] buf;
    return result;
}

ostream& operator<<(ostream& os, const String& s) 
{
    os << s.data;
    return os;
}

istream& operator>>(istream& is, String& s) 
{
    char buffer[MAX_INPUT_LEN + 1];
    is.getline(buffer, MAX_INPUT_LEN + 1);

    delete[] s.data;
    s.length = (int)strlen(buffer);
    s.data = new char[s.length + 1];
    strcpy_s(s.data, s.length + 1, buffer);
    return is;
}

const char* String::c_str() const { return data;}

bool String::empty() const {return length == 0;}

bool String::contains(const String& sub) const 
{
    if (sub.length == 0) return true;
    return strstr(data, sub.data) != nullptr;
}

std::vector<String> String::split(char delimiter) const 
{
    std::vector<String> parts;
    int start = 0;
    for (int i = 0; i <= length; ++i) 
    {
        if (i == length || data[i] == delimiter) 
        {
            parts.push_back((*this)(start, i - start));
            start = i + 1;
        }
    }
    return parts;
}

std::fstream& operator>>(std::fstream& fs, String& s) 
{
    int len = 0;
    fs.read(reinterpret_cast<char*>(&len), sizeof(len));
    if (!fs || len < 0 || len > 2048) 
    {
        throw FileException(105, "Бинарный файл", "Ошибка чтения длины строки из бинарного потока.");
    }
    delete[] s.data;
    s.length = len;
    s.data = new char[len + 1];
    if (len > 0) 
    {
        fs.read(s.data, len);
        if (!fs) 
        {
            delete[] s.data;
            s.data = new char[1];
            s.data[0] = '\0';
            s.length = 0;
            throw FileException(105, "Бинарный файл", "Неожиданный конец бинарного потока при чтении строки.");
        }
    }
    s.data[len] = '\0';
    return fs;
}


std::ifstream& operator>>(std::ifstream& ifs, String& s) {
    char buffer[MAX_INPUT_LEN + 1];
    ifs.getline(buffer, MAX_INPUT_LEN + 1);

    // Убираем символ возврата каретки '\r', если файл сохранен в формате Windows CRLF
    int len = (int)strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\r') {
        buffer[len - 1] = '\0';
        --len;
    }

    delete[] s.data;
    s.length = len;
    s.data = new char[s.length + 1];
    strcpy_s(s.data, s.length + 1, buffer);
    return ifs;
}


void String::writeBinary(std::fstream& fs) const 
{
    fs.write(reinterpret_cast<const char*>(&length), sizeof(length));
    if (length > 0) 
    {
        fs.write(data, length);
    }
}
