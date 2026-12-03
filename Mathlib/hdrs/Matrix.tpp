#include "../hdrs/Matrix.hpp"

template <typename T, std::size_t Rows, std::size_t Columns>
Matrix<T, Rows, Columns>::Matrix(const fixed_array<T, Rows * Columns> &array) : 
_array(array)
{
    if (array.get_length() != Rows*Columns)
    {
        throw std::length_error("Array length bigger than count of matrix elements");
    }
}

template <typename T, std::size_t Rows, std::size_t Columns>
Matrix<T, Rows, Columns>::Matrix(const Matrix<T, Rows, Columns> &other) :
_array(other._array)
{
    for (int i = 0; i < other.GetSize(); i++)
    {
        _array[i] = other[i];
    }
}

template <typename T, std::size_t Rows, std::size_t Columns>
void Matrix<T, Rows, Columns>::AddElement(int index, const T &num)
{
    _array[index] += num;
}

template <typename T, std::size_t Rows, std::size_t Columns>
void Matrix<T, Rows, Columns>::SwapRows(int rowOne, int rowTwo)
{
    T elem;
    for (int k = 0; k < Columns; k++)
    {
        elem = _array[k* Rows + rowTwo];
        _array[k* Rows + rowTwo] = _array[k* Rows + rowOne];
        _array[k* Rows + rowOne] = elem;
    }
}

template <typename T, std::size_t Rows, std::size_t Columns>
void Matrix<T, Rows, Columns>::SwapColumns(int colOne, int colTwo)
{
    T elem;
    for (int k = 0; k < Rows; k++)
    {
        elem = _array[k + colTwo * Rows];
        _array[k + colTwo * Rows] = _array[k + colOne * Rows];
        _array[k + colOne * Rows] = elem;
    }
}

template <typename T, std::size_t Rows, std::size_t Columns>
void Matrix<T, Rows, Columns>::SetElement(int i, int j, const T &num)
{
    i -= 1;
    j -= 1;
    _array[i + j*Rows] = num;
}

template <typename T, std::size_t Rows, std::size_t Columns>
void Matrix<T, Rows, Columns>::Transpose()
requires (Rows == Columns && Rows > 0)
{
    if (Rows == Columns)
    {
        T a;
        size_t lshift = Rows - 1;
        size_t rshift = Rows + 1;
        for(int i = 0; i <= _array.get_length() - 2; i++)
        {
            if (i % rshift == 0)
            {
                continue;
            }
            if (i < (i / Rows)*rshift)
            {
                continue;
            }
            a = _array[i + (i % rshift)*lshift];
            _array[i + (i % rshift)*lshift] = _array[i];
            _array[i] = a;
        }
    }
}

template <typename T, std::size_t Rows, std::size_t Columns>
bool Matrix<T, Rows, Columns>::IsSquare()
{
    return Rows == Columns && Rows > 0;
}

template <typename T, std::size_t Rows, std::size_t Columns>
bool Matrix<T, Rows, Columns>::IsSingular()
{
    if (std::abs(CalculateDet()) < 1e-9)
    {
        return 1;
    }

    return 0;
}

template <typename T, std::size_t Rows, std::size_t Columns>
bool Matrix<T, Rows, Columns>::IsIdentity()
{
    if (IsSquare())
    {
        for (int i = 0; i < Rows * Columns; i++)
        {
            if (i % (Rows + 1) == 0 && (*this)[i] != 1)
            {
                return 0;
            }

            if (i % (Rows + 1) != 0 && (*this)[i] != 0)
            {
                return 0;
            }
        }

        return 1;
    }

    return 0;
}

template <typename T, std::size_t Rows, std::size_t Columns>
int Matrix<T, Rows, Columns>::GetSize() const
{
    return _array.get_length();
}

template <typename T, std::size_t Rows, std::size_t Columns>
int Matrix<T, Rows, Columns>::GetNumRows() const
{
    return Rows;
}

template <typename T, std::size_t Rows, std::size_t Columns>
int Matrix<T, Rows, Columns>::GetNumCol() const
{
    return Columns;
}

template <typename T, std::size_t Rows, std::size_t Columns>
T Matrix<T, Rows, Columns>::CalculateDet() const
requires (Columns == Rows && Rows > 0)
{
    Matrix<T, Rows, Columns> A = (*this);
    int s = 0;
    array_sequence<int> P;
    T det;

    s = LUDecompose(A, P);
    det = 1;
    for (int k = 0; k < Columns; k++)
    {
        det = det * A[k*Columns + k];
    }
    if (s % 2 != 0)
    {
        return -det;
    }
    return det;
}

template <typename T, std::size_t Rows, std::size_t Columns>
T Matrix<T, Rows, Columns>::GetElement(int i, int j) const
{
    i -= 1;
    j -= 1; 
    return _array[i + j*Rows];
}

