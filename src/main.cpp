#include <iostream>
#include <iterator>
#include <utility>
#include "../include/DynamicArray.h"

void showByValue(DynamicArray<int> arr, const int* original) {
    std::cout << arr << ", буфер "
              << (std::cbegin(arr) == original ? "исходный" : "новый");
}

int main() {
    DynamicArray<int> arr(2);
    arr[0] = 10;
    arr[1] = 20;

    DynamicArray<int> copy(0);
    copy = arr;
    arr[0] = 50;
    std::cout << "После копирования и изменения оригинала: " << arr << ", копия " << copy << '\n';

    arr = std::move(copy);
    std::cout << "После перемещающего присваивания: " << arr << ", размер copy = " << copy.getSize() << '\n';

    const int* original = std::cbegin(arr);
    std::cout << "Передача по значению: ";
    showByValue(arr, original);
    std::cout << ", размер arr = " << arr.getSize() << '\n';

    std::cout << "Передача со std::move: ";
    showByValue(std::move(arr), original);
    std::cout << ", размер arr = " << arr.getSize() << '\n';

    return 0;
}
