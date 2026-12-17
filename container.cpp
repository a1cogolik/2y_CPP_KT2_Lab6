// Реализация иерархии классов ёмкостей и полиморфной обработки.

#include "container.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "io.h"

Container::Container(const std::string& name) : name_(name) {
  if (name_.empty()) {
    throw std::invalid_argument("Название ёмкости не может быть пустым");
  }
}

const std::string& Container::getName() const { return name_; }

void Container::PrintName() const {
  std::cout << "Название: " << name_ << "\n";
}

RectangularContainer::RectangularContainer(const std::string& name, double a,
                                           double b, double h)
    : Container(name), a_(a), b_(b), h_(h) {
  if (a_ <= 0.0 || b_ <= 0.0 || h_ <= 0.0) {
    throw std::invalid_argument(
        "Параметры прямоугольной ёмкости должны быть положительными");
  }
}

double RectangularContainer::value() const { return a_ * b_ * h_; }

void RectangularContainer::print() const {
  PrintName();
  std::cout << "Тип: Прямоугольная ёмкость\n";
  std::cout << std::fixed << std::setprecision(2) << "Параметры: a = " << a_
            << " дм, b = " << b_ << " дм, h = " << h_ << " дм\n";
}

CylindricalContainer::CylindricalContainer(const std::string& name, double r,
                                           double h)
    : Container(name), r_(r), h_(h) {
  if (r_ <= 0.0 || h_ <= 0.0) {
    throw std::invalid_argument(
        "Параметры цилиндрической ёмкости должны быть положительными");
  }
}

double CylindricalContainer::value() const { return kPi * r_ * r_ * h_; }

void CylindricalContainer::print() const {
  PrintName();
  std::cout << "Тип: Цилиндрическая ёмкость\n";
  std::cout << std::fixed << std::setprecision(2) << "Параметры: r = " << r_
            << " дм, h = " << h_ << " дм\n";
}

SphericalContainer::SphericalContainer(const std::string& name, double r)
    : Container(name), r_(r) {
  if (r_ <= 0.0) {
    throw std::invalid_argument(
        "Радиус шарообразной ёмкости должен быть положительным");
  }
}

double SphericalContainer::value() const {
  return 4.0 * kPi * std::pow(r_, 3) / 3.0;
}

void SphericalContainer::print() const {
  PrintName();
  std::cout << "Тип: Шарообразная ёмкость\n";
  std::cout << std::fixed << std::setprecision(2) << "Параметры: r = " << r_
            << " дм\n";
}

void ProcessContainers(
    const std::vector<std::unique_ptr<Container>>& containers) {
  if (containers.empty()) {
    std::cout << "Коллекция пуста. Сумма = 0. "
              << "Среднее и максимум не вычисляются.\n";
    return;
  }

  double sum = 0.0;
  const Container* max_container = containers.front().get();
  double max_value = max_container->value();

  std::cout << std::fixed << std::setprecision(2);
  for (const auto& ptr : containers) {
    ptr->print();
    const double value = ptr->value();
    std::cout << "Объём: " << value << " л\n";
    PrintSeparator();

    sum += value;
    if (value > max_value) {
      max_value = value;
      max_container = ptr.get();
    }
  }

  std::cout << "Сумма объёмов: " << sum << " л\n";
  std::cout << "Средний объём: "
            << (sum / static_cast<double>(containers.size())) << " л\n";
  std::cout << "Объект с максимальным объёмом (объём = " << max_value
            << " л):\n";
  max_container->print();
}
