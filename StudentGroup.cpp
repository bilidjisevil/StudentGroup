#include "StudentGroup.h"
#include "AppException.h"
#include <iostream>

// Увеличивает или перевыделяет массив указателей STUDENT** с сохранением существующих указателей
void StudentGroup::resize(int newCapacity) {
    if (newCapacity < size) {
        newCapacity = size;
    }
    if (newCapacity <= 0) {
        newCapacity = 2;
    }
    STUDENT** newList = new STUDENT * [newCapacity];
    for (int i = 0; i < size; ++i) {
        newList[i] = list[i];
    }
    delete[] list; // Удаляем старый массив указателей (сами объекты STUDENT не удаляются)
    list = newList;
    capacity = newCapacity;
}

// Конструктор по умолчанию выделяет память под массив указателей начальной ёмкости 2
StudentGroup::StudentGroup() : list(nullptr), size(0), capacity(2) {
    list = new STUDENT * [capacity];
    std::cout << "[Конструктор без параметров] StudentGroup\n";
}

// Конструктор с параметрами задаёт начальную ёмкость контейнера
StudentGroup::StudentGroup(int initCapacity) : list(nullptr), size(0), capacity(initCapacity) {
    if (initCapacity <= 0) {
        throw AppException("Начальная ёмкость группы должна быть больше 0.");
    }
    list = new STUDENT * [capacity];
    std::cout << "[Конструктор с параметрами] StudentGroup (capacity = " << capacity << ")\n";
}

// Конструктор копирования создаёт независимые копии каждого объекта STUDENT
StudentGroup::StudentGroup(const StudentGroup& other)
    : list(nullptr), size(other.size), capacity(other.capacity) {
    list = new STUDENT * [capacity];
    for (int i = 0; i < size; ++i) {
        list[i] = new STUDENT(*other.list[i]); // Вызов конструктора копирования STUDENT
    }
    std::cout << "[Конструктор копирования] StudentGroup\n";
}

// Деструктор освобождает каждый динамический объект STUDENT и сам массив указателей
StudentGroup::~StudentGroup() {
    std::cout << "[Деструктор] StudentGroup (очистка " << size << " записей)\n";
    for (int i = 0; i < size; ++i) {
        delete list[i];
    }
    delete[] list;
    list = nullptr;
    size = 0;
    capacity = 0;
}

int StudentGroup::getSize() const {
    return size;
}

int StudentGroup::getCapacity() const {
    return capacity;
}

// Возвращает указатель на студента по индексу после проверки диапазона
STUDENT* StudentGroup::getStudentAt(int index) const {
    if (index < 0 || index >= size) {
        throw AppException("Индекс студента выходит за пределы списка.");
    }
    return list[index];
}

// Перезаписывает данные существующего студента по индексу с помощью оператора '='
void StudentGroup::setStudentAt(int index, const STUDENT& st) {
    if (index < 0 || index >= size) {
        throw AppException("Индекс студента выходит за пределы списка при замене.");
    }
    *list[index] = st;
}

// Вставляет динамический объект STUDENT на указанную позицию index (0 <= index <= size)
void StudentGroup::insertAt(int index, STUDENT* student) {
    if (student == nullptr) {
        throw AppException("Попытка добавить нулевой указатель на студента.");
    }
    if (index < 0 || index > size) {
        // Удаляем переданный объект, чтобы не допустить утечки памяти при отказе вставки
        delete student;
        throw AppException("Некорректная позиция вставки. Допустимый диапазон: от 0 до " + std::to_string(size) + ".");
    }
    if (size >= capacity) {
        resize(capacity * 2); // Удваиваем ёмкость при заполнении массива
    }
    // Сдвигаем элементы вправо начиная с конца списка, освобождая место под index
    for (int i = size; i > index; --i) {
        list[i] = list[i - 1];
    }
    list[index] = student;
    ++size;
}

// Удаляет объект STUDENT с позиции index и сдвигает оставшиеся элементы влево
void StudentGroup::removeAt(int index) {
    if (size == 0) {
        throw AppException("Список студентов пуст, удаление невозможно.");
    }
    if (index < 0 || index >= size) {
        throw AppException("Некорректная позиция удаления. Допустимый диапазон: от 0 до " + std::to_string(size - 1) + ".");
    }
    delete list[index]; // Освобождаем память удаляемого студента
    for (int i = index; i < size - 1; ++i) {
        list[i] = list[i + 1];
    }
    --size;
}

// Сортирует список студентов по возрастанию среднего балла (сортировка обменом)
void StudentGroup::sortByAverage() {
    if (size < 2) {
        return; // Список из 0 или 1 элемента уже отсортирован
    }
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (list[j]->getAverage() > list[j + 1]->getAverage()) {
                // Меняем местами указатели без копирования тяжёлых объектов
                STUDENT* temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}

// Выводит полный список студентов с их текущими индексами
void StudentGroup::printAll() const {
    if (size == 0) {
        std::cout << "Список студентов пуст.\n";
        return;
    }
    std::cout << "\n--- Текущий список студентов (всего: " << size << ") ---\n";
    for (int i = 0; i < size; ++i) {
        std::cout << "[" << i << "] " << *list[i] << "\n";
    }
}

// Выводит фамилию и номер группы для студентов, имеющих только оценки 4 и 5
void StudentGroup::printGoodStudents() const {
    if (size == 0) {
        std::cout << "Список студентов пуст.\n";
        return;
    }
    bool found = false;
    std::cout << "\n--- Студенты, имеющие только оценки 4 и 5 ---\n";
    for (int i = 0; i < size; ++i) {
        if (list[i]->hasOnlyFourAndFive()) {
            std::cout << "ФИО: " << list[i]->getFullName()
                << " | Группа: " << list[i]->getGroupNumber() << "\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "Студентов, имеющих только оценки 4 и 5, не найдено.\n";
    }
}