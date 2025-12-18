#pragma once

#include "Figure.hpp"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

template<Scalar T>
class Triangle : public Figure<T> {
public:
    Triangle() {
        for (int i = 0; i < 3; ++i)
            this->_verts.push_back(std::make_unique<Point<T>>(T{}, T{}));
    }

    Triangle(T cx, T cy, T r) { build(cx, cy, r); }

    Triangle(const Triangle& t) : Figure<T>(t) {}
    Triangle(Triangle&& t) noexcept : Figure<T>(std::move(t)) {}

    Triangle& operator=(const Triangle& t) {
        Figure<T>::operator=(t);
        return *this;
    }

    Triangle& operator=(Triangle&& t) noexcept {
        Figure<T>::operator=(std::move(t));
        return *this;
    }

    void build(T cx, T cy, T r) {
        this->_verts.clear();
        for (int i = 0; i < 3; ++i) {
            double ang = M_PI / 2 + i * 2 * M_PI / 3;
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
        return Point<double>(sx / 3, sy / 3);
    }

    double area() const override {
        if (this->_verts.size() < 3) return 0;
        double x1 = static_cast<double>(this->_verts[0]->x());
        double y1 = static_cast<double>(this->_verts[0]->y());
        double x2 = static_cast<double>(this->_verts[1]->x());
        double y2 = static_cast<double>(this->_verts[1]->y());
        double x3 = static_cast<double>(this->_verts[2]->x());
        double y3 = static_cast<double>(this->_verts[2]->y());
        return std::abs((x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2)) / 2.0);
    }

    void print(std::ostream& os) const override {
        os << "Triugogi:" << std::endl;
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
        return std::make_unique<Triangle<T>>(*this);
    }
};
