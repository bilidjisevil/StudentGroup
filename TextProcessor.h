#ifndef TEXTPROCESSOR_H
#define TEXTPROCESSOR_H

#include <string>

// Класс для чтения текста из файла и поиска предложений с заданным словом
// с использованием файловых (std::ifstream) и строковых (std::istringstream) потоков
class TextProcessor {
private:
    std::string filePath; // Путь к обрабатываемому текстовому файлу

    static std::string normalizeWord(const std::string& raw); // Удаляет пунктуацию и приводит к нижнему регистру
    static bool containsTargetWord(const std::string& sentence, const std::string& targetWord); // Разбирает предложение через istringstream

public:
    TextProcessor();                        // Конструктор без параметров
    explicit TextProcessor(const std::string& path); // Конструктор с путём к файлу
    TextProcessor(const TextProcessor& other); // Конструктор копирования
    ~TextProcessor();                       // Деструктор

    std::string getFilePath() const;
    void setFilePath(const std::string& path);

    void findSentencesWithWord(const std::string& targetWord) const; // Считывает файл и выводит подходящие предложения
};

#endif // TEXTPROCESSOR_H