template <typename T, std::size_t Rows, std::size_t Columns>
T Matrix<T, Rows, Columns>::GetIndexEl(int index) const
{
    return _array[index];
}

template <typename T, std::size_t Rows, std::size_t Columns>
const T& Matrix<T, Rows, Columns>::operator[](int index) const
{
    return _array[index];
}

template <typename T, std::size_t Rows, std::size_t Columns>
T& Matrix<T, Rows, Columns>::operator[](int index)
{
    return _array[index];
}

template <typename T, std::size_t Rows, std::size_t Columns>
Matrix<T, Rows, Columns>& Matrix<T, Rows, Columns>::operator=(const Matrix<T, Rows, Columns> &other)
{
    if (this != &other)
    {
        _array = other._array;
    }
    return *this;
}

template <typename T, std::size_t Rows, std::size_t Columns>
Matrix<T, Rows, Columns>& Matrix<T, Rows, Columns>::operator+=(const Matrix<T, Rows, Columns> &other)
{
    for (int i = 0; i < _array.get_length(); i++)
    {
        _array[i] += other._array[i];
    }

    return *this;
}

template <typename T, std::size_t Rows, std::size_t Columns>
Matrix<T, Rows, Columns> Matrix<T, Rows, Columns>::operator*(const T &value) const
{
    Matrix<T, Rows, Columns> result = *this;

    for (int i = 0; i < _array.get_length(); i++)
    {
        result[i] = (*this)[i] * value;
    }

    return  result;
} 

template <typename T, std::size_t Rows, std::size_t Columns>
Vec<T, Rows> Matrix<T, Rows, Columns>::operator*(const Vec<T, Columns> &other) const
{
    Vec<T, Rows> result;
    T a = 0;

    for (int i = 0; i < Rows; i++)
    {
        for (int j = 0; j < Columns; j++)
        {
            a += other[j] * this->GetElement(i + 1, j + 1);
        }
        
        result[i] = a;
        a = 0; 
    }

    return result;
}

template <typename T, std::size_t Rows, std::size_t Columns>
template <std::size_t OtherColumns> 
Matrix<T, Rows, OtherColumns> Matrix<T, Rows, Columns>::operator*(const Matrix<T, Columns, OtherColumns> &other) const
{
    Matrix<T, Rows, OtherColumns> result;
    int numRow = 1;
    T p = 0;

    for (int j = 1; j < OtherColumns + 1; j++)
    {
        for (int k = 1; k < Columns + 1; k++)
        {
           p += (*this).GetElement(numRow, k) * other.GetElement(k, j);
        }

        result[(j - 1)*Rows + numRow - 1] = p;
        p = 0;

        if (j == other.GetNumCol() && numRow < Rows)
        {
            j = 0;
            numRow++;
            continue;
        }
    }

    return result;
}

template <typename T, size_t Rows, size_t Columns>
Matrix<T, Rows, Columns> Matrix<T, Rows, Columns>::operator+(const Matrix &other) const
{
    Matrix<T, Rows, Columns> result;

    for (int i = 0; i < _array.get_length(); i++)
    {
        result[i] = _array[i] + other.GetIndexEl(i);
    }

    return result;
}

template <typename T, size_t Rows, size_t Columns>
Matrix<T, Rows, Columns> Matrix<T, Rows, Columns>::Add(const Matrix<T, Rows, Columns> &other) const
{
    auto result = *this + other;
    return result;
}

template <typename T, size_t Rows, size_t Columns>
Matrix<T, Rows, Columns> Matrix<T, Rows, Columns>::Multiply(const Matrix &other) const 
{
    auto result = *this * other;
    return result;
}

template <typename T, size_t Rows, size_t Columns>
Matrix<T, Rows, Columns> Matrix<T, Rows, Columns>::Multiply(const T &value) const
{
    auto result = *this * value;
    return result;
}

template <typename T, size_t Rows, size_t Columns>
Matrix<T, Rows, Columns> Matrix<T, Rows, Columns>::GetInverse() const
requires (Rows == Columns && Rows > 0)
{
    array_sequence<int> P;
    Matrix<T, Rows, Columns> A = (*this);
    int s = LUDecompose(A, P);
    return InverseLU(A, P);
}

template <typename T, size_t Rows, size_t Columns>
Matrix<T, Rows, Columns> Matrix<T, Rows, Columns>::GetTranspose() const
{
    Matrix<T, Rows, Columns> result = *this;
    result.Transpose();
    return result;
}

template <typename T, std::size_t Rows, std::size_t Columns>
Matrix<T, Rows, Columns> Matrix<T, Rows, Columns>::GetIdentity()
{
    Matrix<T, Rows, Columns> result;

    for (int i = 1; i < result.GetNumCol() + 1; i++)
    {
        result.SetElement(i, i, 1);
    }

    return result;
}

