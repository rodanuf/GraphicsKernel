#include <gtest/gtest.h>
#include <cmath>
#include <initializer_list>
#include <stdexcept>
#include <Matrix.hpp>

namespace
{
constexpr double EPS = 1e-9;


template <std::size_t Rows, std::size_t Columns>
Matrix<double, Rows, Columns> make_matrix(std::initializer_list<double> row_major)
{
    if (row_major.size() != Rows * Columns)
    {
        throw std::length_error("Wrong number of elements for matrix");
    }
    Matrix<double, Rows, Columns> result;
    auto value = row_major.begin();
    for (int i = 1; i <= static_cast<int>(Rows); i++)
    {
        for (int j = 1; j <= static_cast<int>(Columns); j++)
        {
            result.SetElement(i, j, *value);
            ++value;
        }
    }
    return result;
}

template <std::size_t Rows, std::size_t Columns>
void expect_matrix_near(const Matrix<double, Rows, Columns> &actual,
                        std::initializer_list<double> expected_row_major)
{
    auto value = expected_row_major.begin();
    for (int i = 1; i <= static_cast<int>(Rows); i++)
    {
        for (int j = 1; j <= static_cast<int>(Columns); j++)
        {
            EXPECT_NEAR(actual.GetElement(i, j), *value, EPS) << "element (" << i << ", " << j << ")";
            ++value;
        }
    }
}

Vec<double, 3> make_vec3(double x, double y, double z)
{
    Vec<double, 3> result;
    result[0] = x;
    result[1] = y;
    result[2] = z;
    return result;
}

double pi()
{
    return std::acos(-1.0);
}
} 


TEST(test_matrix_add, add_square_matrices)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    auto b = make_matrix<2, 2>({5, 6, 7, 8});
    expect_matrix_near(a + b, {6, 8, 10, 12});
}

TEST(test_matrix_add, add_rectangular_matrices)
{
    auto a = make_matrix<2, 3>({1, 2, 3, 4, 5, 6});
    auto b = make_matrix<2, 3>({-1, 0, 2, 3, -5, 6});
    expect_matrix_near(a + b, {0, 2, 5, 7, 0, 12});
}

TEST(test_matrix_add, method_add_matches_operator)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    auto b = make_matrix<2, 2>({5, 6, 7, 8});
    expect_matrix_near(a.Add(b), {6, 8, 10, 12});
}

TEST(test_matrix_add, add_zero_matrix)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    Matrix<double, 2, 2> zero;
    expect_matrix_near(a + zero, {1, 2, 3, 4});
}

TEST(test_matrix_add, addition_is_commutative)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    auto b = make_matrix<2, 2>({5, 6, 7, 8});
    expect_matrix_near(a + b, {6, 8, 10, 12});
    expect_matrix_near(b + a, {6, 8, 10, 12});
}

TEST(test_matrix_add, addition_is_associative)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    auto b = make_matrix<2, 2>({5, 6, 7, 8});
    auto c = make_matrix<2, 2>({2, 0, 1, 3});
    expect_matrix_near((a + b) + c, {8, 8, 11, 15});
    expect_matrix_near(a + (b + c), {8, 8, 11, 15});
}

TEST(test_matrix_add, operator_plus_assign)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    auto b = make_matrix<2, 2>({5, 6, 7, 8});
    a += b;
    expect_matrix_near(a, {6, 8, 10, 12});
}

TEST(test_matrix_add, operator_plus_assign_self)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    a += a;
    expect_matrix_near(a, {2, 4, 6, 8});
}


TEST(test_matrix_add_element, add_element_to_flat_index)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4}); // хранение: {1, 3, 2, 4}
    a.AddElement(1, 10);                     // (2, 1): 3 + 10
    expect_matrix_near(a, {1, 2, 13, 4});
}

TEST(test_matrix_add_element, add_negative_element)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    a.AddElement(2, -2);                     // (1, 2): 2 - 2
    expect_matrix_near(a, {1, 0, 3, 4});
}


TEST(test_matrix_scalar_multiply, multiply_square_matrix_by_scalar)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    expect_matrix_near(a * 2.0, {2, 4, 6, 8});
}

TEST(test_matrix_scalar_multiply, multiply_rectangular_matrix_by_negative_scalar)
{
    auto a = make_matrix<2, 3>({1, -2, 3, 0, 4, -5});
    expect_matrix_near(a * -2.0, {-2, 4, -6, 0, -8, 10});
}

