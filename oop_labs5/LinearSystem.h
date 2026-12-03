/**
 * @file LinearSystem.h
 * @brief Шаблонный класс и функции для решения систем линейных алгебраических уравнений (СЛАУ).
 * @details Содержит общий шаблон LinearSystem<T, N> (метод Гаусса),
 *          полную специализацию LinearSystem<double, 3> (метод Крамера),
 *          дружественную функцию масштабирования уравнения и глобальные шаблонные функции.
 */

#ifndef LINEAR_SYSTEM_H
#define LINEAR_SYSTEM_H

#include <iostream>
#include <fstream>
#include <cmath>
#include <utility>
#include <type_traits>

// Предварительные объявления класса и глобальных шаблонных функций
// T - тип данных, N - (размер) конкретное целое не минусовое число
template <typename T, size_t N>
class LinearSystem;

template <typename T, size_t N>
void printSystem(const LinearSystem<T, N>& sys);

template <typename T, size_t N>
void solve(const LinearSystem<T, N>& sys);

template <typename T, size_t N>
void scaleEquation(LinearSystem<T, N>& sys, size_t eqIndex, T factor);

/**
 * @class LinearSystem
 * @brief Шаблонный класс, инкапсулирующий матрицу коэффициентов и вектор свободных членов СЛАУ.
 * @tparam T Тип элементов матрицы и вектора (разрешены только типы с плавающей точкой).
 * @tparam N Нетиповой параметр — размерность системы (количество уравнений и неизвестных).
 */
template <typename T, size_t N>
class LinearSystem {
    // Ограничение типов: разрешены только числа с плавающей точкой (float, double, long double)
    static_assert(std::is_floating_point_v<T>, "Only floating point types are allowed for LinearSystem");

private:
    T A[N][N]; ///< Матрица коэффициентов размером N x N (создаётся на стеке/внутри объекта).
    T B[N];    ///< Вектор свободных членов размером N.

    inline static int totalSystemsSolved = 0; ///< Статический счётчик решённых систем данного типа.

public:
    /**
     * @brief Конструктор по умолчанию.
     * @details Инициализирует матрицу A и вектор B нулями, чтобы избежать мусорных значений.
     */
    LinearSystem() {
        for (size_t i = 0; i < N; ++i) {
            B[i] = 0;
            for (size_t j = 0; j < N; ++j) {
                A[i][j] = 0;
            }
        }
    }

    /**
     * @brief Считывает коэффициенты матрицы A и вектора B из входного потока.
     * @param in Входной поток (например, файловый поток std::ifstream).
     * @return true, если система успешно считана; false при ошибке чтения или нехватке данных.
     */
    bool readFromStream(std::istream& in) {
        for (size_t i = 0; i < N; ++i) {
            for (size_t j = 0; j < N; ++j) {
                if (!(in >> A[i][j])) return false;
            }
            if (!(in >> B[i])) return false;
        }
        return true;
    }

    /**
     * @brief Возвращает общее количество решённых систем данного инстанцирования шаблона.
     * @return Количество решённых СЛАУ.
     */
    static int getTotalSystemsSolved() {
        return totalSystemsSolved;
    }

    // открываем доступ к закрытым полям A, B и счётчику для внешних шаблонных функций
    friend void printSystem<T, N>(const LinearSystem<T, N>& sys);
    friend void solve<T, N>(const LinearSystem<T, N>& sys);
    friend void scaleEquation<T, N>(LinearSystem<T, N>& sys, size_t eqIndex, T factor);
};

/**
 * @brief Полная специализация шаблонного класса LinearSystem для типа double и размерности 3x3.
 * @details Оптимизирована для систем 3x3: вместо общего метода Гаусса используется
 *          прямой расчёт корней по развёрнутым формулам метода Крамера.
 */
template <>
class LinearSystem<double, 3> {
private:
    double A[3][3]; ///< Матрица коэффициентов 3x3.
    double B[3];    ///< Вектор свободных членов из 3 элементов.

    inline static int totalSystemsSolved = 0; ///< Счётчик решённых систем типа <double, 3>.

