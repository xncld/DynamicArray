#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>
#include <utility>

template <typename T>
class DynamicArray {
private:
    T* data;
    int size;

    void checkIndex(int index) const {
        if (index < 0 || index >= size)
            throw std::out_of_range("индекс вне границ");
    }

    // Целые числа проверяем до приведения результата к типу элемента.
    using Operand = std::conditional_t<std::is_integral_v<T>, long double, const T&>;

    static T checkValue(Operand value) {
        if constexpr (std::is_integral_v<T>) {
            if (value < -100 || value > 100)
                throw std::invalid_argument("значение от -100 до 100");
            if (value < std::numeric_limits<T>::lowest() || value > std::numeric_limits<T>::max())
                throw std::invalid_argument("результат вне диапазона типа");
        }
        return static_cast<T>(value);
    }

    void swap(DynamicArray& other) noexcept {
        std::swap(data, other.data);
        std::swap(size, other.size);
    }

    template <typename Operation>
    DynamicArray& update(int count, Operation operation) {
        DynamicArray result(*this);
        for (int i = 0; i < count; ++i)
            result.data[i] = checkValue(operation(i));
        swap(result);
        return *this;
    }

public:
    class Iterator;

    // Запись через индекс и итератор проходит через set.
    class Reference {
        friend class Iterator;
        DynamicArray* array;
        int index;

    public:
        Reference(DynamicArray& array, int index) : array(&array), index(index) {}
        Reference(const Reference&) = default;
        operator T() const { return array->get(index); }

        Reference& operator=(T value) {
            array->set(index, value);
            return *this;
        }

        Reference& operator=(const Reference& other) {
            return *this = static_cast<T>(other);
        }

        Reference& operator+=(const T& value) {
            return *this = checkValue(Operand(array->get(index)) + value);
        }

        Reference& operator-=(const T& value) {
            return *this = checkValue(Operand(array->get(index)) - value);
        }

        friend std::ostream& operator<<(std::ostream& out, const Reference& ref) {
            return out << static_cast<T>(ref);
        }
    };

    class Iterator {
        mutable Reference current;

    public:
        using iterator_category = std::input_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = void;
        using reference = Reference&;

        Iterator(DynamicArray& array, int index) : current(array, index) {}
        Iterator(const Iterator&) = default;
        Reference& operator*() const & { return current; }
        Reference operator*() const && { return current; }

        Iterator& operator=(const Iterator& other) {
            current.array = other.current.array;
            current.index = other.current.index;
            return *this;
        }

        Iterator& operator++() {
            ++current.index;
            return *this;
        }

        Iterator operator++(int) {
            Iterator previous = *this;
            ++*this;
            return previous;
        }

        bool operator==(const Iterator& other) const {
            return current.array == other.current.array && current.index == other.current.index;
        }

        bool operator!=(const Iterator& other) const { return !(*this == other); }
    };

    DynamicArray(int size) : size(size) {
        if (size < 0)
            throw std::invalid_argument("размер массива не может быть отрицательным");
        data = new T[size]();
    }

    DynamicArray(const DynamicArray& other) : DynamicArray(other.size) {
        std::copy_n(other.data, size, data);
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            DynamicArray copy(other);
            swap(copy);
        }
        return *this;
    }

    DynamicArray(DynamicArray&& other) noexcept
        : data(std::exchange(other.data, nullptr)), size(std::exchange(other.size, 0)) {}

    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this != &other) {
            DynamicArray moved(std::move(other));
            swap(moved);
        }
        return *this;
    }

    ~DynamicArray() { delete[] data; }

    int getSize() const { return size; }

    void set(int index, T value) {
        checkIndex(index);
        data[index] = checkValue(value);
    }

    T get(int index) const {
        checkIndex(index);
        return data[index];
    }

    Reference operator[](int index) {
        checkIndex(index);
        return Reference(*this, index);
    }

    T operator[](int index) const { return get(index); }

    void push_back(T value) {
        if (size == std::numeric_limits<int>::max())
            throw std::length_error("массив достиг максимального размера");
        DynamicArray expanded(size + 1);
        expanded.set(size, value);
        std::copy_n(data, size, expanded.data);
        swap(expanded);
    }

    bool operator==(const DynamicArray& other) const {
        return size == other.size && std::equal(begin(), end(), other.begin());
    }

    bool operator!=(const DynamicArray& other) const { return !(*this == other); }

    DynamicArray& operator+=(const DynamicArray& other) {
        return update(std::min(size, other.size), [&](int i) {
            return Operand(data[i]) + other.data[i];
        });
    }

    DynamicArray& operator-=(const DynamicArray& other) {
        return update(std::min(size, other.size), [&](int i) {
            return Operand(data[i]) - other.data[i];
        });
    }

    DynamicArray& operator+=(T value) {
        return update(size, [&](int i) { return Operand(data[i]) + value; });
    }

    DynamicArray& operator-=(T value) {
        return update(size, [&](int i) { return Operand(data[i]) - value; });
    }

    void add(const DynamicArray& other) { *this += other; }
    void sub(const DynamicArray& other) { *this -= other; }

    Iterator begin() { return Iterator(*this, 0); }
    Iterator end() { return Iterator(*this, size); }
    const T* begin() const { return data; }
    const T* end() const { return size == 0 ? data : data + size; }

    double distance(const DynamicArray& other) const {
        if constexpr (!std::is_arithmetic_v<T>) {
            throw std::bad_typeid();
        } else {
            if (size != other.size)
                throw std::invalid_argument("размеры не совпадают");
            long double sum = 0;
            for (int i = 0; i < size; ++i) {
                const long double diff = static_cast<long double>(data[i]) - other.data[i];
                sum += diff * diff;
            }
            return std::sqrt(sum);
        }
    }

    friend std::ostream& operator<<(std::ostream& out, const DynamicArray& array) {
        out << "[ ";
        for (const auto& value : array)
            out << value << ' ';
        return out << ']';
    }

    void print() const { std::cout << *this << '\n'; }
};

#endif
