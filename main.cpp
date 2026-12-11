
#include <algorithm>
#include <clocale>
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

bool read_int(int* value) {
    if (std::cin >> *value) {
        return true;
    }

    std::cin.clear();
    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Ошибка ввода. Попробуйте запустить задание снова.\n";
    return false;
}

// Задание 1.1.
void task_1_1() {
    std::string file_name;
    std::cout << "Введите имя исходного файла: ";
    std::cin >> file_name;

    std::ifstream input_file(file_name);

    if (!input_file.is_open()) {
        std::cout << "Не удалось открыть файл.\n";
        return;
    }

    std::vector<int> numbers(
        (std::istream_iterator<int>(input_file)),
        std::istream_iterator<int>());

    std::cout << "Элементы вектора:\n";

    for (std::vector<int>::iterator it = numbers.begin();
         it != numbers.end(); ++it) {
        std::cout << *it << " ";
    }

    std::cout << "\n";
}

// Задание 2.6.
void task_2_6() {
    int size;

    std::cout << "Введите четное количество элементов: ";

    if (!read_int(&size) || size < 2 || size % 2 != 0) {
        std::cout << "Количество должно быть четным и не меньше двух.\n";
        return;
    }

    std::vector<int> values;
    std::deque<int> numbers;

    std::cout << "Введите элементы вектора:\n";

    for (int i = 0; i < size; ++i) {
        int value;

        if (!read_int(&value)) {
            return;
        }

        values.push_back(value);
    }

    std::cout << "Введите элементы дека:\n";

    for (int i = 0; i < size; ++i) {
        int value;

        if (!read_int(&value)) {
            return;
        }

        numbers.push_back(value);
    }

    int middle = size / 2;

    std::vector<int> first_half_deque(
        numbers.begin(), numbers.begin() + middle);

    std::vector<int> second_half_vector(
        values.begin() + middle, values.end());

    values.insert(values.end(),
                  first_half_deque.begin(),
                  first_half_deque.end());

    numbers.insert(numbers.begin(),
                   second_half_vector.rbegin(),
                   second_half_vector.rend());

    std::cout << "Измененный вектор:\n";

    for (std::vector<int>::iterator it = values.begin();
         it != values.end(); ++it) {
        std::cout << *it << " ";
    }

    std::cout << "\nИзмененный дек:\n";

    for (std::deque<int>::iterator it = numbers.begin();
         it != numbers.end(); ++it) {
        std::cout << *it << " ";
    }

    std::cout << "\n";
}

// Задание 3.8.
void task_3_8() {
    int size;

    std::cout << "Введите количество элементов вектора: ";

    if (!read_int(&size) || size < 1) {
        std::cout << "Некорректный размер.\n";
        return;
    }

    std::vector<int> numbers;

    std::cout << "Введите элементы вектора:\n";

    for (int i = 0; i < size; ++i) {
        int value;

        if (!read_int(&value)) {
            return;
        }

        numbers.push_back(value);
    }

    std::vector<int>::iterator it = numbers.begin();

    while (it != numbers.end()) {
        it = numbers.erase(it);

        if (it != numbers.end()) {
            ++it;
        }
    }

    std::cout << "Вектор после удаления:\n";

    for (std::vector<int>::iterator current = numbers.begin();
         current != numbers.end(); ++current) {
        std::cout << *current << " ";
    }

    std::cout << "\n";
}

// Задание 4.2.
void task_4_2() {
    std::string file_name;

    std::cout << "Введите имя исходного файла: ";
    std::cin >> file_name;

    std::ifstream input_file(file_name);

    if (!input_file.is_open()) {
        std::cout << "Не удалось открыть файл.\n";
        return;
    }

    int index = 0;

    std::cout << "Числа с нечетными порядковыми номерами:\n";

    std::remove_copy_if(
        std::istream_iterator<int>(input_file),
        std::istream_iterator<int>(),
        std::ostream_iterator<int>(std::cout, " "),
        [&index](int) mutable {
            ++index;
            return index % 2 == 0;
        });

    std::cout << "\n";
}

