/**
 * @file Parrot.h
 * @brief Заголовочный файл конкретного класса Parrot (Попугай).
 */

#ifndef PARROT_H
#define PARROT_H

#include "Bird.h"

/**
 * @class Parrot
 * @brief Конкретный класс третьего уровня иерархии, представляющий попугая.
 */
class Parrot : public Bird {
private:
    int vocabularySize; ///< Словарный запас попугая (количество слов)

public:
    /**
     * @brief Конструктор инициализации попугая.
     * @param name Кличка попугая.
     * @param age Возраст (в годах).
     * @param wingspan Размах крыльев (в метрах).
     * @param canFly Умеет ли летать.
     * @param vocabularySize Количество выученных слов.
     */
    Parrot(const char* name, int age, double wingspan, bool canFly, int vocabularySize);

    /**
     * @brief Конструктор копирования.
     * @param other Копируемый объект Parrot.
     */
    Parrot(const Parrot& other);

    /**
     * @brief Оператор присваивания.
     * @param other Присваиваемый объект Parrot.
     * @return Ссылка на текущий объект (*this).
     */
    Parrot& operator=(const Parrot& other);

    /**
     * @brief Реализация звукового сигнала и речи попугая.
     */
    void makeSound() const override;

    /**
     * @brief Возвращает биологический вид попугая.
     * @return Строка "Попугай (Psittaciformes)".
     */
    const char* getSpecies() const override;

    /**
     * @brief Вывод полной карточки попугая.
     */
    void printInfo() const override;
};

#endif // PARROT_H