#pragma once
#include <iostream>
#include <type_traits>

template<typename T>
concept Scalar = std::is_scalar_v<T>;

template<Scalar T>
class Point {
public:
    T x{}, y{};

    Point() = default;
    Point(T x, T y) : x(x), y(y) {}
    
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
    
    bool operator!=(const Point& other) const {
        return !(*this == other);
    }
};

template<Scalar T>
std::istream& operator>>(std::istream& istream, Point<T>& point) {
    return istream >> point.x >> point.y;
}

template<Scalar T>
std::ostream& operator<<(std::ostream& ostream, const Point<T>& point) {
    return ostream << "(" << point.x << ", " << point.y << ")";
}