// Задание 5.1.
void task_5_1() {
    int size;

    std::cout << "Введите количество элементов вектора: ";

    if (!read_int(&size) || size < 1) {
        std::cout << "Некорректный размер.\n";
        return;
    }

    std::vector<int> numbers;

    std::cout << "Введите элементы вектора:\n";

    for (int i = 0; i < size; ++i) {
        int value;

        if (!read_int(&value)) {
            return;
        }

        numbers.push_back(value);
    }

    std::vector<int>::iterator first_zero =
        std::find(numbers.begin(), numbers.end(), 0);

    if (first_zero != numbers.end()) {
        std::vector<int>::iterator second_zero =
            std::find(first_zero + 1, numbers.end(), 0);

        if (second_zero != numbers.end()) {
            numbers.erase(second_zero);
        }
    }

    std::cout << "Результат:\n";

    for (std::vector<int>::iterator it = numbers.begin();
         it != numbers.end(); ++it) {
        std::cout << *it << " ";
    }

    std::cout << "\n";
}

// Задание 6.9.
void task_6_9() {
    int size;

    std::cout << "Введите четное количество элементов: ";

    if (!read_int(&size) || size < 2 || size % 2 != 0) {
        std::cout << "Количество должно быть четным и не меньше двух.\n";
        return;
    }

    std::list<int> first_list;
    std::list<int> second_list;

    std::cout << "Введите элементы первого списка:\n";

    for (int i = 0; i < size; ++i) {
        int value;

        if (!read_int(&value)) {
            return;
        }

        first_list.push_back(value);
    }

    std::cout << "Введите элементы второго списка:\n";

    for (int i = 0; i < size; ++i) {
        int value;

        if (!read_int(&value)) {
            return;
        }

        second_list.push_back(value);
    }

    std::list<int>::iterator first_middle = first_list.begin();
    std::advance(first_middle, size / 2);

    std::list<int>::iterator second_middle = second_list.begin();
    std::advance(second_middle, size / 2);

    std::reverse_copy(first_list.begin(),
                      first_middle,
                      std::back_inserter(first_list));

    second_list.insert(second_list.end(),
                       std::make_reverse_iterator(second_middle),
                       second_list.rend());

    std::cout << "Первый список:\n";

    for (std::list<int>::iterator it = first_list.begin();
         it != first_list.end(); ++it) {
        std::cout << *it << " ";
    }

    std::cout << "\nВторой список:\n";

    for (std::list<int>::iterator it = second_list.begin();
         it != second_list.end(); ++it) {
        std::cout << *it << " ";
    }

    std::cout << "\n";
}

// Задание 7.6.
void task_7_6() {
    int size;

    std::cout << "Введите количество элементов списка: ";

    if (!read_int(&size) || size < 1) {
        std::cout << "Некорректный размер.\n";
        return;
    }

    std::list<int> numbers;

    std::cout << "Введите элементы списка:\n";

    for (int i = 0; i < size; ++i) {
        int value;

        if (!read_int(&value)) {
            return;
        }

        numbers.push_back(value);
    }

    std::stable_partition(
        numbers.begin(),
        numbers.end(),
        [](int value) {
            return value > 0;
        });

    std::cout << "Результат:\n";

    for (std::list<int>::iterator it = numbers.begin();
         it != numbers.end(); ++it) {
        std::cout << *it << " ";
    }

    std::cout << "\n";
}

