#include "TextProcessor.h"
#include "AppException.h"
#include <iostream>
#include <fstream> // Файловые потоки std::ifstream
#include <sstream> // Строковые потоки std::istringstream и std::ostringstream
#include <cctype>  // Функции классификации и регистра символов std::ispunct, std::tolower

TextProcessor::TextProcessor() : filePath("input.txt") {
    std::cout << "[Конструктор без параметров] TextProcessor\n";
}

TextProcessor::TextProcessor(const std::string& path) : filePath(path) {
    if (path.empty()) {
        throw AppException("Путь к файлу не может быть пустым.");
    }
    std::cout << "[Конструктор с параметрами] TextProcessor (" << filePath << ")\n";
}

TextProcessor::TextProcessor(const TextProcessor& other) : filePath(other.filePath) {
    std::cout << "[Конструктор копирования] TextProcessor (" << filePath << ")\n";
}

TextProcessor::~TextProcessor() {
    std::cout << "[Деструктор] TextProcessor (" << filePath << ")\n";
}

std::string TextProcessor::getFilePath() const {
    return filePath;
}

void TextProcessor::setFilePath(const std::string& path) {
    if (path.empty()) {
        throw AppException("Путь к файлу не может быть пустым.");
    }
    filePath = path;
}

// Очищает слово от знаков препинания и приводит символы к нижнему регистру
std::string TextProcessor::normalizeWord(const std::string& raw) {
    std::string cleaned;
    for (size_t i = 0; i < raw.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(raw[i]);
        if (!std::ispunct(ch)) {
            cleaned += static_cast<char>(std::tolower(ch));
        }
    }
    return cleaned;
}

// Проверяет наличие искомого слова в предложении с помощью строкового потока std::istringstream
bool TextProcessor::containsTargetWord(const std::string& sentence, const std::string& targetWord) {
    std::string normTarget = normalizeWord(targetWord);
    if (normTarget.empty()) {
        return false;
    }

    std::istringstream iss(sentence); // Поток чтения слов из строки предложения
    std::string token;
    while (iss >> token) {
        if (normalizeWord(token) == normTarget) {
            return true; // Найдено точное совпадение лексемы
        }
    }
    return false;
}

// Открывает файл через std::ifstream, разбивает текст на предложения и выводит совпадения
void TextProcessor::findSentencesWithWord(const std::string& targetWord) const {
    if (targetWord.empty()) {
        throw AppException("Искомое слово не может быть пустым.");
    }

    // Открытие файла для чтения через файловый поток
    std::ifstream file(filePath.c_str());
    if (!file.is_open()) {
        throw AppException("Не удалось открыть файл: " + filePath);
    }

    // Считываем всё содержимое файла в строковый буфер
    std::ostringstream buffer;
    buffer << file.rdbuf();
    std::string fullText = buffer.str();
    file.close(); // Явно закрываем файловый поток

    if (fullText.empty()) {
        throw AppException("Файл пуст: " + filePath);
    }

    std::cout << "\n--- Предложения из файла \"" << filePath
        << "\", содержащие слово \"" << targetWord << "\" ---\n";

    std::string currentSentence;
    int matchCount = 0;

    // Посимвольно формируем предложения до символов конца предложения ('.', '!', '?')
    for (size_t i = 0; i < fullText.size(); ++i) {
        char c = fullText[i];
        if (c == '\n' || c == '\r') {
            c = ' '; // Заменяем переносы строк на пробел для аккуратного вывода
        }
        currentSentence += c;

        if (c == '.' || c == '!' || c == '?') {
            size_t start = currentSentence.find_first_not_of(" \t");
            if (start != std::string::npos) {
                std::string trimmed = currentSentence.substr(start);
                if (containsTargetWord(trimmed, targetWord)) {
                    ++matchCount;
                    std::cout << matchCount << ". " << trimmed << "\n";
                }
            }
            currentSentence.clear(); // Готовим буфер под следующее предложение
        }
    }

    // Обрабатываем хвостовой фрагмент текста, если файл не заканчивается знаком препинания
    size_t start = currentSentence.find_first_not_of(" \t");
    if (start != std::string::npos) {
        std::string trimmed = currentSentence.substr(start);
        if (containsTargetWord(trimmed, targetWord)) {
            ++matchCount;
            std::cout << matchCount << ". " << trimmed << "\n";
        }
    }

    if (matchCount == 0) {
        std::cout << "Предложений, содержащих слово \"" << targetWord << "\", не найдено.\n";
    }
}