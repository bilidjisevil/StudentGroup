#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <iostream>

// Абстрактный базовый класс для сущностей-людей (предок для класса STUDENT)
class Person {
protected:
    std::string fullName; // Фамилия и инициалы (доступны в классах-наследниках)

public:
    Person();                                  // Конструктор без параметров
    explicit Person(const std::string& name);  // Конструктор с параметром (ФИО)
    Person(const Person& other);               // Конструктор копирования
    virtual ~Person();                         // Виртуальный деструктор для корректного удаления через базовый указатель

    std::string getFullName() const;           // Получить ФИО
    void setFullName(const std::string& name); // Задать ФИО с проверкой на пустую строку

    // Чисто виртуальный метод вывода информации в произвольный выходной поток
    virtual void printInfo(std::ostream& out) const = 0;
};

#endif // PERSON_H