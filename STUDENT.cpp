#include "STUDENT.h"
#include "AppException.h"
#include <iomanip> // Для выравнивания колонок и форматирования чисел с плавающей точкой
#include <limits>  // Для очистки буфера ввода при ошибках чтения

// Выделяет динамический массив под count оценок и проверяет каждую оценку (допустимы 2..5)
void STUDENT::copyGrades(const int* srcGrades, int count) {
    if (count <= 0 || srcGrades == nullptr) {
        grades = nullptr;
        gradesCount = 0;
        return;
    }
    gradesCount = count;
    grades = new int[gradesCount]; // Динамическое выделение памяти под массив оценок
    for (int i = 0; i < gradesCount; ++i) {
        if (srcGrades[i] < 2 || srcGrades[i] > 5) {
            // При ошибке сразу освобождаем уже выделенную память, чтобы избежать утечки
            delete[] grades;
            grades = nullptr;
            gradesCount = 0;
            throw AppException("Недопустимая оценка! Оценка должна быть в диапазоне от 2 до 5.");
        }
        grades[i] = srcGrades[i];
    }
}

// Безопасно освобождает динамический массив оценок
void STUDENT::clearGrades() {
    delete[] grades;
    grades = nullptr;
    gradesCount = 0;
}

// Конструктор без параметров вызывает конструктор Person() и задаёт нулевые поля студента
STUDENT::STUDENT() : Person(), groupNumber(0), grades(nullptr), gradesCount(0) {
    std::cout << "[Конструктор без параметров] STUDENT (" << fullName << ")\n";
}

// Конструктор с параметрами проверяет корректность группы и массива оценок
STUDENT::STUDENT(const std::string& name, int group, const int* initGrades, int count)
    : Person(name), groupNumber(0), grades(nullptr), gradesCount(0) {
    if (group <= 0) {
        throw AppException("Номер группы должен быть положительным числом.");
    }
    if (count <= 0 || initGrades == nullptr) {
        throw AppException("Количество оценок студента должно быть больше нуля.");
    }
    groupNumber = group;
    copyGrades(initGrades, count);
    std::cout << "[Конструктор с параметрами] STUDENT (" << fullName << ", гр. " << groupNumber << ")\n";
}

// Конструктор копирования выполняет глубокое копирование динамического массива оценок
STUDENT::STUDENT(const STUDENT& other)
    : Person(other), groupNumber(other.groupNumber), grades(nullptr), gradesCount(0) {
    copyGrades(other.grades, other.gradesCount);
    std::cout << "[Конструктор копирования] STUDENT (" << fullName << ", гр. " << groupNumber << ")\n";
}

// Деструктор выводит диагностику и освобождает динамическую память массива оценок
STUDENT::~STUDENT() {
    std::cout << "[Деструктор] STUDENT (" << fullName << ", гр. " << groupNumber << ")\n";
    clearGrades();
}

// Оператор присваивания с проверкой самоприсваивания и глубоким копированием
STUDENT& STUDENT::operator=(const STUDENT& other) {
    if (this == &other) {
        return *this; // Защита от присваивания объекта самому себе (a = a)
    }
    Person::setFullName(other.fullName);
    groupNumber = other.groupNumber;
    clearGrades(); // Освобождаем старый массив перед выделением нового
    copyGrades(other.grades, other.gradesCount);
    return *this;
}

int STUDENT::getGroupNumber() const {
    return groupNumber;
}

void STUDENT::setGroupNumber(int group) {
    if (group <= 0) {
        throw AppException("Номер группы должен быть положительным числом.");
    }
    groupNumber = group;
}

int STUDENT::getGradesCount() const {
    return gradesCount;
}

// Возвращает оценку по индексу с проверкой границ массива
int STUDENT::getGradeAt(int index) const {
    if (index < 0 || index >= gradesCount) {
        throw AppException("Выход за границы массива оценок при чтении.");
    }
    return grades[index];
}

