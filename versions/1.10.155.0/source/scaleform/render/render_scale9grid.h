#pragma once
#include "scaleform/kernel/sf_arraystaticbuff.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class MemoryHeap; }
namespace Scaleform { namespace Render { struct Image9GridVertex; struct Scale9GridData; struct Scale9GridInfo; struct Scale9GridRect; struct VertexElement; struct VertexFormat; template <class T> class Matrix2x4; template <class T> class Rect; }}

namespace Scaleform {

namespace Render {

struct Scale9GridRect : public Scaleform::RefCountBase<Scaleform::Render::Scale9GridRect, 71> {
    Scaleform::Render::Rect<float> Scale9;  // 0x10
};

struct Scale9GridInfo : public Scaleform::RefCountBase<Scaleform::Render::Scale9GridInfo, 71> {
    Scale9GridInfo(const Scaleform::Render::Rect<float> &, const Scaleform::Render::Matrix2x4<float> &, const Scaleform::Render::Matrix2x4<float> &, const Scaleform::Render::Rect<float> &);
    Scale9GridInfo(const Scaleform::Render::Scale9GridData *, const Scaleform::Render::Matrix2x4<float> &);
    Scale9GridInfo();
    unsigned int Transform(float *, float *) const;
    float GetScale() const;
    float GetXScale() const;
    float GetYScale() const;
    unsigned int GetAreaCode(float, float) const;
    Scaleform::Render::Rect<float> AdjustBounds(const Scaleform::Render::Rect<float> &) const;
    void Compute();
    Scaleform::Render::Rect<float> Scale9;  // 0x10
    Scaleform::Render::Matrix2x4<float> S9gMatrix;  // 0x20
    Scaleform::Render::Matrix2x4<float> ShapeMatrix;  // 0x40
    Scaleform::Render::Rect<float> Bounds;  // 0x60
    Scaleform::Render::Rect<float> ResultingGrid;  // 0x70
    Scaleform::Render::Matrix2x4<float> InverseMatrix;  // 0x80
    Scaleform::Render::Matrix2x4<float> ResultingMatrices[9];  // 0xa0
};

struct Image9GridVertex {
    void Set(float afValue, float afValue2, float afValue3, float afValue4) {
        x = afValue;
        y = afValue2;
        v = afValue4;
        u = afValue3;
    }
    static Scaleform::Render::VertexElement Elements[3];
    static Scaleform::Render::VertexFormat Format;
    float x;  // 0x0
    float y;  // 0x4
    float u;  // 0x8
    float v;  // 0xc
};

struct Scale9GridTess {
    struct TmpVertexType {
        unsigned int AreaCode;  // 0x0
        unsigned int VerIdx;  // 0x4
        float Slope;  // 0x8
    };
    typedef Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2> TmpVertices;
    Scale9GridTess(Scaleform::MemoryHeap *, const Scaleform::Render::Scale9GridInfo &, const Scaleform::Render::Rect<float> &, const Scaleform::Render::Matrix2x4<float> &, const Scaleform::Render::Matrix2x4<float> &);
    unsigned int GetVertexCount() const { return VerCount; }
    Scaleform::Render::Image9GridVertex * GetVertices() { return Vertices; }
    unsigned int GetIndexCount() const;
    unsigned short * GetIndices() { return &Indices[0]; }
private:
    unsigned int getAreaCode(const Scaleform::Render::Rect<float> &, float, float) const;
    void addVertex(Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2> &, float, float, float, float, unsigned int);
    void addVertices(Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2> &, const Scaleform::Render::Matrix2x4<float> &, float, float, unsigned int, unsigned int);
    void addCorner(Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2> &, const float *, float, float, const Scaleform::Render::Matrix2x4<float> &, unsigned int, unsigned int, unsigned int, unsigned int);
    void transformVertex(const Scaleform::Render::Scale9GridInfo &, Scaleform::Render::Image9GridVertex &) const;
    void tessellateArea(Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2> &, unsigned int, unsigned int);
    static bool cmpCodes(const Scaleform::Render::Scale9GridTess::TmpVertexType &arTmpVertexType, const Scaleform::Render::Scale9GridTess::TmpVertexType &arTmpVertexType2) {
        return arTmpVertexType.AreaCode < arTmpVertexType2.AreaCode;
    }
    static bool cmpSlopes(const Scaleform::Render::Scale9GridTess::TmpVertexType &arTmpVertexType, const Scaleform::Render::Scale9GridTess::TmpVertexType &arTmpVertexType2) {
        return arTmpVertexType2.Slope > arTmpVertexType.Slope;
    }
    Scaleform::Render::Image9GridVertex Vertices[24];  // 0x0
    unsigned int VerCount;  // 0x180
    Scaleform::ArrayStaticBuffPOD<unsigned short, 72, 2> Indices;  // 0x188
};

}  // namespace Render

}  // namespace Scaleform
