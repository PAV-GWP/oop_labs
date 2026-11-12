/**
 * @file Lion.h
 * @brief Заголовочный файл конкретного класса Lion (Лев).
 */

#ifndef LION_H
#define LION_H

#include "Mammal.h"

/**
 * @class Lion
 * @brief Конкретный класс третьего уровня иерархии, представляющий льва.
 */
class Lion : public Mammal {
private:
    int prideSize; ///< Численность львиного прайда (количество особей)

public:
    /**
     * @brief Конструктор инициализации льва.
     * @param name Кличка льва.
     * @param age Возраст (в годах).
     * @param gestationPeriod Срок вынашивания (в днях).
     * @param nursing Выкармливает ли молоком.
     * @param prideSize Размер прайда.
     */
    Lion(const char* name, int age, int gestationPeriod, bool nursing, int prideSize);

    /**
     * @brief Конструктор копирования.
     * @param other Копируемый объект Lion.
     */
    Lion(const Lion& other);

    /**
     * @brief Оператор присваивания.
     * @param other Присваиваемый объект Lion.
     * @return Ссылка на текущий объект (*this).
     */
    Lion& operator=(const Lion& other);

    /**
     * @brief Реализация львиного рыка.
     */
    void makeSound() const override;

    /**
     * @brief Возвращает биологический вид льва.
     * @return Строка "Лев (Panthera leo)".
     */
    const char* getSpecies() const override;

    /**
     * @brief Вывод полной карточки льва.
     */
    void printInfo() const override;
};

#endif // LION_H