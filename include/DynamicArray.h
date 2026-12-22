
#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <functional>
#include <iterator>
#include <limits>
#include <memory>
#include <string>
#include <typeinfo>
#include <type_traits>
#include <utility>

template <typename T>
class DynamicArray {
private:
    T* data;
    int size;

    static void checkIntegralValue(long double value) {
        if (value < -100 || value > 100) {
            throw std::invalid_argument("значение от -100 до 100");
        }
    }

    static void checkValue(const T& value) {
        if constexpr (std::is_integral_v<T>) {
            checkIntegralValue(static_cast<long double>(value));
        }
    }

    template <typename Operation>
    static T calculate(const T& left, const T& right, Operation operation) {
        if constexpr (std::is_integral_v<T>) {
            const long double result = operation(static_cast<long double>(left),
                                                 static_cast<long double>(right));
            checkIntegralValue(result);
            if (result < std::numeric_limits<T>::lowest() ||
                result > std::numeric_limits<T>::max()) {
                throw std::invalid_argument("результат вне диапазона типа");
            }
            return static_cast<T>(result);
        }
        else {
            return operation(left, right);
        }
    }

    template <typename Update>
    DynamicArray& update(int count, Update updateValue) {
        DynamicArray result(*this);
        for (int i = 0; i < count; ++i) {
            result.data[i] = updateValue(i);
        }
        std::swap(data, result.data);
        return *this;
    }

public:
    class Iterator;

    class Reference {
        friend class Iterator;

    private:
        DynamicArray* array;
        int index;

    public:
        Reference(DynamicArray& array, int index) : array(&array), index(index) {}
        Reference(const Reference&) = default;

        Reference& operator=(T value) {
            array->set(index, value);
            return *this;
        }

        Reference& operator=(const Reference& other) {
            return *this = static_cast<T>(other);
        }

        Reference& operator+=(const T& value) {
            return *this = calculate(array->get(index), value, std::plus<>{});
        }

        Reference& operator-=(const T& value) {
            return *this = calculate(array->get(index), value, std::minus<>{});
        }

        friend std::ostream& operator<<(std::ostream& stream, const Reference& reference) {
            return stream << static_cast<T>(reference);
        }

        operator T() const {
            return array->get(index);
        }
    };

    class Iterator {
    private:
        mutable Reference current;

    public:
        using iterator_category = std::input_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = void;
        using reference = Reference&;

        Iterator(DynamicArray& array, int index) : current(array, index) {}
        Iterator(const Iterator&) = default;

        Iterator& operator=(const Iterator& other) {
            current.array = other.current.array;
            current.index = other.current.index;
            return *this;
        }

        // A reference obtained from an iterator is valid until it advances.
        Reference& operator*() const & {
            return current;
        }

        Reference operator*() const && {
            return current;
        }

        Iterator& operator++() {
            ++current.index;
            return *this;
        }

        Iterator operator++(int) {
            const Iterator previous = *this;
            ++*this;
            return previous;
        }

        bool operator==(const Iterator& other) const {
            return current.array == other.current.array && current.index == other.current.index;
        }

        bool operator!=(const Iterator& other) const {
            return !(*this == other);
        }
    };

    DynamicArray(int size) {
        if (size < 0) {
            throw std::invalid_argument("размер массива не может быть отрицательным");
        }

        this->size = size;
        data = new T[size]();
    }

    DynamicArray(const DynamicArray& other) {
        size = other.size;

        auto copy = std::make_unique<T[]>(size);
        for (int i = 0; i < size; i++) {
            copy[i] = other.data[i];
        }
        data = copy.release();
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            DynamicArray copy(other);
            std::swap(data, copy.data);
            std::swap(size, copy.size);
        }
        return *this;
    }

    DynamicArray(DynamicArray&& other) noexcept
        : data(std::exchange(other.data, nullptr)),
          size(std::exchange(other.size, 0)) {}

    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = std::exchange(other.data, nullptr);
            size = std::exchange(other.size, 0);
        }
        return *this;
    }

    ~DynamicArray() {
        delete[] data;
    }

    void set(int index, T value) {
        if (index < 0 || index >= size) {
            throw std::out_of_range("индекс вне границ");
        }

        checkValue(value);
        data[index] = value;
    }

    T get(int index) const {
        if (index < 0 || index >= size) {
            throw std::out_of_range("индекс вне границ");
        }

        return data[index];
    }

    Reference operator[](int index) {
        if (index < 0 || index >= size) {
            throw std::out_of_range("индекс вне границ");
        }

        return Reference(*this, index);
    }

    T operator[](int index) const {
        return get(index);
    }

    void print() const {
        std::cout << "[ ";

        for (int i = 0; i < size; i++) {
            std::cout << data[i] << " ";
        }

        std::cout << "]\n";
    }

    void push_back(T value) {
        checkValue(value);

        if (size == std::numeric_limits<int>::max()) {
            throw std::length_error("массив достиг максимального размера");
        }
        auto newData = std::make_unique<T[]>(size + 1);

        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }

        newData[size] = value;

        delete[] data;
        data = newData.release();
        size++;
    }

    void add(const DynamicArray& other) {
        *this += other;
    }

    void sub(const DynamicArray& other) {
        *this -= other;
    }

    int getSize() const {
        return size;
    }

    bool operator==(const DynamicArray& other) const {
        if (size != other.size) {
            return false;
        }

        for (int i = 0; i < size; i++) {
            if (data[i] != other.data[i]) {
                return false;
            }
        }

        return true;
    }

    bool operator!=(const DynamicArray& other) const {
        return !(*this == other);
    }

    DynamicArray& operator+=(const DynamicArray& other) {
        return update(std::min(size, other.size), [&](int i) {
            return calculate(data[i], other.data[i], std::plus<>{});
        });
    }

    DynamicArray& operator-=(const DynamicArray& other) {
        return update(std::min(size, other.size), [&](int i) {
            return calculate(data[i], other.data[i], std::minus<>{});
        });
    }

    DynamicArray& operator+=(T value) {
        return update(size, [&](int i) {
            return calculate(data[i], value, std::plus<>{});
        });
    }

    DynamicArray& operator-=(T value) {
        return update(size, [&](int i) {
            return calculate(data[i], value, std::minus<>{});
        });
    }

    Iterator begin() {
        return Iterator(*this, 0);
    }

    Iterator end() {
        return Iterator(*this, size);
    }

    const T* begin() const {
        return data;
    }

    const T* end() const {
        return size == 0 ? data : data + size;
    }

    double distance(const DynamicArray& other) const {
        if constexpr (!std::is_arithmetic_v<T>) {
            throw std::bad_typeid();
        }
        else {
            if (size != other.size) {
                throw std::invalid_argument("размеры не совпадают");
            }

            long double sum = 0;

            for (int i = 0; i < size; i++) {
                const long double diff = static_cast<long double>(data[i]) - other.data[i];
                sum += diff * diff;
            }

            return static_cast<double>(std::sqrt(sum));
        }
    }

};

template <typename T>
std::ostream& operator<<(std::ostream& os, const DynamicArray<T>& arr) {
    os << "[ ";

    for (int i = 0; i < arr.getSize(); i++) {
        os << arr.get(i) << " ";
    }

    os << "]";
    return os;
}

#endif
