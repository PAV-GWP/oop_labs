#include <iostream>
#include <fstream>
#include "LinearSystem.h"

int main() {
    // Проверка ограничения типов (static_assert):
    // Если раскомментировать строку ниже, программа не скомпилируется с ошибкой:
    // "Only floating point types are allowed for LinearSystem"
    // LinearSystem<int, 2> invalidSystem;

    std::ifstream file("systems.txt");
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл systems.txt\n";
        return 1;
    }

    // Массив из 5 систем 2x2 (используется общий шаблон LinearSystem<float, 2>)
    LinearSystem<float, 2> systems2x2[5];
    // Массив из 5 систем 3x3 (используется специализация LinearSystem<double, 3>)
    LinearSystem<double, 3> systems3x3[5];

    // Считываем 10 систем из файла (сначала 5 систем 2x2, затем 5 систем 3x3)
    for (int i = 0; i < 5; ++i) {
        if (!systems2x2[i].readFromStream(file)) {
            std::cerr << "Ошибка чтения системы 2x2 #" << (i + 1) << '\n';
            return 1;
        }
    }
    for (int i = 0; i < 5; ++i) {
        if (!systems3x3[i].readFromStream(file)) {
            std::cerr << "Ошибка чтения системы 3x3 #" << (i + 1) << '\n';
            return 1;
        }
    }
    file.close();

    std::cout << "=== 1. РЕШЕНИЕ 5 СИСТЕМ 2x2 (ОБЩИЙ ШАБЛОН <float, 2>) ===\n";
    for (int i = 0; i < 5; ++i) {
        std::cout << "\nСистема #" << (i + 1) << ":\n";
        printSystem(systems2x2[i]);
        solve(systems2x2[i]);
    }

    std::cout << "\n=== 2. РЕШЕНИЕ 5 СИСТЕМ 3x3 (СПЕЦИАЛИЗАЦИЯ <double, 3>) ===\n";
    for (int i = 0; i < 5; ++i) {
        std::cout << "\nСистема #" << (i + 6) << ":\n";
        printSystem(systems3x3[i]);
        solve(systems3x3[i]);
    }

    std::cout << "\n=== 3. ПРОВЕРКА ДРУЖЕСТВЕННОЙ ФУНКЦИИ scaleEquation ===\n";
    std::cout << "Первая система 3x3 до умножения первой строки на 2:\n";
    printSystem(systems3x3[0]);
    scaleEquation(systems3x3[0], 0, 2.0);
    std::cout << "После scaleEquation(systems3x3[0], 0, 2.0):\n";
    printSystem(systems3x3[0]);
    solve(systems3x3[0]); // Корни не должны измениться!

    std::cout << "\n=== 4. СТАТИСТИКА (СТАТИЧЕСКИЕ ЧЛЕНЫ КЛАССОВ) ===\n";
    std::cout << "Всего решено систем <float, 2>: "
              << LinearSystem<float, 2>::getTotalSystemsSolved() << '\n';
    std::cout << "Всего решено систем <double, 3>: "
              << LinearSystem<double, 3>::getTotalSystemsSolved() << '\n';

    return 0;
}