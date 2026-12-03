#ifndef LINEAR_SYSTEM_H
#define LINEAR_SYSTEM_H

#include <iostream>
#include <fstream>
#include <cmath>
#include <utility>
#include <type_traits>

// Предварительные объявления класса и глобальных шаблонных функций
// T - тип данных N -(рамер) конкретное целое не минусовое число
template <typename T, size_t N>
class LinearSystem;

template <typename T, size_t N>
void printSystem(const LinearSystem<T, N>& sys);

template <typename T, size_t N>
void solve(const LinearSystem<T, N>& sys);

template <typename T, size_t N>
void scaleEquation(LinearSystem<T, N>& sys, size_t eqIndex, T factor);

// основной шаблонный класс LinearSystem<T, N>
template <typename T, size_t N>
class LinearSystem {
    // Ограничение типов: разрешены только числа с плавающей точкой (float, double, long double)
    static_assert(std::is_floating_point_v<T>, "Only floating point types are allowed for LinearSystem");

private:
    T A[N][N]; // Матрица коэффициентов (размер задаётся нетиповым параметром N)
    T B[N];    // Вектор свободных членов

    // Статический член-данных для подсчёта решённых систем данного типа
    inline static int totalSystemsSolved = 0;

public:
// конструктор, запускается при создании объекта и заполняем
// матрицу А и В векторами
    LinearSystem() {
        for (size_t i = 0; i < N; ++i) {
            B[i] = 0;
            for (size_t j = 0; j < N; ++j) {
                A[i][j] = 0;
            }
        }
    }

    // считывает одну систему из файлового потока (сначала строку матрицы A, затем B)
    bool readFromStream(std::istream& in) {
        for (size_t i = 0; i < N; ++i) {
            for (size_t j = 0; j < N; ++j) {
                if (!(in >> A[i][j])) return false;
            }
            if (!(in >> B[i])) return false;
        }
        return true;
    }

    // статический геттер для получения общего числа решённых систем
    static int getTotalSystemsSolved() {
        return totalSystemsSolved;
    }

    // открываем доступ к закрытым полям A, B и счётчику для внешних шаблонных функций
    friend void printSystem<T, N>(const LinearSystem<T, N>& sys);
    friend void solve<T, N>(const LinearSystem<T, N>& sys);
    friend void scaleEquation<T, N>(LinearSystem<T, N>& sys, size_t eqIndex, T factor);
};

#endif