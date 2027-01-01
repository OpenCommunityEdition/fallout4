#include "f4_common.h"
#include <string.h>
#include <math.h>
#include <stddef.h>

// @f4 0x1421d6fa0
// Scaleform::Render::ShapeMeshProvider::GetCorrectBounds   render_shapemeshprovider.cpp:1827
namespace f4m_1421d6fb0 {
namespace Scaleform {

// RefCountImplCore's destructor has no binding in the shared symbol map.
class RefCountImplCore_FUN_14210ead0 {
public:
    virtual ~RefCountImplCore_FUN_14210ead0();

private:
    int RefCount;
};

class RefCountVImpl : public RefCountImplCore_FUN_14210ead0 {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

private:
    T* pObject;
};

namespace Render {

template <class T>
class Matrix2x4;

template <class T>
class Rect {
public:
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

    T x1, y1, x2, y2;
};

struct FillStyleType;
struct StrokeStyleType;
struct StrokeGenerator;
struct ToleranceParams;

struct ShapePosInfo {
    explicit ShapePosInfo(unsigned position)
        : Pos(position), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
          NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
    {}

    unsigned Pos;
    int StartX, StartY, LastX, LastY;
    unsigned FillBase, StrokeBase, NumFillBits, NumStrokeBits, Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

enum ShapePathType { ShapeEnd, ShapeNewPath, ShapeNewLayer };
enum PathEdgeType { EdgeEnd, EdgeLine, EdgeQuad, EdgeCubic };

class ShapeDataInterface : public RefCountVImpl {
public:
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned, FillStyleType*) const;
    virtual void GetStrokeStyle(unsigned, StrokeStyleType*) const;
    virtual unsigned GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo*, float*, unsigned*) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo*, float*) const;
    virtual void SkipPathData(ShapePosInfo*) const;
};

struct MorphShapeData : public RefCountVImpl {};

class MorphInterpolator : public ShapeDataInterface {
public:
    MorphInterpolator(ShapeDataInterface*, MorphShapeData*, float, const ShapePosInfo&);

private:
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
    float MorphRatio;
    mutable ShapePosInfo Pos;
    ShapePosInfo StartPos;
};

template <class Transformer>
void ExpandBoundsToPath(const ShapeDataInterface&, const Transformer&, ShapePosInfo*, float*, Rect<float>*);

template <class Transformer>
void ExpandBoundsToStrokes(const ShapeDataInterface&, const Transformer&, StrokeGenerator*, const ToleranceParams&,
                          Rect<float>*);

template <class Transformer>
void ExpandBoundsToStrokesSimplified(const ShapeDataInterface&, const Transformer&, Rect<float>*);

class ShapeMeshProvider {
public:
    virtual Rect<float> GetCorrectBounds(const Matrix2x4<float>&, float, StrokeGenerator*, const ToleranceParams*) const;

private:
    unsigned char ProviderState[0x40];
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
};

enum BoundEdges { BoundOuterEdges, BoundFillEdges, BoundAllEdges };

template <class Transformer>
inline void ExpandBoundsToFill(const ShapeDataInterface& shape, const Transformer& transform, Rect<float>* bounds,
                               BoundEdges edges)
{
    ShapePosInfo position(shape.GetStartingPos());
    float coordinates[6];
    unsigned styles[3];
    while (shape.ReadPathInfo(&position, coordinates, styles) != ShapeEnd) {
        bool includePath;
        switch (edges) {
        case BoundOuterEdges:
            includePath = (styles[0] == 0) != (styles[1] == 0);
            break;
        case BoundFillEdges:
            includePath = styles[0] != styles[1];
            break;
        case BoundAllEdges:
            includePath = true;
            break;
        default:
            includePath = false;
            break;
        }
        if (includePath)
            ExpandBoundsToPath(shape, transform, &position, coordinates, bounds);
        else
            shape.SkipPathData(&position);
    }
}

template <class Transformer>
inline Rect<float> ComputeBoundsFillAndStrokes(const ShapeDataInterface& shape, const Transformer& transform,
                                              StrokeGenerator* generator, const ToleranceParams& tolerance,
                                              BoundEdges edges)
{
    Rect<float> bounds(1e30f, 1e30f, -1e30f, -1e30f);
    ExpandBoundsToFill(shape, transform, &bounds, edges);
    if (shape.GetStrokeStyleCount()) {
        shape.Rewind();
        ExpandBoundsToStrokes(shape, transform, generator, tolerance, &bounds);
    }
    return bounds;
}

template <class Transformer>
inline Rect<float> ComputeBoundsFillAndStrokesSimplified(const ShapeDataInterface& shape, const Transformer& transform,
                                                        BoundEdges edges)
{
    Rect<float> bounds(1e30f, 1e30f, -1e30f, -1e30f);
    ExpandBoundsToFill(shape, transform, &bounds, edges);
    if (shape.GetStrokeStyleCount()) {
        shape.Rewind();
        ExpandBoundsToStrokesSimplified(shape, transform, &bounds);
    }
    return bounds;
}

// src: PC_PDB_2019 0x1421d6fb0
Rect<float> ShapeMeshProvider::GetCorrectBounds(const Matrix2x4<float>& transform, float morphRatio,
                                               StrokeGenerator* strokeGenerator, const ToleranceParams* tolerance) const
{
    MorphInterpolator interpolator(pShapeData, pMorphData, morphRatio, ShapePosInfo(pShapeData->GetStartingPos()));
    if (strokeGenerator)
        return ComputeBoundsFillAndStrokes(interpolator, transform, strokeGenerator, *tolerance, BoundOuterEdges);
    return ComputeBoundsFillAndStrokesSimplified(interpolator, transform, BoundOuterEdges);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421d6fb0

// @f4 0x1421d7250
// Scaleform::Render::ShapeMeshProvider::GetData   render_shapemeshprovider.cpp:1573
namespace f4m_1421d7260 {
namespace Scaleform
{
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;
    struct AllocInfo;
    class SysAllocPaged;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(size_t arena) = 0;
    virtual bool ArenaIsEmpty(size_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(size_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void ReleaseOnFree(void* ptr) = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
};

class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

class RefCountVImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();

    void* operator new(size_t size) { return Memory::pGlobalHeap->Alloc(size); }
    void operator delete(void* p);
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    Ptr<C>& operator=(C& robj)
    {
        if (pObject)
            pObject->Release();
        pObject = &robj;
        return *this;
    }

    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }

protected:
    C* pObject;
};

namespace Render
{
class VertexOutput
{
public:
    virtual ~VertexOutput();
};

template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class __declspec(align(16)) Matrix2x4Data
{
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    Matrix2x4() { SetIdentity(); }

    void SetIdentity()
    {
        this->M[0][0] = 1;
        this->M[0][1] = 0;
        this->M[0][2] = 0;
        this->M[0][3] = 0;
        this->M[1][0] = 0;
        this->M[1][1] = 1;
        this->M[1][2] = 0;
        this->M[1][3] = 0;
    }
};

typedef Matrix2x4<float> Matrix2F;
typedef Rect<float> RectF;

struct Scale9GridData : public RefCountVImpl
{
    RectF S9Rect;
    RectF Bounds;
    Matrix2F ShapeMtx;
    Matrix2F Scale9Mtx;
    Matrix2F ViewMtx;
};

struct Scale9GridInfo : public RefCountVImpl
{
    Scale9GridInfo(const Scale9GridData* s9g, const Matrix2F& viewMtx);

    RectF Scale9;
    Matrix2F S9gMatrix;
    Matrix2F ShapeMatrix;
    RectF Bounds;
    RectF ResultingGrid;
    Matrix2F InverseMatrix;
    Matrix2F ResultingMatrices[9];
};

class MeshProvider;

class MeshBase : public RefCountVImpl
{
public:
    unsigned GetLayer() const { return Layer; }

    void* pStagingVTable;
    void* pStagingPrev;
    void* pStagingNext;
    size_t StagingBufferSize;
    size_t StagingBufferOffset;
    size_t StagingBufferIndexOffset;
    unsigned PinCount;
    unsigned VertexCount;
    unsigned IndexCount;
    class Renderer2DImpl* pRenderer2D;
    Ptr<MeshProvider> pProvider;
    Ptr<Scale9GridData> pScale9Grid;
    Matrix2F ViewMatrix;
    float MorphRatio;
    unsigned Layer;
    unsigned MGFlags;
};

class MeshProvider
{
public:
    virtual bool GetData(MeshBase* mesh, VertexOutput* verOut, unsigned meshGenFlags) = 0;
};

class MeshProvider_RCImpl : public RefCountVImpl, public MeshProvider
{
};

class MeshKeyManager;
class MeshKeySet;

class MeshKeySetHandle
{
public:
    MeshKeyManager* pManager;
    MeshKeySet* pKeySet;
};

class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
public:
    MeshKeySetHandle hKeySet;
};

template <class T>
class ArrayLH_POD
{
public:
    T& operator[](size_t i) { return Data[i]; }

    T* Data;
    size_t Size;
    size_t Policy;
};

class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    enum I9gType
    {
        I9G_None,
        I9G_Image
    };

    struct DrawLayerType
    {
        unsigned StartPos;
        unsigned StartFill;
        unsigned FillCount;
        unsigned StrokeStyle;
        I9gType Image9GridType;
    };

    virtual bool GetData(MeshBase* mesh, VertexOutput* verOut, unsigned meshGenFlags);

private:
    bool generateImage9Grid(Scale9GridInfo* s9g, MeshBase* mesh, VertexOutput* verOut, unsigned drawLayer);
    bool tessellateFill(const Scale9GridInfo* s9g, unsigned drawLayer, MeshBase* mesh, VertexOutput* verOut,
                        unsigned meshGenFlags);
    bool tessellateStroke(const Scale9GridInfo* s9g, unsigned strokeStyle, unsigned drawLayer, MeshBase* mesh,
                          VertexOutput* verOut, unsigned meshGenFlags);

    ArrayLH_POD<DrawLayerType> DrawLayers;
};

// src: PC_PDB_2019 0x1421d7260
bool ShapeMeshProvider::GetData(MeshBase* mesh, VertexOutput* verOut, unsigned meshGenFlags)
{
    struct DrawRequest
    {
        unsigned drawLayer;
        unsigned meshGenFlags;

        DrawRequest(unsigned layer, unsigned flags) : drawLayer(layer), meshGenFlags(flags) {}
    };

    const DrawRequest request(mesh->GetLayer(), meshGenFlags);
    Ptr<Scale9GridInfo> s9g;

    if (mesh->pScale9Grid && DrawLayers[request.drawLayer].Image9GridType != I9G_None)
    {
        s9g = *new Scale9GridInfo(mesh->pScale9Grid, Matrix2F());
        return generateImage9Grid(s9g, mesh, verOut, request.drawLayer);
    }

    if (mesh->pScale9Grid)
        s9g = *new Scale9GridInfo(mesh->pScale9Grid, mesh->pScale9Grid->ViewMtx);

    unsigned strokeStyle = DrawLayers[request.drawLayer].StrokeStyle;
    if (strokeStyle == 0)
        return tessellateFill(s9g, request.drawLayer, mesh, verOut, request.meshGenFlags);
    return tessellateStroke(s9g, strokeStyle, request.drawLayer, mesh, verOut, request.meshGenFlags);
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421d7260

// @f4 0x1421db880
// Scaleform::Render::ShapeMeshProvider::addFill   render_shapemeshprovider.cpp:763
namespace f4m_1421db890 {
namespace Scaleform {

class RefCountImplCore_FUN_14210ead0 {
public:
    virtual ~RefCountImplCore_FUN_14210ead0();

private:
    long RefCount;
};

typedef RefCountImplCore_FUN_14210ead0 RefCountImplCore;

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    Ptr() : pObject(nullptr) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

namespace Render {

struct ToleranceParams;
struct StrokeStyleType;
class ComplexFill : public RefCountVImpl {};

struct FillStyleType {
    unsigned Color;
    Ptr<ComplexFill> pFill;
};

struct ShapePosInfo {
    explicit ShapePosInfo(unsigned pos)
        : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0),
          NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Scale(1.0f), Initialized(false)
    {}

    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Scale;
    bool Initialized;
};

enum ShapePathType { Shape_EndShape, Shape_NewPath, Shape_NewLayer };
enum PathEdgeType { Edge_EndPath, Edge_LineTo, Edge_QuadTo, Edge_CubicTo };

class ShapeDataInterface : public RefCountVImpl {
public:
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned index, FillStyleType* style) const;
    virtual void GetStrokeStyle(unsigned index, StrokeStyleType* style) const;
    virtual unsigned GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coordinates, unsigned* styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};

class ShapeDataFloat : public ShapeDataInterface {
    unsigned char FloatShapeState[0x58];
};

struct MorphShapeData : RefCountVImpl {
    unsigned char MorphState[0x38];
    ShapeDataFloat Shape1;
    ShapeDataFloat Shape2;
};

class MorphInterpolator : public ShapeDataInterface {
public:
    MorphInterpolator(ShapeDataInterface* shape, MorphShapeData* morph, float ratio, const ShapePosInfo& pos);

    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coordinates, unsigned* styles) const
    {
        if (!pMorphData.GetPtr())
            return pShapeData->ReadPathInfo(pos, coordinates, styles);

        float target[6];
        unsigned targetStyles[3];
        ShapePathType path = pMorphData->Shape1.ReadPathInfo(pos, coordinates, styles);
        pMorphData->Shape2.ReadPathInfo(&Pos2, target, targetStyles);
        if (path != Shape_EndShape) {
            coordinates[0] += (target[0] - coordinates[0]) * MorphRatio;
            coordinates[1] += (target[1] - coordinates[1]) * MorphRatio;
        }
        return path;
    }

    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const
    {
        if (!pMorphData.GetPtr())
            return pShapeData->ReadEdge(pos, coordinates);

        float target[6];
        PathEdgeType edge = pMorphData->Shape1.ReadEdge(pos, coordinates);
        pMorphData->Shape2.ReadEdge(&Pos2, target);
        if (edge != Edge_EndPath) {
            coordinates[0] += (target[0] - coordinates[0]) * MorphRatio;
            coordinates[1] += (target[1] - coordinates[1]) * MorphRatio;
            if (edge == Edge_QuadTo || edge == Edge_CubicTo) {
                coordinates[2] += (target[2] - coordinates[2]) * MorphRatio;
                coordinates[3] += (target[3] - coordinates[3]) * MorphRatio;
                if (edge == Edge_CubicTo) {
                    coordinates[4] += (target[4] - coordinates[4]) * MorphRatio;
                    coordinates[5] += (target[5] - coordinates[5]) * MorphRatio;
                }
            }
        }
        return edge;
    }

    virtual void SkipPathData(ShapePosInfo* pos) const
    {
        if (!pMorphData.GetPtr()) {
            pShapeData->SkipPathData(pos);
        } else {
            pMorphData->Shape1.SkipPathData(pos);
            pMorphData->Shape2.SkipPathData(&Pos2);
        }
    }

private:
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
    float MorphRatio;
    mutable ShapePosInfo Pos2;
    mutable ShapePosInfo SavedPos2;
};

class TransformerBase {
public:
    virtual ~TransformerBase();
    virtual void Transform(float* x, float* y) const;
};

class TessBase {
public:
    virtual ~TessBase();
    virtual void Clear();
    virtual float GetLastX() const;
    virtual float GetLastY() const;
    virtual void AddVertex(float x, float y);
    virtual void ClosePath();
    virtual void FinalizePath(unsigned left, unsigned right, bool leftComplex, bool rightComplex);
};

class Tessellator : public TessBase {
    unsigned char TessellatorState[0x560];
};

struct MeshGenerator {
    unsigned char LinearHeapState[0xa0];
    Tessellator mTess;
};

void TessellateQuadCurve(TessBase* tess, const ToleranceParams* tolerance, float cx, float cy, float ax, float ay);
void TessellateCubicCurve(TessBase* tess, const ToleranceParams& tolerance,
                          float cx1, float cy1, float cx2, float cy2, float ax, float ay);

class ShapeMeshProvider {
    void addFill(MeshGenerator* gen, const ToleranceParams& tolerance, const TransformerBase* transformer,
                 unsigned startPos, float morphRatio);

    static bool hasComplexFill(const ShapeDataInterface* shape, unsigned style)
    {
        if (style) {
            FillStyleType fill;
            shape->GetFillStyle(style, &fill);
            return fill.pFill.GetPtr() != nullptr;
        }
        return false;
    }

    unsigned char MeshProviderState[0x58];
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
};

// src: PC_PDB_2019 0x1421db890
void ShapeMeshProvider::addFill(MeshGenerator* gen, const ToleranceParams& tolerance,
                                const TransformerBase* transformer, unsigned startPos, float morphRatio)
{
    ShapePosInfo pos(startPos);
    ShapePosInfo morphPos(startPos);
    bool first = true;
    MorphInterpolator shape(pShapeData.GetPtr(), pMorphData.GetPtr(), morphRatio, morphPos);
    float coordinates[6];
    unsigned styles[3];
    ShapePathType path;
    while ((path = shape.ReadPathInfo(&pos, coordinates, styles)) != Shape_EndShape) {
        if (!first && path == Shape_NewLayer)
            break;
        first = false;
        if (styles[0] != styles[1]) {
            transformer->Transform(&coordinates[0], &coordinates[1]);
            TessBase* tess = &gen->mTess;
            tess->AddVertex(coordinates[0], coordinates[1]);

            PathEdgeType edge;
            while ((edge = shape.ReadEdge(&pos, coordinates)) != Edge_EndPath) {
                if (edge == Edge_LineTo) {
                    transformer->Transform(&coordinates[0], &coordinates[1]);
                    tess->AddVertex(coordinates[0], coordinates[1]);
                } else if (edge == Edge_QuadTo) {
                    transformer->Transform(&coordinates[0], &coordinates[1]);
                    transformer->Transform(&coordinates[2], &coordinates[3]);
                    TessellateQuadCurve(tess, &tolerance, coordinates[0], coordinates[1], coordinates[2], coordinates[3]);
                } else if (edge == Edge_CubicTo) {
                    transformer->Transform(&coordinates[0], &coordinates[1]);
                    transformer->Transform(&coordinates[2], &coordinates[3]);
                    transformer->Transform(&coordinates[4], &coordinates[5]);
                    TessellateCubicCurve(tess, tolerance, coordinates[0], coordinates[1], coordinates[2],
                                         coordinates[3], coordinates[4], coordinates[5]);
                }
            }

            tess->FinalizePath(styles[0], styles[1], hasComplexFill(pShapeData.GetPtr(), styles[0]),
                               hasComplexFill(pShapeData.GetPtr(), styles[1]));
        } else {
            shape.SkipPathData(&pos);
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421db890

// @f4 0x1421dc2f0
// Scaleform::Render::ShapeMeshProvider::addToStrokeSorter   render_shapemeshprovider.cpp:853
namespace f4m_1421dc300 {
namespace Scaleform {

class RefCountImplCore_FUN_14210ead0 {
public:
    virtual ~RefCountImplCore_FUN_14210ead0();

private:
    long RefCount;
};

typedef RefCountImplCore_FUN_14210ead0 RefCountImplCore;

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template <class T> class Ptr {
public:
    Ptr() : pObject(nullptr) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

namespace Render {

class ComplexFill : public RefCountVImpl {};
struct DashArray : RefCountVImpl {};
struct FillStyleType;
struct ToleranceParams;

struct StrokeStyleType {
    enum { Hinting = 1 };

    float Width;
    float Units;
    unsigned Flags;
    float Miter;
    unsigned Color;
    Ptr<ComplexFill> pFill;
    Ptr<DashArray> pDashes;
};

struct ShapePosInfo {
    explicit ShapePosInfo(unsigned pos)
        : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0),
          NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Scale(1.0f), Initialized(false)
    {}

    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Scale;
    bool Initialized;
};

enum ShapePathType { Shape_EndShape, Shape_NewPath, Shape_NewLayer };
enum PathEdgeType { Edge_EndPath, Edge_LineTo, Edge_QuadTo, Edge_CubicTo };

class ShapeDataInterface : public RefCountVImpl {
public:
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned index, FillStyleType* style) const;
    virtual void GetStrokeStyle(unsigned index, StrokeStyleType* style) const;
    virtual unsigned GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coordinates, unsigned* styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};

class ShapeDataFloat : public ShapeDataInterface {
    unsigned char FloatShapeState[0x58];
};

struct MorphShapeData : RefCountVImpl {
    unsigned char MorphState[0x38];
    ShapeDataFloat Shape1;
    ShapeDataFloat Shape2;
};

class MorphInterpolator : public ShapeDataInterface {
public:
    MorphInterpolator(ShapeDataInterface* shape, MorphShapeData* morph, float ratio, const ShapePosInfo& pos);

    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coordinates, unsigned* styles) const
    {
        if (!pMorphData.GetPtr())
            return pShapeData->ReadPathInfo(pos, coordinates, styles);

        float target[6];
        unsigned targetStyles[3];
        ShapePathType path = pMorphData->Shape1.ReadPathInfo(pos, coordinates, styles);
        pMorphData->Shape2.ReadPathInfo(&Pos2, target, targetStyles);
        if (path != Shape_EndShape) {
            coordinates[0] += (target[0] - coordinates[0]) * MorphRatio;
            coordinates[1] += (target[1] - coordinates[1]) * MorphRatio;
        }
        return path;
    }

    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const
    {
        if (!pMorphData.GetPtr())
            return pShapeData->ReadEdge(pos, coordinates);

        float target[6];
        PathEdgeType edge = pMorphData->Shape1.ReadEdge(pos, coordinates);
        pMorphData->Shape2.ReadEdge(&Pos2, target);
        if (edge != Edge_EndPath) {
            coordinates[0] += (target[0] - coordinates[0]) * MorphRatio;
            coordinates[1] += (target[1] - coordinates[1]) * MorphRatio;
            if (edge == Edge_QuadTo || edge == Edge_CubicTo) {
                coordinates[2] += (target[2] - coordinates[2]) * MorphRatio;
                coordinates[3] += (target[3] - coordinates[3]) * MorphRatio;
                if (edge == Edge_CubicTo) {
                    coordinates[4] += (target[4] - coordinates[4]) * MorphRatio;
                    coordinates[5] += (target[5] - coordinates[5]) * MorphRatio;
                }
            }
        }
        return edge;
    }

    virtual void SkipPathData(ShapePosInfo* pos) const
    {
        if (!pMorphData.GetPtr()) {
            pShapeData->SkipPathData(pos);
        } else {
            pMorphData->Shape1.SkipPathData(pos);
            pMorphData->Shape2.SkipPathData(&Pos2);
        }
    }

private:
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
    float MorphRatio;
    mutable ShapePosInfo Pos2;
    mutable ShapePosInfo SavedPos2;
};

class TransformerBase {
public:
    virtual ~TransformerBase();
    virtual void Transform(float* x, float* y) const;
    virtual float GetScale() const;
};

class TessBase {
public:
    virtual ~TessBase();
    virtual void Clear();
    virtual float GetLastX() const;
    virtual float GetLastY() const;
    virtual void AddVertex(float x, float y);
    virtual void ClosePath();
    virtual void FinalizePath(unsigned left, unsigned right, bool leftComplex, bool rightComplex);
};

class StrokeSorter : public TessBase {
public:
    void AddVertexNV(float x, float y, unsigned segmentType);
    void AddQuad(float cx, float cy, float ax, float ay);
    void AddCubic(float cx1, float cy1, float cx2, float cy2, float ax, float ay);
    void Sort();
    void GenerateDashes(const DashArray* dashes, const ToleranceParams& tolerance, float scale);
    void Transform(const TransformerBase* transformer);
    void Snap(float offsetX, float offsetY);
    void AddOffset(float offsetX, float offsetY);
};

struct MeshGenerator {
    unsigned char TessellationState[0x660];
    StrokeSorter Sorter;
};

class ShapeMeshProvider {
public:
    void GetStrokeStyle(unsigned styleIndex, StrokeStyleType* style, float morphRatio) const;

private:
    void addToStrokeSorter(MeshGenerator* generator, const ToleranceParams& tolerance,
                           const TransformerBase* transformer, unsigned startPos, unsigned strokeIndex,
                           float snapOffset, float morphRatio);

    unsigned char MeshProviderState[0x58];
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
};

// src: PC_PDB_2019 0x1421dc300
void ShapeMeshProvider::addToStrokeSorter(MeshGenerator* generator, const ToleranceParams& tolerance,
                                          const TransformerBase* transformer, unsigned startPos,
                                          unsigned strokeIndex, float snapOffset, float morphRatio)
{
    ShapePosInfo pos(startPos);
    ShapePosInfo morphPos(startPos);
    StrokeStyleType stroke;
    GetStrokeStyle(strokeIndex, &stroke, morphRatio);
    MorphInterpolator shape(pShapeData.GetPtr(), pMorphData.GetPtr(), morphRatio, morphPos);
    bool first = true;
    float coordinates[6];
    unsigned styles[3];
    ShapePathType path;
    while ((path = shape.ReadPathInfo(&pos, coordinates, styles)) != Shape_EndShape) {
        if (!first && path == Shape_NewLayer)
            break;
        first = false;
        if (styles[2] == strokeIndex) {
            StrokeSorter& sorter = generator->Sorter;
            sorter.AddVertexNV(coordinates[0], coordinates[1], Edge_LineTo);
            PathEdgeType edge;
            while ((edge = shape.ReadEdge(&pos, coordinates)) != Edge_EndPath) {
                if (edge == Edge_LineTo) {
                    sorter.AddVertexNV(coordinates[0], coordinates[1], Edge_LineTo);
                } else if (edge == Edge_QuadTo) {
                    sorter.AddQuad(coordinates[0], coordinates[1], coordinates[2], coordinates[3]);
                } else if (edge == Edge_CubicTo) {
                    sorter.AddCubic(coordinates[0], coordinates[1], coordinates[2], coordinates[3],
                                    coordinates[4], coordinates[5]);
                }
            }
            sorter.FinalizePath(0, 0, false, false);
        } else {
            shape.SkipPathData(&pos);
        }
    }

    generator->Sorter.Sort();
    if (stroke.pDashes.GetPtr())
        generator->Sorter.GenerateDashes(stroke.pDashes.GetPtr(), tolerance, transformer->GetScale());
    generator->Sorter.Transform(transformer);
    if (stroke.Flags & StrokeStyleType::Hinting) {
        if (!stroke.pDashes.GetPtr())
            generator->Sorter.Snap(snapOffset, snapOffset);
    } else if (snapOffset > 0.0f) {
        generator->Sorter.AddOffset(snapOffset, snapOffset);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421dc300

// @f4 0x1421dc820
// Scaleform::Render::ShapeMeshProvider::checkI9gLayer   render_shapemeshprovider.cpp:665
namespace f4m_1421dc830 {
// src: PC_PDB_2019 0x1421dc830 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (member, GetPtr, operator->, destructor; the destructor's release call is RefCountImpl's, by placeholder)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
        }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        class Image;
        class GradientData;
        class MorphShapeData;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (enum values)
        enum WrapMode
        {
            Wrap_Repeat = 0,
            Wrap_Clamp = 1,
            Wrap_Mask = 1,
            Wrap_Count = 2
        };

        // src: PDB 1.10.155 (enum name; values not used here)
        enum PathEdgeType
        {
        };

        // src: PDB 1.10.155 (enum values)
        enum ShapePathType
        {
            Shape_NewPath = 1,
            Shape_NewLayer = 2,
            Shape_EndShape = 0
        };

        // src: PDB 1.10.155 (member, GetWrapMode)
        struct ImageFillMode
        {
            WrapMode GetWrapMode() const { return (WrapMode)(Fill & (unsigned char)Wrap_Mask); }

            unsigned char Fill;
        };

        // src: PDB 1.10.155 (members, constructor)
        template <class T>
        struct Point
        {
            Point(T px, T py) : x(px), y(py) {}

            T x;
            T y;
        };

        // src: PDB 1.10.155 (IsFreeRotation, Transform; size)
        template <class T>
        class Matrix2x4
        {
        public:
            // the header's helpers; the game keeps IsFreeRotation out of line (library's default tolerance)
            inline bool IsFreeRotation(T tolerance = 1e-6f) const;
            Point<T> Transform(const Point<T>& p) const
            {
                return Point<T>(M[0][0] * p.x + M[0][1] * p.y + M[0][3], M[1][0] * p.x + M[1][1] * p.y + M[1][3]);
            }

            T M[2][4];
        };

        // a matrix rotates freely when the unit x vector, without the translation, keeps both components
        template <class T>
        inline bool Matrix2x4<T>::IsFreeRotation(T tolerance) const
        {
            Matrix2x4<T> linear(*this);
            linear.M[0][3] = 0;
            linear.M[1][3] = 0;
            Point<T> unitX = linear.Transform(Point<T>(1, 0));
            return fabsf(unitX.x) > tolerance && fabsf(unitX.y) > tolerance;
        }

        // src: PDB 1.10.155 (members). The PDB's base is RefCountBase<ComplexFill,71>, whose chain ends in RefCountImpl;
        // the stand-in derives from RefCountImpl directly.
        struct ComplexFill : public RefCountImpl
        {
            Ptr<Image> pImage;
            Ptr<GradientData> pGradient;
            Matrix2x4<float> ImageMatrix;
            ImageFillMode FillMode;
            unsigned int BindIndex;
        };

        // src: PDB 1.10.155 (members)
        struct FillStyleType
        {
            unsigned long Color;
            Ptr<ComplexFill> pFill;
        };

        // src: PDB 1.10.155 (members, constructor)
        struct ShapePosInfo
        {
            ShapePosInfo(unsigned int pos)
                : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };

        // src: PDB 1.10.155 (base, slots 0-10)
        class ShapeDataInterface : public RefCountImpl
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned int GetFillStyleCount() const = 0;
            virtual unsigned int GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned int idx, FillStyleType* p) const = 0;
            virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const = 0;
            virtual unsigned int GetStartingPos() const = 0;
            virtual void Rewind() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned int* styles) const = 0;
            virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
            virtual void SkipPathData(ShapePosInfo* pos) const;
        };

        // src: PDB 1.10.155 (slot 0, size)
        class MeshProvider_KeySupport
        {
        public:
            virtual ~MeshProvider_KeySupport();

            uint8_t unknown008[0x20];
        };

        // src: PDB 1.10.155 (base, members, DrawLayerType, checkI9gLayer)
        class ShapeMeshProvider : public MeshProvider_KeySupport
        {
        public:
            struct DrawLayerType
            {
                unsigned int StartPos;
                unsigned int StartFill;
                unsigned int FillCount;
                unsigned int StrokeStyle;
                int Image9GridType;
            };

            bool checkI9gLayer(const DrawLayerType& dl) const;

            uint8_t unknown028[0x30];
            Ptr<ShapeDataInterface> pShapeData;
            Ptr<MorphShapeData> pMorphData;
        };

        // a layer can take the image's 9-grid only without a morph, when its first path has exactly one fill (left
        // or right, no stroke) that is an unrotated, clamped image, and that one path is the whole layer
        bool ShapeMeshProvider::checkI9gLayer(const DrawLayerType& dl) const
        {
            if (pMorphData.GetPtr())
            {
                return false;
            }

            ShapePosInfo posInfo(dl.StartPos);
            float coords[6];
            unsigned int styles[3];
            ShapePathType type = pShapeData->ReadPathInfo(&posInfo, coords, styles);
            if ((type == Shape_NewLayer || type == Shape_NewPath) && (styles[0] == 0) != (styles[1] == 0) &&
                styles[2] == 0)
            {
                unsigned int index = styles[0] ? styles[0] : styles[1];
                FillStyleType f;
                pShapeData->GetFillStyle(index, &f);
                if (f.pFill.GetPtr() != 0 && f.pFill->pImage.GetPtr() != 0 && !f.pFill->ImageMatrix.IsFreeRotation() &&
                    f.pFill->FillMode.GetWrapMode() == Wrap_Clamp)
                {
                    pShapeData->SkipPathData(&posInfo);
                    type = pShapeData->ReadPathInfo(&posInfo, coords, styles);
                    if (type == Shape_NewLayer || type == Shape_EndShape)
                    {
                        return true;
                    }
                }
            }
            return false;
        }
    }
}
}   // namespace f4m_1421dc830

