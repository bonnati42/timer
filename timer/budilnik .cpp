#include <iostream>
#include <iomanip>

class Time {
private:
    int hours;
    int minutes;

    // Вспомогательный метод для нормализации времени
    void normalize() {
        if (minutes >= 60) {
            hours += minutes / 60;
            minutes %= 60;
        }
        if (minutes < 0) {
            hours -= (abs(minutes) / 60) + 1;
            minutes = 60 - (abs(minutes) % 60);
        }
        if (hours < 0) {
            hours = 0;
            minutes = 0;
        }
    }

public:
    // Конструкторы
    Time() : hours(0), minutes(0) {}

    Time(int h, int m) : hours(h), minutes(m) {
        normalize();
    }

    // Перегрузка оператора '+'
    Time operator+(const Time& other) const {
        return Time(hours + other.hours, minutes + other.minutes);
    }

    // Перегрузка оператора '=='
    bool operator==(const Time& other) const {
        return (hours == other.hours && minutes == other.minutes);
    }

    // Перегрузка оператора '!='
    bool operator!=(const Time& other) const {
        return !(*this == other);
    }

    // Дружественная функция для перегрузки оператора '<<'
    friend std::ostream& operator<<(std::ostream& os, const Time& t) {
        os << std::setfill('0') << std::setw(2) << t.hours << ":"
            << std::setfill('0') << std::setw(2) << t.minutes;
        return os;
    }

    // Геттеры для доступа к полям (опционально)
    int getHours() const { return hours; }
    int getMinutes() const { return minutes; }
};

int main() {
    // Демонстрация работы класса
    std::cout << "=== Демонстрация работы класса Time ===\n\n";

    // Создание объектов времени
    Time t1(2, 45);
    Time t2(1, 30);
    Time t3(3, 20);
    Time t4(0, 0);

    std::cout << "Созданные объекты:\n";
    std::cout << "t1 = " << t1 << std::endl;
    std::cout << "t2 = " << t2 << std::endl;
    std::cout << "t3 = " << t3 << std::endl;
    std::cout << "t4 = " << t4 << std::endl;

    std::cout << "\n=== Проверка оператора '+' ===\n";
    Time sum1 = t1 + t2;
    std::cout << t1 << " + " << t2 << " = " << sum1 << std::endl;

    Time sum2 = t2 + t3;
    std::cout << t2 << " + " << t3 << " = " << sum2 << std::endl;

    // Проверка автоматической нормализации
    Time t5(1, 45);
    Time t6(0, 30);
    Time sum3 = t5 + t6;
    std::cout << t5 << " + " << t6 << " = " << sum3 << std::endl;

    Time t7(0, 59);
    Time t8(0, 2);
    Time sum4 = t7 + t8;
    std::cout << t7 << " + " << t8 << " = " << sum4 << " (проверка перехода через час)\n";

    std::cout << "\n=== Проверка оператора '<<' (уже показано выше) ===\n";

    std::cout << "\n=== Проверка оператора '==' ===\n";
    Time t9(2, 45);
    Time t10(2, 45);
    Time t11(3, 15);

    std::cout << t1 << " == " << t9 << ": " << std::boolalpha << (t1 == t9) << std::endl;
    std::cout << t1 << " == " << t10 << ": " << (t1 == t10) << std::endl;
    std::cout << t1 << " == " << t11 << ": " << (t1 == t11) << std::endl;
    std::cout << t1 << " != " << t11 << ": " << (t1 != t11) << std::endl;

    std::cout << "\n=== Дополнительные тесты ===\n";

    // Проверка нормализации при создании
    Time t12(3, 75); // Должно стать 4:15
    std::cout << "Создание Time(3, 75) -> " << t12 << std::endl;

    Time t13(0, 120); // Должно стать 2:00
    std::cout << "Создание Time(0, 120) -> " << t13 << std::endl;

    // Сложение нескольких времен
    Time t14 = t1 + t2 + t3;
    std::cout << t1 << " + " << t2 << " + " << t3 << " = " << t14 << std::endl;

    return 0;
}