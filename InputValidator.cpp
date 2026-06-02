#include "InputValidator.h"

// ввод целого положительного числа (для рублей)
unsigned int InputValidator::getInputUnsignedInt(const std::string& prompt) {
    int value;

    while (true) {
        std::cout << prompt;

        if (std::cin >> value) {
            if (value < 0) {
                std::cout << "Ошибка: число не может быть отрицательным. Повторите ввод.\n";
                clearInputStream();
            }
            else {
                clearInputStream();
                return (unsigned int)value;
            }
        }
        else {
            std::cout << "Ошибка: введите целое неотрицательное число. Повторите ввод.\n";
            clearInputStream();
        }
    }
}

// ввод целого числа в диапазоне (для копеек)
short int InputValidator::getInputShortInRange(const std::string& prompt, short int min, short int max) {
    short int value;

    while (true) {
        std::cout << prompt;

        if (std::cin >> value) {
            if (value < min || value > max) {
                std::cout << "Ошибка: число должно быть в диапазоне ["
                    << min << ", " << max << "]. Повторите ввод.\n";
            }
            else if (value < 0) {
                std::cout << "Ошибка: число не может быть отрицательным. Повторите ввод.\n";
            }
            else {
                clearInputStream();
                return value;
            }
        }
        else {
            std::cout << "Ошибка: введите целое число. Повторите ввод.\n";
            clearInputStream();
        }
    }
}

// преобразование строки в целое число (аналог stoi)
int InputValidator::stringToInt(const std::string& str) {
    int result = 0;
    int sign = 1;
    size_t i = 0;

    if (str[0] == '-') {
        sign = -1;
        i = 1;
    }

    for (; i < str.length(); ++i) {
        result = result * 10 + (str[i] - '0');
    }

    return result * sign;
}

// преобразование строки в беззнаковое целое (аналог stoul)
unsigned int InputValidator::stringToUnsignedInt(const std::string& str) {
    unsigned int result = 0;
    size_t i = 0;

    // пропускаем возможный знак + (если есть)
    if (str[0] == '+') i = 1;

    for (; i < str.length(); ++i) {
        result = result * 10 + (str[i] - '0');
    }

    return result;
}


// очистка буфера ввода
void InputValidator::clearInputStream() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}


// ввод целого числа в диапазоне (для меню)
int InputValidator::getInputIntInRange(const std::string& prompt, int min, int max) {
    int value;

    while (true) {
        std::cout << prompt;

        if (std::cin >> value) {
            if (value >= min && value <= max) {
                clearInputStream();
                return value;
            }
            else {
                std::cout << "Ошибка: число должно быть в диапазоне ["
                    << min << ", " << max << "]. Повторите ввод.\n";
            }
        }
        else {
            std::cout << "Ошибка: введите целое число. Повторите ввод.\n";
            clearInputStream();
        }
    }
}