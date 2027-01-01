#pragma once
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_tessdefs.h"

namespace Scaleform { namespace Render { class LinearHeap; struct TessMesh; struct TessVertex; struct ToleranceParams; template <class T> class Matrix2x4; }}

namespace Scaleform {

namespace Render {

class Hairliner : public Scaleform::Render::TessBase {
public:
    enum EdgeFlags_e {
        EndChainFlag = 1,
        EventFlag,
        IntersectionFlag = 4,
    };
    enum ScanbeamFlags_e {
        InsertEdgesFlag = 1,
        RemoveEdgesFlag,
    };
    struct SrcVertexType {
        float x;  // 0x0
        float y;  // 0x4
    };
    struct OutVertexType {
        float x;  // 0x0
        float y;  // 0x4
        unsigned int alpha;  // 0x8
    };
    struct TriangleType {
        unsigned int v1;  // 0x0
        unsigned int v2;  // 0x4
        unsigned int v3;  // 0x8
    };
    struct PathType {
        unsigned int start;  // 0x0
        unsigned int end;  // 0x4
    };
    struct SrcEdgeType {
        unsigned int lower;  // 0x0
        unsigned int upper;  // 0x4
        float slope;  // 0x8
        Scaleform::Render::Hairliner::SrcEdgeType * next;  // 0x10
    };
    struct MonoChainType {
        Scaleform::Render::Hairliner::SrcEdgeType * edge;  // 0x0
        float ySort;  // 0x8
        float xb;  // 0xc
        float xt;  // 0x10
        unsigned int flags;  // 0x14
        unsigned int prevVertex;  // 0x18
    };
    struct IntersectionType {
        Scaleform::Render::Hairliner::MonoChainType * mc1;  // 0x0
        Scaleform::Render::Hairliner::MonoChainType * mc2;  // 0x8
        float y;  // 0x10
    };
    struct HorizontalEdgeType {
        float x1;  // 0x0
        float x2;  // 0x4
        float y;  // 0x8
        unsigned int lv;  // 0xc
        unsigned int rv;  // 0x10
    };
    struct FanEdgeType {
        unsigned int node1;  // 0x0
        unsigned int node2;  // 0x4
        float slope;  // 0x8
    };
    struct CmpScanbeams {
        CmpScanbeams(const Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16> &ver) : Ver(ver) { }
        bool operator()(unsigned int a, unsigned int b) const { return Ver[a].y < Ver[b].y; }
    private:
        void operator=(Scaleform::Render::Hairliner::CmpScanbeams &);
    public:
        const Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16> & Ver;  // 0x0
    };
    typedef Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8> ChainPtrArray;
    typedef Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16> SrcVertexArray;
    Hairliner(Scaleform::Render::LinearHeap *);
    void SetToleranceParam(const Scaleform::Render::ToleranceParams &);
    void SetWidth(float afValue) { Width = afValue * 2.0f; }
    virtual void Clear();
    virtual float GetLastX() const;
    virtual float GetLastY() const;
    virtual void AddVertex(float, float);
    virtual void ClosePath();
    virtual void FinalizePath(unsigned int, unsigned int, bool, bool);
    void Tessellate();
    virtual void Transform(const Scaleform::Render::Matrix2x4<float> &);
    virtual Scaleform::Render::Matrix2x4<float> StretchTo(float, float, float, float);
    virtual unsigned int GetVertexCount() const;
    virtual unsigned int GetMeshCount() const { return Triangles.GetSize() != 0; }
    virtual unsigned int GetMeshVertexCount(unsigned int) const;
    virtual unsigned int GetMeshTriangleCount(unsigned int) const;
    virtual void GetMesh(unsigned int, Scaleform::Render::TessMesh *) const;
    virtual unsigned int GetVertices(Scaleform::Render::TessMesh *, Scaleform::Render::TessVertex *, unsigned int) const;
    virtual void GetTrianglesI16(unsigned int, unsigned short *, unsigned int, unsigned int) const;
private:
    static bool cmpMonoChains(const Scaleform::Render::Hairliner::MonoChainType *, const Scaleform::Render::Hairliner::MonoChainType *);
    static bool cmpActiveChains(const Scaleform::Render::Hairliner::MonoChainType *, const Scaleform::Render::Hairliner::MonoChainType *);
    static bool cmpIntersections(const Scaleform::Render::Hairliner::IntersectionType &, const Scaleform::Render::Hairliner::IntersectionType &);
    static bool cmpHorizontalEdges(const Scaleform::Render::Hairliner::HorizontalEdgeType &, const Scaleform::Render::Hairliner::HorizontalEdgeType &);
    static bool cmpEdges(const Scaleform::Render::Hairliner::FanEdgeType &, const Scaleform::Render::Hairliner::FanEdgeType &);
    static bool cmpNode1(const Scaleform::Render::Hairliner::FanEdgeType &, unsigned int);
    bool forwardMin(int, int) const;
    bool reverseMin(int, int) const;
    bool forwardMax(int, int) const;
    bool reverseMax(int, int) const;
    void decomposePath(const Scaleform::Render::Hairliner::PathType &);
    void buildEdgeList(unsigned int, unsigned int, int);
    float calcX(const Scaleform::Render::Hairliner::SrcEdgeType *, float) const;
    unsigned int nextScanbeam(float, float, unsigned int, unsigned int);
    void setupIntersections();
    unsigned int addEventVertex(const Scaleform::Render::Hairliner::MonoChainType *, float, bool);
    unsigned int addEventVertex(const Scaleform::Render::Hairliner::SrcVertexType &);
    unsigned int processHorizontalEdges(Scaleform::Render::Hairliner::MonoChainType *, unsigned int, float);
    void sweepScanbeam(const Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8> &, float);
    void buildGraph();
    void emitEdge(Scaleform::Render::Hairliner::HorizontalEdgeType *, unsigned int);
    void emitEdge(Scaleform::Render::Hairliner::MonoChainType *, unsigned int);
    void emitEdge(unsigned int, unsigned int);
    void processInterior(float);
    unsigned int addJoin(unsigned int, const Scaleform::Render::Hairliner::OutVertexType &, const Scaleform::Render::Hairliner::OutVertexType &, const Scaleform::Render::Hairliner::OutVertexType &, float, float, float);
    void generateTriangles(float);
    void generateContourAA(unsigned int);
    Scaleform::Render::LinearHeap * pHeap;  // 0x8
    float Epsilon;  // 0x10
    float IntersectionEpsilon;  // 0x14
    float Width;  // 0x18
    Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::PathType, 4, 4> Paths;  // 0x20
    Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16> SrcVertices;  // 0x48
    Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::OutVertexType, 4, 16> OutVertices;  // 0x70
    Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::TriangleType, 4, 16> Triangles;  // 0x98
    unsigned int LastVertex;  // 0xc0
    Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcEdgeType, 4, 16> SrcEdges;  // 0xc8
    Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType, 4, 8> MonoChains;  // 0xf0
    Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8> MonoChainsSorted;  // 0x118
    Scaleform::Render::ArrayPaged<unsigned int, 4, 16> Scanbeams;  // 0x140
    Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::HorizontalEdgeType, 2, 4> HorizontalEdges;  // 0x168
    unsigned int StartHorizontals;  // 0x190
    unsigned int NumHorizontals;  // 0x194
    float LastX;  // 0x198
    float LastY;  // 0x19c
    float MinX;  // 0x1a0
    float MinY;  // 0x1a4
    float MaxX;  // 0x1a8
    float MaxY;  // 0x1ac
    Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8> ActiveChains;  // 0x1b0
    Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8> ChainsAtBottom;  // 0x1d8
    Scaleform::Render::ArrayPaged<unsigned int, 4, 16> ValidChains;  // 0x200
    Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::IntersectionType, 4, 4> Intersections;  // 0x228
    Scaleform::Render::ArrayPaged<unsigned int, 4, 16> ContourNodes;  // 0x250
    Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16> FanEdges;  // 0x278
};

}  // namespace Render

}  // namespace Scaleform
