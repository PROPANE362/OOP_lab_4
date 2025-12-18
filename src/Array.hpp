#pragma once

#include <memory>
#include <stdexcept>
#include <algorithm>

template<typename T>
class Array {
private:
    std::shared_ptr<T[]> _data;
    size_t _sz;
    size_t _cap;

    void grow(size_t newCap) {
        std::shared_ptr<T[]> tmp(new T[newCap]);
        for (size_t i = 0; i < _sz; ++i)
            tmp[i] = std::move(_data[i]);
        _data = tmp;
        _cap = newCap;
    }

public:
    Array() : _data(nullptr), _sz(0), _cap(0) {}

    explicit Array(size_t cap) : _data(new T[cap]), _sz(0), _cap(cap) {}

    Array(const Array& a) : _data(new T[a._cap]), _sz(a._sz), _cap(a._cap) {
        for (size_t i = 0; i < _sz; ++i)
            _data[i] = a._data[i];
    }

    Array(Array&& a) noexcept : _data(std::move(a._data)), _sz(a._sz), _cap(a._cap) {
        a._sz = 0;
        a._cap = 0;
    }

    Array& operator=(const Array& a) {
        if (this != &a) {
            _data.reset(new T[a._cap]);
            _sz = a._sz;
            _cap = a._cap;
            for (size_t i = 0; i < _sz; ++i)
                _data[i] = a._data[i];
        }
        return *this;
    }

    Array& operator=(Array&& a) noexcept {
        if (this != &a) {
            _data = std::move(a._data);
            _sz = a._sz;
            _cap = a._cap;
            a._sz = 0;
            a._cap = 0;
        }
        return *this;
    }

    ~Array() = default;

    void add(const T& val) {
        if (_sz >= _cap)
            grow(_cap == 0 ? 1 : _cap * 2);
        _data[_sz++] = val;
    }

    void add(T&& val) {
        if (_sz >= _cap)
            grow(_cap == 0 ? 1 : _cap * 2);
        _data[_sz++] = std::move(val);
    }

    void del(size_t idx) {
        if (idx >= _sz)
            throw std::out_of_range("Index nahoditsya v dagestane");
        for (size_t i = idx; i < _sz - 1; ++i)
            _data[i] = std::move(_data[i + 1]);
        --_sz;
    }

    T& operator[](size_t idx) {
        if (idx >= _sz)
            throw std::out_of_range("Index nahoditsya v dagestane");
        return _data[idx];
    }

    const T& operator[](size_t idx) const {
        if (idx >= _sz)
            throw std::out_of_range("Index nahoditsya v dagestane");
        return _data[idx];
    }

    size_t size() const { return _sz; }
    size_t capacity() const { return _cap; }
    bool empty() const { return _sz == 0; }
    void clear() { _sz = 0; }

    T* begin() { return _data.get(); }
    T* end() { return _data.get() + _sz; }
    const T* begin() const { return _data.get(); }
    const T* end() const { return _data.get() + _sz; }
};
