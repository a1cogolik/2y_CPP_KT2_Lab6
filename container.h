#ifndef LAB6_CONTAINER_H_
#define LAB6_CONTAINER_H_

#include <memory>
#include <string>
#include <vector>

/// <summary>
/// Число пи для геометрических расчётов.
/// </summary>
constexpr double kPi = 3.141592653589793;

/// <summary>
/// Абстрактный базовый класс ёмкости.
/// </summary>
class Container {
 public:
  /// <summary>
  /// Создаёт ёмкость с заданным названием.
  /// </summary>
  /// <param name="name">Непустое название ёмкости.</param>
  /// <exception cref="std::invalid_argument">Если название пустое.</exception>
  explicit Container(const std::string& name);

  /// <summary>
  /// Виртуальный деструктор базового класса.
  /// </summary>
  virtual ~Container() = default;

  /// <summary>
  /// Возвращает название ёмкости.
  /// </summary>
  /// <returns>Название ёмкости.</returns>
  const std::string& getName() const;

  /// <summary>
  /// Вычисляет объём ёмкости в литрах.
  /// </summary>
  /// <returns>Объём ёмкости.</returns>
  virtual double value() const = 0;

  /// <summary>
  /// Выводит сведения о ёмкости.
  /// </summary>
  virtual void print() const = 0;

 protected:
  /// <summary>
  /// Выводит общее поле name.
  /// </summary>
  void PrintName() const;

 private:
  std::string name_;
};

/// <summary>
/// Прямоугольная ёмкость.
/// </summary>
class RectangularContainer : public Container {
 public:
  /// <summary>
  /// Создаёт прямоугольную ёмкость.
  /// </summary>
  /// <param name="name">Название ёмкости.</param>
  /// <param name="a">Длина основания в дм.</param>
  /// <param name="b">Ширина основания в дм.</param>
  /// <param name="h">Высота в дм.</param>
  /// <exception cref="std::invalid_argument">Если параметры не
  /// положительны.</exception>
  RectangularContainer(const std::string& name, double a, double b, double h);

  /// <summary>
  /// Вычисляет объём прямоугольной ёмкости.
  /// </summary>
  /// <returns>Объём в литрах.</returns>
  double value() const override;

  /// <summary>
  /// Выводит сведения о прямоугольной ёмкости.
  /// </summary>
  void print() const override;

 private:
  double a_;
  double b_;
  double h_;
};

/// <summary>
/// Цилиндрическая ёмкость.
/// </summary>
class CylindricalContainer : public Container {
 public:
  /// <summary>
  /// Создаёт цилиндрическую ёмкость.
  /// </summary>
  /// <param name="name">Название ёмкости.</param>
  /// <param name="r">Радиус основания в дм.</param>
  /// <param name="h">Высота в дм.</param>
  /// <exception cref="std::invalid_argument">Если параметры не
  /// положительны.</exception>
  CylindricalContainer(const std::string& name, double r, double h);

  /// <summary>
  /// Вычисляет объём цилиндрической ёмкости.
  /// </summary>
  /// <returns>Объём в литрах.</returns>
  double value() const override;

  /// <summary>
  /// Выводит сведения о цилиндрической ёмкости.
  /// </summary>
  void print() const override;

 private:
  double r_;
  double h_;
};

/// <summary>
/// Шарообразная ёмкость.
/// </summary>
class SphericalContainer : public Container {
 public:
  /// <summary>
  /// Создаёт шарообразную ёмкость.
  /// </summary>
  /// <param name="name">Название ёмкости.</param>
  /// <param name="r">Радиус в дм.</param>
  /// <exception cref="std::invalid_argument">Если радиус не
  /// положителен.</exception>
  SphericalContainer(const std::string& name, double r);

  /// <summary>
  /// Вычисляет объём шарообразной ёмкости.
  /// </summary>
  /// <returns>Объём в литрах.</returns>
  double value() const override;

  /// <summary>
  /// Выводит сведения о шарообразной ёмкости.
  /// </summary>
  void print() const override;

 private:
  double r_;
};

/// <summary>
/// Полиморфно обрабатывает коллекцию ёмкостей.
/// </summary>
/// <param name="containers">Коллекция умных указателей на базовый
/// класс.</param>
void ProcessContainers(
    const std::vector<std::unique_ptr<Container>>& containers);

#endif  // LAB6_CONTAINER_H_