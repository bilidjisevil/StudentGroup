#ifndef STUDENTGROUP_H
#define STUDENTGROUP_H

#include "STUDENT.h"

// Контейнер-агрегатор: хранит динамический массив указателей на объекты STUDENT
// без использования стандартных контейнеров STL (std::vector, std::list и т. п.)
class StudentGroup {
private:
    STUDENT** list; // Динамический массив указателей на объекты STUDENT
    int size;       // Фактическое число студентов в списке
    int capacity;   // Текущая выделенная ёмкость массива указателей

    void resize(int newCapacity); // Перевыделяет динамический массив указателей при нехватке места

public:
    StudentGroup();                        // Конструктор без параметров (ёмкость по умолчанию)
    explicit StudentGroup(int initCapacity); // Конструктор с заданной начальной ёмкостью
    StudentGroup(const StudentGroup& other); // Конструктор копирования (глубокое копирование записей)
    ~StudentGroup();                       // Деструктор (удаляет все объекты STUDENT и массив указателей)

    int getSize() const;
    int getCapacity() const;
    STUDENT* getStudentAt(int index) const;
    void setStudentAt(int index, const STUDENT& st);

    void insertAt(int index, STUDENT* student); // Вставляет студента на позицию index (0..size)
    void removeAt(int index);                  // Удаляет студента с позиции index (0..size-1)
    void sortByAverage();                      // Сортирует записи по возрастанию среднего балла

    void printAll() const;         // Выводит все записи с их индексами и средним баллом
    void printGoodStudents() const; // Выводит ФИО и номер группы студентов с оценками только 4 и 5
};

#endif // STUDENTGROUP_H