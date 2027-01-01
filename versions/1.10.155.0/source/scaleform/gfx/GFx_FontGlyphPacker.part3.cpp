#include "f4_common.h"


// @f4 0x14239fef0
// Scaleform::GFx::IsEqualGeometry   gfx_fontglyphpacker.cpp:45
namespace f4m_14239ff00 {
namespace Scaleform
{
// Reference-counted base of the render interfaces (71 = ShapeData, the memory
// statistic class the shape data is accounted to). Only its place in front of
// the derived interface matters here; the count itself is not touched.
template<class T, int StatId>
class RefCountBase
{
public:
    virtual ~RefCountBase() { }
};

namespace Render
{

// Reader position inside compact path data.
struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;

    ShapePosInfo() : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0),
        FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};

// Path types returned by ShapeDataInterface::ReadPathInfo.
enum ShapePathType
{
    Shape_NewPath  = 1, // New path begins
    Shape_NewLayer = 2, // New layer and new path begins
    Shape_EndShape = 0  // No more shape data
};

// Segment types returned by ShapeDataInterface::ReadEdge.
enum PathEdgeType
{
    Edge_LineTo  =  1,  // Straight line
    Edge_QuadTo  =  2,  // Quadratic curve
    Edge_CubicTo =  3,  // Cubic curve
    Edge_EndPath =  0,  // No more path data

    Edge_MaxCoord = 6   // Max number of coordinates one segment can read
};

struct FillStyleType
{
    uint32_t Color;
    void*    pFill;
};

struct StrokeStyleType
{
    float    Width;
    float    Units;
    unsigned Flags;
    float    Miter;
    uint32_t Color;
    void*    pFill;
    void*    pDashes;
};

// Abstract reader over one shape's path data.
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, 71>
{
public:
    virtual bool     IsEmpty() const { return false; }
    virtual unsigned GetFillStyleCount() const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;

    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;

    virtual unsigned GetStartingPos() const = 0;

    virtual void Rewind() const { }

    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;
    virtual PathEdgeType  ReadEdge(ShapePosInfo* pos, float* coord) const = 0;

    virtual void SkipPathData(ShapePosInfo* pos) const = 0;
};

} // namespace Render

namespace GFx
{

// src: PC_PDB_2019 0x14239ff00
bool IsEqualGeometry(const Render::ShapeDataInterface& a, const Render::ShapeDataInterface& b)
{
    bool e1 = a.IsEmpty();
    bool e2 = b.IsEmpty();
    if (e1 || e2)
        return e1 == e2;

    unsigned startPos1 = a.GetStartingPos();
    unsigned startPos2 = b.GetStartingPos();
    Render::ShapePosInfo posInfo1(startPos1);
    Render::ShapePosInfo posInfo2(startPos2);

    Render::ShapePathType pathType1;
    Render::ShapePathType pathType2;
    Render::PathEdgeType  edgeType1;
    Render::PathEdgeType  edgeType2;
    float    coord1[Render::Edge_MaxCoord];
    float    coord2[Render::Edge_MaxCoord];
    unsigned styles1[3];
    unsigned styles2[3];

    bool done = false;
    bool first = true;
    while (!done)
    {
        pathType1 = a.ReadPathInfo(&posInfo1, coord1, styles1);
        pathType2 = b.ReadPathInfo(&posInfo2, coord2, styles2);

        if (pathType1 != pathType2)
            return false;

        if (pathType1 == Render::Shape_EndShape)
            break;

        if (pathType1 == Render::Shape_NewLayer || first)
            first = false;

        if (memcmp(styles1, styles2, 3 * sizeof(unsigned)) != 0)
            return false;

        if (memcmp(coord1, coord2, 2 * sizeof(float)) != 0)
            return false;

        for (;;)
        {
            edgeType1 = a.ReadEdge(&posInfo1, coord1);
            edgeType2 = b.ReadEdge(&posInfo2, coord2);

            if (edgeType1 != edgeType2)
                return false;

            if (edgeType1 == Render::Edge_EndPath)
                break;

            if (memcmp(coord1, coord2,
                       sizeof(float) * ((edgeType1 == Render::Edge_QuadTo) ? 4 : 2)) != 0)
                return false;
        }
    }
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14239ff00