// Задание 8.2.
void task_8_2() {
    int size;

    std::cout << "Введите количество слов (не менее двух): ";

    if (!read_int(&size) || size < 2) {
        std::cout << "Количество слов должно быть не меньше двух.\n";
        return;
    }

    std::list<std::string> words;

    std::cout << "Введите английские слова:\n";

    for (int i = 0; i < size; ++i) {
        std::string word;
        std::cin >> word;

        words.push_back(word);
    }

    std::deque<std::string> result;

    std::adjacent_difference(
        words.begin(),
        words.end(),
        std::back_inserter(result),
        [](const std::string& current, const std::string& previous) {
            return std::string(1, previous.front()) + current.back();
        });

    result.erase(result.begin());

    std::cout << "Полученный дек:\n";

    for (std::deque<std::string>::iterator it = result.begin();
         it != result.end(); ++it) {
        std::cout << *it << " ";
    }

    std::cout << "\n";
}

// Задание 9.1.
void task_9_1() {
    int base_size;

    std::cout << "Введите размер исходного вектора V0: ";

    if (!read_int(&base_size) || base_size < 1) {
        std::cout << "Некорректный размер.\n";
        return;
    }

    std::vector<int> base_vector;

    std::cout << "Введите элементы V0:\n";

    for (int i = 0; i < base_size; ++i) {
        int value;

        if (!read_int(&value)) {
            return;
        }

        base_vector.push_back(value);
    }

    std::set<int> base_set(base_vector.begin(), base_vector.end());

    int count_vectors;

    std::cout << "Введите количество векторов N: ";

    if (!read_int(&count_vectors) || count_vectors < 1) {
        std::cout << "N должно быть положительным.\n";
        return;
    }

    int result = 0;

    for (int i = 0; i < count_vectors; ++i) {
        int size;

        std::cout << "Введите размер вектора V" << i + 1 << ": ";

        if (!read_int(&size) || size < base_size) {
            std::cout << "Размер должен быть не меньше размера V0.\n";
            return;
        }

        std::vector<int> numbers;

        std::cout << "Введите элементы вектора:\n";

        for (int j = 0; j < size; ++j) {
            int value;

            if (!read_int(&value)) {
                return;
            }

            numbers.push_back(value);
        }

        std::set<int> current_set(numbers.begin(), numbers.end());

        if (std::includes(current_set.begin(),
                          current_set.end(),
                          base_set.begin(),
                          base_set.end())) {
            ++result;
        }
    }

    std::cout << "Количество подходящих векторов: "
              << result << "\n";
}

// Задание 10.1.
void task_10_1() {
    int size;

    std::cout << "Введите количество элементов вектора: ";

    if (!read_int(&size) || size < 1) {
        std::cout << "Некорректный размер.\n";
        return;
    }

    std::vector<int> numbers;

    std::cout << "Введите элементы вектора:\n";

    for (int i = 0; i < size; ++i) {
        int value;

        if (!read_int(&value)) {
            return;
        }

        numbers.push_back(value);
    }

    std::map<int, int> frequencies;

    for (std::vector<int>::iterator it = numbers.begin();
         it != numbers.end(); ++it) {
        ++frequencies[*it];
    }

    std::cout << "Число и количество повторений:\n";

    for (std::map<int, int>::iterator it = frequencies.begin();
         it != frequencies.end(); ++it) {
        std::cout << it->first << " - "
                  << it->second << "\n";
    }
}

int main() {
    std::setlocale(LC_ALL, "Russian");

    while (true) {
        std::cout << "1. Задание 1. Заполнение и доступ к элементам\n";
        std::cout << "2. Задание 2. Вставка элементов\n";
        std::cout << "3. Задание 3. Удаление элементов\n";
        std::cout << "4. Задание 4. Итераторы и алгоритмы\n";
        std::cout << "5. Задание 5. Алгоритмы поиска\n";
        std::cout << "6. Задание 6. Базовые модифицирующие алгоритмы\n";
        std::cout << "7. Задание 7. Сортировка и слияние\n";
        std::cout << "8. Задание 8. Численные алгоритмы\n";
        std::cout << "9. Задание 9. Множества\n";
        std::cout << "10. Задание 10. Отображения\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите задание: ";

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
                std::cout << "Завершение программы.\n";
                return 0;
            default:
                std::cout << "Такого пункта меню нет.\n";
                break;
        }
    }

    return 0;
}
