#pragma once
#include "scaleform/kernel/sf_arraystaticbuff.h"

namespace Scaleform { namespace Render { namespace Math2D { struct QuadCoord; }}}

namespace Scaleform {

namespace Render {

namespace Math2D {

struct CubicCurveCoord {
    float x1;  // 0x0
    float y1;  // 0x4
    float x2;  // 0x8
    float y2;  // 0xc
    float x3;  // 0x10
    float y3;  // 0x14
    float x4;  // 0x18
    float y4;  // 0x1c
};

struct QuadCoord {
    float cx;  // 0x0
    float cy;  // 0x4
    float ax;  // 0x8
    float ay;  // 0xc
};

class QuadCurvePath {
public:
    QuadCurvePath();
    void QuadTo(float, float, float, float);
    unsigned int GetQuadCount() const;
    const Scaleform::Render::Math2D::QuadCoord & GetQuad(unsigned int) const;
private:
    Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Math2D::QuadCoord, 32, 2> Quads;  // 0x0
};

}  // namespace Math2D

}  // namespace Render

}  // namespace Scaleform
