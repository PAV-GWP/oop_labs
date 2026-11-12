/**
 * @file Mammal.h
 * @brief Заголовочный файл промежуточного абстрактного класса Mammal.
 */

#ifndef MAMMAL_H
#define MAMMAL_H

#include "Animal.h"

/**
 * @class Mammal
 * @brief Промежуточный класс, описывающий млекопитающих.
 * @details Использует виртуальное наследование от Animal (virtual public Animal)
 * для предотвращения дублирования базового подобъекта при ромбовидном наследовании.
 */
class Mammal : virtual public Animal {
protected:
    int gestationPeriod; ///< Продолжительность беременности (в днях)
    bool nursing;        ///< Признак вскармливания детёнышей молоком

public:
    /**
     * @brief Конструктор инициализации млекопитающего.
     * @param name Кличка животного.
     * @param age Возраст (в годах).
     * @param gestationPeriod Срок вынашивания потомства (в днях).
     * @param nursing Выкармливает ли молоком (true / false).
     */
    Mammal(const char* name, int age, int gestationPeriod, bool nursing);

    /**
     * @brief Конструктор копирования.
     * @param other Копируемый объект Mammal.
     */
    Mammal(const Mammal& other);

    /**
     * @brief Оператор присваивания.
     * @param other Присваиваемый объект Mammal.
     * @return Ссылка на текущий объект (*this).
     */
    Mammal& operator=(const Mammal& other);

    /**
     * @brief Переопределённый способ передвижения млекопитающих по суше.
     */
    void move() const override;

    /**
     * @brief Вывод информации об общих и специфических полях млекопитающего.
     */
    void printInfo() const override;
};

#endif // MAMMAL_H