TEST(test_matrix_scalar_multiply, multiply_by_zero)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    expect_matrix_near(a * 0.0, {0, 0, 0, 0});
}

TEST(test_matrix_scalar_multiply, multiply_by_one)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    expect_matrix_near(a * 1.0, {1, 2, 3, 4});
}

TEST(test_matrix_scalar_multiply, method_multiply_matches_operator)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    expect_matrix_near(a.Multiply(2.0), {2, 4, 6, 8});
}

TEST(test_matrix_scalar_multiply, sum_with_negation_is_zero)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    expect_matrix_near(a + a * -1.0, {0, 0, 0, 0});
}

TEST(test_matrix_scalar_multiply, scalar_multiplication_is_distributive)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    auto b = make_matrix<2, 2>({5, 6, 7, 8});
    expect_matrix_near((a + b) * 3.0, {18, 24, 30, 36});
    expect_matrix_near(a * 3.0 + b * 3.0, {18, 24, 30, 36});
}


TEST(test_matrix_multiply, multiply_square_matrices)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    auto b = make_matrix<2, 2>({5, 6, 7, 8});
    expect_matrix_near(a * b, {19, 22, 43, 50});
}

TEST(test_matrix_multiply, multiplication_is_not_commutative)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    auto b = make_matrix<2, 2>({5, 6, 7, 8});
    expect_matrix_near(a * b, {19, 22, 43, 50});
    expect_matrix_near(b * a, {23, 34, 31, 46});
}

TEST(test_matrix_multiply, multiply_2x3_by_3x2)
{
    auto a = make_matrix<2, 3>({1, 2, 3, 4, 5, 6});
    auto b = make_matrix<3, 2>({7, 8, 9, 10, 11, 12});
    expect_matrix_near(a * b, {58, 64, 139, 154});
}

TEST(test_matrix_multiply, multiply_3x2_by_2x3)
{
    auto a = make_matrix<3, 2>({7, 8, 9, 10, 11, 12});
    auto b = make_matrix<2, 3>({1, 2, 3, 4, 5, 6});
    expect_matrix_near(a * b, {39, 54, 69, 49, 68, 87, 59, 82, 105});
}

TEST(test_matrix_multiply, multiply_by_identity)
{
    auto a = make_matrix<3, 3>({1, 2, 3, 4, 5, 6, 7, 8, 10});
    auto identity = Matrix<double, 3, 3>::GetIdentity();
    expect_matrix_near(a * identity, {1, 2, 3, 4, 5, 6, 7, 8, 10});
    expect_matrix_near(identity * a, {1, 2, 3, 4, 5, 6, 7, 8, 10});
}

TEST(test_matrix_multiply, multiply_by_zero_matrix)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    Matrix<double, 2, 2> zero;
    expect_matrix_near(a * zero, {0, 0, 0, 0});
}

TEST(test_matrix_multiply, multiplication_is_associative)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    auto b = make_matrix<2, 2>({5, 6, 7, 8});
    auto c = make_matrix<2, 2>({2, 0, 1, 3});
    expect_matrix_near((a * b) * c, {60, 66, 136, 150});
    expect_matrix_near(a * (b * c), {60, 66, 136, 150});
}

TEST(test_matrix_multiply, multiplication_is_distributive)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    auto b = make_matrix<2, 2>({5, 6, 7, 8});
    auto c = make_matrix<2, 2>({2, 0, 1, 3});
    expect_matrix_near(a * (b + c), {23, 28, 53, 62});
    expect_matrix_near(a * b + a * c, {23, 28, 53, 62});
}

TEST(test_matrix_multiply, method_multiply_matches_operator)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    auto b = make_matrix<2, 2>({5, 6, 7, 8});
    expect_matrix_near(a.Multiply(b), {19, 22, 43, 50});
}

TEST(test_matrix_multiply, multiply_1x1_matrices)
{
    auto a = make_matrix<1, 1>({3});
    auto b = make_matrix<1, 1>({4});
    expect_matrix_near(a * b, {12});
}


TEST(test_matrix_vector_multiply, multiply_square_matrix_by_vector)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    Vec<double, 2> v;
    v[0] = 5;
    v[1] = 6;
    auto result = a * v;
    EXPECT_NEAR(result[0], 17, EPS);
    EXPECT_NEAR(result[1], 39, EPS);
}

