#pragma once
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_tessdefs.h"

namespace Scaleform { namespace Render { class LinearHeap; struct TessMesh; struct TessVertex; struct ToleranceParams; template <class T> class Matrix2x4; }}

namespace Scaleform {

namespace Render {

class Tessellator : public Scaleform::Render::TessBase {
public:
    enum FillRuleType {
        FillNonZero,
        FillEvenOdd,
        FillStroker,
    };
    enum EdgeFlags_e {
        EndChainFlag = 2,
        VisibleChain = 4,
        EventFlag = 8,
        HasIntersection = 16,
    };
    enum ScanbeamFlags_e {
        InsertEdgesFlag = 1,
        RemoveEdgesFlag,
    };
    enum ChainFlagAtScanline_e {
        ChainContinuesAtScanline = 1,
        ChainStartsAtScanline,
        ChainEndsAtScanline,
    };
    struct SrcVertexType {
        SrcVertexType(float afValue, float afValue2) : x(afValue), y(afValue2) {}
        SrcVertexType();
        float x;  // 0x0
        float y;  // 0x4
    };
    struct MonoVertexType {
        unsigned int srcVer;  // 0x0
        unsigned int aaVer;  // 0x4
        Scaleform::Render::Tessellator::MonoVertexType * next;  // 0x8
    };
    struct TriangleType {
        union {
            struct {
                Scaleform::Render::Tessellator::MonoVertexType * v1;
                Scaleform::Render::Tessellator::MonoVertexType * v2;
                Scaleform::Render::Tessellator::MonoVertexType * v3;
            } m;
            struct {
                unsigned int v1;
                unsigned int v2;
                unsigned int v3;
            } t;
        } d;
    };
    struct PathType {
        unsigned int start;  // 0x0
        unsigned int end;  // 0x4
        unsigned int leftStyle;  // 0x8
        unsigned int rightStyle;  // 0xc
    };
    struct EdgeType {
        unsigned int lower;  // 0x0
        float slope;  // 0x4
    };
    struct MonoChainType {
        unsigned int edge;  // 0x0
        unsigned int end;  // 0x4
        float ySort;  // 0x8
        float xb;  // 0xc
        float xt;  // 0x10
        short dir;  // 0x14
        unsigned short flags;  // 0x16
        unsigned short leftStyle;  // 0x18
        unsigned short rightStyle;  // 0x1a
        unsigned short leftBelow;  // 0x1c
        unsigned short leftAbove;  // 0x1e
        unsigned short rightBelow;  // 0x20
        unsigned short rightAbove;  // 0x22
        unsigned int posIntr;  // 0x24
        unsigned int posScan;  // 0x28
    };
    struct IntersectionType {
        unsigned int pos1;  // 0x0
        unsigned int pos2;  // 0x4
        float y;  // 0x8
    };
    struct BaseLineType {
        float y;  // 0x0
        unsigned int styleLeft;  // 0x4
        unsigned int vertexLeft;  // 0x8
        unsigned int vertexRight;  // 0xc
        unsigned int firstChain;  // 0x10
        unsigned int numChains;  // 0x14
        unsigned int leftAbove;  // 0x18
    };
    struct MonotoneType {
        Scaleform::Render::Tessellator::MonoVertexType * start;  // 0x0
        union {
            struct {
                unsigned int lastIdx;
                unsigned int prevIdx1;
                unsigned int prevIdx2;
            } m;
            struct {
                unsigned int startTriangle;
                unsigned int numTriangles;
                unsigned int meshIdx;
            } t;
        } d;
        unsigned int style;  // 0x14
        Scaleform::Render::Tessellator::BaseLineType * lowerBase;  // 0x18
    };
    struct ScanChainType {
        Scaleform::Render::Tessellator::MonoChainType * chain;  // 0x0
        Scaleform::Render::Tessellator::MonotoneType * monotone;  // 0x8
        unsigned int vertex;  // 0x10
    };
    struct PendingEndType {
        unsigned int vertex;  // 0x0
        Scaleform::Render::Tessellator::MonotoneType * monotone;  // 0x8
    };
    struct EdgeAAType {
        Scaleform::Render::Tessellator::MonoVertexType * cntVer;  // 0x0
        Scaleform::Render::Tessellator::MonoVertexType * rayVer;  // 0x8
        unsigned short style;  // 0x10
        unsigned short slope;  // 0x12
    };
    struct TmpEdgeAAType {
        Scaleform::Render::Tessellator::MonoVertexType * cntVer;  // 0x0
        Scaleform::Render::Tessellator::MonoVertexType * rayVer;  // 0x8
        float slope;  // 0x10
        unsigned int style;  // 0x14
    };
    struct InnerQuadType {
        Scaleform::Render::Tessellator::EdgeAAType * e1;  // 0x0
        Scaleform::Render::Tessellator::EdgeAAType * e2;  // 0x8
    };
    struct OuterEdgeType {
        Scaleform::Render::Tessellator::EdgeAAType * edge;  // 0x0
        unsigned int outVer;  // 0x8
    };
    struct StrokerEdgeType {
        unsigned int node1;  // 0x0
        unsigned int node2;  // 0x4
    };
    struct StarVertexType {
        unsigned int cntVer;  // 0x0
        unsigned int starVer;  // 0x4
    };
    struct CmpScanbeams {
        CmpScanbeams(const Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::SrcVertexType, 4, 16> &ver) : Ver(ver) { }
        bool operator()(unsigned int a, unsigned int b) const { return Ver[a].y < Ver[b].y; }
    private:
        void operator=(Scaleform::Render::Tessellator::CmpScanbeams &);
    public:
        const Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::SrcVertexType, 4, 16> & Ver;  // 0x0
    };
    struct CmpVer1 {
        CmpVer1(const Scaleform::Render::ArrayPaged<Scaleform::Render::TessVertex, 4, 16> &ver) : Ver(ver) { }
        bool operator()(const TriangleType &a, const TriangleType &b) const {
            const TessVertex &va = Ver[a.d.t.v1];
            const TessVertex &vb = Ver[b.d.t.v1];
            if (va.y != vb.y)
                return va.y < vb.y;
            return va.x < vb.x;
        }
    private:
        void operator=(Scaleform::Render::Tessellator::CmpVer1 &);
    public:
        const Scaleform::Render::ArrayPaged<Scaleform::Render::TessVertex, 4, 16> & Ver;  // 0x0
    };
    typedef Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::SrcVertexType, 4, 16> SrcVertexArray;
    typedef Scaleform::Render::ArrayPaged<Scaleform::Render::TessVertex, 4, 16> MeshVertexArray;
    typedef Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType *, 4, 8> ChainPtrArray;
    typedef Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::ScanChainType, 4, 8> ScanChainArray;
    typedef Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::PendingEndType, 4, 4> PendingEndArray;
    typedef Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *, 4, 8> ChainVertexArray;
    typedef Scaleform::Render::ArrayJagged<Scaleform::Render::Tessellator::TriangleType, 4, 16> TriangleArray;
    typedef Scaleform::Render::ArrayUnsafe<Scaleform::Render::Tessellator::EdgeAAType> EdgeFanArray;
private:
    static bool isLeft(unsigned int auiValue) { return auiValue >> 31 != 0; }
    static bool isRight(unsigned int);
    static unsigned int verIdx(unsigned int auiValue) { return auiValue & 0xFFFFFFF; }
    static unsigned short styleIdx(unsigned int auiValue) { return auiValue & 0x7FFF; }
    static unsigned int styleIsLeft(unsigned int auiValue) { return auiValue & 0x8000; }
    unsigned long isComplex(unsigned int, unsigned int) const;
public:
    Tessellator(Scaleform::Render::LinearHeap *, Scaleform::Render::LinearHeap *);
    void SetFillRule(Scaleform::Render::Tessellator::FillRuleType);
    void SetToleranceParam(const Scaleform::Render::ToleranceParams &);
    void SetEdgeAAWidth(float);
    void EnableInvasiveMerge(bool);
    void SetVertexLimit(unsigned int);
    unsigned int GetVertexLimit() const;
    virtual void Clear();
    virtual float GetLastX() const;
    virtual float GetLastY() const;
    virtual void AddVertex(float, float);
    virtual void ClosePath();
    virtual void FinalizePath(unsigned int, unsigned int, bool, bool);
    void GetSrcBounds(float *, float *, float *, float *) const;
    void Tessellate(bool);
    void SplitMeshes();
    virtual void Transform(const Scaleform::Render::Matrix2x4<float> &);
    virtual Scaleform::Render::Matrix2x4<float> StretchTo(float, float, float, float);
    virtual unsigned int GetMeshCount() const;
    virtual unsigned int GetMeshVertexCount(unsigned int) const;
    virtual unsigned int GetMeshTriangleCount(unsigned int) const;
    virtual void GetMesh(unsigned int, Scaleform::Render::TessMesh *) const;
    virtual unsigned int GetVertices(Scaleform::Render::TessMesh *, Scaleform::Render::TessVertex *, unsigned int) const;
    virtual void GetTrianglesI16(unsigned int, unsigned short *, unsigned int, unsigned int) const;
    void SortTrianglesByVertex1(unsigned int);
    virtual unsigned int GetVertexCount() const;
    const Scaleform::Render::TessVertex & GetVertex(unsigned int) const;
    Scaleform::Render::Tessellator::TriangleType & GetTriangle(unsigned int, unsigned int);
    const Scaleform::Render::Tessellator::TriangleType & GetTriangle(unsigned int, unsigned int) const;
    unsigned int GetSrcVertexCount() const;
    const Scaleform::Render::Tessellator::SrcVertexType & GetSrcVertex(unsigned int) const;
private:
    void clearHeap1();
    void monotonize();
    static bool cmpMonoChains(const Scaleform::Render::Tessellator::MonoChainType *, const Scaleform::Render::Tessellator::MonoChainType *);
    static bool cmpActiveChains(const Scaleform::Render::Tessellator::MonoChainType *, const Scaleform::Render::Tessellator::MonoChainType *);
    static bool cmpIntersectionY(const Scaleform::Render::Tessellator::IntersectionType &, const Scaleform::Render::Tessellator::IntersectionType &);
    bool forwardMin(int, int) const;
    bool reverseMin(int, int) const;
    bool forwardMax(int, int) const;
    bool reverseMax(int, int) const;
    void buildEdgeList(unsigned int, unsigned int, int, unsigned int, unsigned int);
    void decomposePath(const Scaleform::Render::Tessellator::PathType &);
    void addStyle(unsigned int, bool);
    void incStyles(const Scaleform::Render::Tessellator::MonoChainType *);
    unsigned short findElderStyle() const;
    void perceiveStyles(const Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType *, 4, 8> &);
    float calcX(const Scaleform::Render::Tessellator::EdgeType *, float) const;
    unsigned int nextScanbeam(float, float, unsigned int, unsigned int);
    void setupIntersections();
    unsigned int addEventVertex(const Scaleform::Render::Tessellator::MonoChainType *, float, bool);
    unsigned int addEventVertex(const Scaleform::Render::Tessellator::SrcVertexType &);
    void addPendingEnd(Scaleform::Render::Tessellator::ScanChainType *, Scaleform::Render::Tessellator::ScanChainType *, float);
    unsigned int lastMonoVertex(const Scaleform::Render::Tessellator::MonotoneType *) const;
    void removeLastMonoVertex(Scaleform::Render::Tessellator::MonotoneType *);
    static void resetMonotone(Scaleform::Render::Tessellator::MonotoneType *, unsigned int);
    void startMonotone(Scaleform::Render::Tessellator::ScanChainType *, unsigned int);
    Scaleform::Render::Tessellator::MonotoneType * startMonotone(unsigned int);
    void replaceMonotone(Scaleform::Render::Tessellator::PendingEndType *, unsigned int);
    void replaceMonotone(Scaleform::Render::Tessellator::ScanChainType *, unsigned int);
    static int pendingMonotoneStyle(const Scaleform::Render::Tessellator::PendingEndType *apPendingEndType) {
        return apPendingEndType->monotone ? apPendingEndType->monotone->style : 0;
    }
    static int startingMonotoneStyle(const Scaleform::Render::Tessellator::ScanChainType *apScanChainType) {
        return apScanChainType->chain->rightAbove;
    }
    void connectPendingToLeft(Scaleform::Render::Tessellator::ScanChainType *, unsigned int);
    void connectPendingToRight(Scaleform::Render::Tessellator::ScanChainType *, unsigned int);
    void connectStartingToPending(Scaleform::Render::Tessellator::ScanChainType *, Scaleform::Render::Tessellator::BaseLineType *);
    void connectStartingToLeft(Scaleform::Render::Tessellator::ScanChainType *, Scaleform::Render::Tessellator::BaseLineType *, unsigned int);
    void connectStartingToRight(Scaleform::Render::Tessellator::ScanChainType *, Scaleform::Render::Tessellator::BaseLineType *, unsigned int);
    void connectStarting(Scaleform::Render::Tessellator::ScanChainType *, Scaleform::Render::Tessellator::BaseLineType *);
    void growMonotone(Scaleform::Render::Tessellator::ScanChainType *, unsigned int);
    void growMonotone(Scaleform::Render::Tessellator::MonotoneType *, unsigned int, unsigned int);
    void growMonotone(Scaleform::Render::Tessellator::MonotoneType *, unsigned int);
    unsigned int nextChainInBundle(unsigned int, unsigned int, unsigned int) const;
    void sweepScanbeam(const Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType *, 4, 8> &, float);
    void swapChains(unsigned int, unsigned int);
    void processInterior(float, float, unsigned int);
    unsigned int setMesh(unsigned int, unsigned int);
    unsigned int setMesh(unsigned int);
    unsigned int emitVertex(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, bool);
    unsigned int emitVertex(unsigned int, unsigned int, unsigned int, unsigned int);
    void splitMesh(Scaleform::Render::TessMesh *);
    static bool cmpEdgeAA(const Scaleform::Render::Tessellator::TmpEdgeAAType &, const Scaleform::Render::Tessellator::TmpEdgeAAType &);
    static bool cmpOuterEdges(const Scaleform::Render::Tessellator::OuterEdgeType &, const Scaleform::Render::Tessellator::OuterEdgeType &);
    static bool cmpStrokerEdges(const Scaleform::Render::Tessellator::StrokerEdgeType &, const Scaleform::Render::Tessellator::StrokerEdgeType &);
    static bool cmpStrokerNode1(const Scaleform::Render::Tessellator::StrokerEdgeType &, unsigned int);
    void collectFanEdges(Scaleform::Render::Tessellator::MonotoneType *);
    void collectFanEdges(const Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *, 4, 8> &, const Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *, 4, 8> &, unsigned int);
    unsigned int countFanEdges(Scaleform::Render::Tessellator::MonotoneType *);
    bool computeMiter(const Scaleform::Render::TessVertex &, const Scaleform::Render::TessVertex &, const Scaleform::Render::TessVertex &, Scaleform::Render::TessVertex *, Scaleform::Render::TessVertex *);
    void processFan(unsigned int, unsigned int);
    void emitTriangles();
    unsigned int addStrokerJoin(const Scaleform::Render::Tessellator::StrokerEdgeType *, const Scaleform::Render::Tessellator::StrokerEdgeType *);
    void emitStrokerVertex(float, float);
    void emitStrokerTrapezoid(const Scaleform::Render::Tessellator::StrokerEdgeType *, unsigned int, unsigned int);
    void addStrokerEdge(unsigned int, unsigned int);
    void processStrokerEdges();
    void processEdgeAA();
    void moveVertexAA(const Scaleform::Render::TessVertex &, Scaleform::Render::TessVertex *, const Scaleform::Render::TessVertex &, const Scaleform::Render::TessVertex &);
    void addTriangleAA(Scaleform::Render::Tessellator::MonoVertexType *, Scaleform::Render::Tessellator::MonoVertexType *, Scaleform::Render::Tessellator::MonoVertexType *, float);
    float triangleRatio(Scaleform::Render::Tessellator::MonoVertexType *, Scaleform::Render::Tessellator::MonoVertexType *, Scaleform::Render::Tessellator::MonoVertexType *) const;
    void triangulateMountainAA();
    void triangulateMonotoneAA(Scaleform::Render::Tessellator::MonotoneType *);
    void unflipTriangles();
    Scaleform::Render::LinearHeap * pHeap1;  // 0x8
    Scaleform::Render::LinearHeap * pHeap2;  // 0x10
    Scaleform::Render::Tessellator::FillRuleType FillRule;  // 0x18
    float Epsilon;  // 0x1c
    bool HasEpsilon;  // 0x20
    bool StrokerMode;  // 0x21
    bool InvasiveMerge;  // 0x22
    bool HasComplexFill;  // 0x23
    unsigned int VertexLimit;  // 0x24
    Scaleform::Render::ArrayUnsafe<unsigned long> ComplexFlags;  // 0x28
    unsigned int MaxStyle;  // 0x40
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::PathType, 4, 4> Paths;  // 0x48
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::SrcVertexType, 4, 16> SrcVertices;  // 0x70
    unsigned int LastVertex;  // 0x98
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::EdgeType, 4, 16> Edges;  // 0xa0
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType, 4, 16> MonoChains;  // 0xc8
    Scaleform::Render::ArrayUnsafe<Scaleform::Render::Tessellator::MonoChainType *> MonoChainsSorted;  // 0xf0
    Scaleform::Render::ArrayPaged<unsigned int, 4, 16> Scanbeams;  // 0x108
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType *, 4, 8> ActiveChains;  // 0x130
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType *, 4, 8> InteriorChains;  // 0x158
    Scaleform::Render::ArrayPaged<unsigned int, 4, 16> ValidChains;  // 0x180
    Scaleform::Render::ArrayPaged<unsigned int, 4, 16> InteriorOrder;  // 0x1a8
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::IntersectionType, 4, 4> Intersections;  // 0x1d0
    Scaleform::Render::ArrayUnsafe<int> StyleCounts;  // 0x1f8
    float LastX;  // 0x210
    float MinX;  // 0x214
    float MinY;  // 0x218
    float MaxX;  // 0x21c
    float MaxY;  // 0x220
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::ScanChainType, 4, 8> ChainsBelow;  // 0x228
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::ScanChainType, 4, 8> ChainsAbove;  // 0x250
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::BaseLineType, 4, 4> BaseLines;  // 0x278
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::PendingEndType, 4, 4> PendingEnds;  // 0x2a0
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonotoneType, 4, 16> Monotones;  // 0x2c8
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType, 4, 16> MonoVertices;  // 0x2f0
    Scaleform::Render::ArrayPaged<Scaleform::Render::TessVertex, 4, 16> MeshVertices;  // 0x318
    Scaleform::Render::ArrayMatrix<unsigned short> StyleMatrix;  // 0x340
    Scaleform::Render::ArrayPaged<Scaleform::Render::TessMesh, 4, 4> Meshes;  // 0x358
    Scaleform::Render::ArrayJagged<Scaleform::Render::Tessellator::TriangleType, 4, 16> MeshTriangles;  // 0x380
    unsigned int MonoStyle;  // 0x3a0
    unsigned int MeshIdx;  // 0x3a4
    unsigned int FactorOneFlag;  // 0x3a8
    float EdgeAAWidth;  // 0x3ac
    bool EdgeAAFlag;  // 0x3b0
    float IntersectionEpsilon;  // 0x3b4
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *, 4, 8> LeftChain;  // 0x3b8
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *, 4, 8> RightChain;  // 0x3e0
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::TmpEdgeAAType, 3, 4> TmpEdgeFan;  // 0x408
    Scaleform::Render::ArrayUnsafe<Scaleform::Render::Tessellator::EdgeAAType> EdgeFans;  // 0x430
    Scaleform::Render::ArrayPaged<unsigned int, 3, 4> StartFan;  // 0x448
    Scaleform::Render::ArrayPaged<unsigned int, 3, 4> EndFan;  // 0x470
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::OuterEdgeType, 4, 16> OuterEdges;  // 0x498
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StrokerEdgeType, 4, 16> StrokerEdges;  // 0x4c0
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *, 4, 2> MonoStack;  // 0x4e8
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::InnerQuadType, 4, 16> InnerQuads;  // 0x510
    Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StarVertexType, 4, 16> StarVertices;  // 0x538
    int FakeVar;  // 0x560
};

}  // namespace Render

}  // namespace Scaleform
