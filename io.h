#ifndef LAB6_IO_H_
#define LAB6_IO_H_

#include <string>

/// <summary>
/// Читает целое число из консоли в заданном диапазоне с проверкой ввода.
/// </summary>
/// <param name="prompt">Приглашение для ввода.</param>
/// <param name="min_value">Минимальное допустимое значение.</param>
/// <param name="max_value">Максимальное допустимое значение.</param>
/// <returns>Введённое целое число.</returns>
int ReadIntRange(const std::string& prompt, int min_value, int max_value);

/// <summary>
/// Читает конечное вещественное число из консоли.
/// </summary>
/// <param name="prompt">Приглашение для ввода.</param>
/// <returns>Введённое конечное вещественное число.</returns>
double ReadFiniteDouble(const std::string& prompt);

/// <summary>
/// Читает положительное конечное вещественное число из консоли.
/// </summary>
/// <param name="prompt">Приглашение для ввода.</param>
/// <returns>Введённое положительное конечное число.</returns>
double ReadPositiveDouble(const std::string& prompt);

/// <summary>
/// Читает непустую строку из консоли.
/// </summary>
/// <param name="prompt">Приглашение для ввода.</param>
/// <returns>Введённая непустая строка без ведущих и хвостовых
/// пробелов.</returns>
std::string ReadNonEmptyString(const std::string& prompt);

/// <summary>
/// Выводит главное меню лабораторной работы.
/// </summary>
void PrintMainMenu();

/// <summary>
/// Выводит заголовок задания.
/// </summary>
/// <param name="task_number">Номер задания.</param>
void PrintTaskHeader(int task_number);

/// <summary>
/// Выводит разделитель консольного интерфейса.
/// </summary>
void PrintSeparator();

/// <summary>
/// Ожидает нажатия Enter для продолжения работы.
/// </summary>
void Pause();

#endif  // LAB6_IO_H_