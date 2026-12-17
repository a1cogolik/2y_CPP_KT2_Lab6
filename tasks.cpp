// Сценарии демонстрации заданий лабораторной работы.

#include "tasks.h"

#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

#include "container.h"
#include "io.h"
#include "templates.h"

namespace {

/// <summary>
/// Создаёт прямоугольную ёмкость с вводом параметров с клавиатуры.
/// </summary>
/// <param name="prefix">Префикс приглашения для названия.</param>
/// <returns>Умный указатель на созданную ёмкость.</returns>
std::unique_ptr<RectangularContainer> CreateRectangular(
    const std::string& prefix) {
  const std::string name = ReadNonEmptyString(prefix);
  const double a = ReadPositiveDouble("Введите длину a (дм): ");
  const double b = ReadPositiveDouble("Введите ширину b (дм): ");
  const double h = ReadPositiveDouble("Введите высоту h (дм): ");
  return std::make_unique<RectangularContainer>(name, a, b, h);
}

/// <summary>
/// Создаёт цилиндрическую ёмкость с вводом параметров с клавиатуры.
/// </summary>
/// <param name="prefix">Префикс приглашения для названия.</param>
/// <returns>Умный указатель на созданную ёмкость.</returns>
std::unique_ptr<CylindricalContainer> CreateCylindrical(
    const std::string& prefix) {
  const std::string name = ReadNonEmptyString(prefix);
  const double r = ReadPositiveDouble("Введите радиус r (дм): ");
  const double h = ReadPositiveDouble("Введите высоту h (дм): ");
  return std::make_unique<CylindricalContainer>(name, r, h);
}

/// <summary>
/// Создаёт шарообразную ёмкость с вводом параметров с клавиатуры.
/// </summary>
/// <param name="prefix">Префикс приглашения для названия.</param>
/// <returns>Умный указатель на созданную ёмкость.</returns>
std::unique_ptr<SphericalContainer> CreateSpherical(const std::string& prefix) {
  const std::string name = ReadNonEmptyString(prefix);
  const double r = ReadPositiveDouble("Введите радиус r (дм): ");
  return std::make_unique<SphericalContainer>(name, r);
}

/// <summary>
/// Выводит демонстрацию методов одиночного объекта ёмкости.
/// </summary>
/// <param name="container">Объект ёмкости.</param>
void DemoSingleContainer(const Container& container) {
  PrintSeparator();
  container.print();
  std::cout << std::fixed << std::setprecision(2)
            << "value(): " << container.value() << " л\n";
  PrintSeparator();
}

/// <summary>
/// Запускает сценарий проверки шаблонной функции sum для заданного типа.
/// </summary>
/// <typeparam name="T">Тестируемый тип.</typeparam>
/// <param name="type_name">Название типа для заголовка.</param>
/// <param name="read_item">Функция чтения одного элемента типа T.</param>
template <typename T>
void TestSumForType(const std::string& type_name,
                    const std::function<T(const std::string&)>& read_item) {
  PrintSeparator();
  std::cout << "\n--- Тип " << type_name << " ---\n";
  std::cout << std::fixed << std::setprecision(2);

  const std::vector<T> empty_vector;
  std::cout << "Пустой вектор: sum = [" << sum(empty_vector) << "]\n";

  PrintSeparator();

  const T one_value = read_item("Введите один элемент: ");
  std::cout << "Один элемент: sum = [" << sum(std::vector<T>{one_value})
            << "]\n";

  PrintSeparator();

  const int count =
      ReadIntRange("Введите количество элементов (>= 2): ", 2, 1000);
  std::vector<T> items;
  items.reserve(static_cast<std::size_t>(count));
  for (int i = 0; i < count; ++i) {
    items.push_back(
        read_item("Введите элемент №" + std::to_string(i + 1) + ": "));
  }
  std::cout << "Вектор: sum = [" << sum(items) << "]\n";
}

}  // namespace

void RunTask1() {
  PrintTaskHeader(1);
  std::cout << "Демонстрация наследования: ёмкости и их объёмы.\n";

  const auto rect =
      CreateRectangular("Введите название прямоугольной ёмкости: ");
  DemoSingleContainer(*rect);

  const auto cyl =
      CreateCylindrical("Введите название цилиндрической ёмкости: ");
  DemoSingleContainer(*cyl);

  const auto sph = CreateSpherical("Введите название шарообразной ёмкости: ");
  DemoSingleContainer(*sph);
}

