#ifndef MONEY_H
#define MONEY_H

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <string>
#include "InputValidator.h"

class Money
{
private:
    unsigned int m_rubles;
    short int m_kopecks;

    void normalize();

public:
    Money();
    Money(unsigned int rubles, short int kopecks);
    Money(const Money& other);

    void set(unsigned int rubles, short int kopecks);
    unsigned int getRubles() const;
    short int getKopecks() const;

    Money subtract(const Money& other) const;

    // бинарные операции
    friend Money operator-(const Money& m1, const Money& m2);
    friend Money operator-(const Money& m, unsigned int value);

    // унарные операции
    Money& operator++();
    Money operator++(int);
    Money& operator--();
    Money operator--(int);

    // операторы сравнения
    bool operator==(const Money& other) const;
    bool operator!=(const Money& other) const;
    bool operator<(const Money& other) const;
    bool operator>(const Money& other) const;
    bool operator<=(const Money& other) const;
    bool operator>=(const Money& other) const;

    // операции приведения типа
    explicit operator unsigned int() const;
    explicit operator double() const;

    // потоковый вывод
    friend std::ostream& operator<<(std::ostream& os, const Money& money);

    void print() const;
};

Money inputFromKeyboard();
Money inputFromFile();
Money generateRandom();

#endif