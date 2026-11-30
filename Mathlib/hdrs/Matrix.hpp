#pragma once

#include "build/_deps/lab3_2ndsem-src/headers/fixed_array.hpp"
#include "build/_deps/lab3_2ndsem-src/headers/array_sequence.hpp"

#include <cmath>
#include <stdexcept>

template <typename T, std::size_t N>
class Vec;

template <typename T, std::size_t Rows = 4, std::size_t Columns = 4>
class Matrix 
{
private:
    fixed_array<T, Rows * Columns> _array{};

public:
    Matrix() = default;
    explicit Matrix(const fixed_array<T, Rows * Columns> &array);
    Matrix(const Matrix<T, Rows, Columns> &other);

    void AddElement(int index, const T &num); // rewrite without void
    void SwapRows(int rowOne, int rowTwo);
    void SwapColumns(int colOne, int colTwo);
    void SetElement(int i, int j, const T &num);
    void Transpose() requires (Rows == Columns && Rows > 0);

    bool IsSquare();
    bool IsSingular();
    bool IsIdentity();

    int GetSize() const;
    int GetNumRows() const;
    int GetNumCol() const;
    
    T CalculateDet() const requires (Columns == Rows && Rows > 0);
    T GetElement(int i, int j) const;
    T GetIndexEl(int index) const;

    const T& operator[](int index) const;
    T& operator[](int index);
    
    Matrix& operator=(const Matrix &other);
    Matrix& operator+=(const Matrix &other);
    Matrix operator*(const T &value) const;
    Vec<T, Rows> operator*(const Vec<T, Columns> &other) const;
    template <std::size_t OtherColumns>
    Matrix<T, Rows, OtherColumns> operator*(const Matrix<T, Columns, OtherColumns> &other) const;
    Matrix operator+(const Matrix &other) const;



    Matrix Add(const Matrix &other) const;
    Matrix Multiply(const Matrix &other) const;
    Matrix Multiply(const T &value) const;
    Matrix GetInverse() const requires (Rows == Columns && Rows > 0);
    Matrix GetTranspose() const;
    static Matrix GetIdentity();
    static Matrix GetScaling(const Vec<T, 3> &scale) requires(Rows == 4 && Columns == 4);
    static Matrix GetRotation(const T &angle, const Vec<T, 3> &axis) requires(Rows == 4 && Columns == 4);
    static Matrix GetTranslation(const Vec<T, 3> &vector) requires(Rows == 4 && Columns == 4);

private:
    int LUDecompose(Matrix &A, array_sequence<int> &P);
    Matrix InverseLU(const Matrix &A, const array_sequence<int> &P);
};

#include "Vec.hpp"
#include "Matrix.tpp"