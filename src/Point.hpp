#pragma once

#include <iostream>
#include <concepts>
#include <cmath>

template<typename T>
concept Scalar = std::is_arithmetic_v<T>;

template<Scalar T>
class Point {
private:
    T _x;
    T _y;

public:
    Point() : _x(T{}), _y(T{}) {}
    Point(T x, T y) : _x(x), _y(y) {}
    Point(const Point& p) : _x(p._x), _y(p._y) {}
    Point(Point&& p) noexcept : _x(std::move(p._x)), _y(std::move(p._y)) {}

    Point& operator=(const Point& p) {
        if (this != &p) {
            _x = p._x;
            _y = p._y;
        }
        return *this;
    }

    Point& operator=(Point&& p) noexcept {
        if (this != &p) {
            _x = std::move(p._x);
            _y = std::move(p._y);
        }
        return *this;
    }

    T x() const { return _x; }
    T y() const { return _y; }

    double dist(const Point& p) const {
        double dx = static_cast<double>(_x - p._x);
        double dy = static_cast<double>(_y - p._y);
        return std::sqrt(dx * dx + dy * dy);
    }

    bool operator==(const Point& p) const {
        return _x == p._x && _y == p._y;
    }

    bool operator!=(const Point& p) const {
        return !(*this == p);
    }

    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p._x << ", " << p._y << ")";
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Point& p) {
        is >> p._x >> p._y;
        return is;
    }
};
