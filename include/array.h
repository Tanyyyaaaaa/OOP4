#pragma once
#include <memory>
#include <cstddef>
#include <iostream>
#include <type_traits>
#include <stdexcept>

template<typename T>
class Array {
private:
    std::unique_ptr<T[]> data;
    size_t capacity;
    size_t size_;
    double total_area_val;

    void resize() {
        capacity *= 2;
        auto new_data = std::make_unique<T[]>(capacity);
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = std::move(data[i]);
        }
        data = std::move(new_data);
    }

    // Вспомогательная функция для получения значения
    template<typename U>
    double get_value(const U& value) const {
        if constexpr (std::is_arithmetic_v<U>) {
            return static_cast<double>(value);
        } else {
            // Для shared_ptr<Figure> используем operator double()
            return static_cast<double>(*value);
        }
    }

public:
    Array() : capacity(10), size_(0), total_area_val(0) {
        data = std::make_unique<T[]>(capacity);
    }
    
    Array(size_t initial_capacity) : capacity(initial_capacity), size_(0), total_area_val(0) {
        data = std::make_unique<T[]>(capacity);
    }
    
    void add(T&& value) {
        if (size_ >= capacity) {
            resize();
        }
        data[size_] = std::move(value);
        total_area_val += get_value(data[size_]);
        size_++;
    }
    
    void remove(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        
        total_area_val -= get_value(data[index]);
        
        for (size_t i = index; i < size_ - 1; ++i) {
            data[i] = std::move(data[i + 1]);
        }
        size_--;
    }
    
    T& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }
    
    const T& operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }
    
    size_t size() const {
        return size_;
    }
    
    double total_area() const {
        return total_area_val;
    }
};