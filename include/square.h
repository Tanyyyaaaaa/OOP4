#pragma once
#include "figure.h"

template<typename T>
class Square : public Figure<T> {
public:
    Square() : Figure<T>(4) {}
    
    Square(const Point<T>& p1, const Point<T>& p2, const Point<T>& p3, const Point<T>& p4) : Figure<T>(4) {
        this->points[0] = p1;
        this->points[1] = p2;
        this->points[2] = p3;
        this->points[3] = p4;
    }

    Square(const Square& other) : Figure<T>(other) {}  
    
    Square& operator=(const Square& other) {
        Figure<T>::operator=(other);
        return *this;
    }

    void print(std::ostream& os) const override {
        os << "Square: ";
        for (size_t i = 0; i < this->size; ++i) {
            os << this->points[i];
            if (i < this->size - 1) os << " ";
        }
        os << " | Center: " << this->geometricCenter() << " | Area: " << this->area();
    }

    void read(std::istream& is) override {
        std::cout << "Enter 4 points for square (x y for each point):\n";
        for (size_t i = 0; i < this->size; ++i) {
            is >> this->points[i].x >> this->points[i].y;
        }
    }

    bool operator==(const Square& other) const {
        for (size_t i = 0; i < this->size; ++i) {
            if (!(this->points[i] == other.points[i])) {
                return false;
            }
        }
        return true;
    }

    bool operator==(const Figure<T>& other) const override {
        const Square<T>* square = dynamic_cast<const Square<T>*>(&other);
        return square && *this == *square;
    }

    std::unique_ptr<Figure<T>> clone() const override {
        return std::make_unique<Square<T>>(*this);
    }
};