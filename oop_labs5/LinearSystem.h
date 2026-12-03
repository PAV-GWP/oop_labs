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

#endif