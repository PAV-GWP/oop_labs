/**
 * @file Bird.h
 * @brief Заголовочный файл промежуточного абстрактного класса Bird.
 */

#ifndef BIRD_H
#define BIRD_H

#include "Animal.h"

/**
 * @class Bird
 * @brief Промежуточный класс, описывающий птиц и летающих животных.
 * @details Использует виртуальное наследование от Animal (virtual public Animal)
 * для корректного слияния веток в классе Bat.
 */
class Bird : virtual public Animal {
protected:
    double wingspan; ///< Размах крыльев (в метрах)
    bool canFly;     ///< Способность к активному полёту

public:
    /**
     * @brief Конструктор инициализации птицы.
     * @param name Кличка животного.
     * @param age Возраст (в годах).
     * @param wingspan Размах крыльев (в метрах).
     * @param canFly Умеет ли летать (true / false).
     */
    Bird(const char* name, int age, double wingspan, bool canFly);

    /**
     * @brief Конструктор копирования.
     * @param other Копируемый объект Bird.
     */
    Bird(const Bird& other);

    /**
     * @brief Оператор присваивания.
     * @param other Присваиваемый объект Bird.
     * @return Ссылка на текущий объект (*this).
     */
    Bird& operator=(const Bird& other);

    /**
     * @brief Переопределённый способ передвижения (полёт или бег по земле).
     */
    void move() const override;

    /**
     * @brief Вывод информации об общих и специфических полях птицы.
     */
    void printInfo() const override;
};

#endif // BIRD_H