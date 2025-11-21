#pragma once
#include "figure.h"

template<typename T>
class Triangle : public Figure<T> {
public:
    Triangle() : Figure<T>(3) {}
    
    // Равнобедренный треугольник, вписанный в круг
    Triangle(const Point<T>& p1, const Point<T>& p2, const Point<T>& p3) : Figure<T>(3) {
        this->points[0] = p1;
        this->points[1] = p2;
        this->points[2] = p3;
    }

    Triangle(const Triangle& other) : Figure<T>(other) {}  
    
    Triangle& operator=(const Triangle& other) {
        Figure<T>::operator=(other);
        return *this;
    }

    void print(std::ostream& os) const override {
        os << "Triangle: ";
        for (size_t i = 0; i < this->size; ++i) {
            os << this->points[i];
            if (i < this->size - 1) os << " ";
        }
        os << " | Center: " << this->geometricCenter() << " | Area: " << this->area();
    }

    void read(std::istream& is) override {
        std::cout << "Enter 3 points for triangle (x y for each point):\n";
        for (size_t i = 0; i < this->size; ++i) {
            is >> this->points[i].x >> this->points[i].y;
        }
    }

    bool operator==(const Triangle& other) const {
        for (size_t i = 0; i < this->size; ++i) {
            if (!(this->points[i] == other.points[i])) {
                return false;
            }
        }
        return true;
    }

    bool operator==(const Figure<T>& other) const override {
        const Triangle<T>* triangle = dynamic_cast<const Triangle<T>*>(&other);
        return triangle && *this == *triangle;
    }

    std::unique_ptr<Figure<T>> clone() const override {
        return std::make_unique<Triangle<T>>(*this);
    }
};