#pragma once
#include "scaleform/gfx/gfx_streamcontext.h"
#include "scaleform/gfx/gfx_tags.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_shapedatadefs.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace GFx { class FillStyleSwfReader; class LoadProcess; class PathAllocator; class ShapeDataBase; class ShapeSwfReader; class StrokeStyleSwfReader; }}
namespace Scaleform { namespace Render { struct FillStyleType; struct ShapePosInfo; struct StrokeStyleType; }}

namespace Scaleform {

namespace GFx {

class FillStyleSwfReader {
public:
    enum FillFlagConstants {
        FF_LinearRGB = 1,
        FF_HasAlpha,
    };
    FillStyleSwfReader(Scaleform::Render::FillStyleType &);
    bool HasTextureFill() const;
    bool NeedsResolving() const;
    void Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType);
private:
    Scaleform::GFx::FillStyleSwfReader & operator=(const Scaleform::GFx::FillStyleSwfReader &);
    Scaleform::Render::FillStyleType & FillStyle;  // 0x0
};

class StrokeStyleSwfReader {
public:
    enum Style {
        LineFlag_StrokeHinting = 1,
        LineScaling_Normal = 0,
        LineScaling_Horizontal = 2,
        LineScaling_Vertical = 4,
        LineScaling_None = 6,
        LineScaling_Mask = 6,
        LineFlag_ComplexFill = 8,
        LineJoin_Round = 0,
        LineJoin_Bevel = 16,
        LineJoin_Miter = 32,
        LineJoin_Mask = 48,
        LineCap_Round = 0,
        LineCap_None = 64,
        LineCap_Square = 128,
        LineCap_Mask = 192,
        LineEndCap_Round = 0,
        LineEndCap_None = 256,
        LineEndCap_Square = 512,
        LineEndCap_Mask = 768,
        LineEndCap_ShiftToCap = 2,
    };
    StrokeStyleSwfReader(Scaleform::Render::StrokeStyleType &);
    bool HasTextureFill() const;
    bool NeedsResolving() const;
    static unsigned int ConvertSwfLineStyles(unsigned int);
    void Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType);
private:
    Scaleform::GFx::StrokeStyleSwfReader & operator=(const Scaleform::GFx::StrokeStyleSwfReader &);
    Scaleform::Render::StrokeStyleType & StrokeStyle;  // 0x0
};

class SwfShapeDecoder {
public:
    struct Edge {
        int Cx;  // 0x0
        int Cy;  // 0x4
        int Ax;  // 0x8
        int Ay;  // 0xc
        bool Curve;  // 0x10
    };
    SwfShapeDecoder(Scaleform::Render::ShapePosInfo *, const unsigned char *, float);
    ~SwfShapeDecoder();
    bool IsEdgeNext() const;
    Scaleform::Render::PathEdgeType ReadEdge(Scaleform::GFx::SwfShapeDecoder::Edge *);
    Scaleform::Render::ShapePathType ReadNonEdgeRec(Scaleform::Render::ShapePathType);
private:
    Scaleform::GFx::StreamContext Stream;  // 0x0
    Scaleform::Render::ShapePosInfo * Pos;  // 0x20
};

class ShapeSwfReader {
    int ReadFillStyles(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType);
    int ReadStrokeStyles(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType);
public:
    ShapeSwfReader(Scaleform::GFx::ShapeDataBase &, Scaleform::GFx::PathAllocator *);
    bool Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType, unsigned int, bool);
    unsigned int GetFillStyleCount() const;
    unsigned int GetStrokeStyleCount() const;
    const Scaleform::Render::FillStyleType * GetFillStyle(unsigned __int64) const;
    const Scaleform::Render::StrokeStyleType * GetStrokeStyle(unsigned __int64) const;
private:
    Scaleform::GFx::ShapeSwfReader & operator=(const Scaleform::GFx::ShapeSwfReader &);
    Scaleform::GFx::ShapeDataBase & Shape;  // 0x0
    Scaleform::GFx::PathAllocator * pAllocator;  // 0x8
    Scaleform::Array<Scaleform::Render::FillStyleType, 259, Scaleform::ArrayDefaultPolicy> FillStyles;  // 0x10
    Scaleform::Array<Scaleform::Render::StrokeStyleType, 259, Scaleform::ArrayDefaultPolicy> StrokeStyles;  // 0x28
};

}  // namespace GFx

}  // namespace Scaleform
