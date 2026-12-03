#include <gtest/gtest.h>
#include <cmath>
#include <array>
#include <initializer_list>
#include <stdexcept>
#include <Camera.hpp>

namespace
{
constexpr float EPS = 1e-4f;
constexpr float PI = 3.14159265358979323846f;

float rad(float degrees)
{
    return degrees * (PI / 180.0f);
}

std::array<float, 4> transform(const Matrix<float, 4, 4> &m, const std::array<float, 4> &v)
{
    std::array<float, 4> result{};
    for (int i = 1; i <= 4; i++)
    {
        for (int j = 1; j <= 4; j++)
        {
            result[i - 1] += m.GetElement(i, j) * v[j - 1];
        }
    }
    return result;
}

std::array<float, 4> transform_point(const Matrix<float, 4, 4> &m, float x, float y, float z)
{
    return transform(m, {x, y, z, 1.0f});
}

void expect_matrix_near(const Matrix<float, 4, 4> &actual, std::initializer_list<float> expected)
{
    auto value = expected.begin();
    for (int i = 1; i <= 4; i++)
    {
        for (int j = 1; j <= 4; j++)
        {
            EXPECT_NEAR(actual.GetElement(i, j), *value, EPS) << "element (" << i << ", " << j << ")";
            ++value;
        }
    }
}

template <std::size_t N>
void expect_vec_near(const Vec<float, N> &actual, std::initializer_list<float> expected)
{
    auto value = expected.begin();
    for (int i = 0; i < static_cast<int>(N); i++)
    {
        EXPECT_NEAR(actual[i], *value, EPS) << "component " << i;
        ++value;
    }
}

Vec<float, 3> camera_right(const Matrix<float, 4, 4> &view)
{
    return {view.GetElement(1, 1), view.GetElement(1, 2), view.GetElement(1, 3)};
}

Vec<float, 3> camera_up(const Matrix<float, 4, 4> &view)
{
    return {view.GetElement(2, 1), view.GetElement(2, 2), view.GetElement(2, 3)};
}

Vec<float, 3> camera_back(const Matrix<float, 4, 4> &view)
{
    return {view.GetElement(3, 1), view.GetElement(3, 2), view.GetElement(3, 3)};
}


Vec<float, 3> expected_eye(const Camera &camera)
{
    float r = camera.GetRadius();
    float w = camera.GetOmega();
    float p = camera.GetPhi();
    Vec<float, 3> eye = camera.GetTarget();
    Vec<float, 3> offset{r * std::sin(w) * std::cos(p), -r * std::sin(p), r * std::cos(w) * std::cos(p)};
    eye += offset;
    return eye;
}
}


TEST(test_camera_rotation, rotate_phi_converts_degrees_to_radians)
{
    Camera camera;
    camera.RotatePhi(90.0f);
    EXPECT_NEAR(camera.GetPhi(), PI / 2, EPS);
}

TEST(test_camera_rotation, rotate_omega_converts_degrees_to_radians)
{
    Camera camera;
    camera.RotateOmega(180.0f);
    EXPECT_NEAR(camera.GetOmega(), PI, EPS);
}

TEST(test_camera_rotation, rotate_phi_accumulates)
{
    Camera camera;
    camera.RotatePhi(30.0f);
    camera.RotatePhi(60.0f);
    EXPECT_NEAR(camera.GetPhi(), rad(90.0f), EPS);
}

TEST(test_camera_rotation, rotate_omega_accumulates)
{
    Camera camera;
    camera.RotateOmega(10.0f);
    camera.RotateOmega(20.0f);
    camera.RotateOmega(30.0f);
    EXPECT_NEAR(camera.GetOmega(), rad(60.0f), EPS);
}

TEST(test_camera_rotation, rotate_phi_by_negative_angle)
{
    Camera camera;
    camera.RotatePhi(-45.0f);
    EXPECT_NEAR(camera.GetPhi(), rad(-45.0f), EPS);
}

TEST(test_camera_rotation, rotate_omega_by_negative_angle)
{
    Camera camera(1.0f, rad(90.0f), 0.0f);
    camera.RotateOmega(-90.0f);
    EXPECT_NEAR(camera.GetOmega(), 0.0f, EPS);
}

TEST(test_camera_rotation, rotate_by_zero_changes_nothing)
{
    Camera camera(2.0f, rad(15.0f), rad(25.0f));
    camera.RotatePhi(0.0f);
    camera.RotateOmega(0.0f);
    EXPECT_NEAR(camera.GetPhi(), rad(25.0f), EPS);
    EXPECT_NEAR(camera.GetOmega(), rad(15.0f), EPS);
}