TEST(test_matrix_vector_multiply, multiply_rectangular_matrix_by_vector)
{
    auto a = make_matrix<2, 3>({1, 2, 3, 4, 5, 6});
    Vec<double, 3> v;
    v[0] = 1;
    v[1] = 2;
    v[2] = 3;
    auto result = a * v;
    EXPECT_NEAR(result[0], 14, EPS);
    EXPECT_NEAR(result[1], 32, EPS);
}

TEST(test_matrix_vector_multiply, multiply_identity_by_vector)
{
    auto identity = Matrix<double, 3, 3>::GetIdentity();
    Vec<double, 3> v;
    v[0] = -1;
    v[1] = 0;
    v[2] = 7;
    auto result = identity * v;
    EXPECT_NEAR(result[0], -1, EPS);
    EXPECT_NEAR(result[1], 0, EPS);
    EXPECT_NEAR(result[2], 7, EPS);
}


TEST(test_matrix_transpose, transpose_square_matrix_in_place)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    a.Transpose();
    expect_matrix_near(a, {1, 3, 2, 4});
}

TEST(test_matrix_transpose, transpose_3x3_matrix)
{
    auto a = make_matrix<3, 3>({1, 2, 3, 4, 5, 6, 7, 8, 9});
    a.Transpose();
    expect_matrix_near(a, {1, 4, 7, 2, 5, 8, 3, 6, 9});
}

TEST(test_matrix_transpose, get_transpose_does_not_change_original)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    expect_matrix_near(a.GetTranspose(), {1, 3, 2, 4});
    expect_matrix_near(a, {1, 2, 3, 4});
}

TEST(test_matrix_transpose, double_transpose_returns_original)
{
    auto a = make_matrix<3, 3>({1, 2, 3, 4, 5, 6, 7, 8, 10});
    expect_matrix_near(a.GetTranspose().GetTranspose(), {1, 2, 3, 4, 5, 6, 7, 8, 10});
}

TEST(test_matrix_transpose, transpose_of_symmetric_matrix)
{
    auto a = make_matrix<3, 3>({2, -1, 0, -1, 2, -1, 0, -1, 2});
    a.Transpose();
    expect_matrix_near(a, {2, -1, 0, -1, 2, -1, 0, -1, 2});
}

TEST(test_matrix_transpose, transpose_of_identity)
{
    auto identity = Matrix<double, 3, 3>::GetIdentity();
    expect_matrix_near(identity.GetTranspose(), {1, 0, 0, 0, 1, 0, 0, 0, 1});
}

TEST(test_matrix_transpose, transpose_of_product)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    auto b = make_matrix<2, 2>({5, 6, 7, 8});
    expect_matrix_near((a * b).GetTranspose(), {19, 43, 22, 50});
    expect_matrix_near(b.GetTranspose() * a.GetTranspose(), {19, 43, 22, 50});
}

TEST(test_matrix_transpose, transpose_of_sum)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    auto b = make_matrix<2, 2>({5, 6, 7, 8});
    expect_matrix_near((a + b).GetTranspose(), {6, 10, 8, 12});
    expect_matrix_near(a.GetTranspose() + b.GetTranspose(), {6, 10, 8, 12});
}


TEST(test_matrix_determinant, det_of_1x1_matrix)
{
    auto a = make_matrix<1, 1>({5});
    EXPECT_NEAR(a.CalculateDet(), 5, EPS);
}

TEST(test_matrix_determinant, det_of_2x2_matrix)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    EXPECT_NEAR(a.CalculateDet(), -2, EPS);
}

TEST(test_matrix_determinant, det_of_3x3_matrix)
{
    auto a = make_matrix<3, 3>({2, -1, 0, -1, 2, -1, 0, -1, 2});
    EXPECT_NEAR(a.CalculateDet(), 4, EPS);
}

TEST(test_matrix_determinant, det_of_identity)
{
    auto identity = Matrix<double, 3, 3>::GetIdentity();
    EXPECT_NEAR(identity.CalculateDet(), 1, EPS);
}

TEST(test_matrix_determinant, det_of_zero_matrix)
{
    Matrix<double, 3, 3> zero;
    EXPECT_NEAR(zero.CalculateDet(), 0, EPS);
}

TEST(test_matrix_determinant, det_of_singular_matrix)
{
    auto a = make_matrix<2, 2>({1, 2, 2, 4});
    EXPECT_NEAR(a.CalculateDet(), 0, EPS);
}

TEST(test_matrix_determinant, det_of_triangular_matrix)
{
    auto a = make_matrix<3, 3>({2, 0, 0, 3, 4, 0, 5, 6, 7});
    EXPECT_NEAR(a.CalculateDet(), 56, EPS);
}

