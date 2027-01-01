#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141bace40
// NiCamera::ScreenSpaceBoundBound   nicamera.cpp:255
namespace f4m_141bace50 {
struct CameraPoint {
    float x, y, z;

    CameraPoint(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
    CameraPoint() {}
    CameraPoint operator+(const CameraPoint& p) const {
        return CameraPoint(x + p.x, y + p.y, z + p.z);
    }
    CameraPoint operator-(const CameraPoint& p) const {
        return CameraPoint(x - p.x, y - p.y, z - p.z);
    }
    CameraPoint& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    float dot(const CameraPoint& p) const {
        return x * p.x + y * p.y + z * p.z;
    }
};

struct CameraRow {
    float value[4];

    void direction(CameraPoint& p) const {
        p.x = value[0];
        p.y = value[1];
        p.z = value[2];
    }

    float evaluate(const CameraPoint& point) const {
        return value[0] * point.x + value[1] * point.y +
               value[2] * point.z + value[3];
    }
};

struct CameraSphere {
    CameraPoint center;
    float radius;
};

struct CameraProjection {
    unsigned char sceneObject[0x70];
    CameraRow forward, up, right;
    CameraPoint translation;
    unsigned char sceneState[0x120 - 0xac];
    CameraRow matrix[4];
    float left, rightEdge, top, bottom, nearDepth, farDepth;
    bool orthographic;
};

void NiCamera_ScreenSpaceBoundBound(const CameraProjection& camera, const CameraSphere& bound,
                   CameraPoint& lower, CameraPoint& upper, float tolerance)
{
    const float radius = bound.radius;
    const CameraPoint center = bound.center;
    const CameraPoint delta = center - camera.translation;
    const float nearDepth = camera.nearDepth;
    const float reciprocal = 1.0f / (camera.farDepth - nearDepth);
    CameraPoint forward;
    camera.forward.direction(forward);
    const float depth = delta.dot(forward) - nearDepth;
    if (camera.orthographic) {
        lower.z = 0.0f;
        upper.z = 0.0f;
    } else {
        lower.z = (depth - radius) * reciprocal;
        upper.z = (depth + radius) * reciprocal;
    }

    auto clip = [](float& low, float& high, float minimum) {
        if (low < minimum) {
            low = minimum;
            if (high < minimum)
                high = minimum;
            else if (high > 1.0f)
                high = 1.0f;
        } else if (high > 1.0f) {
            high = 1.0f;
            if (low > 1.0f)
                low = 1.0f;
        }
    };
    auto project = [&](const CameraPoint& point, unsigned row, float& screen) {
        float w = camera.matrix[3].evaluate(point);
        if (w > tolerance) {
            screen = camera.matrix[row].evaluate(point) / w;
            return true;
        }
        return false;
    };
    CameraPoint horizontal;
    camera.right.direction(horizontal);
    horizontal *= radius;
    if (project(center - horizontal, 0, lower.x) &&
        project(center + horizontal, 0, upper.x)) {
        CameraPoint vertical;
        camera.up.direction(vertical);
        vertical *= radius;
        if (project(center - vertical, 1, lower.y) &&
            project(center + vertical, 1, upper.y)) {
            clip(lower.x, upper.x, -1.0f);
            clip(lower.y, upper.y, -1.0f);
            clip(lower.z, upper.z, 0.0f);
            return;
        }
    }
    lower.x = lower.y = -1.0f;
    upper.y = upper.x = 1.0f;
    clip(lower.z, upper.z, 0.0f);
}
}   // namespace f4m_141bace50
