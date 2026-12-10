
#include <algorithm>
#include <deque>
#include <fstream>
#include <iostream>
#include <iterator>
#include <limits>
#include <list>
#include <map>
#include <numeric>
#include <set>
#include <string>
#include <vector>

using namespace std;

bool read_int(int* value) {
  if (cin >> *value) {
    return true;
  }

  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  cout << "Ошибка ввода. Попробуйте запустить задание снова.\n";
  return false;
}

// Задание 1.1.
void task_1_1() {
  string file_name;
  cout << "Введите имя исходного файла: ";
  cin >> file_name;

  ifstream input_file(file_name);

  if (!input_file.is_open()) {
    cout << "Не удалось открыть файл.\n";
    return;
  }

  vector<int> numbers((istream_iterator<int>(input_file)),
                     istream_iterator<int>());

  cout << "Элементы вектора:\n";

  for (vector<int>::iterator it = numbers.begin();
       it != numbers.end(); ++it) {
    cout << *it << " ";
  }

  cout << "\n";
}

// Задание 2.6.
void task_2_6() {
  int size;

  cout << "Введите четное количество элементов: ";

  if (!read_int(&size) || size < 2 || size % 2 != 0) {
    cout << "Количество должно быть четным и не меньше двух.\n";
    return;
  }

  vector<int> values;
  deque<int> numbers;

  cout << "Введите элементы вектора:\n";

  for (int i = 0; i < size; ++i) {
    int value;

    if (!read_int(&value)) {
      return;
    }

    values.push_back(value);
  }

  cout << "Введите элементы дека:\n";

  for (int i = 0; i < size; ++i) {
    int value;

    if (!read_int(&value)) {
      return;
    }

    numbers.push_back(value);
  }

  int middle = size / 2;

  vector<int> first_half_deque(
      numbers.begin(), numbers.begin() + middle);

  vector<int> second_half_vector(
      values.begin() + middle, values.end());

  values.insert(values.end(),
                first_half_deque.begin(),
                first_half_deque.end());

  numbers.insert(numbers.begin(),
                 second_half_vector.rbegin(),
                 second_half_vector.rend());

  cout << "Измененный вектор:\n";

  for (vector<int>::iterator it = values.begin();
       it != values.end(); ++it) {
    cout << *it << " ";
  }

  cout << "\nИзмененный дек:\n";

  for (deque<int>::iterator it = numbers.begin();
       it != numbers.end(); ++it) {
    cout << *it << " ";
  }

  cout << "\n";
}

// Задание 3.8.
void task_3_8() {
  int size;

  cout << "Введите количество элементов вектора: ";

  if (!read_int(&size) || size < 1) {
    cout << "Некорректный размер.\n";
    return;
  }

  vector<int> numbers;

  cout << "Введите элементы вектора:\n";

  for (int i = 0; i < size; ++i) {
    int value;

    if (!read_int(&value)) {
      return;
    }

    numbers.push_back(value);
  }

  vector<int>::iterator it = numbers.begin();

  while (it != numbers.end()) {
    it = numbers.erase(it);

    if (it != numbers.end()) {
      ++it;
    }
  }

  cout << "Вектор после удаления:\n";

  for (vector<int>::iterator current = numbers.begin();
       current != numbers.end(); ++current) {
    cout << *current << " ";
  }

  cout << "\n";
}

// Задание 4.2.
void task_4_2() {
  string file_name;

  cout << "Введите имя исходного файла: ";
  cin >> file_name;

  ifstream input_file(file_name);

  if (!input_file.is_open()) {
    cout << "Не удалось открыть файл.\n";
    return;
  }

  int index = 0;

  cout << "Числа с нечетными порядковыми номерами:\n";

  remove_copy_if(
      istream_iterator<int>(input_file),
      istream_iterator<int>(),
      ostream_iterator<int>(cout, " "),
      [&index](int) mutable {
        ++index;
        return index % 2 == 0;
      });

  cout << "\n";
}

