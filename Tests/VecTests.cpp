#include <gtest/gtest.h>
#include <cmath>
#include <initializer_list>
#include <Vec.hpp>

namespace
{
constexpr double EPS = 1e-9;

template <std::size_t N>
void expect_vec_near(const Vec<double, N> &actual, std::initializer_list<double> expected)
{
    auto value = expected.begin();
    for (int i = 0; i < static_cast<int>(N); i++)
    {
        EXPECT_NEAR(actual[i], *value, EPS) << "component " << i;
        ++value;
    }
}
} 


TEST(test_vec_add, add_vectors_3d)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    expect_vec_near(a + b, {5, 7, 9});
}

TEST(test_vec_add, add_vectors_2d)
{
    Vec<double, 2> a{1, 2};
    Vec<double, 2> b{3, -4};
    expect_vec_near(a + b, {4, -2});
}

TEST(test_vec_add, add_vectors_4d)
{
    Vec<double, 4> a{1, 2, 3, 4};
    Vec<double, 4> b{-1, 0, 2, 5};
    expect_vec_near(a + b, {0, 2, 5, 9});
}

TEST(test_vec_add, add_zero_vector)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> zero;
    expect_vec_near(a + zero, {1, 2, 3});
}

TEST(test_vec_add, addition_is_commutative)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    expect_vec_near(a + b, {5, 7, 9});
    expect_vec_near(b + a, {5, 7, 9});
}

TEST(test_vec_add, addition_is_associative)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    Vec<double, 3> c{-1, 0, 2};
    expect_vec_near((a + b) + c, {4, 7, 11});
    expect_vec_near(a + (b + c), {4, 7, 11});
}

TEST(test_vec_add, operator_plus_assign)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    a += b;
    expect_vec_near(a, {5, 7, 9});
}

TEST(test_vec_add, operator_plus_assign_self)
{
    Vec<double, 3> a{1, 2, 3};
    a += a;
    expect_vec_near(a, {2, 4, 6});
}

TEST(test_vec_add, sum_with_opposite_is_zero)
{
    Vec<double, 3> a{1, 2, 3};
    expect_vec_near(a + a * -1.0, {0, 0, 0});
}


TEST(test_vec_subtract, subtract_vectors_3d)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    expect_vec_near(a - b, {-3, -3, -3});
}

TEST(test_vec_subtract, subtract_vectors_2d)
{
    Vec<double, 2> a{1, 2};
    Vec<double, 2> b{3, -4};
    expect_vec_near(a - b, {-2, 6});
}

TEST(test_vec_subtract, subtraction_is_anticommutative)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    expect_vec_near(a - b, {-3, -3, -3});
    expect_vec_near(b - a, {3, 3, 3});
}

TEST(test_vec_subtract, subtract_self_is_zero)
{
    Vec<double, 3> a{1, 2, 3};
    expect_vec_near(a - a, {0, 0, 0});
}

TEST(test_vec_subtract, subtract_then_add_returns_original)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    expect_vec_near((a - b) + b, {1, 2, 3});
}

TEST(test_vec_subtract, operator_minus_assign)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    a -= b;
    expect_vec_near(a, {-3, -3, -3});
}

TEST(test_vec_subtract, operator_minus_assign_returns_reference)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{1, 1, 1};
    a -= b;
    expect_vec_near(a, {0, 1, 2});
}


TEST(test_vec_scalar_multiply, multiply_vector_by_scalar)
{
    Vec<double, 3> a{1, -2, 3};
    expect_vec_near(a * 2.0, {2, -4, 6});
}

TEST(test_vec_scalar_multiply, multiply_4d_vector_by_scalar)
{
    Vec<double, 4> a{1, 2, 3, 4};
    expect_vec_near(a * 0.5, {0.5, 1, 1.5, 2});
}

TEST(test_vec_scalar_multiply, multiply_by_zero)
{
    Vec<double, 3> a{1, -2, 3};
    expect_vec_near(a * 0.0, {0, 0, 0});
}

TEST(test_vec_scalar_multiply, multiply_by_one)
{
    Vec<double, 3> a{1, -2, 3};
    expect_vec_near(a * 1.0, {1, -2, 3});
}

TEST(test_vec_scalar_multiply, multiply_by_minus_one)
{
    Vec<double, 3> a{1, -2, 3};
    expect_vec_near(a * -1.0, {-1, 2, -3});
}

TEST(test_vec_scalar_multiply, operator_star_assign_scalar)
{
    Vec<double, 3> a{1, -2, 3};
    a *= 2.0;
    expect_vec_near(a, {2, -4, 6});
}

TEST(test_vec_scalar_multiply, distributive_over_vector_addition)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    expect_vec_near((a + b) * 3.0, {15, 21, 27});
    expect_vec_near(a * 3.0 + b * 3.0, {15, 21, 27});
}

