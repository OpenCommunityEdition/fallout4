#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_gradients.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_matrix2x4.h"

namespace Scaleform { namespace Render { class GradientData; class Image; class ShapeDataInterface; struct ComplexFill; struct DashArray; struct FillStyleType; struct ShapePosInfo; struct StrokeStyleType; }}

namespace Scaleform {

namespace Render {

struct ShapePosInfo {
    ShapePosInfo(unsigned int auiValue) :
        Pos(auiValue),
        StartX(0),
        StartY(0),
        LastX(0),
        LastY(0),
        FillBase(0),
        StrokeBase(0),
        NumFillBits(0),
        NumStrokeBits(0),
        Fill0(0),
        Fill1(0),
        Stroke(0),
        Sfactor(1.0f),
        Initialized(false) {
    }
    ShapePosInfo() :
        Pos(0),
        StartX(0),
        StartY(0),
        LastX(0),
        LastY(0),
        FillBase(0),
        StrokeBase(0),
        NumFillBits(0),
        NumStrokeBits(0),
        Fill0(0),
        Fill1(0),
        Stroke(0),
        Sfactor(1.0f),
        Initialized(false) {
    }
    unsigned int Pos;  // 0x0
    int StartX;  // 0x4
    int StartY;  // 0x8
    int LastX;  // 0xc
    int LastY;  // 0x10
    unsigned int FillBase;  // 0x14
    unsigned int StrokeBase;  // 0x18
    unsigned int NumFillBits;  // 0x1c
    unsigned int NumStrokeBits;  // 0x20
    unsigned int Fill0;  // 0x24
    unsigned int Fill1;  // 0x28
    unsigned int Stroke;  // 0x2c
    float Sfactor;  // 0x30
    bool Initialized;  // 0x34
};

enum ShapePathType {
    Shape_NewPath = 1,
    Shape_NewLayer,
    Shape_EndShape = 0,
};

enum PathEdgeType {
    Edge_LineTo = 1,
    Edge_QuadTo,
    Edge_CubicTo,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6,
};

enum StrokeStyleFlags {
    StrokeFlag_StrokeHinting = 1,
    StrokeScaling_Normal = 0,
    StrokeScaling_Horizontal = 2,
    StrokeScaling_Vertical = 4,
    StrokeScaling_None = 6,
    StrokeScaling_Mask = 6,
    StrokeFlag_ComplexFill = 8,
    StrokeJoin_Round = 0,
    StrokeJoin_Bevel = 16,
    StrokeJoin_Miter = 32,
    StrokeJoin_Mask = 48,
    StrokeCap_Round = 0,
    StrokeCap_None = 64,
    StrokeCap_Square = 128,
    StrokeCap_Mask = 192,
    StrokeEndCap_Round = 0,
    StrokeEndCap_None = 256,
    StrokeEndCap_Square = 512,
    StrokeEndCap_Mask = 768,
};

struct ComplexFill : public Scaleform::RefCountBase<Scaleform::Render::ComplexFill, 71> {
    ComplexFill() : BindIndex(~0u) { }
    ComplexFill(const ComplexFill &other) :
        pImage(other.pImage), pGradient(other.pGradient), ImageMatrix(other.ImageMatrix), FillMode(other.FillMode),
        BindIndex(other.BindIndex) { }

    Scaleform::Ptr<Scaleform::Render::Image> pImage;  // 0x10
    Scaleform::Ptr<Scaleform::Render::GradientData> pGradient;  // 0x18
    Scaleform::Render::Matrix2x4<float> ImageMatrix;  // 0x20
    Scaleform::Render::ImageFillMode FillMode;  // 0x40
    unsigned int BindIndex;  // 0x44
};

struct FillStyleType {
    unsigned long Color;  // 0x0
    Scaleform::Ptr<Scaleform::Render::ComplexFill> pFill;  // 0x8
};

struct DashArray : public Scaleform::RefCountBase<Scaleform::Render::DashArray, 71> {
    DashArray(float, float, float, float, float, float, float, float);
    DashArray();
    float Dashes[16];  // 0x10
    float DashStart;  // 0x50
    unsigned int DashCount;  // 0x54
};

struct StrokeStyleType {
    float Width;  // 0x0
    float Units;  // 0x4
    unsigned int Flags;  // 0x8
    float Miter;  // 0xc
    unsigned long Color;  // 0x10
    Scaleform::Ptr<Scaleform::Render::ComplexFill> pFill;  // 0x18
    Scaleform::Ptr<Scaleform::Render::DashArray> pDashes;  // 0x20
};

class ShapeDataInterface : public Scaleform::RefCountBase<Scaleform::Render::ShapeDataInterface, 71> {
public:
    virtual bool IsEmpty() const { return false; }
    virtual unsigned int GetFillStyleCount() const = 0;
    virtual unsigned int GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned int, Scaleform::Render::FillStyleType *) const = 0;
    virtual void GetStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType *) const = 0;
    virtual unsigned int GetStartingPos() const = 0;
    virtual void Rewind() const {}
    virtual Scaleform::Render::ShapePathType ReadPathInfo(Scaleform::Render::ShapePosInfo *, float *, unsigned int *) const = 0;
    virtual Scaleform::Render::PathEdgeType ReadEdge(Scaleform::Render::ShapePosInfo *, float *) const = 0;
    virtual void SkipPathData(ShapePosInfo *pos) const {
        float coord[Edge_MaxCoord];
        while (ReadEdge(pos, coord) != Edge_EndPath) {
        }
    }
    unsigned CountPathEdges(ShapePosInfo *pos) const {
        float coord[Edge_MaxCoord];
        unsigned count = 0;
        while (ReadEdge(pos, coord) != Edge_EndPath)
            count++;
        return count;
    }
};

}  // namespace Render

}  // namespace Scaleform
