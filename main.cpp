#include <iostream>
#include <string>
#include <limits>
#include <windows.h>
#include "STUDENT.h"
#include "StudentGroup.h"
#include "TextProcessor.h"
#include "AppException.h"

// Безопасно считывает целое число из std::cin; при ошибке выбрасывает AppException
int readInt(const std::string& prompt) {
    int value;
    std::cout << prompt;
    if (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw AppException("Ошибка ввода: ожидалось целое число.");
    }
    return value;
}

// Подменю редактирования выбранного поля или всей записи конкретного студента
void editStudentMenu(StudentGroup& group) {
    if (group.getSize() == 0) {
        throw AppException("Список студентов пуст, редактирование невозможно.");
    }
    group.printAll();
    int index = readInt("Введите индекс студента для редактирования: ");
    STUDENT* st = group.getStudentAt(index);

    std::cout << "\nВыберите поле для редактирования:\n"
        << "1. Фамилия и инициалы\n"
        << "2. Номер группы\n"
        << "3. Отдельная оценка по индексу\n"
        << "4. Весь список оценок\n"
        << "5. Полная перезапись записи студента\n";
    int fieldChoice = readInt("Ваш выбор: ");

    switch (fieldChoice) {
    case 1: { // Редактирование ФИО
        std::string newName;
        std::cout << "Введите новые фамилию и инициалы: ";
        std::getline(std::cin >> std::ws, newName);
        st->setFullName(newName);
        std::cout << "ФИО успешно обновлено.\n";
        break;
    }
    case 2: { // Редактирование номера группы
        int newGroup = readInt("Введите новый номер группы: ");
        st->setGroupNumber(newGroup);
        std::cout << "Номер группы успешно обновлён.\n";
        break;
    }
    case 3: { // Редактирование одной оценки по индексу
        std::cout << "Текущее количество оценок: " << st->getGradesCount() << "\n";
        int gIdx = readInt("Введите индекс оценки (от 0 до " + std::to_string(st->getGradesCount() - 1) + "): ");
        int gVal = readInt("Введите новое значение оценки (2-5): ");
        st->setGradeAt(gIdx, gVal);
        std::cout << "Оценка успешно изменена.\n";
        break;
    }
    case 4: { // Полная замена массива оценок
        int count = readInt("Введите новое количество оценок: ");
        if (count <= 0) {
            throw AppException("Количество оценок должно быть больше 0.");
        }
        int* arr = new int[count];
        std::cout << "Введите " << count << " оценок через пробел: ";
        for (int i = 0; i < count; ++i) {
            if (!(std::cin >> arr[i])) {
                delete[] arr;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                throw AppException("Ошибка ввода оценки.");
            }
        }
        try {
            st->setGrades(arr, count);
        }
        catch (...) {
            delete[] arr;
            throw;
        }
        delete[] arr;
        std::cout << "Список оценок обновлён.\n";
        break;
    }
    case 5: { // Повторный ввод всех полей студента через перегруженный оператор '>>'
        std::cin >> *st;
        std::cout << "Запись студента полностью обновлена.\n";
        break;
    }
    default:
        throw AppException("Некорректный пункт меню редактирования.");
    }
}

// Точка входа в программу: создаёт динамический контейнер, управляет главным меню и перехватывает исключения
int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, "");

    // Контейнер создаётся динамически в куче (heap)
    StudentGroup* group = new StudentGroup();
    bool running = true;

    while (running) {
        std::cout << "\nГЛАВНОЕ МЕНЮ\n"
            << "1. Добавить студента на любую позицию\n"
            << "2. Удалить студента по позиции\n"
            << "3. Редактировать запись студента\n"
            << "4. Вывести список всех студентов\n"
            << "5. Упорядочить студентов по возрастанию среднего балла\n"
            << "6. Вывести студентов, имеющих только оценки 4 и 5\n"
            << "7. (Задание 2)Поиск предложений со словом в файле\n"
            << "0. Выход из программы\n";

        try {
            int choice = readInt("Выберите пункт меню: ");
            switch (choice) {
            case 1: { // Добавление нового объекта STUDENT на произвольную позицию [0..size]
                std::cout << "Доступные позиции для вставки: от 0 до " << group->getSize() << "\n";
                int pos = readInt("Введите позицию вставки: ");
                STUDENT* newStudent = new STUDENT();
                try {
                    std::cin >> *newStudent;
                    group->insertAt(pos, newStudent);
                    std::cout << "Студент успешно добавлен на позицию " << pos << ".\n";
                }
                catch (...) {
                    // Если ввод или вставка не удались, удаляем созданный объект вручную
                    delete newStudent;
                    throw;
                }
                break;
            }
            case 2: { // Удаление студента по индексу
                group->printAll();
                int pos = readInt("Введите позицию студента для удаления: ");
                group->removeAt(pos);
                std::cout << "Студент удалён.\n";
                break;
            }
            case 3: { // Редактирование существующей записи
                editStudentMenu(*group);
                break;
            }
            case 4: { // Вывод всех записей
                group->printAll();
                break;
            }
            case 5: { // Сортировка по возрастанию среднего балла
                group->sortByAverage();
                std::cout << "Список студентов отсортирован по возрастанию среднего балла.\n";
                group->printAll();
                break;
            }
            case 6: { // Вывод студентов, у которых все оценки 4 и 5
                group->printGoodStudents();
                break;
            }
            case 7: { // Поиск предложений по слову из текстового файла
                std::string filePath;
                std::string word;
                std::cout << "Введите имя или путь к текстовому файлу: ";
                std::getline(std::cin >> std::ws, filePath);
                std::cout << "Введите искомое слово: ";
                std::cin >> word;

                TextProcessor processor(filePath);
                processor.findSentencesWithWord(word);
                break;
            }
            case 0: { // Корректный выход из цикла меню
                running = false;
                break;
            }
            default:
                throw AppException("Выбран несуществующий пункт меню.");
            }
        }
        catch (const AppException& ex) {
            // Перехват пользовательских исключений с выводом пояснения
            std::cerr << "\n[ИСКЛЮЧЕНИЕ]: " << ex.what() << "\n";
        }
        catch (const std::exception& ex) {
            // Резервный перехват стандартных исключений
            std::cerr << "\n[СИСТЕМНАЯ ОШИБКА]: " << ex.what() << "\n";
        }
    }

    // Освобождаем динамически выделенный контейнер перед завершением работы
    delete group;
    std::cout << "Работа программы завершена.\n";
    return 0;
}