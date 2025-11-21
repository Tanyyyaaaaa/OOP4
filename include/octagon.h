#pragma once
#include "figure.h"

template<typename T>
class Octagon : public Figure<T> {
public:
    Octagon() : Figure<T>(8) {}
    
    Octagon(const Point<T>& p1, const Point<T>& p2, const Point<T>& p3, const Point<T>& p4,
            const Point<T>& p5, const Point<T>& p6, const Point<T>& p7, const Point<T>& p8) : Figure<T>(8) {
        this->points[0] = p1;
        this->points[1] = p2;
        this->points[2] = p3;
        this->points[3] = p4;
        this->points[4] = p5;
        this->points[5] = p6;
        this->points[6] = p7;
        this->points[7] = p8;
    }

    Octagon(const Octagon& other) : Figure<T>(other) {}  
    
    Octagon& operator=(const Octagon& other) {
        Figure<T>::operator=(other);
        return *this;
    }

    void print(std::ostream& os) const override {
        os << "Octagon: ";
        for (size_t i = 0; i < this->size; ++i) {
            os << this->points[i];
            if (i < this->size - 1) os << " ";
        }
        os << " | Center: " << this->geometricCenter() << " | Area: " << this->area();
    }

    void read(std::istream& is) override {
        std::cout << "Enter 8 points for octagon (x y for each point):\n";
        for (size_t i = 0; i < this->size; ++i) {
            is >> this->points[i].x >> this->points[i].y;
        }
    }

    bool operator==(const Octagon& other) const {
        for (size_t i = 0; i < this->size; ++i) {
            if (!(this->points[i] == other.points[i])) {
                return false;
            }
        }
        return true;
    }

    bool operator==(const Figure<T>& other) const override {
        const Octagon<T>* octagon = dynamic_cast<const Octagon<T>*>(&other);
        return octagon && *this == *octagon;
    }

    std::unique_ptr<Figure<T>> clone() const override {
        return std::make_unique<Octagon<T>>(*this);
    }
};