TEST(test_vec_scalar_multiply, distributive_over_scalar_addition)
{
    Vec<double, 3> a{1, 2, 3};
    expect_vec_near(a * 5.0, {5, 10, 15});
    expect_vec_near(a * 2.0 + a * 3.0, {5, 10, 15});
}

TEST(test_vec_scalar_multiply, scalar_multiplication_is_associative)
{
    Vec<double, 3> a{1, 2, 3};
    expect_vec_near((a * 2.0) * 3.0, {6, 12, 18});
    expect_vec_near(a * 6.0, {6, 12, 18});
}


TEST(test_vec_dot, dot_product_3d)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    EXPECT_NEAR(a * b, 32, EPS);
}

TEST(test_vec_dot, method_dot_matches_operator)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    EXPECT_NEAR(a.Dot(b), 32, EPS);
}

TEST(test_vec_dot, dot_product_is_commutative)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    EXPECT_NEAR(a * b, b * a, EPS);
}

TEST(test_vec_dot, dot_product_of_orthogonal_vectors_is_zero)
{
    Vec<double, 3> a{1, 0, 0};
    Vec<double, 3> b{0, 1, 0};
    EXPECT_NEAR(a * b, 0, EPS);
}

TEST(test_vec_dot, dot_product_with_self_is_squared_norm)
{
    Vec<double, 3> a{1, 2, 3};
    EXPECT_NEAR(a * a, 14, EPS);
    EXPECT_NEAR(a * a, a.GetNorm() * a.GetNorm(), EPS);
}

TEST(test_vec_dot, dot_product_with_zero_vector)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> zero;
    EXPECT_NEAR(a * zero, 0, EPS);
}

TEST(test_vec_dot, dot_product_is_distributive)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    Vec<double, 3> c{-1, 0, 2};
    EXPECT_NEAR(a * (b + c), 37, EPS);
    EXPECT_NEAR(a * b + a * c, 37, EPS);
}

TEST(test_vec_dot, dot_product_2d)
{
    Vec<double, 2> a{3, 4};
    Vec<double, 2> b{-4, 3};
    EXPECT_NEAR(a * b, 0, EPS);
}

TEST(test_vec_dot, dot_product_4d)
{
    Vec<double, 4> a{1, 2, 3, 4};
    Vec<double, 4> b{2, 0, -1, 3};
    EXPECT_NEAR(a * b, 11, EPS);
}

TEST(test_vec_dot, dot_product_with_scaled_vector)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    EXPECT_NEAR((a * 2.0) * b, 64, EPS);
    EXPECT_NEAR(2.0 * (a * b), 64, EPS);
}

TEST(test_vec_cross, cross_of_basis_vectors)
{
    Vec<double, 3> x{1, 0, 0};
    Vec<double, 3> y{0, 1, 0};
    Vec<double, 3> z{0, 0, 1};
    expect_vec_near(x ^ y, {0, 0, 1});
    expect_vec_near(y ^ z, {1, 0, 0});
    expect_vec_near(z ^ x, {0, 1, 0});
}

TEST(test_vec_cross, cross_product_3d)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    expect_vec_near(a ^ b, {-3, 6, -3});
}

TEST(test_vec_cross, method_cross_matches_operator)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    expect_vec_near(a.Cross(b), {-3, 6, -3});
}

TEST(test_vec_cross, cross_product_is_anticommutative)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    expect_vec_near(a ^ b, {-3, 6, -3});
    expect_vec_near(b ^ a, {3, -6, 3});
}

TEST(test_vec_cross, cross_with_self_is_zero)
{
    Vec<double, 3> a{1, 2, 3};
    expect_vec_near(a ^ a, {0, 0, 0});
}

TEST(test_vec_cross, cross_of_parallel_vectors_is_zero)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{2, 4, 6};
    expect_vec_near(a ^ b, {0, 0, 0});
}

TEST(test_vec_cross, cross_product_is_orthogonal_to_operands)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    Vec<double, 3> cross = a ^ b;
    EXPECT_NEAR(cross * a, 0, EPS);
    EXPECT_NEAR(cross * b, 0, EPS);
}

TEST(test_vec_cross, cross_product_is_distributive)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    Vec<double, 3> c{-1, 0, 2};
    expect_vec_near(a ^ (b + c), {1, 1, -1});
    expect_vec_near((a ^ b) + (a ^ c), {1, 1, -1});
}

TEST(test_vec_cross, cross_product_with_scaled_vector)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    expect_vec_near((a * 2.0) ^ b, {-6, 12, -6});
    expect_vec_near((a ^ b) * 2.0, {-6, 12, -6});
}

TEST(test_vec_cross, lagrange_identity)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    Vec<double, 3> cross = a ^ b;
    double left = cross * cross;
    double right = (a * a) * (b * b) - (a * b) * (a * b);
    EXPECT_NEAR(left, 54, EPS);
    EXPECT_NEAR(left, right, EPS);
}