// Задание 5.1.
void task_5_1() {
  int size;

  cout << "Введите количество элементов вектора: ";

  if (!read_int(&size) || size < 1) {
    cout << "Некорректный размер.\n";
    return;
  }

  vector<int> numbers;

  cout << "Введите элементы вектора:\n";

  for (int i = 0; i < size; ++i) {
    int value;

    if (!read_int(&value)) {
      return;
    }

    numbers.push_back(value);
  }

  vector<int>::iterator first_zero =
      find(numbers.begin(), numbers.end(), 0);

  if (first_zero != numbers.end()) {
    vector<int>::iterator second_zero =
        find(first_zero + 1, numbers.end(), 0);

    if (second_zero != numbers.end()) {
      numbers.erase(second_zero);
    }
  }

  cout << "Результат:\n";

  for (vector<int>::iterator it = numbers.begin();
       it != numbers.end(); ++it) {
    cout << *it << " ";
  }

  cout << "\n";
}

// Задание 6.9.

void task_6_9() {
  int size;

  cout << "Введите четное количество элементов: ";

  if (!read_int(&size) || size < 2 || size % 2 != 0) {
    cout << "Количество должно быть четным и не меньше двух.\n";
    return;
  }

  list<int> first_list;
  list<int> second_list;

  cout << "Введите элементы первого списка:\n";

  for (int i = 0; i < size; ++i) {
    int value;

    if (!read_int(&value)) {
      return;
    }

    first_list.push_back(value);
  }

  cout << "Введите элементы второго списка:\n";

  for (int i = 0; i < size; ++i) {
    int value;

    if (!read_int(&value)) {
      return;
    }

    second_list.push_back(value);
  }

  list<int>::iterator first_middle = first_list.begin();
  advance(first_middle, size / 2);

  list<int>::iterator second_middle = second_list.begin();
  advance(second_middle, size / 2);


  reverse_copy(first_list.begin(),
               first_middle,
               back_inserter(first_list));


  second_list.insert(second_list.end(),
                     make_reverse_iterator(second_middle),
                     second_list.rend());

  cout << "Первый список:\n";

  for (list<int>::iterator it = first_list.begin();
       it != first_list.end(); ++it) {
    cout << *it << " ";
  }

  cout << "\nВторой список:\n";

  for (list<int>::iterator it = second_list.begin();
       it != second_list.end(); ++it) {
    cout << *it << " ";
  }

  cout << "\n";
}

// Задание 7.6.
void task_7_6() {
  int size;

  cout << "Введите количество элементов списка: ";

  if (!read_int(&size) || size < 1) {
    cout << "Некорректный размер.\n";
    return;
  }

  list<int> numbers;

  cout << "Введите элементы списка:\n";

  for (int i = 0; i < size; ++i) {
    int value;

    if (!read_int(&value)) {
      return;
    }

    numbers.push_back(value);
  }

  stable_partition(
      numbers.begin(),
      numbers.end(),
      [](int value) {
        return value > 0;
      });

  cout << "Результат:\n";

  for (list<int>::iterator it = numbers.begin();
       it != numbers.end(); ++it) {
    cout << *it << " ";
  }

  cout << "\n";
}

// Задание 8.2.
void task_8_2() {
  int size;

  cout << "Введите количество слов (не менее двух): ";

  if (!read_int(&size) || size < 2) {
    cout << "Количество слов должно быть не меньше двух.\n";
    return;
  }

  list<string> words;

  cout << "Введите английские слова:\n";

  for (int i = 0; i < size; ++i) {
    string word;
    cin >> word;

    words.push_back(word);
  }

  deque<string> result;

  adjacent_difference(
      words.begin(),
      words.end(),
      back_inserter(result),
      [](const string& current, const string& previous) {
        return string(1, previous.front()) + current.back();
      });

  result.erase(result.begin());

  cout << "Полученный дек:\n";

  for (deque<string>::iterator it = result.begin();
       it != result.end(); ++it) {
    cout << *it << " ";
  }

  cout << "\n";
}

