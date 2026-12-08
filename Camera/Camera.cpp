#include "Camera.hpp"
#include <algorithm>

Camera::Camera() : _radius(1.0f), _omega(0.0f), _phi(0.0f) {}

Camera::Camera(float radius, float omega, float phi) : _radius(radius), _omega(omega), _phi(phi) {}

void Camera::SetRadius(float radius) { _radius = radius; }

void Camera::SetOmega(float omega) { _omega = omega; }

void Camera::SetPhi(float phi) { _phi = phi; }

void Camera::SetTarget(const Vec<float, 3> &target) { _target = target; }

void Camera::RotatePhi(float deltaPhi)
{
    deltaPhi = deltaPhi * (3.14159265358979323846f / 180.0f);

    SetPhi(_phi + deltaPhi);
}

void Camera::RotateOmega(float deltaOmega)
{
    deltaOmega = deltaOmega * (3.14159265358979323846f / 180.0f);
    _omega += deltaOmega;
}

void Camera::Zoom(float coefficient)
{
    _radius *= coefficient;
}

void Camera::Pan(float dx, float dy, float fov, int height)
{
    if (height <= 0 )
    {
        throw std::logic_error("height must be positive");
    }
    
    fov *= (3.14159265358979323846f / 180.0f);
    float wop = (2 * _radius * std::tan(fov/2)) / height;

    float right = dx * wop;
    float up = dy * wop;

    Matrix<float, 4, 4> m = GetViewMatrix();
    Vec<float, 3> r = {m.GetElement(1, 1), m.GetElement(1, 2), m.GetElement(1, 3)};
    Vec<float, 3> u = {m.GetElement(2, 1), m.GetElement(2, 2), m.GetElement(2, 3)};
    r *= right;
    u *= up;

    _target += r * (-1);
    _target += u;
}

float Camera::GetRadius() const { return _radius; }

float Camera::GetOmega() const { return _omega; }

float Camera::GetPhi() const { return _phi; }

Vec<float, 3> Camera::GetTarget() const { return _target; }

Matrix<float, 4, 4> Camera::GetViewMatrix() const
{
    return Matrix<float, 4, 4>::GetTranslation(Vec<float, 3>{0.0f, 0.0f, -_radius}) *
       Matrix<float, 4, 4>::GetRotation(-_phi, Vec<float, 3>{1.0f, 0.0f, 0.0f}) *
       Matrix<float, 4, 4>::GetRotation(-_omega, Vec<float, 3>{0.0f, 1.0f, 0.0f}) *
       Matrix<float, 4, 4>::GetTranslation(Vec<float, 3>{-_target[0], -_target[1], -_target[2]});
}

Matrix<float, 4, 4> Camera::GetPerspective(float fovY, float aspect, float zNear, float zFar) 
{
    Matrix<float, 4, 4> res;

    fovY = fovY * (3.14159265358979323846f / 180.0f); // Convert degrees to radians
    float tanHalfFovy = std::tan(fovY / 2.0f);

    res.SetElement(1, 1, 1.0f / (aspect * tanHalfFovy));
    res.SetElement(2, 2, 1.0f / tanHalfFovy);
    res.SetElement(3, 3, (zFar + zNear) / (zNear - zFar));
    res.SetElement(4, 3, -1.0f);
    res.SetElement(3, 4, (2.0f * zFar * zNear) / (zNear - zFar));

    return res;
}