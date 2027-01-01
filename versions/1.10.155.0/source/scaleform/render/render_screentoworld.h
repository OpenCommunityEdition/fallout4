#pragma once
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"

namespace Scaleform { namespace Render { template <class T> class Point3; template <class T> class Point; }}

namespace Scaleform {

namespace Render {

class ScreenToWorld {
public:
    ScreenToWorld();
    void SetNormalizedScreenCoords(float, float);
    void SetView(const Scaleform::Render::Matrix3x4<float> &);
    void SetProjection(const Scaleform::Render::Matrix4x4<float> &);
    void SetWorld(const Scaleform::Render::Matrix3x4<float> &);
    void GetWorldPoint(Scaleform::Render::Point3<float> *);
    void GetWorldPoint(Scaleform::Render::Point<float> *);
    Scaleform::Render::Point<float> GetLastWorldPoint() const;
private:
    void VectorMult(float *, const float *, const float *);
    void VectorMult(float *, const float *, float, float, float, float);
    void VectorInvHomog(float *);
    float Sx;  // 0x0
    float Sy;  // 0x4
    float LastX;  // 0x8
    float LastY;  // 0xc
    Scaleform::Render::Matrix4x4<float> MatProj;  // 0x10
    Scaleform::Render::Matrix3x4<float> MatView;  // 0x50
    Scaleform::Render::Matrix3x4<float> MatWorld;  // 0x80
    Scaleform::Render::Matrix4x4<float> MatInvProj;  // 0xb0
};

}  // namespace Render

}  // namespace Scaleform
