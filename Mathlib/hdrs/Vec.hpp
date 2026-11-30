#pragma once

#include <cstddef>

#include "build/_deps/lab3_2ndsem-src/headers/fixed_array.hpp"

template <typename T, std::size_t Rows, std::size_t Columns>
class Matrix;

template <typename T, std::size_t N>
class Vec
{
private:
    fixed_array<T, N> _array{};

public:
    Vec() = default;
    Vec(const Vec &other);
    Vec(const std::initializer_list<T> &list);

    Vec& operator=(const Vec &other);
    Vec& operator+=(const Vec &other);
    Vec& operator-=(const Vec &other);
    Vec operator+(const Vec &other);
    Vec operator-(const Vec &other);
    T operator*=(const Vec &other); // dot product
    Vec& operator*=(const T &num);
    Vec operator*(const T &num);
    T operator*(const Vec &other) const;
    T& operator[](int i);
    const T& operator[](int i) const;
    Vec operator^(const Vec &other) const; // cross product

    T Dot(const Vec<T, N> &other) const;
    Vec<T, N> Cross(const Vec<T, N> &other) const;
    void Normalize();
    T GetNorm() const;

};

#include "Matrix.hpp"
#include "Vec.tpp"