    /**
     * @brief Вычисляет определитель матрицы 3x3 по развёрнутой формуле.
     * @param a00 Элемент (0, 0).
     * @param a01 Элемент (0, 1).
     * @param a02 Элемент (0, 2).
     * @param a10 Элемент (1, 0).
     * @param a11 Элемент (1, 1).
     * @param a12 Элемент (1, 2).
     * @param a20 Элемент (2, 0).
     * @param a21 Элемент (2, 1).
     * @param a22 Элемент (2, 2).
     * @return Значение определителя третьего порядка.
     */
    double det3(double a00, double a01, double a02,
                double a10, double a11, double a12,
                double a20, double a21, double a22) const {
        return a00 * (a11 * a22 - a12 * a21)
             - a01 * (a10 * a22 - a12 * a20)
             + a02 * (a10 * a21 - a11 * a20);
    }

public:
    /**
     * @brief Конструктор по умолчанию для специализированной системы 3x3.
     */
    LinearSystem() {
        for (size_t i = 0; i < 3; ++i) {
            B[i] = 0.0;
            for (size_t j = 0; j < 3; ++j) {
                A[i][j] = 0.0;
            }
        }
    }

    /**
     * @brief Считывает систему размерности 3x3 из входного потока.
     * @param in Входной поток данных.
     * @return true при успешном чтении, иначе false.
     */
    bool readFromStream(std::istream& in) {
        for (size_t i = 0; i < 3; ++i) {
            for (size_t j = 0; j < 3; ++j) {
                if (!(in >> A[i][j])) return false;
            }
            if (!(in >> B[i])) return false;
        }
        return true;
    }

    /**
     * @brief Решает систему 3x3 методом Крамера.
     * @param[out] x Массив из 3 элементов, в который записываются найденные корни x1, x2, x3.
     * @return true, если главный определитель не равен нулю и корни найдены; иначе false.
     */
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

    /**
     * @brief Возвращает количество решённых систем специализации <double, 3>.
     * @return Число решённых систем 3x3.
     */
    static int getTotalSystemsSolved() {
        return totalSystemsSolved;
    }

    friend void printSystem<double, 3>(const LinearSystem<double, 3>& sys);
    friend void solve<double, 3>(const LinearSystem<double, 3>& sys);
    friend void scaleEquation<double, 3>(LinearSystem<double, 3>& sys, size_t eqIndex, double factor);
};

/**
 * @brief Дружественная шаблонная функция для умножения выбранного уравнения системы на число.
 * @tparam T Тип элементов системы.
 * @tparam N Размерность системы.
 * @param[in,out] sys Ссылка на изменяемый объект СЛАУ.
 * @param eqIndex Индекс уравнения (строки), начиная с 0.
 * @param factor Множитель, на который умножаются коэффициенты строки и свободный член.
 */
template <typename T, size_t N>
void scaleEquation(LinearSystem<T, N>& sys, size_t eqIndex, T factor) {
    if (eqIndex >= N) return; // защита от выхода за границы массива

    // напрямую меняем закрытые поля A и B, так как функция объявлена friend
    for (size_t j = 0; j < N; ++j) {
        sys.A[eqIndex][j] *= factor;
    }
    sys.B[eqIndex] *= factor;
}

/**
 * @brief Глобальная шаблонная функция вывода СЛАУ в стандартный поток вывода.
 * @tparam T Тип элементов системы.
 * @tparam N Размерность системы.
 * @param sys Константная ссылка на объект СЛАУ.
 */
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

/**
 * @brief Глобальная шаблонная функция решения СЛАУ общим методом Гаусса.
 * @tparam T Тип элементов системы.
 * @tparam N Размерность системы.
 * @param sys Константная ссылка на решаемую систему уравнений.
 */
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

/**
 * @brief Явная специализация глобальной функции solve для LinearSystem<double, 3>.
 * @details Вызывает оптимизированный метод Крамера вместо общего метода Гаусса.
 * @param sys Константная ссылка на систему размерности 3x3.
 */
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