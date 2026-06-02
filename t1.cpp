#include "t1.h"

// конструктор по умолчанию
Money::Money() : m_rubles(0), m_kopecks(0) {}// создаёт объект со значением 0 рублей 0 копеек

// конструктор с параметрами
Money::Money(unsigned int rubles, short int kopecks)
    : m_rubles(rubles), m_kopecks(kopecks) { // инициализация полей

    // если копейки отрицательные
    if (kopecks < 0)
        m_kopecks = 0; // заменяем их на 0

    normalize(); // нормализуем значение(150 копеек - 1 руб 50 коп)
}

// конструктор копирования
Money::Money(const Money& other)
    : m_rubles(other.m_rubles), // копируем рубли
    m_kopecks(other.m_kopecks) { // копируем копейки
}


//нормализация
void Money::normalize() {
    if (m_kopecks < 0) {// если копейки отрицательные
        int borrow = (-m_kopecks + 99) / 100;// вычисляем сколько рублей нужно занять

        // проверяем хватает ли рублей
        if (m_rubles >= (unsigned int)borrow) {
            m_rubles -= borrow;// уменьшаем количество рублей
            m_kopecks += borrow * 100;// добавляем копейки
        }
        else {
            // если рублей недостаточно -> обнуляем сумму
            m_rubles = 0;
            m_kopecks = 0;
        }
    }
    // если копеек 100 или больше
    else if (m_kopecks >= 100) {
        m_rubles += m_kopecks / 100;// переводим лишние копейки в рубли
        m_kopecks %= 100;// оставляем остаток копеек
    }
}

// метод установки значения
void Money::set(unsigned int rubles, short int kopecks) {
    m_rubles = rubles;// записываем рубли

    // если копейки отрицательные -> 0
    // иначе сохраняем только диапазон 0-99
    m_kopecks = (kopecks < 0 ? 0 : kopecks) % 100;

    // нормализуем данные
    normalize();
}

// геттер рублей
unsigned int Money::getRubles() const {
    return m_rubles;// возвращаем рубли
}

// геттер копеек
short int Money::getKopecks() const {
    return m_kopecks;// возвращаем копейки
}

// метод вычитания одной суммы из другой
Money Money::subtract(const Money& other) const {

    // переводим текущий объект полностью в копейки
    long long total1 = (long long)m_rubles * 100 + m_kopecks;

    // переводим второй объект полностью в копейки
    long long total2 =  (long long)other.m_rubles * 100 + other.m_kopecks;

    long long result = total1 - total2; // вычитаем

    if (result < 0) {// если результат отрицательный
        return Money(0, (short int)0);// возвращаем 0 рублей 0 копеек
    }

    // переводим обратно в рубли и копейки
    return Money(
        (unsigned int)(result / 100), // рубли
        (short int)(result % 100) // копейки
    );
}

// бинарные операции:
// оператор Money - Money
Money operator-(const Money& m1, const Money& m2) {
    return m1.subtract(m2);// вызываем метод 
}

// оператор Money - unsigned int
Money operator-(const Money& m, unsigned int value) {

    // переводим сумму в копейки и вычитаем value
    long long total = (long long)m.m_rubles * 100 + m.m_kopecks - value;

    // если результат отрицательный
    if (total < 0) {
        return Money(0, (short int)0);// возвращаем ноль
    }
    // возвращаем новую сумму
    return Money(
        (unsigned int)(total / 100), // рубли
        (short int)(total % 100) // копейки
    );
}

// унарные операции ++ и --:
// префиксный ++
Money& Money::operator++() {
    m_kopecks++;// увеличиваем копейки на 1
    normalize();// нормализуем значение
    return *this;// возвращаем текущий объект
}

// постфиксный ++
Money Money::operator++(int) {
    Money old = *this;// сохраняем старое значение
    ++(*this);// увеличиваем текущий объект
    return old;// возвращаем старое значение
}

// префиксный --
Money& Money::operator--() {
   m_kopecks--;
   normalize();// нормализуем значени
   return *this;// возвращаем текущий объект
}

// постфиксный --
Money Money::operator--(int) {
    Money old = *this;// сохраняем старое значение
    --(*this); // уменьшаем текущий объект
    return old;// возвращаем старое значение
}


// оператор равенства
bool Money::operator==(const Money& other) const {

    // сравниваем рубли и копейки
    return m_rubles == other.m_rubles && m_kopecks == other.m_kopecks;
}

bool Money::operator!=(const Money& other) const {

    // противоположность ==
    return !(*this == other);
}

bool Money::operator<(const Money& other) const {

    // сравниваем суммы в копейках
    return (m_rubles * 100 + m_kopecks) < (other.m_rubles * 100 + other.m_kopecks);
}

bool Money::operator>(const Money& other) const {

    // используем оператор <
    return other < *this; //заместо того, чтобы писать аналогичную логику у оператора <, мы просто используем уже готовый < (но наоборот: выполняем a > b, используем оператор, подставляем значения b < a
}

bool Money::operator<=(const Money& other) const {

    // не больше
    return !(other < *this);
}

bool Money::operator>=(const Money& other) const {

    // не меньше
    return !(*this < other);
}

// операции приведения типа:
// преобразование в unsigned int
Money::operator unsigned int() const {

    return m_rubles;// возвращаем только рубли
}

// преобразование в double
Money::operator double() const {

    return m_kopecks / 100.0;// переводим копейки в дробную часть рубля
}

//потоковый вывод
std::ostream& operator<<(std::ostream& os, const Money& money) {
    os << money.m_rubles << " руб. "
        << std::setw(2) << std::setfill('0') << money.m_kopecks << " коп.";
    return os;
}

void Money::print() const {
    std::cout << *this;
}

Money inputFromKeyboard() {
    std::cout << "\n=== Ввод денежной суммы с клавиатуры ===\n";

    unsigned int rub = InputValidator::getInputUnsignedInt(
        "Введите рубли (неотрицательное число): "
    );

    short int kop = InputValidator::getInputShortInRange(
        "Введите копейки (0-99): ", 0, 99
    );

    return Money(rub, kop);
}

Money inputFromFile() {
    std::cout << "\n=== Чтение денежной суммы из файла ===\n";
    std::string filename;
    std::cout << "Введите имя файла: ";
    std::cin >> filename;
    InputValidator::clearInputStream();

    std::ifstream file(filename.c_str());
    if (!file) {
        std::cout << "Ошибка: не удалось открыть файл. Возвращено значение по умолчанию.\n";
        return Money();
    }

    unsigned int rub = 0;
    short int kop = 0;

    if (!(file >> rub >> kop)) {
        std::cout << "Ошибка: некорректные данные в файле. Возвращено значение по умолчанию.\n";
        return Money();
    }

    if (kop < 0) kop = 0;

    file.close();
    std::cout << "Данные успешно прочитаны из файла.\n";
    return Money(rub, kop);
}

Money generateRandom() {
    std::cout << "\n=== Генерация случайной денежной суммы ===\n";

    unsigned int rub = rand() % 10001;
    short int kop = rand() % 100;

    std::cout << "Сгенерировано: " << rub << " руб. " << kop << " коп.\n";
    return Money(rub, kop);
}