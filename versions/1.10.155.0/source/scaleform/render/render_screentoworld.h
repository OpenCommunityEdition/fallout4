#pragma once
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"

namespace Scaleform { namespace Render { template <class T> class Point3; template <class T> class Point; }}

namespace Scaleform {

namespace Render {

class ScreenToWorld {
public:
    ScreenToWorld();
    void SetNormalizedScreenCoords(float afValue, float afValue2) {
        Sx = afValue;
        Sy = -afValue2;
    }
    void SetView(const Scaleform::Render::Matrix3x4<float> &arMatrix3x4) {
        MatView.M[0][0] = arMatrix3x4.M[0][0];
        MatView.M[0][1] = arMatrix3x4.M[0][1];
        MatView.M[0][2] = arMatrix3x4.M[0][2];
        MatView.M[0][3] = arMatrix3x4.M[0][3];
        MatView.M[1][0] = arMatrix3x4.M[1][0];
        MatView.M[1][1] = arMatrix3x4.M[1][1];
        MatView.M[1][2] = arMatrix3x4.M[1][2];
        MatView.M[1][3] = arMatrix3x4.M[1][3];
        MatView.M[2][0] = arMatrix3x4.M[2][0];
        MatView.M[2][1] = arMatrix3x4.M[2][1];
        MatView.M[2][2] = arMatrix3x4.M[2][2];
        MatView.M[2][3] = arMatrix3x4.M[2][3];
    }
    void SetProjection(const Scaleform::Render::Matrix4x4<float> &arMatrix4x4) {
        MatProj.M[0][0] = arMatrix4x4.M[0][0];
        MatProj.M[0][1] = arMatrix4x4.M[0][1];
        MatProj.M[0][2] = arMatrix4x4.M[0][2];
        MatProj.M[0][3] = arMatrix4x4.M[0][3];
        MatProj.M[1][0] = arMatrix4x4.M[1][0];
        MatProj.M[1][1] = arMatrix4x4.M[1][1];
        MatProj.M[1][2] = arMatrix4x4.M[1][2];
        MatProj.M[1][3] = arMatrix4x4.M[1][3];
        MatProj.M[2][0] = arMatrix4x4.M[2][0];
        MatProj.M[2][1] = arMatrix4x4.M[2][1];
        MatProj.M[2][2] = arMatrix4x4.M[2][2];
        MatProj.M[2][3] = arMatrix4x4.M[2][3];
        MatProj.M[3][0] = arMatrix4x4.M[3][0];
        MatProj.M[3][1] = arMatrix4x4.M[3][1];
        MatProj.M[3][2] = arMatrix4x4.M[3][2];
        MatProj.M[3][3] = arMatrix4x4.M[3][3];
    }
    void SetWorld(const Scaleform::Render::Matrix3x4<float> &arMatrix3x4) {
        MatWorld.M[0][0] = arMatrix3x4.M[0][0];
        MatWorld.M[0][1] = arMatrix3x4.M[0][1];
        MatWorld.M[0][2] = arMatrix3x4.M[0][2];
        MatWorld.M[0][3] = arMatrix3x4.M[0][3];
        MatWorld.M[1][0] = arMatrix3x4.M[1][0];
        MatWorld.M[1][1] = arMatrix3x4.M[1][1];
        MatWorld.M[1][2] = arMatrix3x4.M[1][2];
        MatWorld.M[1][3] = arMatrix3x4.M[1][3];
        MatWorld.M[2][0] = arMatrix3x4.M[2][0];
        MatWorld.M[2][1] = arMatrix3x4.M[2][1];
        MatWorld.M[2][2] = arMatrix3x4.M[2][2];
        MatWorld.M[2][3] = arMatrix3x4.M[2][3];
    }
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
