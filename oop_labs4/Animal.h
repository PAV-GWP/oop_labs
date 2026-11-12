/**
 * @file Animal.h
 * @brief Заголовочный файл базового абстрактного класса Animal.
 * @details Содержит объявление интерфейса животных зоопарка, статических счётчиков
 * поголовья и дружественной функции инспекции.
 */

#ifndef ANIMAL_H
#define ANIMAL_H

#include <iostream>
#include <cstring>

/**
 * @class Animal
 * @brief Абстрактный базовый класс, представляющий животное в зоопарке.
 * @note Класс является абстрактным из-за наличия чисто виртуальных методов
 * makeSound() и getSpecies(). Создание экземпляров напрямую запрещено.
 */
class Animal {
protected: 
    char* name; ///< Динамическая строка с кличкой животного (выделяется в куче)
    int age;    ///< Возраст животного в полных годах

    static int totalCount;       ///< Общее количество живых объектов Animal в памяти
    static Animal* oldestAnimal; ///< Указатель на самое возрастное животное зоопарка

public:
    /**
     * @brief Конструктор инициализации.
     * @param name Кличка животного (C-строка).
     * @param age Возраст животного (в годах).
     */
    Animal(const char* name, int age);

    /**
     * @brief Конструктор копирования (выполняет глубокое копирование).
     * @param other Копируемый объект класса Animal.
     */
    Animal(const Animal& other);

    /**
     * @brief Оператор присваивания с глубоким копированием динамической памяти.
     * @param other Присваиваемый объект класса Animal.
     * @return Ссылка на текущий объект (*this).
     */
    Animal& operator=(const Animal& other);

    /**
     * @brief Виртуальный деструктор для корректного полиморфного удаления наследников.
     */
    virtual ~Animal();

    /**
     * @brief Издать характерный для вида звук (чисто виртуальный метод).
     */
    virtual void makeSound() const = 0;

    /**
     * @brief Передвижение животного (виртуальный метод с поведением по умолчанию).
     */
    virtual void move() const;

    /**
     * @brief Получить название биологического вида (чисто виртуальный метод).
     * @return Константная C-строка с названием вида.
     */
    virtual const char* getSpecies() const = 0;

    /**
     * @brief Вывести подробную информацию о животном в стандартный поток вывода.
     */
    virtual void printInfo() const;

    /**
     * @brief Получить кличку животного.
     * @return Указатель на строку с кличкой.
     */
    const char* getName() const;

    /**
     * @brief Получить возраст животного.
     * @return Возраст в годах.
     */
    int getAge() const;

    /**
     * @brief Получить общее количество созданных и активных в памяти животных.
     * @return Текущее значение счётчика totalCount.
     */
    static int getTotalCount();

    /**
     * @brief Получить указатель на самое старое животное в зоопарке.
     * @return Указатель Animal* на старейший экземпляр или nullptr, если животных нет.
     */
    static Animal* getOldestAnimal();

    /**
     * @brief Обновить указатель на самое возрастное животное при добавлении/изменении объекта.
     * @param candidate Указатель на проверяемое животное.
     */
    static void updateOldest(Animal* candidate);

    /**
     * @brief Дружественная функция внешней инспекции закрытых полей животного.
     * @param a Константная ссылка на проверяемый объект Animal.
     */
    friend void printAnimalInfo(const Animal& a);
};

#endif // ANIMAL_H