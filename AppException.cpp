#include "AppException.h"
#include <iostream> // Для вывода диагностических сообщений при создании/разрушении объекта

// Конструктор без параметров: задаёт стандартное сообщение об ошибке
AppException::AppException() : message("Неизвестная ошибка программы.") {
    std::cout << "[Конструктор без параметров] AppException\n";
}

// Конструктор с параметрами: сохраняет переданное описание исключительной ситуации
AppException::AppException(const std::string& msg) : message(msg) {
    std::cout << "[Конструктор с параметрами] AppException\n";
}

// Конструктор копирования: копирует текст сообщения из другого объекта AppException
AppException::AppException(const AppException& other) : message(other.message) {
    std::cout << "[Конструктор копирования] AppException\n";
}

// Деструктор: сообщает об уничтожении объекта исключения
AppException::~AppException() noexcept {
    std::cout << "[Деструктор] AppException\n";
}

// Переопределённый метод std::exception::what() для перехвата через базовый интерфейс
const char* AppException::what() const noexcept {
    return message.c_str();
}

// Геттер текста исключения
std::string AppException::getMessage() const {
    return message;
}

// Сеттер текста исключения
void AppException::setMessage(const std::string& msg) {
    message = msg;
}