#include <iostream>
#include "../include/DynamicArray.h"

int main() {
    DynamicArray<int> arr(3);
    arr[0] = 10;
    arr[1] = 20;
    arr[2] = 30;

    DynamicArray<int> arr2(2);
    arr2[0] = 1;
    arr2[1] = 2;

    std::cout << "arr = " << arr << ", arr2 = " << arr2 << ", arr[0] = " << arr[0] << '\n';
    std::cout << std::boolalpha << "arr == arr2: " << (arr == arr2) << '\n';
    std::cout << "arr != arr2: " << (arr != arr2) << '\n';

    std::cout << "arr += arr2: " << (arr += arr2) << '\n';
    std::cout << "arr -= arr2: " << (arr -= arr2) << '\n';
    std::cout << "arr += 5: " << (arr += 5) << '\n';
    std::cout << "arr -= 5: " << (arr -= 5) << '\n';

    std::cout << "Обход:";
    for (const auto& x : arr) {
        std::cout << ' ' << x;
    }
    for (auto& x : arr) {
        x += 1;
    }
    std::cout << "\nПосле x += 1: " << arr << '\n';

    return 0;
}
