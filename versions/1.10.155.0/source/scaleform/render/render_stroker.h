#pragma once
#include <math.h>
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_tessdefs.h"

namespace Scaleform { namespace Render { class DashGenerator; class LinearHeap; class StrokePath; class StrokeScaler; class Stroker; class TransformerBase; struct DashArray; struct StrokeVertex; struct TessMesh; struct TessVertex; struct ToleranceParams; template <class T> class Matrix2x4; }}

namespace Scaleform {

namespace Render {

struct StrokeVertex {
    StrokeVertex(float afValue, float afValue2) : x(afValue), y(afValue2), dist(0.0f) {}
    StrokeVertex() {}
    // Sets the distance to the next vertex. Returns false when they are at the same place.
    bool Distance(const StrokeVertex &val) {
        float dx = val.x - x;
        float dy = val.y - y;
        dist = sqrtf(dx * dx + dy * dy);
        return dist > 0;
    }
    float x;  // 0x0
    float y;  // 0x4
    float dist;  // 0x8
};

class StrokePath {
public:
    typedef float CoordType;
    typedef Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex, 4, 16> ContainerType;
private:
    StrokePath(const Scaleform::Render::StrokePath &);
public:
    StrokePath(LinearHeap *pheap) : Path(pheap) { }
    void Clear();
    void ClearAndRelease();
    float GetLastX() const { return Path[Path.GetSize() - 1].x; }
    float GetLastY() const { return Path[Path.GetSize() - 1].y; }
    void AddVertex(const Scaleform::Render::StrokeVertex &);
    bool ClosePath();
    unsigned __int64 GetVertexCount() const { return Path.GetSize(); }
    // Neighbours of a vertex in the closed path.
    const StrokeVertex &GetVertexPrev(UPInt idx) const { return Path[(idx ? idx : Path.GetSize()) - 1]; }
    StrokeVertex &GetVertex(UPInt idx) { return Path[idx]; }
    const StrokeVertex &GetVertex(UPInt idx) const { return Path[idx]; }
    const StrokeVertex &GetVertexNext(UPInt idx) const {
        if (++idx >= Path.GetSize())
            idx -= Path.GetSize();
        return Path[idx];
    }
    const StrokeVertex &GetVertexForw(UPInt idx) const {
        idx += 2;
        if (idx >= Path.GetSize())
            idx -= Path.GetSize();
        return Path[idx];
    }
private:
    void operator=(Scaleform::Render::StrokePath &);
    Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex, 4, 16> Path;  // 0x0
};

class StrokerTypes {
public:
    enum LineCapType {
        ButtCap,
        SquareCap,
        RoundCap,
    };
    enum LineJoinType {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin,
    };
    enum EquidistantDir {
        DirForward,
        DirBackward,
    };
};

class Stroker : public Scaleform::Render::StrokerTypes, public Scaleform::Render::TessBase {
public:
    typedef float CoordType;
private:
    Stroker(const Scaleform::Render::Stroker &);
public:
    Stroker(Scaleform::Render::LinearHeap *);
    void SetToleranceParam(const Scaleform::Render::ToleranceParams &);
    void SetWidth(float afValue) { Width = afValue * 0.5f; }
    void SetLineJoin(Scaleform::Render::StrokerTypes::LineJoinType aeLineJoinType) { LineJoin = aeLineJoinType; }
    void SetLineCap(LineCapType cap) {
        StartLineCap = cap;
        EndLineCap = cap;
    }
    void SetStartLineCap(Scaleform::Render::StrokerTypes::LineCapType aeLineCapType) { StartLineCap = aeLineCapType; }
    void SetEndLineCap(Scaleform::Render::StrokerTypes::LineCapType aeLineCapType) { EndLineCap = aeLineCapType; }
    void SetMiterLimit(float afValue) { MiterLimit = afValue; }
    virtual void Clear();
    virtual float GetLastX() const { return Path.GetLastX(); }
    virtual float GetLastY() const { return Path.GetLastY(); }
    virtual void AddVertex(float afValue, float afValue2) {
        Scaleform::Render::StrokeVertex kStrokeVertex;
        kStrokeVertex.x = afValue;
        kStrokeVertex.y = afValue2;
        kStrokeVertex.dist = 0.0f;
        Path.AddVertex(kStrokeVertex);
    }
    virtual void ClosePath();
    void GenerateStroke(Scaleform::Render::TessBase *);
    virtual void FinalizePath(unsigned int, unsigned int, bool, bool) {}
    virtual void Transform(const Scaleform::Render::Matrix2x4<float> &) {}
    virtual Matrix2x4<float> StretchTo(float, float, float, float) { return Matrix2x4<float>(); }
    virtual unsigned int GetVertexCount() const { return 0; }
    virtual unsigned int GetMeshCount() const { return 0; }
    virtual unsigned int GetMeshVertexCount(unsigned int) const { return 0; }
    virtual unsigned int GetMeshTriangleCount(unsigned int) const { return 0; }
    virtual void GetMesh(unsigned int, Scaleform::Render::TessMesh *) const {}
    virtual unsigned int GetVertices(Scaleform::Render::TessMesh *, Scaleform::Render::TessVertex *, unsigned int) const { return 0; }
    virtual void GetTrianglesI16(unsigned int, unsigned short *, unsigned int, unsigned int) const {}
    void CalcEquidistant(Scaleform::Render::TessBase *, Scaleform::Render::StrokerTypes::EquidistantDir);
private:
    void operator=(Scaleform::Render::Stroker &);
    void generateStroke(Scaleform::Render::TessBase *, unsigned __int64, unsigned __int64, bool);
    void calcArc(Scaleform::Render::TessBase *, float, float, float, float, float, float);
    void calcMiter(Scaleform::Render::TessBase *, const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokeVertex &, float, float, float, float, Scaleform::Render::StrokerTypes::LineJoinType, float, float, float);
    void calcCap(Scaleform::Render::TessBase *, const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokeVertex &, float, Scaleform::Render::StrokerTypes::LineCapType);
    void calcJoin(Scaleform::Render::TessBase *, const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokeVertex &, const Scaleform::Render::StrokeVertex &, float, float);
    Scaleform::Render::LinearHeap * pHeap;  // 0x8
    Scaleform::Render::StrokePath Path;  // 0x10
    float Width;  // 0x38
    Scaleform::Render::StrokerTypes::LineJoinType LineJoin;  // 0x3c
    Scaleform::Render::StrokerTypes::LineCapType StartLineCap;  // 0x40
    Scaleform::Render::StrokerTypes::LineCapType EndLineCap;  // 0x44
    float MiterLimit;  // 0x48
    float CurveTolerance;  // 0x4c
    float IntersectionEpsilon;  // 0x50
    bool Closed;  // 0x54
};

class StrokeScaler : public Scaleform::Render::TessBase {
public:
    StrokeScaler(Scaleform::Render::Stroker &arStroker, float afValue, float afValue2) :
        Str(arStroker),
        ScaleX(afValue),
        ScaleY(afValue2),
        LastX(0.0f),
        LastY(0.0f) {
    }
    virtual void Clear() {}
    virtual float GetLastX() const { return LastX; }
    virtual float GetLastY() const { return LastY; }
    virtual void AddVertex(float afValue, float afValue2) {
        LastX = afValue;
        LastY = afValue2;
        Str.AddVertex(afValue * ScaleX, afValue2 * ScaleY);
    }
    virtual void ClosePath() {}
    virtual void FinalizePath(unsigned int, unsigned int, bool, bool) {}
    virtual void Transform(const Scaleform::Render::Matrix2x4<float> &) {}
    virtual Matrix2x4<float> StretchTo(float, float, float, float) { return Matrix2x4<float>(); }
    virtual unsigned int GetVertexCount() const { return 0; }
    virtual unsigned int GetMeshCount() const { return 0; }
    virtual unsigned int GetMeshVertexCount(unsigned int) const { return 0; }
    virtual unsigned int GetMeshTriangleCount(unsigned int) const { return 0; }
    virtual void GetMesh(unsigned int, Scaleform::Render::TessMesh *) const {}
    virtual unsigned int GetVertices(Scaleform::Render::TessMesh *, Scaleform::Render::TessVertex *, unsigned int) const { return 0; }
    virtual void GetTrianglesI16(unsigned int, unsigned short *, unsigned int, unsigned int) const {}
private:
    void operator=(Scaleform::Render::StrokeScaler &);
    Scaleform::Render::Stroker & Str;  // 0x8
    float ScaleX;  // 0x10
    float ScaleY;  // 0x14
    float LastX;  // 0x18
    float LastY;  // 0x1c
};

class StrokeSorter : public Scaleform::Render::TessBase {
public:
    enum {
        NumVerMask = 0x0FFFFFFF,
        VisitedFlag = 0x40000000,
        ClosedFlag = 0x20000000,
    };

