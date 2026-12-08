#pragma once

#include "../Mathlib/hdrs/Matrix.hpp"
#include "../Mathlib/hdrs/Vec.hpp"

class Camera
{
private:
    float _radius;
    float _omega;
    float _phi;
    Vec<float, 3> _target{0.0f, 0.0f, 0.0f};

public:
    Camera();
    Camera(float radius, float omega, float phi);

    void SetRadius(float radius);
    void SetOmega(float omega);
    void SetPhi(float phi);
    void SetTarget(const Vec<float, 3> &target);
    void RotatePhi(float deltaPhi);
    void RotateOmega(float deltaOmega);
    void Zoom(float coefficient);
    void Pan(float dx, float dy, float fov, int height);

    float GetRadius() const;
    float GetOmega() const;
    float GetPhi() const;
    Vec<float, 3> GetTarget() const;

    Matrix<float, 4, 4> GetViewMatrix() const;
    static Matrix<float, 4, 4> GetPerspective(float fovY, float aspect, float zNear, float zFar);
};