template <typename T, std::size_t Rows, std::size_t Columns>
Matrix<T, Rows, Columns> Matrix<T, Rows, Columns>::GetScaling(const Vec<T, 3> &scale)
requires(Rows == 4 && Columns == 4)
{
    Matrix<T, Rows, Columns> result;
    for (int i = 1; i < 4; i ++)
    {
        result.SetElement(i, i, scale[i - 1]);
    }
    result.SetElement(4, 4, 1);
    return result;
}

template <typename T, std::size_t Rows, std::size_t Columns>
Matrix<T, Rows, Columns> Matrix<T, Rows, Columns>::GetRotation(const T &angle, const Vec<T, 3> &axis)
requires(Rows == 4 && Columns == 4)
{
    Matrix<T, Rows, Columns> result;
    T c = std::cos(angle);
    T s = std::sin(angle);
    T t = 1 - c;
    T x = axis[0];
    T y = axis[1];
    T z = axis[2];

    result.SetElement(1, 1, t*x*x + c);
    result.SetElement(1, 2, t*x*y - s*z);
    result.SetElement(1, 3, t*x*z + s*y);
    result.SetElement(2, 1, t*x*y + s*z);
    result.SetElement(2, 2, t*y*y + c);
    result.SetElement(2, 3, t*y*z - s*x);
    result.SetElement(3, 1, t*x*z - s*y);
    result.SetElement(3, 2, t*y*z + s*x);
    result.SetElement(3, 3, t*z*z + c);
    result.SetElement(4, 4, 1);

    return result;
}

template <typename T, std::size_t Rows, std::size_t Columns>
Matrix<T, Rows, Columns> Matrix<T, Rows, Columns>::GetTranslation(const Vec<T, 3> &vector)
requires(Rows == 4 && Columns == 4)
{
    Matrix<T, Rows, Columns> result;
    for (int i = 1; i < 5; i ++)
    {
        result.SetElement(i, i, 1);
    }
    for (int i = 1; i < 4; i++)
    {
        result.SetElement(i, 4, vector[i - 1]);
    }

    return result;
}

template <typename T, std::size_t Rows, std::size_t Columns>
int Matrix<T, Rows, Columns>::LUDecompose(Matrix<T, Rows, Columns> &A, array_sequence<int> &P) const
{
    P.clear();
    P = array_sequence<int>(Rows);
    for (int i = 0; i < Rows; i++)
    {
        P[i] = i;
    }
    int s = 0;
    int target_line;
    int buffer = 0;
    T max_el = 0;
    T det = 0;

    for (int k = 0; k < Columns; k++)
    {
        target_line = k;
        max_el = std::abs(A[k*Columns + k]);
        for (int g = k; g < Rows; g++)
        {
            if (max_el < std::abs(A[k*Columns + g]))
            {
                max_el = std::abs(A[k*Columns + g]);
                target_line = g;
            }         
        }
        if (max_el < std::pow(10, -12))
        {
            return det;
        }
        if (k != target_line)
        {
            buffer = P[k];
            P[k] = P[target_line];
            P[target_line] = buffer;
            A.SwapRows(k, target_line);
            s += 1; 
        }

        for (int i = k + 1; i < Rows; i++)
        {
            T factor = A[k*Rows + i]/A[k*Columns + k];
            A[k*Rows + i] = factor;
            for (int j = k + 1; j < Columns; j++)
            {
                A[j*Rows + i] -= factor * A[j*Rows + k];
            }
        }
    }

    return s;
}

template <typename T, std::size_t Rows, std::size_t Columns>
Matrix<T, Rows, Columns> Matrix<T, Rows, Columns>::InverseLU(const Matrix<T, Rows, Columns> &LU, const array_sequence<int> &P) const
{
    Matrix<T, Rows, Columns> result;
    for (int k = 1; k < Rows + 1; k++)
    {
        for (int i = 1; i < Rows + 1; i++)
        {
            if (P[i - 1] + 1 == k)
            {
                result.SetElement(i, k, 1);
            }
            else
            {
                result.SetElement(i, k, 0);
            }
        }

        for (int i = 1; i < Rows + 1; i++)
        {
            T sum = result.GetElement(i, k);
            for (int j = 1; j < i; j++)
            {
                sum -= LU.GetElement(i, j) * result.GetElement(j, k);
            }
            result.SetElement(i, k, sum);
        }

        for (int i = Rows; i > 0; i--)
        {
            T sum = result.GetElement(i, k);
            for (int j = i + 1; j < Rows + 1; j++)
            {
                sum -= LU.GetElement(i, j) * result.GetElement(j, k);
            }
            result.SetElement(i, k, sum / LU.GetElement(i, i));
        }
    }

    return result;
}