TEST(test_vec_cross, scalar_triple_product_is_cyclic)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    Vec<double, 3> c{-1, 0, 2};
    EXPECT_NEAR(a * (b ^ c), -3, EPS);
    EXPECT_NEAR(b * (c ^ a), -3, EPS);
    EXPECT_NEAR(c * (a ^ b), -3, EPS);
}

TEST(test_vec_cross, vector_triple_product_bac_cab)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    Vec<double, 3> c{-1, 0, 2};
    double ac = a * c;
    double ab = a * b;
    expect_vec_near(a ^ (b ^ c), {52, 25, -34});
    expect_vec_near(b * ac - c * ab, {52, 25, -34});
}

TEST(test_vec_cross, jacobi_identity)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    Vec<double, 3> c{-1, 0, 2};
    expect_vec_near((a ^ (b ^ c)) + (b ^ (c ^ a)) + (c ^ (a ^ b)), {0, 0, 0});
}


TEST(test_vec_norm, norm_of_2d_vector)
{
    Vec<double, 2> a{3, 4};
    EXPECT_NEAR(a.GetNorm(), 5, EPS);
}

TEST(test_vec_norm, norm_of_vector_with_negative_components)
{
    Vec<double, 2> a{-3, -4};
    EXPECT_NEAR(a.GetNorm(), 5, EPS);
}

TEST(test_vec_norm, norm_of_3d_vector)
{
    Vec<double, 3> a{1, 2, 3};
    EXPECT_NEAR(a.GetNorm(), std::sqrt(14.0), EPS);
}

TEST(test_vec_norm, norm_of_4d_vector)
{
    Vec<double, 4> a{1, 2, 2, 4};
    EXPECT_NEAR(a.GetNorm(), 5, EPS);
}

TEST(test_vec_norm, norm_of_zero_vector)
{
    Vec<double, 3> zero;
    EXPECT_NEAR(zero.GetNorm(), 0, EPS);
}

TEST(test_vec_norm, norm_of_unit_vector)
{
    Vec<double, 3> z{0, 0, 1};
    EXPECT_NEAR(z.GetNorm(), 1, EPS);
}

TEST(test_vec_norm, norm_of_scaled_vector)
{
    Vec<double, 3> a{1, 2, 3};
    EXPECT_NEAR((a * 3.0).GetNorm(), 3 * std::sqrt(14.0), EPS);
    EXPECT_NEAR((a * -3.0).GetNorm(), 3 * std::sqrt(14.0), EPS);
}

TEST(test_vec_norm, norm_is_homogeneous)
{
    Vec<double, 3> a{1, 2, 3};
    double k = -2.5;
    EXPECT_NEAR((a * k).GetNorm(), std::abs(k) * a.GetNorm(), EPS);
}

TEST(test_vec_norm, triangle_inequality)
{
    Vec<double, 3> a{1, 2, 3};
    Vec<double, 3> b{4, 5, 6};
    EXPECT_LE((a + b).GetNorm(), a.GetNorm() + b.GetNorm() + EPS);
}


TEST(test_vec_normalize, normalize_2d_vector)
{
    Vec<double, 2> a{3, 4};
    a.Normalize();
    expect_vec_near(a, {0.6, 0.8});
    EXPECT_NEAR(a.GetNorm(), 1, EPS);
}

TEST(test_vec_normalize, normalize_3d_vector)
{
    Vec<double, 3> a{1, 2, 3};
    double norm = std::sqrt(14.0);
    a.Normalize();
    expect_vec_near(a, {1 / norm, 2 / norm, 3 / norm});
    EXPECT_NEAR(a.GetNorm(), 1, EPS);
}

TEST(test_vec_normalize, normalize_vector_with_negative_components)
{
    Vec<double, 2> a{-3, -4};
    a.Normalize();
    expect_vec_near(a, {-0.6, -0.8});
}

TEST(test_vec_normalize, normalize_unit_vector_does_not_change_it)
{
    Vec<double, 3> z{0, 0, 1};
    z.Normalize();
    expect_vec_near(z, {0, 0, 1});
}

TEST(test_vec_normalize, normalize_is_idempotent)
{
    Vec<double, 3> a{1, 2, 3};
    a.Normalize();
    auto once = a;
    a.Normalize();
    expect_vec_near(a, {once[0], once[1], once[2]});
}

TEST(test_vec_normalize, normalize_preserves_direction)
{
    Vec<double, 3> a{1, 2, 3};
    double norm = a.GetNorm();
    a.Normalize();
    expect_vec_near(a * norm, {1, 2, 3});
}

TEST(test_vec_normalize, normalize_zero_vector_keeps_zero)
{
    Vec<double, 3> zero;
    zero.Normalize();
    expect_vec_near(zero, {0, 0, 0});
}