// Главный файл: настройка кодировки и меню лабораторной работы.

#include <windows.h>

#include <iostream>
#include <locale>

#include "io.h"
#include "tasks.h"

/// <summary>
/// Точка входа в программу.
/// </summary>
/// <returns>Код завершения программы.</returns>
int main() {
  SetConsoleCP(1251);
  SetConsoleOutputCP(1251);
  setlocale(LC_ALL, "RU");

  while (true) {
    system("cls");
    PrintMainMenu();
    const int choice = ReadIntRange("Ваш выбор: ", 0, 4);
    PrintSeparator();

    switch (choice) {
      case 0:
        system("cls");
        std::cout << "Выход из программы.\n";
        return 0;
      case 1:
        system("cls");
        RunTask1();
        break;
      case 2:
        system("cls");
        RunTask2();
        break;
      case 3:
        system("cls");
        RunTask3();
        break;
      case 4:
        system("cls");
        RunTask4();
        break;
      default:
        std::cout << "Ошибка: неизвестный пункт меню.\n";
        break;
    }

    PrintSeparator();
    Pause();
  }
}
