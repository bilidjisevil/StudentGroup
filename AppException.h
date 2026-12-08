#ifndef APPEXCEPTION_H
#define APPEXCEPTION_H

#include <exception> // Базовый класс стандартных исключений std::exception
#include <string>    // Строковый тип std::string

// Пользовательский класс исключений, наследуемый от std::exception
class AppException : public std::exception {
private:
    std::string message; // Поясняющий текст возникшей ошибки

public:
    AppException();                                // Конструктор по умолчанию
    explicit AppException(const std::string& msg); // Конструктор с поясняющим сообщением
    AppException(const AppException& other);       // Конструктор копирования
    ~AppException() noexcept override;             // Деструктор (не выбрасывает исключений)

    const char* what() const noexcept override; // Возвращает сообщение об ошибке в виде C-строки
    std::string getMessage() const;             // Возвращает копию текста ошибки
    void setMessage(const std::string& msg);    // Устанавливает новый текст ошибки
};

#endif // APPEXCEPTION_H