TEST(test_camera_rotation, full_turn_is_two_pi_without_wrapping)
{
    Camera camera;
    for (int i = 0; i < 4; i++)
    {
        camera.RotateOmega(90.0f);
    }
    EXPECT_NEAR(camera.GetOmega(), 2 * PI, EPS); // нормализации углов нет
}

TEST(test_camera_rotation, rotation_of_one_axis_does_not_affect_another)
{
    Camera camera;
    camera.RotatePhi(45.0f);
    EXPECT_NEAR(camera.GetOmega(), 0.0f, EPS);
    camera.RotateOmega(30.0f);
    EXPECT_NEAR(camera.GetPhi(), rad(45.0f), EPS);
}

TEST(test_camera_rotation, rotation_does_not_change_radius_and_target)
{
    Camera camera(3.0f, 0.0f, 0.0f);
    camera.SetTarget(Vec<float, 3>{1.0f, 2.0f, 3.0f});
    camera.RotatePhi(20.0f);
    camera.RotateOmega(-40.0f);
    EXPECT_NEAR(camera.GetRadius(), 3.0f, EPS);
    expect_vec_near(camera.GetTarget(), {1.0f, 2.0f, 3.0f});
}


TEST(test_camera_zoom, zoom_multiplies_radius)
{
    Camera camera(2.0f, 0.0f, 0.0f);
    camera.Zoom(3.0f);
    EXPECT_NEAR(camera.GetRadius(), 6.0f, EPS);
}

TEST(test_camera_zoom, zoom_by_one_keeps_radius)
{
    Camera camera(2.5f, 0.0f, 0.0f);
    camera.Zoom(1.0f);
    EXPECT_NEAR(camera.GetRadius(), 2.5f, EPS);
}

TEST(test_camera_zoom, zoom_by_half_halves_radius)
{
    Camera camera(4.0f, 0.0f, 0.0f);
    camera.Zoom(0.5f);
    EXPECT_NEAR(camera.GetRadius(), 2.0f, EPS);
}

TEST(test_camera_zoom, several_zooms_multiply_coefficients)
{
    Camera camera(2.0f, 0.0f, 0.0f);
    camera.Zoom(2.0f);
    camera.Zoom(3.0f);
    EXPECT_NEAR(camera.GetRadius(), 12.0f, EPS);
}

TEST(test_camera_zoom, zoom_does_not_change_angles_and_target)
{
    Camera camera(2.0f, rad(10.0f), rad(20.0f));
    camera.SetTarget(Vec<float, 3>{1.0f, -1.0f, 2.0f});
    camera.Zoom(0.25f);
    EXPECT_NEAR(camera.GetOmega(), rad(10.0f), EPS);
    EXPECT_NEAR(camera.GetPhi(), rad(20.0f), EPS);
    expect_vec_near(camera.GetTarget(), {1.0f, -1.0f, 2.0f});
}

TEST(test_camera_zoom, zoom_changes_distance_in_view_matrix)
{
    Camera camera(2.0f, rad(30.0f), rad(-15.0f));
    camera.SetTarget(Vec<float, 3>{1.0f, 2.0f, 3.0f});
    camera.Zoom(2.0f);
    auto point = transform_point(camera.GetViewMatrix(), 1.0f, 2.0f, 3.0f);
    EXPECT_NEAR(point[0], 0.0f, EPS);
    EXPECT_NEAR(point[1], 0.0f, EPS);
    EXPECT_NEAR(point[2], -4.0f, EPS);
}

TEST(test_camera_zoom, non_positive_coefficient_is_not_validated)
{
    Camera camera(2.0f, 0.0f, 0.0f);
    camera.Zoom(0.0f);
    EXPECT_NEAR(camera.GetRadius(), 0.0f, EPS);
    camera.Zoom(-1.0f);
    EXPECT_NEAR(camera.GetRadius(), 0.0f, EPS);
}


TEST(test_camera_pan, pan_moves_target_against_right_axis)
{
    Camera camera; 
    camera.Pan(10, 0, 90.0f, 100); 
    expect_vec_near(camera.GetTarget(), {-0.2f, 0.0f, 0.0f});
}