TEST(test_matrix_determinant, det_of_permutation_matrix)
{
    auto a = make_matrix<2, 2>({0, 1, 1, 0});
    EXPECT_NEAR(a.CalculateDet(), -1, EPS);
}

TEST(test_matrix_determinant, det_with_small_pivot_uses_pivoting)
{
    auto a = make_matrix<2, 2>({1e-15, 1, 1, 1});
    EXPECT_NEAR(a.CalculateDet(), -1, EPS);
}

TEST(test_matrix_determinant, det_of_transpose_equals_det)
{
    auto a = make_matrix<3, 3>({1, 2, 3, 4, 5, 6, 7, 8, 10});
    EXPECT_NEAR(a.CalculateDet(), -3, EPS);
    EXPECT_NEAR(a.GetTranspose().CalculateDet(), -3, EPS);
}

TEST(test_matrix_determinant, det_of_product_equals_product_of_dets)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    auto b = make_matrix<2, 2>({5, 6, 7, 8});
    EXPECT_NEAR((a * b).CalculateDet(), a.CalculateDet() * b.CalculateDet(), EPS);
    EXPECT_NEAR((a * b).CalculateDet(), 4, EPS);
}

TEST(test_matrix_determinant, det_of_scaled_matrix)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    EXPECT_NEAR((a * 3.0).CalculateDet(), 9 * a.CalculateDet(), EPS);
    EXPECT_NEAR((a * 3.0).CalculateDet(), -18, EPS);
}

TEST(test_matrix_determinant, det_changes_sign_after_row_swap)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    a.SwapRows(0, 1);
    EXPECT_NEAR(a.CalculateDet(), 2, EPS);
}

TEST(test_matrix_determinant, det_changes_sign_after_column_swap)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    a.SwapColumns(0, 1);
    EXPECT_NEAR(a.CalculateDet(), 2, EPS);
}


TEST(test_matrix_inverse, inverse_of_2x2_matrix)
{
    auto a = make_matrix<2, 2>({4, 7, 2, 6});
    expect_matrix_near(a.GetInverse(), {0.6, -0.7, -0.2, 0.4});
}

TEST(test_matrix_inverse, inverse_of_3x3_matrix)
{
    auto a = make_matrix<3, 3>({2, -1, 0, -1, 2, -1, 0, -1, 2});
    expect_matrix_near(a.GetInverse(), {0.75, 0.5, 0.25,
                                        0.5, 1.0, 0.5,
                                        0.25, 0.5, 0.75});
}

TEST(test_matrix_inverse, inverse_of_identity)
{
    auto identity = Matrix<double, 3, 3>::GetIdentity();
    expect_matrix_near(identity.GetInverse(), {1, 0, 0, 0, 1, 0, 0, 0, 1});
}

TEST(test_matrix_inverse, inverse_of_diagonal_matrix)
{
    auto a = make_matrix<3, 3>({2, 0, 0, 0, 4, 0, 0, 0, 8});
    expect_matrix_near(a.GetInverse(), {0.5, 0, 0, 0, 0.25, 0, 0, 0, 0.125});
}

TEST(test_matrix_inverse, product_with_inverse_is_identity)
{
    auto a = make_matrix<3, 3>({2, -1, 0, -1, 2, -1, 0, -1, 2});
    expect_matrix_near(a * a.GetInverse(), {1, 0, 0, 0, 1, 0, 0, 0, 1});
    expect_matrix_near(a.GetInverse() * a, {1, 0, 0, 0, 1, 0, 0, 0, 1});
}

TEST(test_matrix_inverse, inverse_of_inverse_is_original)
{
    auto a = make_matrix<2, 2>({4, 7, 2, 6});
    expect_matrix_near(a.GetInverse().GetInverse(), {4, 7, 2, 6});
}

TEST(test_matrix_inverse, inverse_of_product)
{
    auto a = make_matrix<2, 2>({4, 7, 2, 6});
    auto b = make_matrix<2, 2>({1, 2, 3, 4});
    expect_matrix_near((a * b).GetInverse(), {-1.4, 1.8, 1.0, -1.25});
    expect_matrix_near(b.GetInverse() * a.GetInverse(), {-1.4, 1.8, 1.0, -1.25});
}

TEST(test_matrix_inverse, det_of_inverse)
{
    auto a = make_matrix<2, 2>({4, 7, 2, 6});
    EXPECT_NEAR(a.GetInverse().CalculateDet(), 1.0 / a.CalculateDet(), EPS);
    EXPECT_NEAR(a.GetInverse().CalculateDet(), 0.1, EPS);
}

