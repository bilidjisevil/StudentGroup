#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"
#include <iostream>
#include <string>

// Класс STUDENT расширяет Person номером группы и динамическим массивом оценок
class STUDENT : public Person {
private:
    int groupNumber; // Номер учебной группы
    int* grades;     // Указатель на динамический массив оценок
    int gradesCount; // Текущее количество оценок в массиве

    // Вспомогательные методы управления динамическим массивом оценок
    void copyGrades(const int* srcGrades, int count); // Выделяет память и копирует оценки с валидацией
    void clearGrades();                               // Освобождает память массива оценок и сбрасывает счётчик

public:
    STUDENT();                                                               // Конструктор без параметров
    STUDENT(const std::string& name, int group, const int* initGrades, int count); // Конструктор с параметрами
    STUDENT(const STUDENT& other);                                           // Конструктор копирования (глубокое копирование)
    ~STUDENT() override;                                                     // Деструктор с освобождением массива оценок

    STUDENT& operator=(const STUDENT& other); // Перегрузка оператора присваивания (глубокое копирование)

    // Методы доступа (get и set) к группе и оценкам
    int getGroupNumber() const;
    void setGroupNumber(int group);

    int getGradesCount() const;
    int getGradeAt(int index) const;
    void setGradeAt(int index, int value);
    void setGrades(const int* newGrades, int count);

    // Методы для решения задач по варианту
    double getAverage() const;      // Вычисляет средний балл студента
    bool hasOnlyFourAndFive() const; // Проверяет, состоят ли все оценки только из 4 и 5

    void printInfo(std::ostream& out) const override; // Форматированный вывод сведений о студенте

    // Перегруженные операции вставки (<<) и извлечения (>>) для стандартных потоков
    friend std::ostream& operator<<(std::ostream& out, const STUDENT& st);
    friend std::istream& operator>>(std::istream& in, STUDENT& st);
};

#endif // STUDENT_H