    struct PathType {
        unsigned int start;  // 0x0
        unsigned int numVer;  // 0x4
    };
    struct SortedPathType {
        float x;  // 0x0
        float y;  // 0x4
        Scaleform::Render::StrokeSorter::PathType * thisPath;  // 0x8
    };
    struct VertexType {
        float x;  // 0x0
        float y;  // 0x4
        float Dist;  // 0x8
        unsigned char segType;  // 0xc
        bool snapX;  // 0xd
        bool snapY;  // 0xe
    };
    typedef float CoordType;
    typedef Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType, 4, 16> VertexArrayType;
    typedef Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType, 4, 16> PathArrayType;
    StrokeSorter(Scaleform::Render::LinearHeap *);
    virtual void Clear();
    virtual float GetLastX() const { return SrcVertices[SrcVertices.GetSize() - 1].x; }
    virtual float GetLastY() const { return SrcVertices[SrcVertices.GetSize() - 1].y; }
    virtual void AddVertex(float, float);
    virtual void FinalizePath(unsigned int, unsigned int, bool, bool);
    virtual void ClosePath() {}
    void Transform(const TransformerBase *) { }
    virtual void Transform(const Scaleform::Render::Matrix2x4<float> &) {}
    virtual Matrix2x4<float> StretchTo(float, float, float, float) { return Matrix2x4<float>(); }
    unsigned GetVertexCount(unsigned path) const { return OutPaths[path].numVer & NumVerMask; }
    virtual unsigned int GetVertexCount() const { return 0; }
    virtual unsigned int GetMeshCount() const { return 0; }
    virtual unsigned int GetMeshVertexCount(unsigned int) const { return 0; }
    virtual unsigned int GetMeshTriangleCount(unsigned int) const { return 0; }
    virtual void GetMesh(unsigned int, Scaleform::Render::TessMesh *) const {}
    virtual unsigned int GetVertices(Scaleform::Render::TessMesh *, Scaleform::Render::TessVertex *, unsigned int) const { return 0; }
    virtual void GetTrianglesI16(unsigned int, unsigned short *, unsigned int, unsigned int) const {}
    void AddVertexNV(float, float, unsigned int);
    void AddQuad(float, float, float, float);
    void AddCubic(float, float, float, float, float, float);
    void Sort();
    void AddOffset(float, float);
    void Snap(float, float);
    void GenerateDashes(const Scaleform::Render::DashArray *, const Scaleform::Render::ToleranceParams &, float);
    unsigned GetPathCount() const { return (unsigned)OutPaths.GetSize(); }
    bool IsClosed(unsigned path) const { return (OutPaths[path].numVer & ClosedFlag) != 0; }
    const VertexType &GetVertex(unsigned path, unsigned idx) const {
        const PathType &p = OutPaths[path];
        unsigned numVer = p.numVer & NumVerMask;
        if (idx >= numVer)
            idx -= numVer;
        return OutVertices[p.start + idx];
    }
private:
    static bool cmpPaths(const SortedPathType &a, const SortedPathType &b) {
        if (a.x != b.x)
            return a.x < b.x;
        return a.y < b.y;
    }
    void appendPath(Scaleform::Render::StrokeSorter::PathType *, Scaleform::Render::StrokeSorter::PathType *);
    unsigned int findNext(const Scaleform::Render::StrokeSorter::PathType &) const;
    Scaleform::Render::StrokeSorter::VertexType * getVertex(unsigned int, unsigned int);
    Scaleform::Render::LinearHeap * pHeap;  // 0x8
    Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType, 4, 16> SrcVertices;  // 0x10
    Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType, 4, 16> SrcPaths;  // 0x38
    Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType> SortedPaths;  // 0x60
    Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType, 4, 16> OutVertices;  // 0x78
    Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType, 4, 16> OutPaths;  // 0xa0
    unsigned int LastVertex;  // 0xc8
};

class DashGenerator {
public:
    enum DashStatus {
        Status_Ready,
        Status_Polyline,
        Status_Stop,
    };
private:
    DashGenerator(const Scaleform::Render::DashGenerator &);
public:
    DashGenerator(const float *, unsigned int, float, Scaleform::Render::StrokeSorter::VertexType *, unsigned int, bool);
    unsigned int GetVertex(float *, float *);
private:
    const Scaleform::Render::DashGenerator & operator=(const Scaleform::Render::DashGenerator &);
    const float * pDashArray;  // 0x0
    unsigned int DashCount;  // 0x8
    float DashStart;  // 0xc
    unsigned int CurrDash;  // 0x10
    float CurrRest;  // 0x14
    float CurrDashStart;  // 0x18
    Scaleform::Render::StrokeSorter::VertexType * Vertices;  // 0x20
    unsigned int VerCount;  // 0x28
    const Scaleform::Render::StrokeSorter::VertexType * Ver1;  // 0x30
    const Scaleform::Render::StrokeSorter::VertexType * Ver2;  // 0x38
    bool Closed;  // 0x40
    Scaleform::Render::DashGenerator::DashStatus Status;  // 0x44
    unsigned int SrcVertex;  // 0x48
};

}  // namespace Render

}  // namespace Scaleform
