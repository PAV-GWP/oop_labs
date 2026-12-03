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

//  ПОЛНАЯ СПЕЦИАЛИЗАЦИЯ КЛАССА ДЛЯ <double, 3> (МЕТОД КРАМЕРА)
template <> // пустые скобки означают, что все параметры шаблона заданы жёстко
class LinearSystem<double, 3> {
private:
    double A[3][3];
    double B[3];

    inline static int totalSystemsSolved = 0;

    // развёрнутая формула определителя матрицы 3x3 (без циклов)
    double det3(double a00, double a01, double a02,
                double a10, double a11, double a12,
                double a20, double a21, double a22) const {
        return a00 * (a11 * a22 - a12 * a21)
             - a01 * (a10 * a22 - a12 * a20)
             + a02 * (a10 * a21 - a11 * a20);
    }

public:
    LinearSystem() {
        for (size_t i = 0; i < 3; ++i) {
            B[i] = 0.0;
            for (size_t j = 0; j < 3; ++j) {
                A[i][j] = 0.0;
            }
        }
    }

    bool readFromStream(std::istream& in) {
        for (size_t i = 0; i < 3; ++i) {
            for (size_t j = 0; j < 3; ++j) {
                if (!(in >> A[i][j])) return false;
            }
            if (!(in >> B[i])) return false;
        }
        return true;
    }

    // решение системы 3x3 по формулам Крамера
    bool solveCramer(double x[3]) const {
        // главный определитель системы
        double det = det3(A[0][0], A[0][1], A[0][2],
                          A[1][0], A[1][1], A[1][2],
                          A[2][0], A[2][1], A[2][2]);

        // если определитель близок к нулю, делить нельзя — единственного решения нет
        if (std::abs(det) < 1e-9) {
            return false;
        }

        // вспомогательные определители: по очереди заменяем 1-й, 2-й и 3-й столбцы на вектор B
        double det1 = det3(B[0], A[0][1], A[0][2],
                           B[1], A[1][1], A[1][2],
                           B[2], A[2][1], A[2][2]);

        double det2 = det3(A[0][0], B[0], A[0][2],
                           A[1][0], B[1], A[1][2],
                           A[2][0], B[2], A[2][2]);

        double det3_val = det3(A[0][0], A[0][1], B[0],
                               A[1][0], A[1][1], B[1],
                               A[2][0], A[2][1], B[2]);

        x[0] = det1 / det;
        x[1] = det2 / det;
        x[2] = det3_val / det;
        return true;
    }

    static int getTotalSystemsSolved() {
        return totalSystemsSolved;
    }

    friend void printSystem<double, 3>(const LinearSystem<double, 3>& sys);
    friend void solve<double, 3>(const LinearSystem<double, 3>& sys);
    friend void scaleEquation<double, 3>(LinearSystem<double, 3>& sys, size_t eqIndex, double factor);
};

//ДРУЖЕСТВЕННАЯ ФУНКЦИЯ (УМНОЖЕНИЕ УРАВНЕНИЯ НА ЧИСЛО)
template <typename T, size_t N>
void scaleEquation(LinearSystem<T, N>& sys, size_t eqIndex, T factor) {
    if (eqIndex >= N) return; // защита от выхода за границы массива

    // напрямую меняем закрытые поля A и B, так как функция объявлена friend
    for (size_t j = 0; j < N; ++j) {
        sys.A[eqIndex][j] *= factor;
    }
    sys.B[eqIndex] *= factor;
}

// ГЛОБАЛЬНАЯ ШАБЛОННАЯ ФУНКЦИЯ ВЫВОДА СИСТЕМЫ НА ЭКРАН
template <typename T, size_t N>
void printSystem(const LinearSystem<T, N>& sys) {
    for (size_t i = 0; i < N; ++i) {
        for (size_t j = 0; j < N; ++j) {
            std::cout << sys.A[i][j] << "*x" << (j + 1);
            if (j + 1 < N) std::cout << " + ";
        }
        std::cout << " = " << sys.B[i] << '\n';
    }
}

//ГЛОБАЛЬНАЯ ФУНКЦИЯ РЕШЕНИЯ — ОБЩИЙ СЛУЧАЙ (МЕТОД ГАУССА)
template <typename T, size_t N>
void solve(const LinearSystem<T, N>& sys) {
    // копируем систему во временные массивы, чтобы не испортить исходные данные в объекте
    T a[N][N];
    T b[N];
    for (size_t i = 0; i < N; ++i) {
        b[i] = sys.B[i];
        for (size_t j = 0; j < N; ++j) {
            a[i][j] = sys.A[i][j];
        }
    }

    // прямой ход метода Гаусса: приводим матрицу к треугольному виду (нули под диагональю)
    for (size_t k = 0; k < N; ++k) {
        // если на диагонали оказался ноль, меняем текущую строку со строкой ниже
        if (std::abs(a[k][k]) < static_cast<T>(1e-6)) {
            for (size_t r = k + 1; r < N; ++r) {
                if (std::abs(a[r][k]) >= static_cast<T>(1e-6)) {
                    for (size_t c = 0; c < N; ++c) std::swap(a[k][c], a[r][c]);
                    std::swap(b[k], b[r]);
                    break;
                }
            }
        }
        if (std::abs(a[k][k]) < static_cast<T>(1e-6)) {
            std::cout << "Система не имеет единственного решения.\n";
            return;
        }

        // вычитаем текущую строку из всех нижних строк, чтобы обнулить элементы под a[k][k]
        for (size_t i = k + 1; i < N; ++i) {
            T factor = a[i][k] / a[k][k];
            for (size_t j = k; j < N; ++j) {
                a[i][j] -= factor * a[k][j];
            }
            b[i] -= factor * b[k];
        }
    }

    // обратный ход: находим корни снизу вверх от последнего уравнения к первому
    T x[N];
    for (int i = static_cast<int>(N) - 1; i >= 0; --i) {
        T sum = b[i];
        for (size_t j = i + 1; j < N; ++j) {
            sum -= a[i][j] * x[j];
        }
        x[i] = sum / a[i][i];
    }

    LinearSystem<T, N>::totalSystemsSolved++;

    std::cout << "Решение (метод Гаусса): ";
    for (size_t i = 0; i < N; ++i) {
        std::cout << "x" << (i + 1) << " = " << x[i] << (i + 1 < N ? ", " : "\n");
    }
}

// ЯВНАЯ СПЕЦИАЛИЗАЦИЯ ФУНКЦИИ solve ДЛЯ <double, 3>
template <>
inline void solve(const LinearSystem<double, 3>& sys) {
    // для 3x3 вместо общего метода Гаусса вызываем быстрый метод Крамера
    double x[3];
    if (!sys.solveCramer(x)) {
        std::cout << "Система 3x3 не имеет единственного решения (det = 0).\n";
        return;
    }

    LinearSystem<double, 3>::totalSystemsSolved++;

    std::cout << "Решение 3x3 (специализация, метод Крамера): "
              << "x1 = " << x[0] << ", x2 = " << x[1] << ", x3 = " << x[2] << '\n';
}

#endif