TEST(test_camera_pan, pan_moves_target_along_up_axis)
{
    Camera camera;
    camera.Pan(0, 10, 90.0f, 100);
    expect_vec_near(camera.GetTarget(), {0.0f, 0.2f, 0.0f});
}

TEST(test_camera_pan, pan_along_both_axes)
{
    Camera camera;
    camera.Pan(10, -5, 90.0f, 100);
    expect_vec_near(camera.GetTarget(), {-0.2f, -0.1f, 0.0f});
}

TEST(test_camera_pan, pan_by_zero_changes_nothing)
{
    Camera camera(2.0f, rad(10.0f), rad(20.0f));
    camera.SetTarget(Vec<float, 3>{1.0f, 2.0f, 3.0f});
    camera.Pan(0, 0, 60.0f, 480);
    expect_vec_near(camera.GetTarget(), {1.0f, 2.0f, 3.0f});
}

TEST(test_camera_pan, pan_is_additive)
{
    Camera first(2.0f, rad(20.0f), rad(10.0f));
    Camera second = first;
    first.Pan(10, 5, 60.0f, 400);
    first.Pan(-3, 7, 60.0f, 400);
    second.Pan(7, 12, 60.0f, 400);
    auto a = first.GetTarget();
    auto b = second.GetTarget();
    for (int i = 0; i < 3; i++)
    {
        EXPECT_NEAR(a[i], b[i], EPS) << "component " << i;
    }
}

TEST(test_camera_pan, pan_scales_with_radius)
{
    Camera camera(5.0f, 0.0f, 0.0f);
    camera.Pan(10, 0, 90.0f, 100);
    expect_vec_near(camera.GetTarget(), {-1.0f, 0.0f, 0.0f});
}

TEST(test_camera_pan, pan_scales_with_fov)
{
    Camera camera;
    camera.Pan(10, 0, 60.0f, 100); 
    float expected = -10.0f * 2.0f * std::tan(rad(60.0f) / 2) / 100.0f;
    expect_vec_near(camera.GetTarget(), {expected, 0.0f, 0.0f});
}

TEST(test_camera_pan, pan_inversely_proportional_to_height)
{
    Camera camera;
    camera.Pan(10, 0, 90.0f, 200);
    expect_vec_near(camera.GetTarget(), {-0.1f, 0.0f, 0.0f});
}

TEST(test_camera_pan, pan_follows_yaw_rotated_axes)
{
    Camera camera;
    camera.RotateOmega(90.0f);
    camera.Pan(10, 0, 90.0f, 100);
    expect_vec_near(camera.GetTarget(), {0.0f, 0.0f, 0.2f});
}

TEST(test_camera_pan, pan_follows_pitch_rotated_axes)
{
    Camera camera;
    camera.RotatePhi(90.0f); 
    camera.Pan(0, 10, 90.0f, 100);
    expect_vec_near(camera.GetTarget(), {0.0f, 0.0f, 0.2f});
}

TEST(test_camera_pan, pan_does_not_change_radius_and_angles)
{
    Camera camera(2.0f, rad(15.0f), rad(25.0f));
    camera.Pan(20, -30, 60.0f, 480);
    EXPECT_NEAR(camera.GetRadius(), 2.0f, EPS);
    EXPECT_NEAR(camera.GetOmega(), rad(15.0f), EPS);
    EXPECT_NEAR(camera.GetPhi(), rad(25.0f), EPS);
}

TEST(test_camera_pan, pan_throws_on_zero_height)
{
    Camera camera;
    EXPECT_THROW(camera.Pan(1, 1, 90.0f, 0), std::logic_error);
}

TEST(test_camera_pan, pan_throws_on_negative_height)
{
    Camera camera;
    EXPECT_THROW(camera.Pan(1, 1, 90.0f, -10), std::logic_error);
}

TEST(test_camera_pan, pan_does_not_change_state_on_throw)
{
    Camera camera(2.0f, rad(15.0f), rad(25.0f));
    camera.SetTarget(Vec<float, 3>{1.0f, 2.0f, 3.0f});
    EXPECT_THROW(camera.Pan(10, 10, 60.0f, 0), std::logic_error);
    expect_vec_near(camera.GetTarget(), {1.0f, 2.0f, 3.0f});
    EXPECT_NEAR(camera.GetRadius(), 2.0f, EPS);
}


TEST(test_camera_view_matrix, default_view_is_translation_by_minus_radius)
{
    Camera camera;
    expect_matrix_near(camera.GetViewMatrix(), {1, 0, 0, 0,
                                                0, 1, 0, 0,
                                                0, 0, 1, -1,
                                                0, 0, 0, 1});
}