// Задание 9.1.
void task_9_1() {
  int base_size;

  cout << "Введите размер исходного вектора V0: ";

  if (!read_int(&base_size) || base_size < 1) {
    cout << "Некорректный размер.\n";
    return;
  }

  vector<int> base_vector;

  cout << "Введите элементы V0:\n";

  for (int i = 0; i < base_size; ++i) {
    int value;

    if (!read_int(&value)) {
      return;
    }

    base_vector.push_back(value);
  }

  set<int> base_set(base_vector.begin(), base_vector.end());

  int count_vectors;

  cout << "Введите количество векторов N: ";

  if (!read_int(&count_vectors) || count_vectors < 1) {
    cout << "N должно быть положительным.\n";
    return;
  }

  int result = 0;

  for (int i = 0; i < count_vectors; ++i) {
    int size;

    cout << "Введите размер вектора V" << i + 1 << ": ";

    if (!read_int(&size) || size < base_size) {
      cout << "Размер должен быть не меньше размера V0.\n";
      return;
    }

    vector<int> numbers;

    cout << "Введите элементы вектора:\n";

    for (int j = 0; j < size; ++j) {
      int value;

      if (!read_int(&value)) {
        return;
      }

      numbers.push_back(value);
    }

    set<int> current_set(numbers.begin(), numbers.end());

    if (includes(current_set.begin(),
                 current_set.end(),
                 base_set.begin(),
                 base_set.end())) {
      ++result;
    }
  }

  cout << "Количество подходящих векторов: "
       << result << "\n";
}

// Задание 10.1.
void task_10_1() {
  int size;

  cout << "Введите количество элементов вектора: ";

  if (!read_int(&size) || size < 1) {
    cout << "Некорректный размер.\n";
    return;
  }

  vector<int> numbers;

  cout << "Введите элементы вектора:\n";

  for (int i = 0; i < size; ++i) {
    int value;

    if (!read_int(&value)) {
      return;
    }

    numbers.push_back(value);
  }

  map<int, int> frequencies;

  for (vector<int>::iterator it = numbers.begin();
       it != numbers.end(); ++it) {
    ++frequencies[*it];
  }

  cout << "Число и количество повторений:\n";

  for (map<int, int>::iterator it = frequencies.begin();
       it != frequencies.end(); ++it) {
    cout << it->first << " - "
         << it->second << "\n";
  }
}

int main() {
  setlocale(LC_ALL, "Russian");

  while (true) {
    cout << "1. Задание 1. Заполнение и доступ к элементам\n";
    cout << "2. Задание 2. Вставка элементов\n";
    cout << "3. Задание 3. Удаление элементов\n";
    cout << "4. Задание 4. Итераторы и алгоритмы\n";
    cout << "5. Задание 5. Алгоритмы поиска\n";
    cout << "6. Задание 6. Базовые модифицирующие алгоритмы\n";
    cout << "7. Задание 7. Сортировка и слияние\n";
    cout << "8. Задание 8. Численные алгоритмы\n";
    cout << "9. Задание 9. Множества\n";
    cout << "10. Задание 10. Отображения\n";
    cout << "0. Выход\n";
    cout << "Выберите задание: ";

    int choice;

    if (!read_int(&choice)) {
      continue;
    }

    switch (choice) {
      case 1:
        task_1_1();
        break;
      case 2:
        task_2_6();
        break;
      case 3:
        task_3_8();
        break;
      case 4:
        task_4_2();
        break;
      case 5:
        task_5_1();
        break;
      case 6:
        task_6_9();
        break;
      case 7:
        task_7_6();
        break;
      case 8:
        task_8_2();
        break;
      case 9:
        task_9_1();
        break;
      case 10:
        task_10_1();
        break;
      case 0:
        cout << "Завершение программы.\n";
        return 0;
      default:
        cout << "Такого пункта меню нет.\n";
        break;
    }
  }

  return 0;
}
