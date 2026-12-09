#include "TextProcessor.h"

#include "LabException.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace {

bool isEnglishLetter(char character) {
    return (character >= 'A' && character <= 'Z') ||
           (character >= 'a' && character <= 'z');
}

char toLowerEnglish(char character) {
    if (character >= 'A' && character <= 'Z') {
        return static_cast<char>(character - 'A' + 'a');
    }
    return character;
}

bool isVowel(char character) {
    const char lowerCharacter = toLowerEnglish(character);
    return lowerCharacter == 'a' || lowerCharacter == 'e' ||
           lowerCharacter == 'i' || lowerCharacter == 'o' ||
           lowerCharacter == 'u';
}

bool extractWord(const std::string& token, std::string& word) {
    std::size_t begin = 0;
    std::size_t end = token.size();

    while (begin < end && !isEnglishLetter(token[begin])) {
        ++begin;
    }
    while (end > begin && !isEnglishLetter(token[end - 1])) {
        --end;
    }
    if (begin == end) {
        return false;
    }

    // Внутри слова допускаются только буквы, апостроф и дефис.
    for (std::size_t i = begin; i < end; ++i) {
        const char character = token[i];
        if (!isEnglishLetter(character) && character != '\'' && character != '-') {
            return false;
        }
    }

    word = token.substr(begin, end - begin);
    return true;
}

} // namespace

TextProcessor::TextProcessor()
    : fileName_() {
    std::cout << "TextProcessor Вызван конструктор без параметров.\n";
}

TextProcessor::TextProcessor(const std::string& fileName)
    : fileName_() {
    setFileName(fileName);
    std::cout << "TextProcessor Вызван конструктор с параметром.\n";
}

TextProcessor::TextProcessor(const TextProcessor& other)
    : fileName_(other.fileName_) {
    std::cout << "TextProcessor Вызван конструктор копирования.\n";
}

TextProcessor::~TextProcessor() {
    std::cout << "TextProcessor Вызван деструктор.\n";
}

TextProcessor& TextProcessor::operator=(const TextProcessor& other) {
    if (this != &other) {
        fileName_ = other.fileName_;
    }
    std::cout << "TextProcessor Вызван оператор присваивания.\n";
    return *this;
}

const std::string& TextProcessor::getFileName() const noexcept {
    return fileName_;
}

void TextProcessor::setFileName(const std::string& fileName) {
    if (fileName.empty()) {
        throw LabException("Путь к текстовому файлу не может быть пустым.");
    }
    fileName_ = fileName;
}

void TextProcessor::processFile() const {
    std::ifstream inputFile(fileName_);
    if (!inputFile.is_open()) {
        throw LabException("Не удалось открыть файл: " + fileName_ + ". Проверьте путь и наличие файла.");
    }

    std::cout << "\nСлова, которые начинаются и заканчиваются гласными:\n";

    std::string line;
    std::string token;
    int matchingWords = 0;

    while (std::getline(inputFile, line)) {
        std::istringstream lineStream(line);

        while (lineStream >> token) {
            std::string word;
            if (extractWord(token, word) &&
                isVowel(word.front()) && isVowel(word.back())) {
                std::cout << word << '\n';
                ++matchingWords;
            }
        }
    }

    if (inputFile.bad()) {
        throw LabException("Произошла ошибка при чтении текстового файла");
    }

    if (matchingWords == 0) {
        std::cout << "Подходящие слова в файле не найдены\n";
    } else {
        std::cout << "Всего найдено слов: " << matchingWords << ".\n";
    }
}
