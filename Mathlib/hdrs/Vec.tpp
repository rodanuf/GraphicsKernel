#include "Vec.hpp"

template <typename T, std::size_t N>
Vec<T, N>::Vec(const Vec &other) : _array(other._array), length(other.length) {}

template <typename T, std::size_t N>
Vec<T, N>::Vec(const std::initializer_list<T> &list)
{
    if (N != list.size())
    {
        throw std::logic_error("List length != vector length");
    }

    int i = 0;
    for (const auto &value : list)
    {
        _array[i++] = value;
    }
}

template <typename T, std::size_t N>
Vec<T, N>& Vec<T, N>::operator=(const Vec &other)
{
    for (int i = 0; i < N; i++)
    {
        _array[i] = other._array[i];
    }

    return *this;
}


template <typename T, std::size_t N>
Vec<T, N>& Vec<T, N>::operator+=(const Vec &other)
{
    for (int i = 0; i < N; i++)
    {
        _array[i] += other._array[i];
    }

    return *this;
}

template <typename T, std::size_t N>
Vec<T, N>& Vec<T, N>::operator-=(const Vec &other)
{
    for (int i = 0; i < N; i++)
    {
        _array[i] -= other._array[i];
    }
}


template <typename T, std::size_t N>
Vec<T, N> Vec<T, N>::operator+(const Vec &other)
{
    Vec<T, N> result;
    for (int i = 0; i < N; i++)
    {
        result._array[i] = (*this)._array[i] + other._array[i];
    }

    return result;
}

template <typename T, std::size_t N>
Vec<T, N> Vec<T, N>::operator-(const Vec &other)
{
    Vec<T, N> result;
    for (int i = 0; i < N; i++)
    {
        result._array[i] = (*this)._array[i] - other._array[i];
    }

    return result;
}


template <typename T, std::size_t N>
T Vec<T, N>::operator*=(const Vec &other)
{
    T result = 0;
    for (int i = 0; i < N; i++)
    {
        result += _array[i] * other._array[i];
    }

    return result;
}


template <typename T, std::size_t N>
Vec<T, N>& Vec<T, N>::operator*=(const T &num)
{
    for (int i = 0; i < N; i++)
    {
        _array[i] *= num;
    }

    return *this;
}


template <typename T, std::size_t N>
Vec<T, N> Vec<T, N>::operator*(const T &num)
{
    Vec<T, N> result;
    for (int i = 0; i < N; i++)
    {
        result._array[i] = _array[i] * num;
    }

    return result;
}


template <typename T, std::size_t N>
T Vec<T, N>::operator*(const Vec &other) const
{
    T result = 0;
    for (int i = 0; i < N; i++)
    {
        result += _array[i] * other._array[i];
    }

    return result;
}


template <typename T, std::size_t N>
T& Vec<T, N>::operator[](int i)
{
    return _array[i];
}

template <typename T, std::size_t N>
const T& Vec<T, N>::operator[](int i) const
{
    return _array[i];
}

template <typename T, std::size_t N>
const T& Vec<T, N>::operator[](int i) const
{
    return _array[i];
}

template <typename T, std::size_t N>
Vec<T, N> Vec<T, N>::operator^(const Vec &other) const
{
    static_assert(N == 3, "Cross product is only defined for 3D vectors.");

    Vec<T, N> result;
    result._array[0] = _array[1] * other._array[2] - _array[2] * other._array[1];
    result._array[1] = _array[2] * other._array[0] - _array[0] * other._array[2];
    result._array[2] = _array[0] * other._array[1] - _array[1] * other._array[0];

    return result;
}


template <typename T, std::size_t N>
T Vec<T, N>::Dot(const Vec<T, N> &other) const
{
    T result;
    result = (*this) * other;
    return result;
}


template <typename T, std::size_t N>
Vec<T, N> Vec<T, N>::Cross(const Vec<T, N> &other) const
{
    Vec<T, N> result;
    result = (*this) ^ other;
    return result;
}

template <typename T, std::size_t N>
void Vec<T, N>::Normalize()
{
    T magnitude = GetNorm();

    if (magnitude != 0)
    {
        for (int i = 0; i < N; i++)
        {
            _array[i] /= magnitude;
        }
    }
}

template <typename T, std::size_t N>
T Vec<T, N>::GetNorm() const
{
    T magnitude = 0;
    for (int i = 0; i < N; i++)
    {
        magnitude += _array[i] * _array[i];
    }
    return std::sqrt(magnitude);
}
