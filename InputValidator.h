#pragma once
#ifndef INPUTVALIDATOR_H
#define INPUTVALIDATOR_H

#include <string>
#include <iostream>
#include <limits>

class InputValidator
{
public:
   
        // ввод целого положительного числа с проверкой на отрицательность (для рублей)
    static unsigned int getInputUnsignedInt(const std::string& prompt);

    // преобразование строки в целое число (аналог stoi)
    static int stringToInt(const std::string& str);

    // преобразование строки в беззнаковое целое (аналог stoul)
    static unsigned int stringToUnsignedInt(const std::string& str);

    // очистка буфера ввода
    static void clearInputStream();


    // ввод целого числа в диапазоне (для копеек)
    static short int getInputShortInRange(const std::string& prompt, short int min, short int max);

    // ввод целого числа в диапазоне (для меню)
    static int getInputIntInRange(const std::string& prompt, int min, int max);
};

#endif