/**
 * @file main.cpp
 * @brief Точка входа и демонстрация работы шаблонного класса LinearSystem.
 * @details Считывает 10 систем уравнений из файла systems.txt с помощью перегруженного
 *          оператора >>, решает их с помощью основного шаблона и полной специализации,
 *          проверяет дружественную функцию scaleEquation, оператор вывода << и статистику.
 */

#include <iostream>
#include <fstream>
#include "LinearSystem.h"
#ifdef _WIN32
#include <windows.h>
#endif

/**
 * @brief Главная функция программы.
 * @return 0 при успешном завершении работы; 1 при ошибке открытия или чтения файла systems.txt.
 */
int main() {
    
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    // демонстрация static_assert: если раскомментировать, компилятор запретит тип int
    // LinearSystem<int, 2> invalidSystem;

    // 1. Открываем файл и считываем 10 систем через перегруженный operator>>
    std::ifstream file("systems.txt");
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл systems.txt\n";
        return 1;
    }

    LinearSystem<float, 2> systems2x2[5];  // использует основной шаблон
    LinearSystem<double, 3> systems3x3[5]; // использует полную специализацию

    for (int i = 0; i < 5; ++i) {
        if (!(file >> systems2x2[i])) {
            std::cerr << "Ошибка чтения системы 2x2 #" << (i + 1) << '\n';
            return 1;
        }
    }
    for (int i = 0; i < 5; ++i) {
        if (!(file >> systems3x3[i])) {
            std::cerr << "Ошибка чтения системы 3x3 #" << (i + 1) << '\n';
            return 1;
        }
    }
    file.close();

    // 2. Решаем 5 систем 2x2 (срабатывает общий шаблон solve — метод Гаусса)
    std::cout << "=== 1. РЕШЕНИЕ 5 СИСТЕМ 2x2 (ОБЩИЙ ШАБЛОН <float, 2>) ===\n";
    for (int i = 0; i < 5; ++i) {
        std::cout << "\nСистема #" << (i + 1) << ":\n";
        printSystem(systems2x2[i]); // внутри вызывает std::cout << systems2x2[i]
        solve(systems2x2[i]);
    }

    // 3. Решаем 5 систем 3x3 (срабатывает специализация solve — метод Крамера)
    std::cout << "\n=== 2. РЕШЕНИЕ 5 СИСТЕМ 3x3 (СПЕЦИАЛИЗАЦИЯ <double, 3>) ===\n";
    for (int i = 0; i < 5; ++i) {
        std::cout << "\nСистема #" << (i + 6) << ":\n";
        printSystem(systems3x3[i]);
        solve(systems3x3[i]);
    }

    // 4. Проверяем дружественную функцию scaleEquation и прямой вывод через std::cout <<
    std::cout << "\n=== 3. ПРОВЕРКА scaleEquation И ОПЕРАТОРА << ===\n";
    std::cout << "Первая система 3x3 до умножения первой строки на 2:\n"
              << systems3x3[0];

    scaleEquation(systems3x3[0], 0, 2.0);

    std::cout << "После scaleEquation(systems3x3[0], 0, 2.0):\n"
              << systems3x3[0];
    solve(systems3x3[0]); // корни должны остаться прежними

    // 5. Выводим статистику через статические методы классов (будет 5 и 6)
    std::cout << "\n=== 4. СТАТИСТИКА (СТАТИЧЕСКИЕ ЧЛЕНЫ КЛАССОВ) ===\n";
    std::cout << "Всего решено систем <float, 2>: "
              << LinearSystem<float, 2>::getTotalSystemsSolved() << '\n';
    std::cout << "Всего решено систем <double, 3>: "
              << LinearSystem<double, 3>::getTotalSystemsSolved() << '\n';

    return 0;
}