#include "Person.h"
#include "AppException.h"

// Инициализирует базовый объект значением по умолчанию
Person::Person() : fullName("Неизвестно") {
    std::cout << "[Конструктор без параметров] Person (" << fullName << ")\n";
}

// Инициализирует ФИО и проверяет, что строка не пуста
Person::Person(const std::string& name) : fullName(name) {
    if (name.empty()) {
        throw AppException("ФИО не может быть пустой строкой.");
    }
    std::cout << "[Конструктор с параметрами] Person (" << fullName << ")\n";
}

// Копирует ФИО из существующего объекта Person
Person::Person(const Person& other) : fullName(other.fullName) {
    std::cout << "[Конструктор копирования] Person (" << fullName << ")\n";
}

// Виртуальный деструктор: вызывается при уничтожении объекта-наследника
Person::~Person() {
    std::cout << "[Деструктор] Person (" << fullName << ")\n";
}

std::string Person::getFullName() const {
    return fullName;
}

// Изменяет ФИО, предварительно выбрасывая исключение при пустом вводе
void Person::setFullName(const std::string& name) {
    if (name.empty()) {
        throw AppException("Попытка установить пустое значение ФИО.");
    }
    fullName = name;
}