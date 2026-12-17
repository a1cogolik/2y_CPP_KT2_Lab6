// Функции безопасного консольного ввода и оформления интерфейса.

#include "io.h"

#include <cctype>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

/// <summary>
/// Удаляет ведущие и хвостовые пробельные символы.
/// </summary>
/// <param name="text">Исходная строка.</param>
/// <returns>Строка без ведущих и хвостовых пробелов.</returns>
static std::string Trim(const std::string& text) {
  std::size_t begin = 0;
  while (begin < text.size() &&
         std::isspace(static_cast<unsigned char>(text[begin]))) {
    ++begin;
  }

  std::size_t end = text.size();
  while (end > begin &&
         std::isspace(static_cast<unsigned char>(text[end - 1]))) {
    --end;
  }

  return text.substr(begin, end - begin);
}

int ReadIntRange(const std::string& prompt, int min_value, int max_value) {
  while (true) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
      std::cin.clear();
      std::cout << "Ошибка: не удалось прочитать строку. Повторите ввод.\n";
      continue;
    }

    std::string trimmed = Trim(line);
    if (trimmed.empty()) {
      std::cout << "Ошибка: пустой ввод. Повторите ввод.\n";
      continue;
    }

    try {
      std::size_t pos = 0;
      long long value = std::stoll(trimmed, &pos);
      if (pos != trimmed.size()) {
        std::cout << "Ошибка: введены лишние символы. Повторите ввод.\n";
        continue;
      }

      if (value < static_cast<long long>(min_value) ||
          value > static_cast<long long>(max_value)) {
        std::cout << "Ошибка: значение вне диапазона [" << min_value << "; "
                  << max_value << "]. Повторите ввод.\n";
        continue;
      }

      return static_cast<int>(value);
    } catch (const std::exception&) {
      std::cout << "Ошибка: некорректное целое число. Повторите ввод.\n";
    }
  }
}

double ReadFiniteDouble(const std::string& prompt) {
  while (true) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
      std::cin.clear();
      std::cout << "Ошибка: не удалось прочитать строку. Повторите ввод.\n";
      continue;
    }

    std::string trimmed = Trim(line);
    if (trimmed.empty()) {
      std::cout << "Ошибка: пустой ввод. Повторите ввод.\n";
      continue;
    }

    try {
      std::size_t pos = 0;
      double value = std::stod(trimmed, &pos);
      if (pos != trimmed.size()) {
        std::cout << "Ошибка: введены лишние символы. Повторите ввод.\n";
        continue;
      }

      if (!std::isfinite(value)) {
        std::cout << "Ошибка: число должно быть конечным. Повторите ввод.\n";
        continue;
      }

      return value;
    } catch (const std::exception&) {
      std::cout << "Ошибка: некорректное вещественное число. Повторите ввод.\n";
    }
  }
}

double ReadPositiveDouble(const std::string& prompt) {
  while (true) {
    double value = ReadFiniteDouble(prompt);
    if (value > 0.0) {
      return value;
    }
    std::cout
        << "Ошибка: число должно быть строго положительным. Повторите ввод.\n";
  }
}

std::string ReadNonEmptyString(const std::string& prompt) {
  while (true) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
      std::cin.clear();
      std::cout << "Ошибка: не удалось прочитать строку. Повторите ввод.\n";
      continue;
    }

    std::string trimmed = Trim(line);
    if (trimmed.empty()) {
      std::cout << "Ошибка: строка не может быть пустой. Повторите ввод.\n";
      continue;
    }

    return trimmed;
  }
}

void PrintMainMenu() {
  std::cout << "\n========================================\n";
  std::cout << "Лабораторная работа №6. Вариант 13\n";
  std::cout << "========================================\n";
  std::cout << "1 - Задание 1. Наследование (Container)\n";
  std::cout << "2 - Задание 2. Абстрактные классы и полиморфизм\n";
  std::cout << "3 - Задание 3. Шаблонная функция sum\n";
  std::cout << "4 - Задание 4. Шаблонный класс FilterList\n";
  std::cout << "0 - Выход\n";
}

void PrintTaskHeader(int task_number) {
  std::cout << "\n========================================\n";
  std::cout << "Задание " << task_number << "\n";
  std::cout << "========================================\n";
}

void PrintSeparator() {
  std::cout << "----------------------------------------\n";
}

void Pause() {
  std::cout << "\nНажмите Enter для продолжения..." << std::flush;
  std::string temp;
  std::getline(std::cin, temp);
}