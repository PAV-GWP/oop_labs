/**
 * @file Bat.h
 * @brief Заголовочный файл гибридного класса Bat (Летучая мышь).
 */

#ifndef BAT_H
#define BAT_H

#include "Mammal.h"
#include "Bird.h"

/**
 * @class Bat
 * @brief Гибридный класс с множественным ромбовидным наследованием от Mammal и Bird.
 * @details Объединяет признаки млекопитающего и летающего существа. Благодаря
 * виртуальному наследованию содержит ровно один базовый подобъект Animal.
 */
class Bat : public Mammal, public Bird {
private:
    double echolocationFreq; ///< Рабочая частота ультразвуковой эхолокации (в кГц)

public:
    /**
     * @brief Конструктор инициализации летучей мыши.
     * @param name Кличка.
     * @param age Возраст (в годах).
     * @param gestationPeriod Срок вынашивания (в днях).
     * @param nursing Выкармливает ли молоком.
     * @param wingspan Размах крыльев (в метрах).
     * @param canFly Способность к полёту.
     * @param echolocationFreq Частота ультразвука (в кГц).
     */
    Bat(const char* name, int age, int gestationPeriod, bool nursing,
        double wingspan, bool canFly, double echolocationFreq);

    /**
     * @brief Конструктор копирования.
     * @param other Копируемый объект Bat.
     */
    Bat(const Bat& other);

    /**
     * @brief Оператор присваивания.
     * @param other Присваиваемый объект Bat.
     * @return Ссылка на текущий объект (*this).
     */
    Bat& operator=(const Bat& other);

    /**
     * @brief Генерация ультразвукового сигнала эхолокации.
     */
    void makeSound() const override;

    /**
     * @brief Ночной полёт с ориентацией по эхолокации.
     */
    void move() const override;

    /**
     * @brief Возвращает биологический вид летучей мыши.
     * @return Строка "Летучая мышь (Chiroptera)".
     */
    const char* getSpecies() const override;

    /**
     * @brief Вывод полной карточки летучей мыши с данными обоих родителей.
     */
    void printInfo() const override;
};

#endif // BAT_H