void RunTask2() {
  PrintTaskHeader(2);
  std::cout << "Демонстрация абстрактного базового класса и полиморфизма.\n";

  std::cout << "\nПроверка пустой коллекции:\n";
  std::vector<std::unique_ptr<Container>> empty_containers;
  ProcessContainers(empty_containers);
  PrintSeparator();

  std::cout << "\nВведите параметры двух объектов каждого типа (всего 6).\n";
  std::vector<std::unique_ptr<Container>> containers;
  containers.reserve(6);

  for (int i = 1; i <= 2; ++i) {
    containers.push_back(CreateRectangular("Название прямоугольной ёмкости №" +
                                           std::to_string(i) + ": "));
    PrintSeparator();
  }
  for (int i = 1; i <= 2; ++i) {
    containers.push_back(CreateCylindrical("Название цилиндрической ёмкости №" +
                                           std::to_string(i) + ": "));
    PrintSeparator();
  }
  for (int i = 1; i <= 2; ++i) {
    containers.push_back(CreateSpherical("Название шарообразной ёмкости №" +
                                         std::to_string(i) + ": "));
    PrintSeparator();
  }

  std::cout << "\nПолиморфная обработка коллекции:\n";
  ProcessContainers(containers);
  std::cout << "Коллекция будет автоматически очищена при выходе из функции.\n";
}

void RunTask3() {
  PrintTaskHeader(3);
  std::cout << "Демонстрация шаблонной функции sum<T>.\n";

  TestSumForType<int>("int", [](const std::string& prompt) {
    return ReadIntRange(prompt, std::numeric_limits<int>::min(),
                        std::numeric_limits<int>::max());
  });

  TestSumForType<double>("double", ReadFiniteDouble);
  TestSumForType<std::string>("std::string", ReadNonEmptyString);
}

void RunTask4() {
  PrintTaskHeader(4);
  std::cout << "Демонстрация шаблонного класса FilterList<T>.\n";
  std::cout << std::boolalpha;

  std::cout << "\n--- FilterList<int> ---\n";
  {
    FilterList<int> list;
    std::cout << "Пустой контейнер: empty = " << list.empty()
              << ", size = " << list.size() << "\n";
    list.print();
    std::cout << "countLess(0) = " << list.countLess(0) << "\n";
    list.removeLess(0);

    for (int i = 0; i < 5; ++i) {
      const int value =
          ReadIntRange("Введите элемент int: ", std::numeric_limits<int>::min(),
                       std::numeric_limits<int>::max());
      list.add(value);
    }
    std::cout << "Содержимое после добавления 5 элементов:\n";
    list.print();

    const int threshold = ReadIntRange(
        "Введите порог x для countLess/removeLess: ",
        std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
    std::cout << "countLess(x) = " << list.countLess(threshold) << "\n";
    list.removeLess(threshold);
    std::cout << "После removeLess(x):\n";
    list.print();
  }

  std::cout << "\n--- FilterList<std::string> ---\n";
  {
    FilterList<std::string> list;
    std::cout << "Пустой контейнер: empty = " << list.empty()
              << ", size = " << list.size() << "\n";
    list.print();
    std::cout << "countLess(\"\") = " << list.countLess("") << "\n";
    list.removeLess("");

    for (int i = 0; i < 5; ++i) {
      list.add(ReadNonEmptyString("Введите строку: "));
    }
    std::cout << "Содержимое после добавления 5 строк:\n";
    list.print();

    const std::string threshold =
        ReadNonEmptyString("Введите порог x (строка): ");
    std::cout << "countLess(x) = " << list.countLess(threshold) << "\n";
    list.removeLess(threshold);
    std::cout << "После removeLess(x):\n";
    list.print();
  }

  std::cout << "\n--- FilterList<Record> ---\n";
  {
    FilterList<Record> list;
    std::cout << "Пустой контейнер: empty = " << list.empty()
              << ", size = " << list.size() << "\n";
    list.print();
    std::cout << "countLess(Record{id=0}) = " << list.countLess(Record())
              << "\n";
    list.removeLess(Record());

    for (int i = 0; i < 5; ++i) {
      const int id = ReadIntRange("Введите id записи: ", 0,
                                  std::numeric_limits<int>::max());
      const std::string name = ReadNonEmptyString("Введите название записи: ");
      list.add(Record(id, name));
    }
    std::cout << "Содержимое после добавления 5 записей:\n";
    list.print();

    const int threshold_id =
        ReadIntRange("Введите порог id для countLess/removeLess: ", 0,
                     std::numeric_limits<int>::max());
    const Record threshold(threshold_id, "Порог");

    std::cout << "countLess(x) = " << list.countLess(threshold) << "\n";
    list.removeLess(threshold);
    std::cout << "После removeLess(x):\n";
    list.print();
  }
}
