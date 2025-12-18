#pragma once

#include "Figure.hpp"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

template<Scalar T>
class Rectangle : public Figure<T> {
public:
    Rectangle() {
        for (int i = 0; i < 4; ++i)
            this->_verts.push_back(std::make_unique<Point<T>>(T{}, T{}));
    }

    Rectangle(T cx, T cy, T r, double ratio = 2.0) { build(cx, cy, r, ratio); }

    Rectangle(const Rectangle& rec) : Figure<T>(rec) {}
    Rectangle(Rectangle&& rec) noexcept : Figure<T>(std::move(rec)) {}

    Rectangle& operator=(const Rectangle& rec) {
        Figure<T>::operator=(rec);
        return *this;
    }

    Rectangle& operator=(Rectangle&& rec) noexcept {
        Figure<T>::operator=(std::move(rec));
        return *this;
    }

    void build(T cx, T cy, T r, double ratio = 2.0) {
        this->_verts.clear();
        double rad = static_cast<double>(r);
        double h = 2 * rad / std::sqrt(ratio * ratio + 1);
        double w = ratio * h;
        double hw = w / 2;
        double hh = h / 2;
        double ccx = static_cast<double>(cx);
        double ccy = static_cast<double>(cy);

        this->_verts.push_back(std::make_unique<Point<T>>(
            static_cast<T>(ccx + hw), static_cast<T>(ccy + hh)));
        this->_verts.push_back(std::make_unique<Point<T>>(
            static_cast<T>(ccx - hw), static_cast<T>(ccy + hh)));
        this->_verts.push_back(std::make_unique<Point<T>>(
            static_cast<T>(ccx - hw), static_cast<T>(ccy - hh)));
        this->_verts.push_back(std::make_unique<Point<T>>(
            static_cast<T>(ccx + hw), static_cast<T>(ccy - hh)));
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
        if (this->_verts.size() < 3) return 0;
        double w = this->_verts[0]->dist(*this->_verts[1]);
        double h = this->_verts[1]->dist(*this->_verts[2]);
        return w * h;
    }

    void print(std::ostream& os) const override {
        os << "Pryamougoli:" << std::endl;
        this->printVerts(os);
        os << "Centr: " << center() << std::endl;
        os << "ploshadb: " << area() << std::endl;
    }

    void read(std::istream& is) override {
        T cx, cy, r;
        double ratio;
        is >> cx >> cy >> r >> ratio;
        build(cx, cy, r, ratio);
    }

    std::unique_ptr<Figure<T>> clone() const override {
        return std::make_unique<Rectangle<T>>(*this);
    }
};
