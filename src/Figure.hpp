#pragma once

#include <iostream>
#include <memory>
#include <vector>
#include "Point.hpp"

template<Scalar T>
class Figure {
protected:
    std::vector<std::unique_ptr<Point<T>>> _verts;

public:
    Figure() = default;

    Figure(const Figure& f) {
        for (const auto& v : f._verts) {
            _verts.push_back(std::make_unique<Point<T>>(*v));
        }
    }

    Figure(Figure&& f) noexcept : _verts(std::move(f._verts)) {}

    Figure& operator=(const Figure& f) {
        if (this != &f) {
            _verts.clear();
            for (const auto& v : f._verts) {
                _verts.push_back(std::make_unique<Point<T>>(*v));
            }
        }
        return *this;
    }

    Figure& operator=(Figure&& f) noexcept {
        if (this != &f) {
            _verts = std::move(f._verts);
        }
        return *this;
    }

    virtual ~Figure() = default;

    virtual Point<double> center() const = 0;
    virtual double area() const = 0;
    virtual void print(std::ostream& os) const = 0;
    virtual void read(std::istream& is) = 0;
    virtual std::unique_ptr<Figure<T>> clone() const = 0;

    size_t vertCount() const { return _verts.size(); }

    const Point<T>& vert(size_t i) const { return *_verts.at(i); }

    void printVerts(std::ostream& os) const {
        os << "Vertices: ";
        for (size_t i = 0; i < _verts.size(); ++i) {
            os << *_verts[i];
            if (i < _verts.size() - 1) os << ", ";
        }
        os << std::endl;
    }

    explicit operator double() const { return area(); }

    bool operator==(const Figure& f) const {
        return std::abs(area() - f.area()) < 1e-9;
    }

    bool operator!=(const Figure& f) const {
        return !(*this == f);
    }

    friend std::ostream& operator<<(std::ostream& os, const Figure& f) {
        f.print(os);
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Figure& f) {
        f.read(is);
        return is;
    }
};
