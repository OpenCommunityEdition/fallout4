#pragma once
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_tessdefs.h"

namespace Scaleform { class MemoryHeap; }
namespace Scaleform { namespace Render { struct TessMesh; struct TessVertex; template <class T> class Matrix2x4; }}

namespace Scaleform {

namespace Render {

class GlyphFitter : public Scaleform::Render::TessBase {
public:
    enum DirType {
        DirCW = 1,
        DirCCW,
    };
    enum FitDir {
        FitX = 1,
        FitY,
    };
    struct VertexType {
        short x;  // 0x0
        short y;  // 0x2
    };
    struct ContourType {
        unsigned int StartVertex;  // 0x0
        unsigned int NumVertices;  // 0x4
    };
    GlyphFitter(Scaleform::MemoryHeap *, int);
    void SetNominalFontHeight(int aiValue) { NominalFontHeight = aiValue; }
    virtual void Clear();
    void MoveTo(float, float);
    void LineTo(float, float);
    virtual void AddVertex(float afValue, float afValue2) { LineTo(afValue, afValue2); }
    virtual float GetLastX() const { return LastXf; }
    virtual float GetLastY() const { return LastYf; }
    virtual void ClosePath();
    virtual void FinalizePath(unsigned int, unsigned int, bool, bool) {}
    virtual void Transform(const Scaleform::Render::Matrix2x4<float> &) {}
    virtual Scaleform::Render::Matrix2x4<float> StretchTo(float, float, float, float);
    virtual unsigned int GetVertexCount() const { return 0; }
    virtual unsigned int GetMeshCount() const { return 0; }
    virtual unsigned int GetMeshVertexCount(unsigned int) const { return 0; }
    virtual unsigned int GetMeshTriangleCount(unsigned int) const { return 0; }
    virtual void GetMesh(unsigned int, Scaleform::Render::TessMesh *) const {}
    virtual unsigned int GetVertices(Scaleform::Render::TessMesh *, Scaleform::Render::TessVertex *, unsigned int) const { return 0; }
    virtual void GetTrianglesI16(unsigned int, unsigned short *, unsigned int, unsigned int) const {}
    int ComputeTopY();
    void FitGlyph(int, int, int, int);
    int GetNominalFontHeight() const;
    int GetUnitsPerPixelX() const;
    int GetUnitsPerPixelY() const { return UnitsPerPixelY; }
    int GetSnappedHeight() const;
    unsigned __int64 GetNumContours() const { return Contours.GetSize(); }
    const Scaleform::Render::GlyphFitter::ContourType & GetContour(unsigned int) const;
    const Scaleform::Render::GlyphFitter::VertexType & GetVertex(const Scaleform::Render::GlyphFitter::ContourType &, unsigned int) const;
    void SnapVertex(Scaleform::Render::GlyphFitter::VertexType &);
private:
    void removeDuplicateClosures();
    void computeBounds();
    void detectEvents(Scaleform::Render::GlyphFitter::FitDir);
    void computeLerpRamp(Scaleform::Render::GlyphFitter::FitDir, int, int, int, int);
    int snapToPixel(int aiValue, int aiValue2) { return (SnappedHeight + aiValue) / aiValue2 * aiValue2 - SnappedHeight; }
    int NominalFontHeight;  // 0x8
    Scaleform::Render::LinearHeap LHeap;  // 0x10
    Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::ContourType, 2, 4> Contours;  // 0x38
    Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::VertexType, 4, 16> Vertices;  // 0x60
    Scaleform::Render::ArrayUnsafe<unsigned char> Events;  // 0x88
    Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::VertexType, 4, 16> LerpPairs;  // 0xa0
    Scaleform::Render::ArrayUnsafe<short> LerpRampX;  // 0xc8
    Scaleform::Render::ArrayUnsafe<short> LerpRampY;  // 0xe0
    short MinX;  // 0xf8
    short MinY;  // 0xfa
    short MaxX;  // 0xfc
    short MaxY;  // 0xfe
    Scaleform::Render::GlyphFitter::DirType Direction;  // 0x100
    int UnitsPerPixelX;  // 0x104
    int UnitsPerPixelY;  // 0x108
    int SnappedHeight;  // 0x10c
    float StartX;  // 0x110
    float StartY;  // 0x114
    float LastXf;  // 0x118
    float LastYf;  // 0x11c
};

}  // namespace Render

}  // namespace Scaleform