TEST(test_camera_view_matrix, view_translation_depends_on_radius)
{
    Camera camera(5.0f, 0.0f, 0.0f);
    expect_matrix_near(camera.GetViewMatrix(), {1, 0, 0, 0,
                                                0, 1, 0, 0,
                                                0, 0, 1, -5,
                                                0, 0, 0, 1});
}

TEST(test_camera_view_matrix, view_with_target_only)
{
    Camera camera;
    camera.SetTarget(Vec<float, 3>{1.0f, 2.0f, 3.0f});
    expect_matrix_near(camera.GetViewMatrix(), {1, 0, 0, -1,
                                                0, 1, 0, -2,
                                                0, 0, 1, -4,
                                                0, 0, 0, 1});
}

TEST(test_camera_view_matrix, view_with_yaw_90_degrees)
{
    Camera camera(2.0f, rad(90.0f), 0.0f);
    expect_matrix_near(camera.GetViewMatrix(), {0, 0, -1, 0,
                                                0, 1, 0, 0,
                                                1, 0, 0, -2,
                                                0, 0, 0, 1});
}

TEST(test_camera_view_matrix, view_with_pitch_90_degrees)
{
    Camera camera(1.0f, 0.0f, rad(90.0f));
    expect_matrix_near(camera.GetViewMatrix(), {1, 0, 0, 0,
                                                0, 0, 1, 0,
                                                0, -1, 0, -1,
                                                0, 0, 0, 1});
}

TEST(test_camera_view_matrix, view_maps_target_to_minus_radius_on_z)
{
    Camera camera(3.0f, rad(30.0f), rad(45.0f));
    camera.SetTarget(Vec<float, 3>{1.0f, 2.0f, 3.0f});
    auto point = transform_point(camera.GetViewMatrix(), 1.0f, 2.0f, 3.0f);
    EXPECT_NEAR(point[0], 0.0f, EPS);
    EXPECT_NEAR(point[1], 0.0f, EPS);
    EXPECT_NEAR(point[2], -3.0f, EPS);
    EXPECT_NEAR(point[3], 1.0f, EPS);
}

TEST(test_camera_view_matrix, view_maps_eye_to_origin)
{
    Camera camera(4.0f, rad(35.0f), rad(-20.0f));
    camera.SetTarget(Vec<float, 3>{1.0f, -2.0f, 3.0f});
    auto eye = expected_eye(camera);
    auto point = transform_point(camera.GetViewMatrix(), eye[0], eye[1], eye[2]);
    EXPECT_NEAR(point[0], 0.0f, EPS);
    EXPECT_NEAR(point[1], 0.0f, EPS);
    EXPECT_NEAR(point[2], 0.0f, EPS);
    EXPECT_NEAR(point[3], 1.0f, EPS);
}

TEST(test_camera_view_matrix, eye_distance_to_target_equals_radius)
{
    Camera camera(4.0f, rad(35.0f), rad(-20.0f));
    camera.SetTarget(Vec<float, 3>{1.0f, -2.0f, 3.0f});
    auto eye = expected_eye(camera);
    auto target = camera.GetTarget();
    Vec<float, 3> difference = eye - target;
    EXPECT_NEAR(difference.GetNorm(), camera.GetRadius(), EPS);
}

TEST(test_camera_view_matrix, rotation_part_is_orthonormal)
{
    Camera camera(3.0f, rad(25.0f), rad(-40.0f));
    auto view = camera.GetViewMatrix();
    auto r = camera_right(view);
    auto u = camera_up(view);
    auto b = camera_back(view);
    EXPECT_NEAR(r * r, 1.0f, EPS);
    EXPECT_NEAR(u * u, 1.0f, EPS);
    EXPECT_NEAR(b * b, 1.0f, EPS);
    EXPECT_NEAR(r * u, 0.0f, EPS);
    EXPECT_NEAR(r * b, 0.0f, EPS);
    EXPECT_NEAR(u * b, 0.0f, EPS);
}

TEST(test_camera_view_matrix, rotation_part_is_right_handed)
{
    Camera camera(3.0f, rad(25.0f), rad(-40.0f));
    auto view = camera.GetViewMatrix();
    expect_vec_near(camera_right(view) ^ camera_up(view),
                    {camera_back(view)[0], camera_back(view)[1], camera_back(view)[2]});
}