TEST(test_matrix_inverse, inverse_of_scaling_matrix)
{
    auto scaling = Matrix<double, 4, 4>::GetScaling(make_vec3(2, 3, 4));
    auto expected = Matrix<double, 4, 4>::GetScaling(make_vec3(0.5, 1.0 / 3.0, 0.25));
    expect_matrix_near(scaling.GetInverse(), {0.5, 0, 0, 0,
                                             0, 1.0 / 3.0, 0, 0,
                                             0, 0, 0.25, 0,
                                             0, 0, 0, 1});
    expect_matrix_near(scaling * expected, {1, 0, 0, 0,
                                            0, 1, 0, 0,
                                            0, 0, 1, 0,
                                            0, 0, 0, 1});
}


TEST(test_matrix_predicates, is_square_true_for_square_matrix)
{
    auto a = make_matrix<3, 3>({1, 2, 3, 4, 5, 6, 7, 8, 9});
    EXPECT_TRUE(a.IsSquare());
}

TEST(test_matrix_predicates, is_square_false_for_rectangular_matrix)
{
    auto a = make_matrix<2, 3>({1, 2, 3, 4, 5, 6});
    EXPECT_FALSE(a.IsSquare());
}

TEST(test_matrix_predicates, is_singular_true_for_zero_matrix)
{
    Matrix<double, 3, 3> zero;
    EXPECT_TRUE(zero.IsSingular());
}

TEST(test_matrix_predicates, is_singular_true_for_dependent_rows)
{
    auto a = make_matrix<2, 2>({1, 2, 2, 4});
    EXPECT_TRUE(a.IsSingular());
}

TEST(test_matrix_predicates, is_singular_false_for_identity)
{
    auto identity = Matrix<double, 3, 3>::GetIdentity();
    EXPECT_FALSE(identity.IsSingular());
}

TEST(test_matrix_predicates, is_singular_false_for_negative_determinant)
{
    auto a = make_matrix<2, 2>({1, 2, 3, 4});
    EXPECT_FALSE(a.IsSingular());
}

TEST(test_matrix_predicates, is_identity_true_for_identity)
{
    auto identity = Matrix<double, 3, 3>::GetIdentity();
    EXPECT_TRUE(identity.IsIdentity());
}

TEST(test_matrix_predicates, is_identity_false_for_non_identity_diagonal)
{
    auto a = make_matrix<2, 2>({1, 0, 0, 2});
    EXPECT_FALSE(a.IsIdentity());
}

TEST(test_matrix_predicates, is_identity_false_for_zero_matrix)
{
    Matrix<double, 2, 2> zero;
    EXPECT_FALSE(zero.IsIdentity());
}

TEST(test_matrix_predicates, is_identity_false_for_permutation_matrix)
{
    auto a = make_matrix<2, 2>({0, 1, 1, 0});
    EXPECT_FALSE(a.IsIdentity());
}

TEST(test_matrix_predicates, is_identity_false_for_rectangular_matrix)
{
    auto a = make_matrix<2, 3>({1, 0, 0, 0, 1, 0});
    EXPECT_FALSE(a.IsIdentity());
}


TEST(test_matrix_special, identity_4x4_elements_and_determinant)
{
    auto identity = Matrix<double, 4, 4>::GetIdentity();
    expect_matrix_near(identity, {1, 0, 0, 0,
                                  0, 1, 0, 0,
                                  0, 0, 1, 0,
                                  0, 0, 0, 1});
    EXPECT_NEAR(identity.CalculateDet(), 1, EPS);
}

TEST(test_matrix_special, scaling_matrix_elements)
{
    auto scaling = Matrix<double, 4, 4>::GetScaling(make_vec3(2, 3, 4));
    expect_matrix_near(scaling, {2, 0, 0, 0,
                                 0, 3, 0, 0,
                                 0, 0, 4, 0,
                                 0, 0, 0, 1});
}

TEST(test_matrix_special, scaling_matrix_determinant)
{
    auto scaling = Matrix<double, 4, 4>::GetScaling(make_vec3(2, 3, 4));
    EXPECT_NEAR(scaling.CalculateDet(), 24, EPS);
}

TEST(test_matrix_special, scaling_matrices_compose)
{
    auto first = Matrix<double, 4, 4>::GetScaling(make_vec3(2, 3, 4));
    auto second = Matrix<double, 4, 4>::GetScaling(make_vec3(5, 0.5, 2));
    expect_matrix_near(first * second, {10, 0, 0, 0,
                                        0, 1.5, 0, 0,
                                        0, 0, 8, 0,
                                        0, 0, 0, 1});
}

