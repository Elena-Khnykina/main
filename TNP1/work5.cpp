#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>
#include <windows.h>

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

void requireNonNegative(int value) {
    if (value < 0) {
        throw std::runtime_error("Negative value is not allowed");
    }
}

void validateNumberToken(const std::string& token, std::size_t position) {
    std::string prefix =
        std::string("Ошибка в элементе №") +
        std::to_string(position) + ": ";

    if (token.empty()) {
        throw std::runtime_error(prefix + "пустой элемент.");
    }

    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }

    if (start == token.size()) {
        throw std::runtime_error(prefix + "после знака нет цифр.");
    }

    for (std::size_t i = start; i < token.size(); ++i) {
        if (!isDigit(token[i])) {
            throw std::runtime_error(
                prefix + "недопустимый символ в позиции " +
                std::to_string(i + 1) + ".");
        }
    }
}

int parseNumber(const std::string& token, std::size_t position) {
    validateNumberToken(token, position);

    std::string prefix =
        std::string("Ошибка в элементе №") +
        std::to_string(position) + ": ";

    std::size_t processed = 0;
    int value = 0;

    try {
        value = std::stoi(token, &processed, 10);
    } catch (const std::invalid_argument&) {
        throw std::runtime_error(prefix + "невозможно преобразовать в число.");
    } catch (const std::out_of_range&) {
        throw std::runtime_error(prefix + "число выходит за диапазон int.");
    }

    if (processed != token.size()) {
        throw std::runtime_error(prefix + "число преобразовано не полностью.");
    }

    return value;
}

void showParse(const std::string& token, std::size_t position) {
    try {
        int value = parseNumber(token, position);
        std::cout << "[" << token << "] -> " << value << '\n';
    } catch (const std::exception& error) {
        std::cout << "[" << token << "] -> " << error.what() << '\n';
    }
}

int main() {
    SetConsoleOutputCP(65001);

    try {
        requireNonNegative(-3);
    } catch (const std::runtime_error& error) {
        std::cerr << error.what() << '\n';
    }

    showParse("123", 1);
    showParse("-42", 2);
    showParse("+17", 3);
    showParse("0012", 4);
    showParse("12abc", 5);
    showParse("abc", 6);

    showParse("", 1);
    showParse("+", 2);
    showParse("12 34", 3);
    showParse("+-5", 4);

    std::string minimumText = std::to_string(std::numeric_limits<int>::min());
    std::string maximumText = std::to_string(std::numeric_limits<int>::max());

    showParse(minimumText, 1);
    showParse(maximumText, 2);
    showParse(maximumText + "0", 3);
    showParse(minimumText + "0", 4);

    return 0;
}