TEST(test_camera_view_matrix, back_axis_points_from_target_to_eye)
{
    Camera camera(4.0f, rad(35.0f), rad(-20.0f));
    camera.SetTarget(Vec<float, 3>{1.0f, -2.0f, 3.0f});
    auto eye = expected_eye(camera);
    auto target = camera.GetTarget();
    Vec<float, 3> direction = eye - target;
    direction *= 1.0f / camera.GetRadius();
    expect_vec_near(camera_back(camera.GetViewMatrix()), {direction[0], direction[1], direction[2]});
}

TEST(test_camera_view_matrix, view_matches_analytic_formula)
{
    Camera camera(3.0f, rad(25.0f), rad(-40.0f));
    Vec<float, 3> target{1.5f, -2.0f, 0.5f};
    camera.SetTarget(target);

    float cw = std::cos(camera.GetOmega());
    float sw = std::sin(camera.GetOmega());
    float cp = std::cos(camera.GetPhi());
    float sp = std::sin(camera.GetPhi());
    float rotation[3][3] = {{cw, 0.0f, -sw},
                            {sp * sw, cp, sp * cw},
                            {cp * sw, -sp, cp * cw}};

    auto view = camera.GetViewMatrix();
    for (int i = 1; i <= 3; i++)
    {
        for (int j = 1; j <= 3; j++)
        {
            EXPECT_NEAR(view.GetElement(i, j), rotation[i - 1][j - 1], EPS);
        }
        float translation = -(rotation[i - 1][0] * target[0] +
                              rotation[i - 1][1] * target[1] +
                              rotation[i - 1][2] * target[2]);
        if (i == 3)
        {
            translation -= camera.GetRadius();
        }
        EXPECT_NEAR(view.GetElement(i, 4), translation, EPS);
        EXPECT_NEAR(view.GetElement(4, i), 0.0f, EPS);
    }
    EXPECT_NEAR(view.GetElement(4, 4), 1.0f, EPS);
}

TEST(test_camera_view_matrix, target_stays_centered_after_all_operations)
{
    Camera camera(2.0f, 0.0f, 0.0f);
    camera.RotateOmega(37.0f);
    camera.RotatePhi(-12.0f);
    camera.Zoom(2.5f);
    camera.Pan(4, -6, 70.0f, 600);
    auto target = camera.GetTarget();
    auto point = transform_point(camera.GetViewMatrix(), target[0], target[1], target[2]);
    EXPECT_NEAR(point[0], 0.0f, EPS);
    EXPECT_NEAR(point[1], 0.0f, EPS);
    EXPECT_NEAR(point[2], -camera.GetRadius(), EPS);
}


TEST(test_camera_perspective, perspective_90_fov_square_aspect)
{
    auto projection = Camera::GetPerspective(90.0f, 1.0f, 1.0f, 100.0f);
    expect_matrix_near(projection, {1, 0, 0, 0,
                                    0, 1, 0, 0,
                                    0, 0, -101.0f / 99.0f, -200.0f / 99.0f,
                                    0, 0, -1, 0});
}

TEST(test_camera_perspective, aspect_divides_x_scale)
{
    auto projection = Camera::GetPerspective(90.0f, 2.0f, 1.0f, 100.0f);
    EXPECT_NEAR(projection.GetElement(1, 1), 0.5f, EPS);
    EXPECT_NEAR(projection.GetElement(2, 2), 1.0f, EPS);
    EXPECT_NEAR(projection.GetElement(1, 1) * 2.0f, projection.GetElement(2, 2), EPS);
}

TEST(test_camera_perspective, perspective_60_fov_scale)
{
    auto projection = Camera::GetPerspective(60.0f, 1.0f, 1.0f, 100.0f);
    float expected = 1.0f / std::tan(rad(60.0f) / 2);
    EXPECT_NEAR(projection.GetElement(1, 1), expected, EPS);
    EXPECT_NEAR(projection.GetElement(2, 2), expected, EPS);
}

TEST(test_camera_perspective, smaller_fov_increases_scale)
{
    auto narrow = Camera::GetPerspective(30.0f, 1.0f, 1.0f, 100.0f);
    auto wide = Camera::GetPerspective(60.0f, 1.0f, 1.0f, 100.0f);
    EXPECT_GT(narrow.GetElement(2, 2), wide.GetElement(2, 2));
}

