#ifndef LAB6_TEMPLATES_H_
#define LAB6_TEMPLATES_H_

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

/// <summary>
/// Запись с идентификатором и названием.
/// </summary>
struct Record {
  /// <summary>
  /// Идентификатор записи.
  /// </summary>
  int id = 0;

  /// <summary>
  /// Название записи.
  /// </summary>
  std::string name = "Без названия";

  /// <summary>
  /// Создаёт запись со значениями по умолчанию.
  /// </summary>
  Record() = default;

  /// <summary>
  /// Создаёт запись с заданными id и названием.
  /// </summary>
  /// <param name="id_value">Идентификатор записи.</param>
  /// <param name="name_value">Название записи.</param>
  Record(int id_value, const std::string& name_value)
      : id(id_value), name(name_value) {}
};

/// <summary>
/// Выводит запись в поток.
/// </summary>
/// <param name="os">Выходной поток.</param>
/// <param name="record">Запись для вывода.</param>
/// <returns>Выходной поток.</returns>
inline std::ostream& operator<<(std::ostream& os, const Record& record) {
  os << "Record{id=" << record.id << ", name=\"" << record.name << "\"}";
  return os;
}

/// <summary>
/// Проверяет равенство записей по id.
/// </summary>
/// <param name="lhs">Левая запись.</param>
/// <param name="rhs">Правая запись.</param>
/// <returns>true, если id равны.</returns>
inline bool operator==(const Record& lhs, const Record& rhs) {
  return lhs.id == rhs.id;
}

/// <summary>
/// Сравнивает записи по id.
/// </summary>
/// <param name="lhs">Левая запись.</param>
/// <param name="rhs">Правая запись.</param>
/// <returns>true, если id левой записи меньше.</returns>
inline bool operator<(const Record& lhs, const Record& rhs) {
  return lhs.id < rhs.id;
}

/// <summary>
/// Вычисляет сумму элементов коллекции.
/// </summary>
/// <typeparam name="T">Тип элементов коллекции.</typeparam>
/// <param name="items">Исходная коллекция.</param>
/// <returns>Сумма элементов; для пустой коллекции T{}.</returns>
template <typename T>
T sum(const std::vector<T>& items) {
  T result{};
  for (const T& item : items) {
    result += item;
  }
  return result;
}

/// <summary>
/// Шаблонный контейнер с фильтрацией элементов.
/// </summary>
/// <typeparam name="T">Тип хранимых элементов.</typeparam>
template <typename T>
class FilterList {
 public:
  /// <summary>
  /// Создаёт пустой контейнер.
  /// </summary>
  FilterList() = default;

  /// <summary>
  /// Возвращает количество элементов.
  /// </summary>
  /// <returns>Количество элементов.</returns>
  std::size_t size() const { return data_.size(); }

  /// <summary>
  /// Проверяет пустоту контейнера.
  /// </summary>
  /// <returns>true, если контейнер пуст.</returns>
  bool empty() const { return data_.empty(); }

  /// <summary>
  /// Выводит элементы в порядке хранения.
  /// </summary>
  void print() const {
    if (data_.empty()) {
      std::cout << "(пусто)\n";
      return;
    }

    for (std::size_t i = 0; i < data_.size(); ++i) {
      if (i > 0) {
        std::cout << "\n";
      }
      std::cout << data_[i];
    }
    std::cout << "\n";
  }

  /// <summary>
  /// Добавляет элемент в конец контейнера.
  /// </summary>
  /// <param name="x">Добавляемый элемент.</param>
  void add(const T& x) { data_.push_back(x); }

  /// <summary>
  /// Считает элементы, строго меньшие заданного значения.
  /// </summary>
  /// <param name="x">Пороговое значение.</param>
  /// <returns>Количество элементов, строго меньших x.</returns>
  std::size_t countLess(const T& x) const {
    std::size_t count = 0;
    for (const T& item : data_) {
      if (item < x) {
        ++count;
      }
    }
    return count;
  }

  /// <summary>
  /// Удаляет все элементы, строго меньшие заданного значения.
  /// </summary>
  /// <param name="x">Пороговое значение.</param>
  void removeLess(const T& x) {
    data_.erase(std::remove_if(data_.begin(), data_.end(),
                               [&x](const T& item) { return item < x; }),
                data_.end());
  }

 private:
  std::vector<T> data_;
};

#endif  // LAB6_TEMPLATES_H_
