
#include <iostream>
#include <string>
#include <utility>
#include "../include/DynamicArray.h"

static void showByValue(DynamicArray<std::string> array, const std::string* originalData) {
    std::cout << array << ", тот же буфер: " << std::boolalpha
              << (std::as_const(array).begin() == originalData) << std::noboolalpha << '\n';
}

int main() {
    DynamicArray<int> arr(3);

    arr.set(0, 10);
    arr.set(1, 20);
    arr.set(2, 30);

    std::cout << "массив int: " << arr << std::endl;

    arr[0] = 50;
    std::cout << "operator[]: " << arr[0] << std::endl;
    std::cout << "массив после изменения: " << arr << std::endl;

    DynamicArray<int> arr2(3);

    arr2.set(0, 13);
    arr2.set(1, 24);
    arr2.set(2, 35);

    std::cout << "arr == arr2: " << (arr == arr2) << std::endl;
    std::cout << "arr != arr2: " << (arr != arr2) << std::endl;

    DynamicArray<int> arr3(3);
    arr3.set(0, 50);
    arr3.set(1, 20);
    arr3.set(2, 30);

    std::cout << "arr == arr3: " << (arr == arr3) << std::endl;

    DynamicArray<int> arithmetic(3);
    arithmetic.set(0, 10);
    arithmetic.set(1, 20);
    arithmetic.set(2, 30);

    arithmetic += arr2;
    std::cout << "массив после += array: " << arithmetic << std::endl;

    arithmetic -= arr2;
    std::cout << "массив после -= array: " << arithmetic << std::endl;

    arithmetic += 5;
    std::cout << "массив после += 5: " << arithmetic << std::endl;

    arithmetic -= 5;
    std::cout << "массив после -= 5: " << arithmetic << std::endl;

    std::cout << "перебор массива: ";

    for (const auto& x : arithmetic) {
        std::cout << x << " ";
    }

    std::cout << std::endl;

    for (auto& x : arithmetic) {
        x += 1;
    }

    std::cout << "после изменения через итератор: "
              << arithmetic << std::endl;

    try {
        arr[1] = 150;
    }
    catch (const std::invalid_argument& e) {
        std::cout << "operator[] invalid_argument: " << e.what() << std::endl;
    }

    try {
        arr[5] = 10;
    }
    catch (const std::out_of_range& e) {
        std::cout << "operator[] out_of_range: " << e.what() << std::endl;
    }

    DynamicArray<std::string> words(3);

    words.set(0, "Hello");
    words.set(1, "World");
    words.set(2, "C++");

    std::cout << "массив string: " << words << std::endl;

    std::cout << "расстояние: " << arr.distance(arr2) << std::endl;

    try {
        words.distance(words);
    }
    catch (const std::bad_typeid& e) {
        std::cout << "bad_typeid: расстояние для string недоступно\n";
    }

    try {
        DynamicArray<int> arr4(2);
        std::cout << arr.distance(arr4) << std::endl;
    }
    catch (const std::invalid_argument& e) {
        std::cout << "invalid_argument: " << e.what() << std::endl;
    }

    DynamicArray<std::string> copied(0);
    copied = words;
    words[0] = "Changed";
    std::cout << "копирующее присваивание: " << copied << std::endl;

    DynamicArray<std::string> moved(std::move(copied));
    std::cout << "конструктор перемещения: " << moved
              << ", исходный размер: " << copied.getSize() << std::endl;

    copied = std::move(moved);
    std::cout << "перемещающее присваивание: " << copied
              << ", исходный размер: " << moved.getSize() << std::endl;

    const std::string* originalData = std::as_const(words).begin();
    std::cout << "передача по значению без std::move: ";
    showByValue(words, originalData);
    std::cout << "исходный размер после копирования: " << words.getSize() << '\n';

    std::cout << "передача по значению со std::move: ";
    showByValue(std::move(words), originalData);
    std::cout << "исходный размер после перемещения: " << words.getSize() << '\n';

    return 0;
}
