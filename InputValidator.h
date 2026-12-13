#pragma once
#include "String.h"
#include "InputException.h"

class InputValidator 
{
private:
    static bool isEnglishLetter(unsigned char ch);
    static bool isRussianLetter(unsigned char ch);

public:
    static int parseInt(const String& raw, const char* fieldName, int minVal, int maxVal);
    static double parseDouble(const String& raw, const char* fieldName, double minVal, double maxVal);
    static String validateLettersOnly(const String& raw, const char* fieldName, bool allowSpaces = true);
    static String validateDate(const String& raw, const char* fieldName);
    static String validateNonEmpty(const String& raw, const char* fieldName);

    static int readInt(const char* prompt, const char* fieldName, int minVal, int maxVal);
    static double readDouble(const char* prompt, const char* fieldName, double minVal, double maxVal);
    static String readLettersOnly(const char* prompt, const char* fieldName, bool allowSpaces = true);
    static String readDate(const char* prompt, const char* fieldName);
    static String readNonEmpty(const char* prompt, const char* fieldName);
    static bool readBool(const char* prompt, const char* fieldName);
};
