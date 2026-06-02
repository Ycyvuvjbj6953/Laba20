#include <iostream>
#include <cstdlib>
#include <ctime>
#include "t1.h"
#include "InputValidator.h"


void testWithData(const Money& m1, const Money& m2) {
    std::cout << "\n========================================\n";
    std::cout << "  ТЕСТИРОВАНИЕ ВСЕХ ОПЕРАЦИЙ\n";
    std::cout << "========================================\n";

    std::cout << "\n--- Данные ---\n";
    std::cout << "m1 = " << m1 << "\n";
    std::cout << "m2 = " << m2 << "\n";

    std::cout << "\n--- Приведение типов ---\n";

   
    // неявная в unsigned int (рубли, копейки отбрасываются)
    unsigned int r1 = (unsigned int)m1;
    unsigned int r2 = (unsigned int)m2;
    std::cout << "unsigned int = m1: " << r1 << " рублей (неявная, копейки отброшены)\n";
    std::cout << "unsigned int = m2: " << r2 << " рублей (неявная, копейки отброшены)\n";

    // явная в double (копейки в рублях, <1)
    double d1 = (double)m1;
    double d2 = (double)m2;
    std::cout << "(double)m1: " << d1 << " рублей (явная, только копейки, <1)\n";
    std::cout << "(double)m2: " << d2 << " рублей (явная, только копейки, <1)\n";

    std::cout << "\n--- Операторы сравнения ---\n";
    std::cout << "m1 == m2: " << (m1 == m2 ? "true" : "false") << "\n";
    std::cout << "m1 != m2: " << (m1 != m2 ? "true" : "false") << "\n";
    std::cout << "m1 < m2:  " << (m1 < m2 ? "true" : "false") << "\n";
    std::cout << "m1 > m2:  " << (m1 > m2 ? "true" : "false") << "\n";
    std::cout << "m1 <= m2: " << (m1 <= m2 ? "true" : "false") << "\n";
    std::cout << "m1 >= m2: " << (m1 >= m2 ? "true" : "false") << "\n";

    std::cout << "\n--- Бинарная операция: Money - Money ---\n";
    Money diff1 = m1 - m2;
    std::cout << "m1 - m2 = " << diff1 << " (тип: Money)\n";

    Money diff2 = m2 - m1;
    std::cout << "m2 - m1 = " << diff2 << " (тип: Money)";
    if ((unsigned int)diff2 == 0) {
        std::cout << " - корректно: результат не может быть < 0";
    }
    std::cout << "\n";

    std::cout << "\n--- Бинарная операция: Money - беззнаковое целое число ---\n";
    std::cout << "Введите беззнаковое целое число: ";
    unsigned int userNumber;
    std::cin >> userNumber;
    InputValidator::clearInputStream();

    Money diff3 = m1 - userNumber;
    std::cout << "m1 - " << userNumber << " = " << diff3 << " (тип: Money)\n";

    Money diff4 = m2 - userNumber;
    std::cout << "m2 - " << userNumber << " = " << diff4 << " (тип: Money)\n";


    std::cout << "\n--- Унарные операции ++ и -- ---\n";
    Money inc = m1;
    std::cout << "inc = m1 = " << inc << "\n";
    ++inc;
    std::cout << "++inc = " << inc << " (добавлена копейка)\n";
    inc++;
    std::cout << "inc++ = " << inc << " (ещё копейка)\n";

    Money dec = m1;
    std::cout << "\ndec = m1 = " << dec << "\n";
    --dec;
    std::cout << "--dec = " << dec << " (вычтена копейка)\n";
    dec--;
    std::cout << "dec-- = " << dec << " (ещё копейка)\n";

    std::cout << "\n--- Конструкторы---\n";
    Money copyMoney(m1);
    std::cout << "Конструктор копирования Money(m1): " << copyMoney << "\n";
    std::cout << "m1 == copyMoney: " << (m1 == copyMoney ? "true" : "false") << " (должно быть true)\n";

    Money paramMoney(m1.getRubles(), m1.getKopecks());
    std::cout << "Конструктор с параметрами Money(" << m1.getRubles() << ", " << m1.getKopecks() << "): " << paramMoney << "\n";
    std::cout << "m1 == paramMoney: " << (m1 == paramMoney ? "true" : "false") << " (должно быть true)\n";

    Money defaultMoney;
    std::cout << "Конструктор по умолчанию Money(): " << defaultMoney << "\n";

    std::cout << "\n========================================\n";
    std::cout << "        ТЕСТИРОВАНИЕ ЗАВЕРШЕНО\n";
    std::cout << "========================================\n";
}

int main() {
    srand((unsigned int)time(NULL));
    setlocale(LC_ALL, "");

    while (true) {
        std::cout << "\n========================================\n";
        std::cout << "           ГЛАВНОЕ МЕНЮ\n";
        std::cout << "========================================\n";
        std::cout << " 1. Задача 1 (класс Money)\n";
        std::cout << " 0. Выход\n";
        std::cout << "========================================\n";

        int choice = InputValidator::getInputIntInRange("Ваш выбор: ", 0, 2);

        if (choice == 0) {
            std::cout << "Выход из программы.\n";
            return 0;
        }

        std::cout << "\n--- Выберите способ ввода ---\n";
        std::cout << "1. Ввод с клавиатуры\n";
        std::cout << "2. Чтение из файла\n";
        std::cout << "3. Генерация случайных чисел\n";

        int method = InputValidator::getInputIntInRange("Ваш выбор (1-3): ", 1, 3);

        if (choice == 1) {
            Money m1, m2;

            switch (method) {
            case 1:
                m1 = inputFromKeyboard();
                m2 = inputFromKeyboard();
                break;
            case 2:
                m1 = inputFromFile();
                m2 = inputFromFile();
                break;
            case 3:
                m1 = generateRandom();
                m2 = generateRandom();
                break;
            }
            std::cout << "\n========================================\n";
            std::cout << "  РЕЗУЛЬТАТЫ ВЫЧИТАНИЯ\n";
            std::cout << "========================================\n";
            std::cout << "Первая сумма:  " << m1 << "\n";
            std::cout << "Вторая сумма:  " << m2 << "\n";

            // m1 - m2
            std::cout << "\n" << m1 << " - " << m2 << " = ";
            if (m1 < m2) {
                std::cout << "ОШИБКА: Money не может быть отрицательным!";
            }
            else {
                Money result1 = m1 - m2;
                std::cout << result1;
            }
            std::cout << "\n";

            // m2 - m1
            std::cout << "\n" << m2 << " - " << m1 << " = ";
            if (m2 < m1) {
                std::cout << "ОШИБКА: Money не может быть отрицательным!";
            }
            else {
                Money result2 = m2 - m1;
                std::cout << result2;
            }
            std::cout << "\n";
            
            testWithData(m1, m2);
        }
        

        std::cout << "\nНажмите Enter для продолжения...";
        std::cin.get();
    }

    return 0;
}