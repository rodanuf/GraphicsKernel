#pragma once

#include <cstddef>

#include <fixed_array.hpp>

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
    Vec operator+(const Vec &other) const;
    Vec operator-(const Vec &other) const;
    Vec& operator*=(const T &num);
    Vec operator*(const T &num) const;
    T operator*(const Vec &other) const;
    T& operator[](int i);
    const T& operator[](int i) const;
    Vec operator^(const Vec &other) const requires (N == 3); // cross product

    T Dot(const Vec<T, N> &other) const;
    Vec<T, N> Cross(const Vec<T, N> &other) const;
    void Normalize() requires (std::floating_point<T>);
    T GetNorm() const requires (std::floating_point<T>);

};

#include "Matrix.hpp"
#include "Vec.tpp"