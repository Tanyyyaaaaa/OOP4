#ifndef FIGURE_H
#define FIGURE_H

#include <iostream>
#include <memory>
#include <type_traits>
#include "point.h"

template<typename T>
class Figure {
protected:
    size_t size;
    std::unique_ptr<Point<T>[]> points;

public:
    Figure(size_t size) : size(size), points(std::make_unique<Point<T>[]>(size)) {}
    
    Figure(const Figure& other) : size(other.size), points(std::make_unique<Point<T>[]>(other.size)) {
        for (size_t i = 0; i < size; ++i) {
            points[i] = other.points[i];
        }
    }
    
    Figure(Figure&& other) noexcept = default;
    
    Figure& operator=(const Figure& other) {
        if (this != &other) {
            size = other.size;
            points = std::make_unique<Point<T>[]>(other.size);
            for (size_t i = 0; i < size; ++i) {
                points[i] = other.points[i];
            }
        }
        return *this;
    }
    
    Figure& operator=(Figure&& other) noexcept = default;
    
    virtual ~Figure() = default;

    virtual Point<T> geometricCenter() const {
        T center_x = 0;
        T center_y = 0;
        for (size_t i = 0; i < size; ++i) {
            center_x += points[i].x;
            center_y += points[i].y;
        }
        return Point<T>(center_x / size, center_y / size);
    }

    virtual operator double() const {
        return area();
    }

    virtual double area() const {
        T area_val = 0;
        for (size_t i = 0; i < size; ++i) {
            size_t j = (i + 1) % size;
            area_val += points[i].x * points[j].y - points[j].x * points[i].y;
        }
        return std::abs(static_cast<double>(area_val)) / 2.0;
    }

    virtual void print(std::ostream& os) const = 0;
    virtual void read(std::istream& is) = 0;
    virtual bool operator==(const Figure<T>& other) const = 0;
    virtual std::unique_ptr<Figure<T>> clone() const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Figure<T>& figure) {
        figure.print(os);
        return os;
    }
    
    friend std::istream& operator>>(std::istream& is, Figure<T>& figure) {
        figure.read(is);
        return is;
    }
};

#endif