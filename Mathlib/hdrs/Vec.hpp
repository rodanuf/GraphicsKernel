#pragma once

#include <cstddef>

#include <dynamic_array.hpp>
#include <fixed_array.hpp>

template <typename T, std::size_t Rows, std::size_t Columns>
class Matrix;

template <typename T, std::size_t N = std::dynamic_extent>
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

template <typename T>
class Vec<T, std::dynamic_extent>
{
private:
    static_assert(!std::same_as<T, bool>,
                  "Vec<bool> is not supported");

    dynamic_array<T> _array;

public:
    Vec() = default;
    explicit Vec(std::size_t size);
    Vec(std::size_t size, const T &value);
    Vec(const std::initializer_list<T> &list);

    Vec &operator+=(const Vec &other);
    Vec &operator-=(const Vec &other);
    Vec operator+(const Vec &other) const;
    Vec operator-(const Vec &other) const;
    Vec &operator*=(const T &num);
    Vec operator*(const T &num) const;
    T operator*(const Vec &other) const;
    T &operator[](std::size_t i);
    const T &operator[](std::size_t i) const;
    Vec operator^(const Vec &other) const;

    T Dot(const Vec &other) const;
    Vec Cross(const Vec &other) const;
    void Normalize() requires(std::floating_point<T>);
    T GetNorm() const requires(std::floating_point<T>);

    [[nodiscard]]
    std::size_t GetSize() const noexcept;
    [[nodiscard]]
    T *GetData() noexcept;
    [[nodiscard]]
    const T *GetData() const noexcept;
    [[nodiscard]]
    std::span<T> GetSpan() noexcept;
    [[nodiscard]]
    std::span<const T> GetSpan() const noexcept;

private:
    bool CheckSize(const Vec &other) const;
};

#include "Matrix.hpp"
#include "Vec.tpp"
#include "DynamicVec.tpp"