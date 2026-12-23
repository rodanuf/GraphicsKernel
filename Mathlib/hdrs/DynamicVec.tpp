#include "Vec.hpp"
#include <stdexcept>


template <typename T>
Vec<T, std::dynamic_extent>::Vec(std::size_t size) : _array(size) {}

template <typename T>
Vec<T, std::dynamic_extent>::Vec(std::size_t size, const T& value) : _array(size)
{
    for (auto& item : _array) item = value;
}

template <typename T>
Vec<T, std::dynamic_extent>::Vec(const std::initializer_list<T>& list) : _array(list) {}

template <typename T>
Vec<T, std::dynamic_extent> &
Vec<T, std::dynamic_extent>::operator+=(const Vec &other)
{
    if (!CheckSize(other)) throw std::logic_error("Lengths are different");

    for (std::size_t i = 0; i < _array.get_length(); ++i)
    {
        _array[i] += other._array[i];
    }

    return *this;
}

template <typename T>
Vec<T, std::dynamic_extent> &
Vec<T, std::dynamic_extent>::operator-=(const Vec &other)
{
    if (!CheckSize(other)) throw std::logic_error("Lengths are different");

    for (std::size_t i = 0; i < _array.get_length(); ++i)
    {
        _array[i] -= other._array[i];
    }

    return *this;
}

template <typename T>
Vec<T, std::dynamic_extent>
Vec<T, std::dynamic_extent>::operator+(const Vec &other) const
{
    Vec result(*this);

    result += other;

    return result;
}

template <typename T>
Vec<T, std::dynamic_extent>
Vec<T, std::dynamic_extent>::operator-(const Vec &other) const
{
    Vec result(*this);

    result -= other;

    return result;
}

template <typename T>
Vec<T, std::dynamic_extent> &
Vec<T, std::dynamic_extent>::operator*=(const T &num)
{
    for (auto &value : _array)
    {
        value *= num;
    }

    return *this;
}

template <typename T>
Vec<T, std::dynamic_extent>
Vec<T, std::dynamic_extent>::operator*(const T &num) const
{
    Vec result(*this);

    result *= num;

    return result;
}

template <typename T>
T Vec<T, std::dynamic_extent>::operator*(const Vec &other) const
{
    if(!CheckSize(other))
    {
        throw std::logic_error("Lengths are different");
    }

    T result = 0;
    for (int i = 0; i < _array.get_length(); i++)
    {
        result += _array[i] * other._array[i];
    }

    return result;
}

template <typename T>
T& Vec<T, std::dynamic_extent>::operator[](std::size_t i)
{
    return _array[i];
}

template <typename T>
const T& Vec<T, std::dynamic_extent>::operator[](std::size_t i) const
{
    return _array[i];
}

template <typename T>
Vec<T, std::dynamic_extent>
Vec<T, std::dynamic_extent>::operator^(const Vec &other) const
{
    return Cross(other);
}

template <typename T>
T Vec<T, std::dynamic_extent>::Dot(const Vec &other) const
{
    T result;
    result = (*this) * other;
    return result;
}

template <typename T>
Vec<T, std::dynamic_extent>
Vec<T, std::dynamic_extent>::Cross(const Vec &other) const
{
    if (_array.get_length() != 3 ||
        other._array.get_length() != 3)
    {
        throw std::invalid_argument(
            "Cross product requires 3D vectors");
    }

    return Vec{
        _array[1] * other._array[2] -
            _array[2] * other._array[1],

        _array[2] * other._array[0] -
            _array[0] * other._array[2],

        _array[0] * other._array[1] -
            _array[1] * other._array[0]};
}

template <typename T>
void Vec<T, std::dynamic_extent>::Normalize()
    requires(std::floating_point<T>)
{
    T magnitude = GetNorm();

    if (magnitude != 0)
    {
        for (int i = 0; i < _array.get_length(); i++)
        {
            _array[i] /= magnitude;
        }
    }
}

template <typename T>
T Vec<T, std::dynamic_extent>::GetNorm() const
    requires(std::floating_point<T>)
{
    return std::sqrt(Dot(*this));
}

template <typename T>
std::size_t Vec<T, std::dynamic_extent>::GetSize() const noexcept
{
    return _array.get_length();
}

template <typename T>
T *Vec<T, std::dynamic_extent>::GetData() noexcept
{
    return GetSize() ? &_array[0] : nullptr;
}

template <typename T>
const T *Vec<T, std::dynamic_extent>::GetData() const noexcept
{
    return GetSize() ? &_array[0] : nullptr;
}

template <typename T>
std::span<T>
Vec<T, std::dynamic_extent>::GetSpan() noexcept
{
    return std::span<T>(GetData(), GetSize());
}

template <typename T>
std::span<const T>
Vec<T, std::dynamic_extent>::GetSpan() const noexcept
{
    return std::span<const T>(GetData(), GetSize());
}

template <typename T>
bool Vec<T, std::dynamic_extent>::CheckSize(const Vec &other) const
{
    if (_array.get_length() != other._array.get_length())
    {
        return false;
    }

    return true;
}