TEST(test_matrix_special, translation_matrix_elements)
{
    auto translation = Matrix<double, 4, 4>::GetTranslation(make_vec3(1, 2, 3));
    expect_matrix_near(translation, {1, 0, 0, 1,
                                     0, 1, 0, 2,
                                     0, 0, 1, 3,
                                     0, 0, 0, 1});
}

TEST(test_matrix_special, translation_matrix_determinant)
{
    auto translation = Matrix<double, 4, 4>::GetTranslation(make_vec3(1, 2, 3));
    EXPECT_NEAR(translation.CalculateDet(), 1, EPS);
}

TEST(test_matrix_special, translations_compose)
{
    auto first = Matrix<double, 4, 4>::GetTranslation(make_vec3(1, 2, 3));
    auto second = Matrix<double, 4, 4>::GetTranslation(make_vec3(4, -5, 6));
    expect_matrix_near(first * second, {1, 0, 0, 5,
                                        0, 1, 0, -3,
                                        0, 0, 1, 9,
                                        0, 0, 0, 1});
}

TEST(test_matrix_special, rotation_around_z_by_pi_2)
{
    auto rotation = Matrix<double, 4, 4>::GetRotation(pi() / 2, make_vec3(0, 0, 1));
    expect_matrix_near(rotation, {0, -1, 0, 0,
                                  1, 0, 0, 0,
                                  0, 0, 1, 0,
                                  0, 0, 0, 1});
}

TEST(test_matrix_special, rotation_around_x_by_pi_2)
{
    auto rotation = Matrix<double, 4, 4>::GetRotation(pi() / 2, make_vec3(1, 0, 0));
    expect_matrix_near(rotation, {1, 0, 0, 0,
                                  0, 0, -1, 0,
                                  0, 1, 0, 0,
                                  0, 0, 0, 1});
}

TEST(test_matrix_special, rotation_determinant_is_one)
{
    double norm = std::sqrt(14.0);
    auto rotation = Matrix<double, 4, 4>::GetRotation(0.7, make_vec3(1 / norm, 2 / norm, 3 / norm));
    EXPECT_NEAR(rotation.CalculateDet(), 1, EPS);
}

TEST(test_matrix_special, rotation_is_orthogonal)
{
    double norm = std::sqrt(14.0);
    auto rotation = Matrix<double, 4, 4>::GetRotation(0.7, make_vec3(1 / norm, 2 / norm, 3 / norm));
    expect_matrix_near(rotation * rotation.GetTranspose(), {1, 0, 0, 0,
                                                           0, 1, 0, 0,
                                                           0, 0, 1, 0,
                                                           0, 0, 0, 1});
}

TEST(test_matrix_special, rotation_by_zero_angle_is_identity)
{
    auto rotation = Matrix<double, 4, 4>::GetRotation(0.0, make_vec3(0, 0, 1));
    expect_matrix_near(rotation, {1, 0, 0, 0,
                                  0, 1, 0, 0,
                                  0, 0, 1, 0,
                                  0, 0, 0, 1});
}

TEST(test_matrix_special, opposite_rotations_compose_to_identity)
{
    double norm = std::sqrt(3.0);
    auto axis = make_vec3(1 / norm, 1 / norm, 1 / norm);
    auto forward = Matrix<double, 4, 4>::GetRotation(0.9, axis);
    auto backward = Matrix<double, 4, 4>::GetRotation(-0.9, axis);
    expect_matrix_near(forward * backward, {1, 0, 0, 0,
                                            0, 1, 0, 0,
                                            0, 0, 1, 0,
                                            0, 0, 0, 1});
}

TEST(test_matrix_special, scaling_and_translation_do_not_commute)
{
    auto scaling = Matrix<double, 4, 4>::GetScaling(make_vec3(2, 2, 2));
    auto translation = Matrix<double, 4, 4>::GetTranslation(make_vec3(1, 2, 3));
    expect_matrix_near(translation * scaling, {2, 0, 0, 1,
                                               0, 2, 0, 2,
                                               0, 0, 2, 3,
                                               0, 0, 0, 1});
    expect_matrix_near(scaling * translation, {2, 0, 0, 2,
                                               0, 2, 0, 4,
                                               0, 0, 2, 6,
                                               0, 0, 0, 1});
}