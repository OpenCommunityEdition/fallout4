#pragma once
#include "scaleform/render/render_containers.h"

namespace Scaleform { namespace Render { class LinearHeap; struct PathBasic; struct TessMesh; struct TessVertex; struct VertexBasic; template <class T> class Matrix2x4; }}

namespace Scaleform {

namespace Render {

enum TessStyleFlags {
    TessStyleTranslucent = 1,
    TessStyleOpaque,
    TessStyleFactorHalf = 4,
    TessStyleFactorOne = 8,
    TessStyleMixColors = 16,
    TessStyleUseColor2 = 32,
    TessStyleComplex = 0x8000,
};

struct TessMesh {
    unsigned int MeshIdx;  // 0x0
    unsigned int Style1;  // 0x4
    unsigned int Style2;  // 0x8
    unsigned int Flags1;  // 0xc
    unsigned int Flags2;  // 0x10
    unsigned int StartVertex;  // 0x14
    unsigned int VertexCount;  // 0x18
};

struct TessVertex {
    float x;  // 0x0
    float y;  // 0x4
    unsigned int Idx;  // 0x8
    unsigned short Styles[2];  // 0xc
    unsigned short Flags;  // 0x10
    unsigned short Mesh;  // 0x12
};

struct VertexBasic {
    float x;  // 0x0
    float y;  // 0x4
};

struct PathBasic {
    unsigned int Start;  // 0x0
    unsigned int Count;  // 0x4
};

class TessBase {
public:
    virtual ~TessBase() {}
    virtual void Clear() = 0;
    virtual float GetLastX() const = 0;
    virtual float GetLastY() const = 0;
    virtual void AddVertex(float, float) = 0;
    virtual void ClosePath() = 0;
    virtual void FinalizePath(unsigned int, unsigned int, bool, bool) = 0;
    virtual void Transform(const Scaleform::Render::Matrix2x4<float> &) = 0;
    virtual Scaleform::Render::Matrix2x4<float> StretchTo(float, float, float, float) = 0;
    virtual unsigned int GetVertexCount() const = 0;
    virtual unsigned int GetMeshCount() const = 0;
    virtual unsigned int GetMeshVertexCount(unsigned int) const = 0;
    virtual unsigned int GetMeshTriangleCount(unsigned int) const = 0;
    virtual void GetMesh(unsigned int, Scaleform::Render::TessMesh *) const = 0;
    virtual unsigned int GetVertices(Scaleform::Render::TessMesh *, Scaleform::Render::TessVertex *, unsigned int) const = 0;
    virtual void GetTrianglesI16(unsigned int, unsigned short *, unsigned int, unsigned int) const = 0;
};

class VertexPath : public Scaleform::Render::TessBase {
public:
    typedef float CoordType;
    typedef Scaleform::Render::VertexBasic VertexType;
    VertexPath(Scaleform::Render::LinearHeap *);
    virtual void Clear();
    virtual float GetLastX() const;
    virtual float GetLastY() const;
    virtual void AddVertex(float, float);
    virtual void ClosePath();
    virtual void FinalizePath(unsigned int, unsigned int, bool, bool);
    virtual void Transform(const Scaleform::Render::Matrix2x4<float> &) {}
    virtual Scaleform::Render::Matrix2x4<float> StretchTo(float, float, float, float);
    virtual unsigned int GetVertexCount() const { return 0; }
    virtual unsigned int GetMeshCount() const { return 0; }
    virtual unsigned int GetMeshVertexCount(unsigned int) const { return 0; }
    virtual unsigned int GetMeshTriangleCount(unsigned int) const { return 0; }
    virtual void GetMesh(unsigned int, Scaleform::Render::TessMesh *) const {}
    virtual unsigned int GetVertices(Scaleform::Render::TessMesh *, Scaleform::Render::TessVertex *, unsigned int) const { return 0; }
    virtual void GetTrianglesI16(unsigned int, unsigned short *, unsigned int, unsigned int) const {}
    unsigned __int64 GetNumPaths() const { return Paths.GetSize(); }
    const Scaleform::Render::PathBasic & GetPath(unsigned int) const;
    unsigned __int64 GetNumVertices() const { return Vertices.GetSize(); }
    const Scaleform::Render::VertexBasic & GetVertex(unsigned int) const;
    void Scale(float, float);
private:
    Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic, 4, 16> Vertices;  // 0x8
    Scaleform::Render::ArrayPaged<Scaleform::Render::PathBasic, 2, 4> Paths;  // 0x30
    unsigned int LastVertex;  // 0x58
};

class TransformerBase {
public:
    virtual ~TransformerBase() {}
    virtual void Transform(float *, float *) const = 0;
    virtual float GetScale() const = 0;
    virtual float GetXScale() const = 0;
    virtual float GetYScale() const = 0;
};

}  // namespace Render

}  // namespace Scaleform