TEST(test_camera_perspective, near_plane_center_maps_to_ndc_minus_one)
{
    auto projection = Camera::GetPerspective(60.0f, 1.5f, 1.0f, 100.0f);
    auto clip = transform_point(projection, 0.0f, 0.0f, -1.0f);
    ASSERT_NEAR(clip[3], 1.0f, EPS);
    EXPECT_NEAR(clip[2] / clip[3], -1.0f, EPS);
}

TEST(test_camera_perspective, far_plane_center_maps_to_ndc_plus_one)
{
    auto projection = Camera::GetPerspective(60.0f, 1.5f, 1.0f, 100.0f);
    auto clip = transform_point(projection, 0.0f, 0.0f, -100.0f);
    ASSERT_NEAR(clip[3], 100.0f, 1e-2f);
    EXPECT_NEAR(clip[2] / clip[3], 1.0f, EPS);
}

TEST(test_camera_perspective, clip_w_equals_minus_view_z)
{
    auto projection = Camera::GetPerspective(60.0f, 1.5f, 1.0f, 100.0f);
    auto clip = transform_point(projection, 0.3f, -0.7f, -5.0f);
    EXPECT_NEAR(clip[3], 5.0f, EPS);
}

TEST(test_camera_perspective, right_edge_of_near_plane_maps_to_ndc_one)
{
    float fov = 60.0f;
    float aspect = 1.5f;
    float near_plane = 0.5f;
    auto projection = Camera::GetPerspective(fov, aspect, near_plane, 100.0f);
    float x = aspect * std::tan(rad(fov) / 2) * near_plane;
    auto clip = transform_point(projection, x, 0.0f, -near_plane);
    EXPECT_NEAR(clip[0] / clip[3], 1.0f, EPS);
}

TEST(test_camera_perspective, top_edge_of_near_plane_maps_to_ndc_one)
{
    float fov = 60.0f;
    float near_plane = 0.5f;
    auto projection = Camera::GetPerspective(fov, 1.5f, near_plane, 100.0f);
    float y = std::tan(rad(fov) / 2) * near_plane;
    auto clip = transform_point(projection, 0.0f, y, -near_plane);
    EXPECT_NEAR(clip[1] / clip[3], 1.0f, EPS);
}

TEST(test_camera_perspective, ndc_is_symmetric_for_opposite_points)
{
    auto projection = Camera::GetPerspective(60.0f, 1.5f, 1.0f, 100.0f);
    auto first = transform_point(projection, 0.3f, -0.4f, -5.0f);
    auto second = transform_point(projection, -0.3f, 0.4f, -5.0f);
    EXPECT_NEAR(first[0] / first[3], -second[0] / second[3], EPS);
    EXPECT_NEAR(first[1] / first[3], -second[1] / second[3], EPS);
}

TEST(test_camera_perspective, depth_is_monotonic_between_planes)
{
    auto projection = Camera::GetPerspective(60.0f, 1.5f, 1.0f, 100.0f);
    auto near_clip = transform_point(projection, 0.0f, 0.0f, -1.0f);
    auto middle_clip = transform_point(projection, 0.0f, 0.0f, -10.0f);
    auto far_clip = transform_point(projection, 0.0f, 0.0f, -100.0f);
    float near_ndc = near_clip[2] / near_clip[3];
    float middle_ndc = middle_clip[2] / middle_clip[3];
    float far_ndc = far_clip[2] / far_clip[3];
    EXPECT_LT(near_ndc, middle_ndc);
    EXPECT_LT(middle_ndc, far_ndc);
    EXPECT_NEAR(middle_ndc, 8.18181818f / 10.0f, 1e-3f);
}

TEST(test_camera_perspective, view_and_projection_chain_keeps_target_on_axis)
{
    Camera camera(5.0f, rad(20.0f), rad(-10.0f));
    camera.SetTarget(Vec<float, 3>{1.0f, 2.0f, 3.0f});
    auto projection = Camera::GetPerspective(60.0f, 1.5f, 0.1f, 100.0f);
    auto view = camera.GetViewMatrix();
    auto in_view = transform_point(view, 1.0f, 2.0f, 3.0f);
    auto clip = transform_point(projection, in_view[0], in_view[1], in_view[2]);
    ASSERT_NEAR(clip[3], 5.0f, EPS);
    EXPECT_NEAR(clip[0] / clip[3], 0.0f, EPS);
    EXPECT_NEAR(clip[1] / clip[3], 0.0f, EPS);
}