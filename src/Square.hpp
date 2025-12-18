#pragma once

#include "Figure.hpp"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

template<Scalar T>
class Square : public Figure<T> {
public:
    Square() {
        for (int i = 0; i < 4; ++i)
            this->_verts.push_back(std::make_unique<Point<T>>(T{}, T{}));
    }

    Square(T cx, T cy, T r) { build(cx, cy, r); }

    Square(const Square& s) : Figure<T>(s) {}
    Square(Square&& s) noexcept : Figure<T>(std::move(s)) {}

    Square& operator=(const Square& s) {
        Figure<T>::operator=(s);
        return *this;
    }

    Square& operator=(Square&& s) noexcept {
        Figure<T>::operator=(std::move(s));
        return *this;
    }

    void build(T cx, T cy, T r) {
        this->_verts.clear();
        for (int i = 0; i < 4; ++i) {
            double ang = M_PI / 4 + i * M_PI / 2;
            T px = static_cast<T>(cx + r * std::cos(ang));
            T py = static_cast<T>(cy + r * std::sin(ang));
            this->_verts.push_back(std::make_unique<Point<T>>(px, py));
        }
    }

    Point<double> center() const override {
        double sx = 0, sy = 0;
        for (const auto& v : this->_verts) {
            sx += static_cast<double>(v->x());
            sy += static_cast<double>(v->y());
        }
        return Point<double>(sx / 4, sy / 4);
    }

    double area() const override {
        if (this->_verts.size() < 2) return 0;
        double side = this->_verts[0]->dist(*this->_verts[1]);
        return side * side;
    }

    void print(std::ostream& os) const override {
        os << "Kvadrate:" << std::endl;
        this->printVerts(os);
        os << "Centr: " << center() << std::endl;
        os << "ploshadb: " << area() << std::endl;
    }

    void read(std::istream& is) override {
        T cx, cy, r;
        is >> cx >> cy >> r;
        build(cx, cy, r);
    }

    std::unique_ptr<Figure<T>> clone() const override {
        return std::make_unique<Square<T>>(*this);
    }
};