// Изменяет конкретную оценку по индексу с проверкой границ и допустимого диапазона (2..5)
void STUDENT::setGradeAt(int index, int value) {
    if (index < 0 || index >= gradesCount) {
        throw AppException("Выход за границы массива оценок при изменении.");
    }
    if (value < 2 || value > 5) {
        throw AppException("Недопустимая оценка (допустимы значения 2, 3, 4, 5).");
    }
    grades[index] = value;
}

// Полностью заменяет массив оценок новым динамическим массивом заданной длины
void STUDENT::setGrades(const int* newGrades, int count) {
    if (count <= 0 || newGrades == nullptr) {
        throw AppException("Новый массив оценок не может быть пустым.");
    }
    clearGrades();
    copyGrades(newGrades, count);
}

// Вычисляет арифметический средний балл по всем оценкам студента
double STUDENT::getAverage() const {
    if (gradesCount == 0 || grades == nullptr) {
        return 0.0;
    }
    int sum = 0;
    for (int i = 0; i < gradesCount; ++i) {
        sum += grades[i];
    }
    return static_cast<double>(sum) / gradesCount;
}

// Возвращает true, если у студента есть хотя бы одна оценка и все они равны 4 или 5
bool STUDENT::hasOnlyFourAndFive() const {
    if (gradesCount == 0 || grades == nullptr) {
        return false;
    }
    for (int i = 0; i < gradesCount; ++i) {
        if (grades[i] != 4 && grades[i] != 5) {
            return false; // Найдена оценка 2 или 3
        }
    }
    return true;
}

// Выводит поля объекта STUDENT и его средний балл в переданный поток вывода
void STUDENT::printInfo(std::ostream& out) const {
    out << "ФИО: " << std::left << std::setw(22) << fullName
        << " | Группа: " << std::setw(6) << groupNumber
        << " | Оценки: [";
    for (int i = 0; i < gradesCount; ++i) {
        out << grades[i] << (i + 1 < gradesCount ? ", " : "");
    }
    out << "] | Ср. балл: " << std::fixed << std::setprecision(2) << getAverage();
}

// Перегруженный оператор вставки в поток (например, std::cout << student)
std::ostream& operator<<(std::ostream& out, const STUDENT& st) {
    st.printInfo(out);
    return out;
}

// Перегруженный оператор извлечения из потока (ввод данных студента с клавиатуры)
std::istream& operator>>(std::istream& in, STUDENT& st) {
    std::string name;
    std::cout << "Введите фамилию и инициалы: ";
    // std::ws пропускает оставшиеся в потоке пробельные символы и переводы строк
    std::getline(in >> std::ws, name);
    if (name.empty()) {
        throw AppException("Фамилия и инициалы не могут быть пустыми.");
    }

    int group = 0;
    std::cout << "Введите номер группы: ";
    if (!(in >> group) || group <= 0) {
        in.clear(); // Сбрасываем флаги ошибок потока
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Очищаем остаток строки
        throw AppException("Ошибка ввода: номер группы должен быть целым положительным числом.");
    }

    int count = 0;
    std::cout << "Введите количество оценок: ";
    if (!(in >> count) || count <= 0) {
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw AppException("Ошибка ввода: количество оценок должно быть больше 0.");
    }

    // Временный динамический массив для считывания оценок перед записью в объект st
    int* tempGrades = new int[count];
    std::cout << "Введите " << count << " оценок (от 2 до 5) через пробел: ";
    for (int i = 0; i < count; ++i) {
        if (!(in >> tempGrades[i]) || tempGrades[i] < 2 || tempGrades[i] > 5) {
            delete[] tempGrades;
            in.clear();
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            throw AppException("Ошибка ввода: каждая оценка должна быть целым числом от 2 до 5.");
        }
    }

    // Применяем считанные данные к объекту st
    st.setFullName(name);
    st.setGroupNumber(group);
    try {
        st.setGrades(tempGrades, count);
    }
    catch (...) {
        delete[] tempGrades; // Освобождаем временный буфер при любом исключении
        throw;
    }
    delete[] tempGrades;
    return in;
}