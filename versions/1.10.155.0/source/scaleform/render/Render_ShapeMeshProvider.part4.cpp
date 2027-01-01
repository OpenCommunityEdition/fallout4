#include "f4_common.h"
#include <string.h>
#include <math.h>
#include <stddef.h>

// @f4 0x1421d23b0
// Scaleform::Render::ExpandBoundsToLayerStrokes<Scaleform::Render::Matrix2x4<float> >   render_boundbox.h:536
namespace f4m_1421d23c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421d23c0
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
public:
    inline C* operator -> ()  const        ;
    inline operator C* () const            ;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
public:
    MemoryHeap* GetMemoryHeap() { return pHeap; }
private:
    MemoryHeap*     pHeap;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
};
class BitSet
{
public:
    BitSet(MemoryHeap* heap) :
        Size(32),
        Local(0),
        pData(&Local),
        pHeap(heap)
    {}
    ~BitSet()
    {
        if (pData != &Local)
            pHeap->Free(pData);
    }
    void Set(unsigned bit)
    {
        if (bit >= Size)
            resize(bit+1);
        pData[bit >> 5] |= 1 << (bit & 31);
    }
    UInt32 operator [] (unsigned bit) const
    {
        return (bit < Size) ? (pData[bit >> 5] & (1 << (bit & 31))) : 0;
    }
private:
    void resize(unsigned newSize)
    {
        unsigned oldWords = (Size    + 31) >> 5;
        unsigned newWords = (newSize + 31) >> 5;
        if (newWords < oldWords*2)
            newWords = oldWords*2;
        if (newWords > oldWords)
        {
            if (pData == &Local)
            {
                pData = (UInt32*)pHeap->Alloc(newWords * sizeof(UInt32));
                *pData = Local;
            }
            else
            {
                pData = (UInt32*)pHeap->Realloc(pData, newWords * sizeof(UInt32));
            }
            memset(pData + oldWords, 0, (newWords - oldWords) * sizeof(UInt32));
            Size = newWords * 32;
        }
    }
    unsigned    Size;
    UInt32      Local;
    UInt32*     pData;
    MemoryHeap* pHeap;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline bool IsNormal() const   { return (x2 >= x1) && (y2 >= y1); }
    inline Rect<T>& ExpandToPoint(T x, T y);
};
template <class T>
inline Rect<T>& Rect<T>::ExpandToPoint(T x, T y)
{
    x1 = Alg::Min<T>(x1, x);
    y1 = Alg::Min<T>(y1, y);
    x2 = Alg::Max<T>(x2, x);
    y2 = Alg::Max<T>(y2, y);
    return *this;
}
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
     T       GetScale() const;
     T       GetXScale() const;
     T       GetYScale() const;
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform { namespace Render {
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
    ShapePosInfo(unsigned pos) ;
};
enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};
enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
enum StrokeStyleFlags
{
    StrokeFlag_StrokeHinting  = 0x0001,
    StrokeScaling_Normal      = 0x0000,
    StrokeScaling_Horizontal  = 0x0002,
    StrokeScaling_Vertical    = 0x0004,
    StrokeScaling_None        = 0x0006,
    StrokeScaling_Mask        = 0x0006,
    StrokeFlag_ComplexFill    = 0x0008,
    StrokeJoin_Round          = 0x0000,
    StrokeJoin_Bevel          = 0x0010,
    StrokeJoin_Miter          = 0x0020,
    StrokeJoin_Mask           = 0x0030,
    StrokeCap_Round           = 0x0000,
    StrokeCap_None            = 0x0040,
    StrokeCap_Square          = 0x0080,
    StrokeCap_Mask            = 0x00C0,
    StrokeEndCap_Round        = 0x0000,
    StrokeEndCap_None         = 0x0100,
    StrokeEndCap_Square       = 0x0200,
    StrokeEndCap_Mask         = 0x0300
};
struct FillStyleType
{
};
struct StrokeStyleType
{
    float               Width;
    unsigned            Flags;
    float               Miter;
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
public:
    virtual bool     IsEmpty() const ;
    virtual unsigned GetFillStyleCount()   const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
    virtual unsigned GetStartingPos() const = 0;
    virtual void Rewind() const ;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline void PointOnQuadCurve(CoordType x1, CoordType y1,
                             CoordType x2, CoordType y2,
                             CoordType x3, CoordType y3,
                             CoordType t,
                             CoordType* x, CoordType* y);
inline void PointOnCubicCurve(CoordType x1, CoordType y1,
                              CoordType x2, CoordType y2,
                              CoordType x3, CoordType y3,
                              CoordType x4, CoordType y4,
                              CoordType t,
                              CoordType* x, CoordType* y);
inline CoordType QuadCurveExtremum(CoordType x1, CoordType x2, CoordType x3);
inline void CubicCurveExtremum(CoordType x1, CoordType x2, CoordType x3, CoordType x4, CoordType* t1, CoordType* t2);
enum SegmentType
{
    Seg_MoveTo  = 0,
    Seg_LineTo  = 1,
    Seg_QuadTo  = 2,
    Seg_CubicTo = 3,
    Seg_EndPath = 4
};
}}}
namespace Scaleform { namespace Render {
struct StrokeGenerator;
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class RenderQueueItem
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
struct TessMesh
{
};
struct TessVertex
{
};
struct VertexBasic
{
    float x,y;
};
class TessBase
{
};
class VertexPath : public TessBase
{
public:
    typedef VertexBasic VertexType;
    virtual void        Clear();
    UPInt             GetNumVertices()        const ;
    const VertexType& GetVertex(unsigned idx) const ;
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    virtual RectF   GetCorrectBounds(const Matrix2F& m, float morphRatio,
                                     StrokeGenerator* gen, const ToleranceParams* tol) const;
private:
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};
class Stroker : public StrokerTypes, public TessBase
{
public:
    void    SetToleranceParam(const ToleranceParams& param);
    void    SetWidth(CoordType v)           ;
    void    SetLineJoin(LineJoinType v)     ;
    void    SetStartLineCap(LineCapType v)  ;
    void    SetEndLineCap(LineCapType v)    ;
    void    SetMiterLimit(CoordType v)      ;
    virtual void        Clear();
    virtual void        AddVertex(CoordType x, CoordType y);
    void                GenerateStroke(TessBase* tess);
};
class StrokeSorter : public TessBase
{
    struct PathType
    {
    };
public:
    struct VertexType
    {
        CoordType x, y;
        UInt8     segType;
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    unsigned GetPathCount() const;
    unsigned GetVertexCount(unsigned pathIdx) const;
    const VertexType& GetVertex(unsigned pathIdx, unsigned verIdx) const;
};
}}
namespace Scaleform { namespace Render {
struct StrokeGenerator
{
    LinearHeap      Heap1;
    Stroker         mStroker;
    StrokeSorter    mStrokeSorter;
    VertexPath      mPath;
};
}}
namespace Scaleform { namespace Render {
void TessellateQuadCurve(TessBase* con, const ToleranceParams& param,
                         CoordType x2, CoordType y2,
                         CoordType x3, CoordType y3);
void TessellateCubicCurve(TessBase* con, const ToleranceParams& param,
                          CoordType x2, CoordType y2,
                          CoordType x3, CoordType y3,
                          CoordType x4, CoordType y4);
}}
namespace Scaleform { namespace Render {
template<class Transformer>
ShapePathType AddStrokeToSorter(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                const Transformer& trans, StrokeGenerator* gen);
}}
namespace Scaleform { namespace Render {
enum BoundEdges
{
    Bound_OuterEdges,
    Bound_FillEdges,
    Bound_AllEdges
};
template<class Transformer>
void ExpandBoundsToFill(const ShapeDataInterface& shape, const Transformer& trans, RectF* bounds,
                        BoundEdges edgesToCheck=Bound_OuterEdges);
template<class Transformer>
RectF ComputeBoundsFillAndStrokesSimplified(const ShapeDataInterface& shape, const Transformer& trans,
                                            BoundEdges edgesToCheck=Bound_OuterEdges);
template<class Transformer>
RectF ComputeBoundsRoundStrokeSorter(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                     const Transformer& trans, float scaledWidth, StrokeGenerator* gen)
{
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);
    unsigned i, j;
    for (i = 0; i < gen->mStrokeSorter.GetPathCount(); ++i)
    {
        unsigned n = gen->mStrokeSorter.GetVertexCount(i);
        float lastX = 0;
        float lastY = 0;
        for (j = 0; j < n; )
        {
            const StrokeSorter::VertexType& v1 = gen->mStrokeSorter.GetVertex(i, j++);
            if (v1.segType == Math2D::Seg_MoveTo || v1.segType == Math2D::Seg_LineTo)
            {
                bounds.ExpandToPoint(lastX = v1.x, lastY = v1.y);
            }
            else
            if (v1.segType == Math2D::Seg_QuadTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                float x, y, t;
                t = Math2D::QuadCurveExtremum(lastX, v1.x, v2.x);
                if (t > 0 && t < 1)
                {
                    Math2D::PointOnQuadCurve(lastX, lastY, v1.x, v1.y, v2.x, v2.y, t, &x, &y);
                    bounds.ExpandToPoint(x, y);
                }
                t = Math2D::QuadCurveExtremum(lastY, v1.y, v2.y);
                if (t > 0 && t < 1)
                {
                    Math2D::PointOnQuadCurve(lastX, lastY, v1.x, v1.y, v2.x, v2.y, t, &x, &y);
                    bounds.ExpandToPoint(x, y);
                }
                bounds.ExpandToPoint(v2.x, v2.y);
                lastX = v2.x;
                lastY = v2.y;
            }
            else
            if (v1.segType == Math2D::Seg_CubicTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                const StrokeSorter::VertexType& v3 = gen->mStrokeSorter.GetVertex(i, j++);
                float x, y, t1, t2;
                Math2D::CubicCurveExtremum(lastX, v1.x, v2.x, v3.x, &t1, &t2);
                if (t1 > 0 && t1 < 1)
                {
                    Math2D::PointOnCubicCurve(lastX, lastY, v1.x, v1.y, v2.x, v2.y, v3.x, v3.y, t1, &x, &y);
                    bounds.ExpandToPoint(x, y);
                }
                if (t2 > 0 && t2 < 1)
                {
                    Math2D::PointOnCubicCurve(lastX, lastY, v1.x, v1.y, v2.x, v2.y, v3.x, v3.y, t2, &x, &y);
                    bounds.ExpandToPoint(x, y);
                }
                Math2D::CubicCurveExtremum(lastY, v1.y, v2.y, v3.y, &t1, &t2);
                if (t1 > 0 && t1 < 1)
                {
                    Math2D::PointOnCubicCurve(lastX, lastY, v1.x, v1.y, v2.x, v2.y, v3.x, v3.y, t1, &x, &y);
                    bounds.ExpandToPoint(x, y);
                }
                if (t2 > 0 && t2 < 1)
                {
                    Math2D::PointOnCubicCurve(lastX, lastY, v1.x, v1.y, v2.x, v2.y, v3.x, v3.y, t2, &x, &y);
                    bounds.ExpandToPoint(x, y);
                }
                bounds.ExpandToPoint(v3.x, v3.y);
                lastX = v3.x;
                lastY = v3.y;
            }
        }
    }
    if (bounds.IsNormal())
    {
        scaledWidth /= 2;
        bounds.x1 -= scaledWidth;
        bounds.y1 -= scaledWidth;
        bounds.x2 += scaledWidth;
        bounds.y2 += scaledWidth;
    }
    return bounds;
}
template<class Transformer>
RectF ComputeBoundsSingleStroke(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                const Transformer& trans, StrokeGenerator* gen, const ToleranceParams& tol)
{
    StrokeStyleType strokeStyle;
    shape.GetStrokeStyle(strokeStyleIdx, &strokeStyle);
    float widthScale = 1.0f;
    switch(strokeStyle.Flags & StrokeScaling_Mask)
    {
    case StrokeScaling_Normal:      widthScale = trans.GetScale();  break;
    case StrokeScaling_Horizontal:  widthScale = trans.GetXScale(); break;
    case StrokeScaling_Vertical:    widthScale = trans.GetYScale(); break;
    case StrokeScaling_None:                                        break;
    }
    float scaledWidth = strokeStyle.Width * widthScale;
    if ((strokeStyle.Flags & StrokeJoin_Mask) == StrokeJoin_Round &&
        (strokeStyle.Flags & StrokeCap_Mask)  == StrokeCap_Round)
    {
        return ComputeBoundsRoundStrokeSorter(shape, pos, strokeStyleIdx, trans, scaledWidth, gen);
    }
    StrokerTypes::LineJoinType join     = StrokerTypes::RoundJoin;
    StrokerTypes::LineCapType  startCap = StrokerTypes::RoundCap;
    StrokerTypes::LineCapType  endCap   = StrokerTypes::RoundCap;
    switch(strokeStyle.Flags & StrokeJoin_Mask)
    {
    case StrokeJoin_Round: break;
    case StrokeJoin_Bevel: join = StrokerTypes::BevelJoin; break;
    case StrokeJoin_Miter: join = StrokerTypes::MiterJoin; break;
    }
    switch(strokeStyle.Flags & StrokeCap_Mask)
    {
    case StrokeCap_Round:  break;
    case StrokeCap_None:   startCap = StrokerTypes::ButtCap;   break;
    case StrokeCap_Square: startCap = StrokerTypes::SquareCap; break;
    }
    switch(strokeStyle.Flags & StrokeEndCap_Mask)
    {
    case StrokeEndCap_Round:  break;
    case StrokeEndCap_None:   endCap = StrokerTypes::ButtCap;   break;
    case StrokeEndCap_Square: endCap = StrokerTypes::SquareCap; break;
    }
    gen->mStroker.SetWidth(scaledWidth);
    gen->mStroker.SetLineJoin(join);
    gen->mStroker.SetStartLineCap(startCap);
    gen->mStroker.SetEndLineCap(endCap);
    gen->mStroker.SetMiterLimit(strokeStyle.Miter);
    gen->mStroker.SetToleranceParam(tol);
    AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    unsigned i, j;
    gen->mStroker.Clear();
    for (i = 0; i < gen->mStrokeSorter.GetPathCount(); ++i)
    {
        gen->mPath.Clear();
        unsigned n = gen->mStrokeSorter.GetVertexCount(i);
        for (j = 0; j < n; )
        {
            const StrokeSorter::VertexType& v1 = gen->mStrokeSorter.GetVertex(i, j++);
            if (v1.segType == Math2D::Seg_MoveTo || v1.segType == Math2D::Seg_LineTo)
            {
                gen->mStroker.AddVertex(v1.x, v1.y);
            }
            else
            if (v1.segType == Math2D::Seg_QuadTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                TessellateQuadCurve(&gen->mStroker, tol, v1.x, v1.y, v2.x, v2.y);
            }
            else
            if (v1.segType == Math2D::Seg_CubicTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                const StrokeSorter::VertexType& v3 = gen->mStrokeSorter.GetVertex(i, j++);
                TessellateCubicCurve(&gen->mStroker, tol, v1.x, v1.y, v2.x, v2.y, v3.x, v3.y);
            }
        }
        gen->mStroker.GenerateStroke(&gen->mPath);
        for (j = 0; j < gen->mPath.GetNumVertices(); ++j)
        {
            const VertexPath::VertexType& v = gen->mPath.GetVertex(j);
            bounds.ExpandToPoint(v.x, v.y);
        }
    }
    return bounds;
}
template<class Transformer>
void ExpandBoundsToLayerStrokes(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                const Transformer& trans, StrokeGenerator* gen,
                                const ToleranceParams& tol, RectF* bounds)
{
    BitSet strokeStyles(gen->Heap1.GetMemoryHeap());
    ShapePathType pathType;
    ShapePosInfo prevPos;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    for(;;)
    {
        prevPos = *pos;
        pathType = shape.ReadPathInfo(pos, coord, styles);
        if (pathType == Shape_EndShape)
        {
            *pos = prevPos;
            break;
        }
        if (pathType == Shape_NewLayer && !first)
        {
            *pos = prevPos;
            break;
        }
        if (styles[2] && strokeStyles[styles[2]] == 0)
        {
            RectF b2 = ComputeBoundsSingleStroke(shape, &prevPos, styles[2], trans, gen, tol);
            if (b2.IsNormal())
            {
                bounds->ExpandToPoint(b2.x1, b2.y1);
                bounds->ExpandToPoint(b2.x2, b2.y2);
            }
            strokeStyles.Set(styles[2]);
        }
        shape.SkipPathData(pos);
        first = false;
    }
}
template<class Transformer>
void ExpandBoundsToStrokes(const ShapeDataInterface& shape, const Transformer& trans,
                           StrokeGenerator* gen, const ToleranceParams& tol, RectF* bounds)
{
    ShapePathType pathType;
    ShapePosInfo pos(shape.GetStartingPos());
    ShapePosInfo prevPos;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    for(;;)
    {
        prevPos = pos;
        pathType = shape.ReadPathInfo(&pos, coord, styles);
        if (pathType == Shape_EndShape)
            break;
        pos = prevPos;
        ExpandBoundsToLayerStrokes(shape, &pos,trans, gen, tol, bounds);
        first = false;
    }
}
template<class Transformer>
RectF ComputeBoundsFillAndStrokes(const ShapeDataInterface& shape, const Transformer& trans,
                                  StrokeGenerator* gen, const ToleranceParams& tol,
                                  BoundEdges edgesToCheck=Bound_OuterEdges)
{
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    ExpandBoundsToFill(shape, trans, &bounds, edgesToCheck);
    if (shape.GetStrokeStyleCount())
    {
        shape.Rewind();
        ExpandBoundsToStrokes(shape, trans, gen, tol, &bounds);
    }
    return bounds;
}
}}
namespace Scaleform { namespace Render {
class MorphInterpolator : public ShapeDataInterface
{
public:
    MorphInterpolator(ShapeDataInterface* shape, MorphShapeData* morph, float ratio,
                      const ShapePosInfo& pos2);
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned idx, FillStyleType* f1) const;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* s1) const;
    virtual unsigned GetStartingPos() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos1, float* coord1, unsigned* styles1) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos1, float* coord1) const;
};
template void ExpandBoundsToLayerStrokes<Matrix2F>(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                   const Matrix2F& trans, StrokeGenerator* gen,
                                                   const ToleranceParams& tol, RectF* bounds);
}}
}   // namespace f4m_1421d23c0

// @f4 0x1421d3fa0
// Scaleform::Render::HitTestLayerStrokes<Scaleform::Render::TransformerBase>   render_hittest.h:405
namespace f4m_1421d3fb0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421d3fb0
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
public:
    inline C* operator -> ()  const        ;
    inline operator C* () const            ;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
class LinearHeap
{
public:
    MemoryHeap* GetMemoryHeap() { return pHeap; }
private:
    MemoryHeap*     pHeap;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
};
class BitSet
{
public:
    BitSet(MemoryHeap* heap) :
        Size(32),
        Local(0),
        pData(&Local),
        pHeap(heap)
    {}
    ~BitSet()
    {
        if (pData != &Local)
            pHeap->Free(pData);
    }
    void Set(unsigned bit)
    {
        if (bit >= Size)
            resize(bit+1);
        pData[bit >> 5] |= 1 << (bit & 31);
    }
    UInt32 operator [] (unsigned bit) const
    {
        return (bit < Size) ? (pData[bit >> 5] & (1 << (bit & 31))) : 0;
    }
private:
    void resize(unsigned newSize)
    {
        unsigned oldWords = (Size    + 31) >> 5;
        unsigned newWords = (newSize + 31) >> 5;
        if (newWords < oldWords*2)
            newWords = oldWords*2;
        if (newWords > oldWords)
        {
            if (pData == &Local)
            {
                pData = (UInt32*)pHeap->Alloc(newWords * sizeof(UInt32));
                *pData = Local;
            }
            else
            {
                pData = (UInt32*)pHeap->Realloc(pData, newWords * sizeof(UInt32));
            }
            memset(pData + oldWords, 0, (newWords - oldWords) * sizeof(UInt32));
            Size = newWords * 32;
        }
    }
    unsigned    Size;
    UInt32      Local;
    UInt32*     pData;
    MemoryHeap* pHeap;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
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
    ShapePosInfo(unsigned pos) ;
};
enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};
enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
enum StrokeStyleFlags
{
    StrokeFlag_StrokeHinting  = 0x0001,
    StrokeScaling_Normal      = 0x0000,
    StrokeScaling_Horizontal  = 0x0002,
    StrokeScaling_Vertical    = 0x0004,
    StrokeScaling_None        = 0x0006,
    StrokeScaling_Mask        = 0x0006,
    StrokeFlag_ComplexFill    = 0x0008,
    StrokeJoin_Round          = 0x0000,
    StrokeJoin_Bevel          = 0x0010,
    StrokeJoin_Miter          = 0x0020,
    StrokeJoin_Mask           = 0x0030,
    StrokeCap_Round           = 0x0000,
    StrokeCap_None            = 0x0040,
    StrokeCap_Square          = 0x0080,
    StrokeCap_Mask            = 0x00C0,
    StrokeEndCap_Round        = 0x0000,
    StrokeEndCap_None         = 0x0100,
    StrokeEndCap_Square       = 0x0200,
    StrokeEndCap_Mask         = 0x0300
};
struct FillStyleType
{
};
struct StrokeStyleType
{
    float               Width;
    unsigned            Flags;
    float               Miter;
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
public:
    virtual bool     IsEmpty() const ;
    virtual unsigned GetFillStyleCount()   const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
    virtual unsigned GetStartingPos() const = 0;
    virtual void Rewind() const ;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};
}}
namespace Scaleform { namespace Render {
struct Scale9GridData;
struct Scale9GridInfo : public RefCountBase<Scale9GridInfo, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
}}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
enum SegmentType
{
    Seg_MoveTo  = 0,
    Seg_LineTo  = 1,
    Seg_QuadTo  = 2,
    Seg_CubicTo = 3,
    Seg_EndPath = 4
};
}}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
struct StrokeGenerator;
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class RenderQueueItem
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
class VertexPath : public TessBase
{
public:
    virtual void        Clear();
};
class TransformerBase
{
public:
    virtual float GetScale() const = 0;
    virtual float GetXScale() const = 0;
    virtual float GetYScale() const = 0;
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
template<class TransformerType>
class TransformerWrapper : public TransformerBase
{
public:
    TransformerWrapper() ;
    TransformerWrapper(const TransformerType* tr) ;
    virtual void Transform(float* x, float* y) const ;
    virtual float GetScale() const ;
    virtual float GetXScale() const ;
    virtual float GetYScale() const ;
};
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    bool            HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                 StrokeGenerator* gen, const ToleranceParams* tol, Scale9GridInfo* s9g) const;
private:
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};
class Stroker : public StrokerTypes, public TessBase
{
public:
    void    SetToleranceParam(const ToleranceParams& param);
    void    SetWidth(CoordType v)           ;
    void    SetLineJoin(LineJoinType v)     ;
    void    SetStartLineCap(LineCapType v)  ;
    void    SetEndLineCap(LineCapType v)    ;
    void    SetMiterLimit(CoordType v)      ;
    virtual void        Clear();
    virtual void        AddVertex(CoordType x, CoordType y);
    void                GenerateStroke(TessBase* tess);
};
class StrokeSorter : public TessBase
{
    struct PathType
    {
    };
public:
    struct VertexType
    {
        CoordType x, y;
        UInt8     segType;
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    unsigned GetPathCount() const;
    unsigned GetVertexCount(unsigned pathIdx) const;
    const VertexType& GetVertex(unsigned pathIdx, unsigned verIdx) const;
};
}}
namespace Scaleform { namespace Render {
struct StrokeGenerator
{
    LinearHeap      Heap1;
    Stroker         mStroker;
    StrokeSorter    mStrokeSorter;
    VertexPath      mPath;
};
}}
namespace Scaleform { namespace Render {
void TessellateQuadCurve(TessBase* con, const ToleranceParams& param,
                         CoordType x2, CoordType y2,
                         CoordType x3, CoordType y3);
void TessellateCubicCurve(TessBase* con, const ToleranceParams& param,
                          CoordType x2, CoordType y2,
                          CoordType x3, CoordType y3,
                          CoordType x4, CoordType y4);
}}
namespace Scaleform { namespace Render {
template<class Transformer>
bool HitTestFill(const ShapeDataInterface& shape, const Transformer& trans, float x, float y);
template<class Transformer>
ShapePathType AddStrokeToSorter(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                const Transformer& trans, StrokeGenerator* gen);
bool HitTestGeneralStroke(const VertexPath& path, float x, float y);
template<class Transformer>
bool HitTestRoundJoinStroke(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                            const Transformer& trans, float scaledWidth, float x, float y,
                            StrokeGenerator* gen, const ToleranceParams& tol);
template<class Transformer>
bool HitTestSingleStroke(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                         const Transformer& trans, float x, float y,
                         StrokeGenerator* gen, const ToleranceParams& tol)
{
    StrokeStyleType strokeStyle;
    shape.GetStrokeStyle(strokeStyleIdx, &strokeStyle);
    float widthScale = 1.0f;
    switch(strokeStyle.Flags & StrokeScaling_Mask)
    {
    case StrokeScaling_Normal:      widthScale = trans.GetScale();  break;
    case StrokeScaling_Horizontal:  widthScale = trans.GetXScale(); break;
    case StrokeScaling_Vertical:    widthScale = trans.GetYScale(); break;
    case StrokeScaling_None:                                        break;
    }
    float scaledWidth = strokeStyle.Width * widthScale;
    if ((strokeStyle.Flags & StrokeJoin_Mask) == StrokeJoin_Round &&
        (strokeStyle.Flags & StrokeCap_Mask)  == StrokeCap_Round)
    {
        return HitTestRoundJoinStroke(shape, pos, strokeStyleIdx, trans, scaledWidth, x, y, gen, tol);
    }
    StrokerTypes::LineJoinType join     = StrokerTypes::RoundJoin;
    StrokerTypes::LineCapType  startCap = StrokerTypes::RoundCap;
    StrokerTypes::LineCapType  endCap   = StrokerTypes::RoundCap;
    switch(strokeStyle.Flags & StrokeJoin_Mask)
    {
    case StrokeJoin_Round: break;
    case StrokeJoin_Bevel: join = StrokerTypes::BevelJoin; break;
    case StrokeJoin_Miter: join = StrokerTypes::MiterJoin; break;
    }
    switch(strokeStyle.Flags & StrokeCap_Mask)
    {
    case StrokeCap_Round:  break;
    case StrokeCap_None:   startCap = StrokerTypes::ButtCap;   break;
    case StrokeCap_Square: startCap = StrokerTypes::SquareCap; break;
    }
    switch(strokeStyle.Flags & StrokeEndCap_Mask)
    {
    case StrokeEndCap_Round:  break;
    case StrokeEndCap_None:   endCap = StrokerTypes::ButtCap;   break;
    case StrokeEndCap_Square: endCap = StrokerTypes::SquareCap; break;
    }
    gen->mStroker.SetWidth(scaledWidth);
    gen->mStroker.SetLineJoin(join);
    gen->mStroker.SetStartLineCap(startCap);
    gen->mStroker.SetEndLineCap(endCap);
    gen->mStroker.SetMiterLimit(strokeStyle.Miter);
    gen->mStroker.SetToleranceParam(tol);
    AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);
    unsigned i, j;
    gen->mStroker.Clear();
    for (i = 0; i < gen->mStrokeSorter.GetPathCount(); ++i)
    {
        gen->mPath.Clear();
        unsigned n = gen->mStrokeSorter.GetVertexCount(i);
        for (j = 0; j < n; )
        {
            const StrokeSorter::VertexType& v1 = gen->mStrokeSorter.GetVertex(i, j++);
            if (v1.segType == Math2D::Seg_MoveTo || v1.segType == Math2D::Seg_LineTo)
            {
                gen->mStroker.AddVertex(v1.x, v1.y);
            }
            else
            if (v1.segType == Math2D::Seg_QuadTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                TessellateQuadCurve(&gen->mStroker, tol, v1.x, v1.y, v2.x, v2.y);
            }
            else
            if (v1.segType == Math2D::Seg_CubicTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                const StrokeSorter::VertexType& v3 = gen->mStrokeSorter.GetVertex(i, j++);
                TessellateCubicCurve(&gen->mStroker, tol, v1.x, v1.y, v2.x, v2.y, v3.x, v3.y);
            }
        }
        gen->mStroker.GenerateStroke(&gen->mPath);
        if (HitTestGeneralStroke(gen->mPath, x, y))
            return true;
    }
    return false;
}
template<class Transformer>
bool HitTestLayerStrokes(const ShapeDataInterface& shape, ShapePosInfo* pos,
                         const Transformer& trans, float x, float y,
                         StrokeGenerator* gen, const ToleranceParams& tol)
{
    BitSet strokeStyles(gen->Heap1.GetMemoryHeap());
    ShapePathType pathType;
    ShapePosInfo prevPos;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    for(;;)
    {
        prevPos = *pos;
        pathType = shape.ReadPathInfo(pos, coord, styles);
        if (pathType == Shape_EndShape)
        {
            *pos = prevPos;
            break;
        }
        if (pathType == Shape_NewLayer && !first)
        {
            *pos = prevPos;
            break;
        }
        if (styles[2] && strokeStyles[styles[2]] == 0)
        {
            if (HitTestSingleStroke(shape, &prevPos, styles[2], trans, x, y, gen, tol))
                return true;
            strokeStyles.Set(styles[2]);
        }
        shape.SkipPathData(pos);
        first = false;
    }
    return false;
}
template<class Transformer>
bool HitTestShapeStrokes(const ShapeDataInterface& shape,
                         const Transformer& trans, float x, float y,
                         StrokeGenerator* gen, const ToleranceParams& tol)
{
    ShapePathType pathType;
    ShapePosInfo pos(shape.GetStartingPos());
    ShapePosInfo prevPos;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    for(;;)
    {
        prevPos = pos;
        pathType = shape.ReadPathInfo(&pos, coord, styles);
        if (pathType == Shape_EndShape)
            break;
        pos = prevPos;
        if (HitTestLayerStrokes(shape, &pos, trans, x, y, gen, tol))
            return true;
        first = false;
    }
    return false;
}
template<class Transformer>
bool HitTestFillAndStrokes(const ShapeDataInterface& shape,
                           const Transformer& trans, float x, float y,
                           StrokeGenerator* gen, const ToleranceParams& tol)
{
    if (HitTestFill(shape, trans, x, y))
    {
        return true;
    }
    if (shape.GetStrokeStyleCount())
    {
        shape.Rewind();
        return HitTestShapeStrokes(shape, trans, x, y, gen, tol);
    }
    return false;
}
}}
namespace Scaleform { namespace Render {
class MorphInterpolator : public ShapeDataInterface
{
public:
    MorphInterpolator(ShapeDataInterface* shape, MorphShapeData* morph, float ratio,
                      const ShapePosInfo& pos2);
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned idx, FillStyleType* f1) const;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* s1) const;
    virtual unsigned GetStartingPos() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos1, float* coord1, unsigned* styles1) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos1, float* coord1) const;
};
template bool HitTestLayerStrokes<TransformerBase>(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                    const TransformerBase& trans, float x, float y,
                                                    StrokeGenerator* gen, const ToleranceParams& tol);
}}
}   // namespace f4m_1421d3fb0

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

// @f4 0x1421dab00
// Scaleform::Render::ShapeMeshProvider::acquireShapeData   render_shapemeshprovider.cpp:529
namespace f4m_1421dab10 {
// src: PC_PDB_2019 0x1421dab10 (function name)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source, in our own words.
namespace Scaleform
{
    struct AllocInfo
    {
        AllocInfo(unsigned id, const char*, unsigned) : StatId(id) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class MemoryHeap: the allocation slots; the others are named by their vtable offset; overloaded slots are declared in the library's order)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
        virtual void* AllocAutoHeap(const void* addr, size_t size, const AllocInfo* info = 0) = 0;
        virtual void* AllocAutoHeap(const void* addr, size_t size, size_t align, const AllocInfo* info = 0) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class Memory: the global-heap entry points)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
        static void* AllocInHeap(MemoryHeap* pheap, size_t size) { return pheap->Alloc(size); }
        static void* AllocAutoHeap(const void* addr, size_t size) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(addr, size); }
        static void* AllocAutoHeap(const void* addr, size_t size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(addr, size, &info); }
        static void* Realloc(void* p, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: non-virtual AddRef and Release, kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class, no members)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: built from a pointer or copied, it takes the reference before it stores the pointer)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }
        Ptr(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr() { if (pObject) pObject->Release(); }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct ArrayDefaultPolicy: the capacity, the shrink rules the array code reads)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        size_t GetMinCapacity() const { return 0; }
        size_t GetGranularity() const { return 4; }
        bool NeverShrinking() const { return false; }
        size_t GetCapacity() const { return Capacity; }
        void SetCapacity(size_t capacity) { Capacity = capacity; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template AllocatorBaseLH: local-heap allocation, the statistics tag names the allocation class)
    template <int StatTag>
    class AllocatorBaseLH
    {
    public:
        enum { StatId = StatTag };

        static void* Alloc(const void* pheapAddr, size_t size, const char*, unsigned)
        {
            return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(StatId, 0, 0));
        }
        static void* Realloc(void* p, size_t newSize, const char*, unsigned) { return Memory::Realloc(p, newSize); }
        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template ConstructorPOD: plain-data elements need no construction)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void*) {}
        static void Construct(void* p, const T& source) { *(T*)p = source; }
        static void ConstructArray(void*, size_t) {}
        static void Destruct(T*) {}
        static void DestructArray(T*, size_t) {}
        static bool IsMovable() { return true; }
    };

    // src: PDB 1.10.155 (struct template AllocatorLH_POD)
    template <class T, int StatTag>
    struct AllocatorLH_POD : public AllocatorBaseLH<StatTag>, public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (struct template ArrayDataBase: Data, Size, Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef T ValueType;

        size_t GetCapacity() const { return Policy.GetCapacity(); }

        void Reserve(const void* pheapAddr, size_t newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;
            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    AllocT::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                size_t gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (AllocT::IsMovable())
                    {
                        Data = (T*)AllocT::Realloc(Data, sizeof(T) * newCapacity, __FILE__, __LINE__);
                    }
                    else
                    {
                        T* newData = (T*)AllocT::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
                        size_t i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            AllocT::Construct(&newData[i], Data[i]);
                            AllocT::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            AllocT::Destruct(&Data[i]);
                        AllocT::Free(Data);
                        Data = newData;
                    }
                }
                else
                {
                    Data = (T*)AllocT::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
                }
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;
            if (newSize < oldSize)
            {
                AllocT::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template ArrayData: Resize)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    // src: PDB 1.10.155 (class template ArrayBase: Data member; Clear resizes to nothing)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        typedef typename ArrayDataT::ValueType ValueType;

        size_t GetSize() const { return Data.Size; }
        void Clear() { Data.Resize(0); }
        void Resize(size_t newSize) { Data.Resize(newSize); }
        ValueType& operator[](size_t index) { return Data.Data[index]; }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template ArrayLH_POD: array of plain-data elements in the local heap)
    template <class T, int StatTag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, StatTag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template ArrayStaticBuffPOD: the first Static elements live in the object)
    template <class T, int StaticCount, int StatTag>
    class ArrayStaticBuffPOD
    {
    public:
        ArrayStaticBuffPOD(MemoryHeap* heap = 0) : pHeap(heap), Size(0), Reserved(StaticCount), Data(Static) {}
        ~ArrayStaticBuffPOD() { Clear(); }

        void Clear()
        {
            if (Data != Static)
                Memory::Free(Data);
            Data = Static;
            Size = 0;
        }

        void PushBack(const T& val)
        {
            if (Size < StaticCount)
            {
                Static[Size++] = val;
                return;
            }
            if (Size == StaticCount)
            {
                Reserved *= 2;
                Data = (T*)(pHeap ? Memory::AllocInHeap(pHeap, Reserved * sizeof(T)) : Memory::AllocAutoHeap(this, Reserved * sizeof(T)));
                memcpy(Data, Static, sizeof(Static));
            }
            else if (Size >= Reserved)
            {
                Reserved *= 2;
                Data = (T*)Memory::Realloc(Data, Reserved * sizeof(T));
            }
            Data[Size++] = val;
        }

        size_t GetSize() const { return Size; }
        void CutAt(size_t size)
        {
            if (size < Size)
                Size = size;
        }
        T& operator[](size_t i) { return Data[i]; }
        const T& operator[](size_t i) const { return Data[i]; }

    private:
        ArrayStaticBuffPOD(const ArrayStaticBuffPOD&);
        const ArrayStaticBuffPOD& operator=(const ArrayStaticBuffPOD&);

        MemoryHeap* pHeap;
        size_t Size;
        size_t Reserved;
        T Static[StaticCount];
        T* Data;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enums ShapePathType and PathEdgeType)
        enum ShapePathType
        {
            Shape_NewPath = 1,
            Shape_NewLayer = 2,
            Shape_EndShape = 0
        };

        enum PathEdgeType
        {
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_EndPath = 0,
            Edge_MaxCoord = 6
        };

        // src: PDB 1.10.155 (struct ShapePosInfo)
        struct ShapePosInfo
        {
            ShapePosInfo(unsigned pos)
                : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0),
                  NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned Pos;
            int StartX, StartY;
            int LastX, LastY;
            unsigned FillBase, StrokeBase;
            unsigned NumFillBits, NumStrokeBits;
            unsigned Fill0, Fill1, Stroke;
            float Sfactor;
            bool Initialized;
        };

        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (class ShapeDataInterface: the abstract shape reader, slots by the PDB's order)
        class ShapeDataInterface : public RefCountBase<ShapeDataInterface, 71>
        {
        public:
            virtual bool IsEmpty() const;
            virtual unsigned GetFillStyleCount() const = 0;
            virtual unsigned GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
            virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
            virtual unsigned GetStartingPos() const = 0;
            virtual void Rewind() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coords, unsigned* styles) const = 0;
            virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coords) const = 0;
            virtual void SkipPathData(ShapePosInfo* pos) const;

            unsigned CountPathEdges(ShapePosInfo* pos) const
            {
                PathEdgeType edgeType;
                float coords[Edge_MaxCoord];
                unsigned edgeCount = 0;
                while ((edgeType = ReadEdge(pos, coords)) != Edge_EndPath)
                    ++edgeCount;
                return edgeCount;
            }
        };

        // src: PDB 1.10.155 (class template ShapeDataFloatTempl: the base, then the members this function never reads)
        template <class ContT>
        class ShapeDataFloatTempl : public ShapeDataInterface
        {
        public:
            virtual unsigned GetFillStyleCount() const;
            virtual unsigned GetStrokeStyleCount() const;
            virtual void GetFillStyle(unsigned idx, FillStyleType* p) const;
            virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const;
            virtual unsigned GetStartingPos() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coords, unsigned* styles) const;
            virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coords) const;

            unsigned char unknown010[0x58];
        };

        typedef ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> ShapeByteArray;

        // src: PDB 1.10.155 (struct MorphShapeData: the two containers, then the two shape readers)
        struct MorphShapeData : public RefCountBase<MorphShapeData, 71>
        {
            Ptr<ShapeDataInterface> pMorphTo;
            ShapeByteArray Container1;
            ShapeByteArray Container2;
            ShapeDataFloatTempl<ShapeByteArray> ShapeData1;
            ShapeDataFloatTempl<ShapeByteArray> ShapeData2;
        };

        // src: PDB 1.10.155 (class template Rect: the library gives the float form 16-byte alignment)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect() {}
            Rect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

            void SetRect(T l, T t, T r, T b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }
            const Rect& operator=(const Rect& rc)
            {
                SetRect(rc.x1, rc.y1, rc.x2, rc.y2);
                return *this;
            }
        };

        // src: PDB 1.10.155 (class template Matrix2x4: the float form is 16-byte aligned; the default constructor builds the identity)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                this->M[0][0] = 1; this->M[0][1] = 0; this->M[0][2] = 0; this->M[0][3] = 0;
                this->M[1][0] = 0; this->M[1][1] = 1; this->M[1][2] = 0; this->M[1][3] = 0;
            }
        };

        typedef Matrix2x4<float> Matrix2F;
        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (class MeshKeySetHandle: the manager pointer and the key set, 0x10 bytes; the other types are only named)
        class MeshKeyManager;
        class MeshKeySet;
        class MeshBase;
        class VertexOutput;

        class MeshKeySetHandle
        {
        public:
            MeshKeyManager* volatile pManager;
            MeshKeySet* volatile pKeySet;
        };

        // src: PDB 1.10.155 (class MeshProvider: the slots up to GetBounds are named; the rest are named by their vtable offset)
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
            virtual void AddRef();
            virtual void Release();
            virtual bool GetData(MeshBase* pmesh, VertexOutput* pout, unsigned flags) = 0;
            virtual void OnEvict(MeshBase* pmesh);
            virtual RectF GetIdentityBounds() const;
            virtual RectF GetBounds(const Matrix2F& m) const;
        };

        // src: PDB 1.10.155 (class MeshProvider_RCImpl: the counted base first, the provider interface at +0x10)
        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class MeshProvider_KeySupport : public MeshProvider_RCImpl
        {
        public:
            MeshKeySetHandle hKeySet;
        };

        // src: PDB 1.10.155 (class ShapeMeshProvider)
        class ShapeMeshProvider : public MeshProvider_KeySupport
        {
        public:
            enum I9gType
            {
                I9gNone,
                I9gNormalSlice,
                I9gMergedSlice
            };

            struct DrawLayerType
            {
                unsigned StartPos;
                unsigned StartFill;
                unsigned FillCount;
                unsigned StrokeStyle;
                I9gType Image9GridType;
            };

            virtual RectF GetBounds(const Matrix2F& m) const;

        private:
            struct TmpPathInfoType
            {
                unsigned ShapeLayer;
                unsigned Pos;
                unsigned Styles[3];
                unsigned EdgeCount;
            };

            typedef ArrayStaticBuffPOD<TmpPathInfoType, 32, 2> TmpPathsArray;

            void acquireShapeData();
            void createDrawLayers(const TmpPathsArray& paths, size_t i1, size_t i2);
            bool checkI9gMergedSlice() const;
            bool checkI9gLayer(const DrawLayerType& dl) const;
            void perceiveImage9GridLayers();

            ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy> DrawLayers;
            ArrayLH_POD<unsigned, 2, ArrayDefaultPolicy> FillToStyleTable;
            Ptr<ShapeDataInterface> pShapeData;
            Ptr<MorphShapeData> pMorphData;
            RectF IdentityBounds;
            bool GradientMorph;
            bool Strokes;
        };

        // src: PC_PDB_2019 0x1421dab10 (function name)
        void ShapeMeshProvider::acquireShapeData()
        {
            const ShapeDataInterface* shape = pMorphData.GetPtr() ? &pMorphData->ShapeData1 : pShapeData;

            unsigned startPos = shape->GetStartingPos();
            ShapePosInfo posInfo(startPos);

            ShapePathType pathType;
            float coords[Edge_MaxCoord];
            unsigned styles[3];
            bool first = true;
            unsigned shapeLayer = 0;

            TmpPathsArray paths(Memory::GetGlobalHeap());
            Strokes = false;

            for (;;)
            {
                unsigned prevPos = posInfo.Pos;
                pathType = shape->ReadPathInfo(&posInfo, coords, styles);
                if (pathType == Shape_EndShape)
                    break;

                if (pathType == Shape_NewLayer && !first)
                    ++shapeLayer;

                TmpPathInfoType path;
                path.Pos = prevPos;
                path.ShapeLayer = shapeLayer;
                path.Styles[0] = styles[0];
                path.Styles[1] = styles[1];
                path.Styles[2] = styles[2];
                path.EdgeCount = shape->CountPathEdges(&posInfo);
                paths.PushBack(path);
                first = false;
            }

            size_t i;
            size_t j = 0;
            for (i = 0; i < paths.GetSize(); ++i)
            {
                if (paths[i].EdgeCount && (paths[i].Styles[0] || paths[i].Styles[1] || paths[i].Styles[2]))
                {
                    paths[j++] = paths[i];
                }
            }
            paths.CutAt(j);

            DrawLayers.Clear();
            FillToStyleTable.Clear();

            shapeLayer = 0;
            size_t prevIdx = 0;
            for (i = 0; i < paths.GetSize(); ++i)
            {
                if (shapeLayer != paths[i].ShapeLayer)
                {
                    createDrawLayers(paths, prevIdx, i);
                    prevIdx = i;
                    shapeLayer = paths[i].ShapeLayer;
                }
            }
            createDrawLayers(paths, prevIdx, paths.GetSize());
            IdentityBounds = GetBounds(Matrix2F());

            if (checkI9gMergedSlice())
            {
                DrawLayers.Resize(1);
                DrawLayers[0].Image9GridType = I9gMergedSlice;
            }
            else
            {
                perceiveImage9GridLayers();
            }
        }

        // src: PC_PDB_2019 0x1421deb70 (function name)
        // @f4-second-body 0x1421deb70
        void ShapeMeshProvider::perceiveImage9GridLayers()
        {
            for (size_t i = 0; i < DrawLayers.GetSize(); ++i)
            {
                DrawLayerType& dl = DrawLayers[i];
                if (dl.StrokeStyle == 0 && checkI9gLayer(dl))
                    dl.Image9GridType = I9gNormalSlice;
            }
        }
    }
}
}   // namespace f4m_1421dab10

// @f4 0x1421dafc0
// Scaleform::Render::ShapeMeshProvider::acquireTessMeshes   render_shapemeshprovider.cpp:1047
namespace f4m_1421dafd0 {
// src: PC_PDB_2019 0x1421dafd0 (function name; parameter names tess, mtx, pout, drawLayerIdx, strokeStyleIdx, meshGenFlags and morphRatio)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source, in our own words.
namespace Scaleform
{
    typedef unsigned char UInt8;
    typedef unsigned short UInt16;
    typedef unsigned long UInt32;

    struct AllocInfo;

    // src: PDB 1.10.155 (class MemoryHeap: the allocation slots; the others are named by their vtable offset; overloaded slots are declared in the library's order)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo* = 0) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo* = 0) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class Memory: the global-heap entry points)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
        static void* AllocInHeap(MemoryHeap* heap, size_t size) { return heap->Alloc(size); }
        static void* AllocAutoHeap(const void* p, size_t size) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size); }
        static void* Realloc(void* p, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: non-virtual AddRef and Release, kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class, no members)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; the destructor releases the object)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr() { if (pObject) pObject->Release(); }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct ArrayDefaultPolicy: the capacity)
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template AllocatorLH_POD)
    template <class T, int StatTag>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (struct templates ArrayDataBase and ArrayData: Data, Size, Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef T ValueType;

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
    };

    // src: PDB 1.10.155 (class template ArrayBase: the element access)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        typedef typename ArrayDataT::ValueType ValueType;

        ValueType& operator[](size_t pos) { return Data.Data[pos]; }
        const ValueType& operator[](size_t pos) const { return Data.Data[pos]; }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template ArrayLH_POD: array of plain-data elements in the local heap)
    template <class T, int StatTag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, StatTag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template ArrayStaticBuffPOD: the first Static elements live in the object)
    template <class T, int StaticCount, int StatTag>
    class ArrayStaticBuffPOD
    {
    public:
        ArrayStaticBuffPOD(MemoryHeap* heap = 0) : pHeap(heap), Size(0), Reserved(StaticCount), Data(Static) {}
        ~ArrayStaticBuffPOD() { Clear(); }

        void Clear()
        {
            if (Data != Static)
                Memory::Free(Data);
            Data = Static;
            Size = 0;
        }

        void PushBack(const T& val)
        {
            if (Size < StaticCount)
            {
                Static[Size++] = val;
                return;
            }
            if (Size == StaticCount)
            {
                Reserved *= 2;
                Data = (T*)(pHeap ? Memory::AllocInHeap(pHeap, Reserved * sizeof(T)) : Memory::AllocAutoHeap(this, Reserved * sizeof(T)));
                memcpy(Data, Static, sizeof(Static));
            }
            else if (Size >= Reserved)
            {
                Reserved *= 2;
                Data = (T*)Memory::Realloc(Data, Reserved * sizeof(T));
            }
            Data[Size++] = val;
        }

        size_t GetSize() const { return Size; }
        T& operator[](size_t i) { return Data[i]; }
        const T& operator[](size_t i) const { return Data[i]; }

    private:
        ArrayStaticBuffPOD(const ArrayStaticBuffPOD&);
        const ArrayStaticBuffPOD& operator=(const ArrayStaticBuffPOD&);

        MemoryHeap* pHeap;
        size_t Size;
        size_t Reserved;
        T Static[StaticCount];
        T* Data;
    };

    // src: PDB 1.10.155 (class Log: the warning entry and the default log; the base counts references)
    class Log : public RefCountBase<Log, 2>
    {
    public:
        void LogWarning(const char*, ...);
        static Log* GetDefaultLog();
    };

    // the global log's accessor is out of line and has no name in the shared map
    // src: PDB 1.10.155 (Log::GetGlobalLog)
    Log* Scaleform_Log_GetGlobalLog();

    namespace Render
    {
        // src: PDB 1.10.155 (enums TessStyleFlags and FillMergeFlags)
        enum TessStyleFlags
        {
            TessStyleTranslucent = 1,
            TessStyleOpaque = 2,
            TessStyleFactorHalf = 4,
            TessStyleFactorOne = 8,
            TessStyleMixColors = 0x10,
            TessStyleUseColor2 = 0x20,
            TessStyleComplex = 0x8000
        };

        enum FillMergeFlags
        {
            FillMerge_None = 0,
            FillMerge_EAlpha = 1,
            FillMerge_Weight = 2,
            FillMerge_EAlpha_Weight = 3
        };

        // The tessellator's vertex flags, read as the library's header reads them.
        inline unsigned TessGetAlpha(unsigned bits) { return bits & 3; }
        inline unsigned TessGetFactor(unsigned bits) { return (bits >> 2) & 3; }
        inline unsigned TessGetUsedStyle(unsigned bits) { return (bits & TessStyleUseColor2) >> 5; }
        inline unsigned TessStyleMixesColors(unsigned bits) { return bits & TessStyleMixColors; }
        inline unsigned TessStyleIsComplex(unsigned bits) { return bits & TessStyleComplex; }

        // The library's edge-alpha factor table (four bytes, defined in another unit); the shared map does not name it.
        extern const UInt8 Scaleform_Render_Factors[4];

        // src: PDB 1.10.155 (class Color: the channels and the raw word share the storage)
        class Color
        {
        public:
            struct Rgb32
            {
                UInt8 Blue;
                UInt8 Green;
                UInt8 Red;
                UInt8 Alpha;
            };

            Color(const Color& c) { SetColor(c); }
            Color(UInt32 raw32) { SetColor(raw32); }

            void SetColor(const Color& c) { Raw = c.Raw; }
            void SetColor(UInt32 raw) { Raw = raw; }

            static Color Blend(Color, Color, float);

            union
            {
                Rgb32 Channels;
                UInt32 Raw;
            };
        };

        // src: PDB 1.10.155 (structs ComplexFill and DashArray: counted objects, only released here)
        struct ComplexFill : public RefCountBase<ComplexFill, 71>
        {
            unsigned char unknown010[0x40];
        };

        struct DashArray : public RefCountBase<DashArray, 71>
        {
            unsigned char unknown010[0x48];
        };

        // src: PDB 1.10.155 (structs FillStyleType and StrokeStyleType)
        struct FillStyleType
        {
            UInt32 Color;
            Ptr<ComplexFill> pFill;
        };

        struct StrokeStyleType
        {
            float Width;
            float Units;
            unsigned Flags;
            float Miter;
            UInt32 Color;
            Ptr<ComplexFill> pFill;
            Ptr<DashArray> pDashes;
        };

        // src: PDB 1.10.155 (class template Matrix2x4: the float form is 16-byte aligned; the default constructor builds the identity)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            inline Matrix2x4();

            void SetIdentity();
            void SetInverse(const Matrix2x4& m);
            inline Matrix2x4 GetInverse() const;
        };

        template <class T>
        inline Matrix2x4<T>::Matrix2x4()
        {
            SetIdentity();
        }

        // src: PC_PDB_2019 0x1421d7b60 (the game's kept copy of this header inline)
        template <class T>
        inline Matrix2x4<T> Matrix2x4<T>::GetInverse() const
        {
            Matrix2x4<T> inverse;
            inverse.SetInverse(*this);
            return inverse;
        }

        template <class T>
        void Matrix2x4<T>::SetIdentity()
        {
            M[0][0] = 1.0f;
            M[0][1] = 0.0f;
            M[0][2] = 0.0f;
            M[0][3] = 0.0f;
            M[1][0] = 0.0f;
            M[1][1] = 1.0f;
            M[1][2] = 0.0f;
            M[1][3] = 0.0f;
        }

        // src: PC_PDB_2019 0x1420cfec0 (the game's kept copy of this header member template)
        template <class T>
        void Matrix2x4<T>::SetInverse(const Matrix2x4& m)
        {
            T determinant = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
            if (determinant == 0.0f)
            {
                SetIdentity();
                M[0][3] = -m.M[0][3];
                M[1][3] = -m.M[1][3];
            }
            else
            {
                T scale = 1.0f / determinant;
                M[0][0] = m.M[1][1] * scale;
                M[1][1] = m.M[0][0] * scale;
                M[0][1] = -m.M[0][1] * scale;
                M[1][0] = -m.M[1][0] * scale;
                M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
                M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
            }
        }

        typedef Matrix2x4<float> Matrix2F;

        // src: PDB 1.10.155 (class template Rect: the library gives the float form 16-byte alignment)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (structs TessMesh and TessVertex, class TessBase: the tessellator's output interface)
        struct TessMesh
        {
            unsigned MeshIdx;
            unsigned Style1;
            unsigned Style2;
            unsigned Flags1;
            unsigned Flags2;
            unsigned StartVertex;
            unsigned VertexCount;
        };

        struct TessVertex
        {
            float x, y;
            unsigned Idx;
            UInt16 Styles[2];
            UInt16 Flags;
            UInt16 Mesh;
        };

        class TessBase
        {
        public:
            virtual ~TessBase() {}
            virtual void Clear() = 0;
            virtual float GetLastX() const = 0;
            virtual float GetLastY() const = 0;
            virtual void AddVertex(float, float) = 0;
            virtual void ClosePath() = 0;
            virtual void FinalizePath(unsigned, unsigned, bool, bool) = 0;
            virtual void Transform(const Matrix2F&) = 0;
            virtual Matrix2F StretchTo(float, float, float, float) = 0;
            virtual unsigned GetVertexCount() const = 0;
            virtual unsigned GetMeshCount() const = 0;
            virtual unsigned GetMeshVertexCount(unsigned) const = 0;
            virtual unsigned GetMeshTriangleCount(unsigned) const = 0;
            virtual void GetMesh(unsigned, TessMesh*) const = 0;
            virtual unsigned GetVertices(TessMesh*, TessVertex*, unsigned) const = 0;
            virtual void GetTrianglesI16(unsigned, UInt16*, unsigned, unsigned) const = 0;
        };

        // src: PDB 1.10.155 (struct VertexFormat: only named here; struct VertexXY16iCF32: the vertex the meshes are written in)
        struct VertexFormat;

        struct VertexXY16iCF32
        {
            short x, y;
            UInt32 Color;
            UInt8 Factors[4];
        };

        // The vertex type's format descriptor (a static member in the library); the shared map does not name it.
        extern VertexFormat Render_VertexXY16iCF32_Format;

        // src: PDB 1.10.155 (class VertexOutput: the mesh writer interface and its fill record)
        class VertexOutput
        {
        public:
            struct Fill
            {
                unsigned VertexCount;
                unsigned IndexCount;
                const VertexFormat* pFormat;
                unsigned FillIndex0, FillIndex1;
                unsigned MergeFlags;
                unsigned MeshIndex;
            };

            virtual ~VertexOutput() {}
            virtual bool BeginOutput(const Fill*, unsigned, const Matrix2F&) = 0;
            virtual void EndOutput() = 0;
            virtual void SetVertices(unsigned, unsigned, void*, unsigned) = 0;
            virtual void SetIndices(unsigned, unsigned, UInt16*, unsigned) = 0;
        };

        class MeshBase;
        class StrokeGenerator;
        struct ToleranceParams;

        // src: PDB 1.10.155 (class ShapeDataInterface: the abstract shape reader, slots by the PDB's order)
        class ShapeDataInterface : public RefCountBase<ShapeDataInterface, 71>
        {
        public:
            virtual bool IsEmpty() const;
            virtual unsigned GetFillStyleCount() const = 0;
            virtual unsigned GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned, FillStyleType*) const = 0;
            virtual void GetStrokeStyle(unsigned, StrokeStyleType*) const = 0;
        };

        // src: PDB 1.10.155 (struct MorphShapeData: the shape morphed to, then the containers and readers this function never reads)
        struct MorphShapeData : public RefCountBase<MorphShapeData, 71>
        {
            Ptr<ShapeDataInterface> pMorphTo;
            unsigned char unknown018[0x100];
        };

        // src: PDB 1.10.155 (class MeshKeySetHandle: the manager pointer and the key set, 0x10 bytes; the other types are only named)
        class MeshKeyManager;
        class MeshKeySet;

        class MeshKeySetHandle
        {
        public:
            MeshKeyManager* volatile pManager;
            MeshKeySet* volatile pKeySet;
        };

        // src: PDB 1.10.155 (class MeshProvider: the slots up to GetFillCount)
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
            virtual void AddRef();
            virtual void Release();
            virtual bool GetData(MeshBase*, VertexOutput*, unsigned) = 0;
            virtual void OnEvict(MeshBase*);
            virtual RectF GetIdentityBounds() const;
            virtual RectF GetBounds(const Matrix2F&) const;
            virtual RectF GetCorrectBounds(const Matrix2F&, float, StrokeGenerator*, const ToleranceParams*) const;
            virtual bool HitTestShape(const Matrix2F&, float, float, float, StrokeGenerator*, const ToleranceParams*) const;
            virtual unsigned GetLayerCount() const;
            virtual unsigned GetFillCount(unsigned, unsigned) const;
        };

        // src: PDB 1.10.155 (class MeshProvider_RCImpl: the counted base first, the provider interface at +0x10)
        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class MeshProvider_KeySupport : public MeshProvider_RCImpl
        {
        public:
            MeshKeySetHandle hKeySet;
        };

        // src: PDB 1.10.155 (class ShapeMeshProvider)
        class ShapeMeshProvider : public MeshProvider_KeySupport
        {
        public:
            enum I9gType
            {
                I9gNone,
                I9gNormalSlice,
                I9gMergedSlice
            };

            struct DrawLayerType
            {
                unsigned StartPos;
                unsigned StartFill;
                unsigned FillCount;
                unsigned StrokeStyle;
                I9gType Image9GridType;
            };

            virtual unsigned GetFillCount(unsigned drawLayer, unsigned meshGenFlags) const;

            unsigned GetFillStyleCount() const { return pShapeData->GetFillStyleCount(); }
            void GetFillStyle(unsigned idx, FillStyleType* f1, float morphRatio) const;
            void GetStrokeStyle(unsigned idx, StrokeStyleType* s1, float morphRatio) const;
            unsigned GetStyleByFillIdx(unsigned drawLayer, unsigned fillIdx) const
            {
                return FillToStyleTable[DrawLayers[drawLayer].StartFill + fillIdx];
            }

        private:
            bool createNullMesh(VertexOutput* pout, unsigned drawLayer, unsigned meshGenFlags);
            bool acquireTessMeshes(TessBase* tess, const Matrix2F& mtx, VertexOutput* pout,
                                   unsigned drawLayerIdx, unsigned strokeStyleIdx, unsigned meshGenFlags,
                                   float morphRatio);

            ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy> DrawLayers;
            ArrayLH_POD<unsigned, 2, ArrayDefaultPolicy> FillToStyleTable;
            Ptr<ShapeDataInterface> pShapeData;
            Ptr<MorphShapeData> pMorphData;
            RectF IdentityBounds;
            bool GradientMorph;
            bool Strokes;
        };

        // src: PC_PDB_2019 0x1421d7a20
        // @f4-second-body 0x1421d7a20
        void ShapeMeshProvider::GetFillStyle(unsigned idx, FillStyleType* f1, float morphRatio) const
        {
            pShapeData->GetFillStyle(idx, f1);
            if (pMorphData.GetPtr() == 0 || morphRatio == 0)
                return;

            FillStyleType f2;
            pMorphData->pMorphTo->GetFillStyle(idx, &f2);

            if (f1->pFill.GetPtr() == 0)
            {
                f1->Color = Color::Blend(Color(f1->Color), Color(f2.Color), morphRatio).Raw;
                return;
            }
        }

        // src: PC_PDB_2019 0x1421dafd0
        bool ShapeMeshProvider::acquireTessMeshes(TessBase* tess, const Matrix2F& mtx, VertexOutput* pout,
                                                  unsigned drawLayerIdx, unsigned strokeStyleIdx,
                                                  unsigned meshGenFlags, float morphRatio)
        {
            VertexXY16iCF32 meshVerC[256];          // the library's vertex buffer size
            TessVertex tessVer[256];
            UInt16 tri[256 * 3];                    // the library's triangle buffer size, three indices a triangle
            TessMesh tessMesh;
            StrokeStyleType strokeStyle;
            ArrayStaticBuffPOD<VertexOutput::Fill, 16, 2> fills(Memory::GetGlobalHeap());
            ArrayStaticBuffPOD<unsigned, 16, 2> fillIndexByStyle(Memory::GetGlobalHeap());

            if (tess->GetMeshCount() == 0 || tess->GetVertexCount() == 0)
            {
                return createNullMesh(pout, drawLayerIdx, meshGenFlags);
            }

            if (strokeStyleIdx == 0)
            {
                unsigned n;
                unsigned styleTotal = GetFillStyleCount() + 1;  // fill styles are numbered from 1
                for (n = 0; n < styleTotal; ++n)
                    fillIndexByStyle.PushBack(0);

                unsigned fillTotal = GetFillCount(drawLayerIdx, meshGenFlags);
                for (n = 0; n < fillTotal; ++n)
                {
                    unsigned style = GetStyleByFillIdx(drawLayerIdx, n);
                    fillIndexByStyle[style] = n;
                }
            }
            else
            {
                GetStrokeStyle(strokeStyleIdx, &strokeStyle, morphRatio);
            }

            tess->Transform(mtx.GetInverse());

            // the 16-bit vertex range, four units in from each end
            Matrix2F m16i = tess->StretchTo(-32768 + 4, -32768 + 4, 32768 - 4, 32768 - 4);

            unsigned meshNum;
            unsigned vertexTotal = 0;
            for (meshNum = 0; meshNum < tess->GetMeshCount(); ++meshNum)
            {
                VertexOutput::Fill vfill;

                tess->GetMesh(meshNum, &tessMesh);

                vfill.VertexCount = tess->GetMeshVertexCount(meshNum);
                vfill.IndexCount = tess->GetMeshTriangleCount(meshNum) * 3;
                if (vfill.VertexCount && vfill.IndexCount)
                {
                    vfill.pFormat = &Render_VertexXY16iCF32_Format;    // the vertex type's format
                    vfill.FillIndex0 = 0;
                    vfill.FillIndex1 = 0;
                    if (strokeStyleIdx == 0)
                    {
                        vfill.FillIndex0 = fillIndexByStyle[tessMesh.Style1];
                        vfill.FillIndex1 = fillIndexByStyle[tessMesh.Style2];
                    }
                    vfill.MergeFlags = FillMerge_EAlpha;
                    if (TessStyleIsComplex(tessMesh.Flags1))
                        vfill.MergeFlags |= FillMerge_Weight;

                    vfill.MeshIndex = meshNum;

                    fills.PushBack(vfill);
                    vertexTotal += tessMesh.VertexCount;
                }
            }

            if (fills.GetSize() == 0)
            {
                return createNullMesh(pout, drawLayerIdx, meshGenFlags);
            }

            if (vertexTotal > 65535)
            {
                Log* sink = Scaleform_Log_GetGlobalLog();
                if (sink == 0)
                    sink = Log::GetDefaultLog();
                if (sink)
                    sink->LogWarning("Render_ShapeMeshProvider: More than 65535 vertices, the shape cannot be displayed");
                return createNullMesh(pout, drawLayerIdx, meshGenFlags);
            }

            if (!pout->BeginOutput(&fills[0], (unsigned)fills.GetSize(), m16i))
                return false;

            unsigned outIdx;
            unsigned lastStyleA = 0;
            unsigned lastStyleB = 0;
            FillStyleType f1, f2;
            for (outIdx = 0; outIdx < fills.GetSize(); ++outIdx)
            {
                const VertexOutput::Fill& outFill = fills[outIdx];
                tess->GetMesh(outFill.MeshIndex, &tessMesh);

                unsigned first = 0;
                unsigned got;
                while ((got = tess->GetVertices(&tessMesh, tessVer, 256)) > 0)
                {
                    unsigned k;
                    for (k = 0; k < got; ++k)
                    {
                        const TessVertex& src = tessVer[k];
                        VertexXY16iCF32& dst = meshVerC[k];
                        dst.x = (short)floorf((src.x < 0) ? src.x - 0.5f : src.x + 0.5f);
                        dst.y = (short)floorf((src.y < 0) ? src.y - 0.5f : src.y + 0.5f);
                        if (strokeStyleIdx)
                        {
                            dst.Color = strokeStyle.Color;
                        }
                        else
                        {
                            dst.Color = 0;
                            if (!TessStyleIsComplex(src.Flags))
                            {
                                if (TessStyleMixesColors(src.Flags))
                                {
                                    if (lastStyleA != src.Styles[0])
                                    {
                                        GetFillStyle(src.Styles[0], &f1, morphRatio);
                                        lastStyleA = src.Styles[0];
                                    }
                                    if (lastStyleB != src.Styles[1])
                                    {
                                        GetFillStyle(src.Styles[1], &f2, morphRatio);
                                        lastStyleB = src.Styles[1];
                                    }
                                    dst.Color = ((f1.Color & 0xFEFEFEFE) >> 1) | ((f2.Color & 0xFEFEFEFE) >> 1);
                                }
                                else
                                {
                                    if (lastStyleA != src.Styles[TessGetUsedStyle(src.Flags)])
                                    {
                                        GetFillStyle(src.Styles[TessGetUsedStyle(src.Flags)], &f1, morphRatio);
                                        lastStyleA = src.Styles[TessGetUsedStyle(src.Flags)];
                                    }
                                    dst.Color = f1.Color;
                                }
                            }
                        }
                        dst.Factors[0] = Scaleform_Render_Factors[TessGetAlpha(src.Flags)];
                        dst.Factors[1] = Scaleform_Render_Factors[TessGetFactor(src.Flags)];
                    }
                    pout->SetVertices(outIdx, first, meshVerC, got);
                    first += got;
                }

                first = 0;
                unsigned triTotal = tess->GetMeshTriangleCount(outFill.MeshIndex);
                while (first < triTotal)
                {
                    unsigned batch = 256;
                    if (first + batch > triTotal)
                    {
                        batch = triTotal - first;
                        if (batch == 0)
                            break;
                    }
                    tess->GetTrianglesI16(outFill.MeshIndex, tri, first, batch);
                    pout->SetIndices(outIdx, first * 3, tri, batch * 3);
                    first += batch;
                }
            }

            pout->EndOutput();
            return true;
        }
    }
}
}   // namespace f4m_1421dafd0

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

// @f4 0x1421dca60
// Scaleform::Render::ShapeMeshProvider::computeImgAdjustMatrix   render_shapemeshprovider.cpp:1705
namespace f4m_1421dca70 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421dca70
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b);
template <typename T> inline const T Max(const T a, const T b);
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline Rect<T>& ExpandToPoint(T x, T y);
};
template <class T>
inline Rect<T>& Rect<T>::ExpandToPoint(T x, T y)
{
    x1 = Alg::Min<T>(x1, x);
    y1 = Alg::Min<T>(y1, y);
    x2 = Alg::Max<T>(x2, x);
    y2 = Alg::Max<T>(y2, y);
    return *this;
}
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
     void     SetIdentity();
    Matrix2x4& SetParlToParl(const T* src, const T* dst);
    Matrix2x4& SetRectToParl(T x1, T y1, T x2, T y2,
                            const T* parl);
    inline void			Transform(T* x, T* y) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline void Matrix2x4<T>::Transform(T* x, T* y) const
{
    T tx = *x;
    T ty = *y;
    *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
    *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
template<typename T>
Matrix2x4<T>& Matrix2x4<T>::SetRectToParl(T x1, T y1, T x2, T y2,
                                          const T* parl)
{
    T src[6];
    src[0] = x1; src[1] = y1;
    src[2] = x2; src[3] = y1;
    src[4] = x2; src[5] = y2;
    return SetParlToParl(src, parl);
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform { namespace Render {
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
    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0),         FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};
enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};
enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
struct FillStyleType
{
};
struct StrokeStyleType
{
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
public:
    virtual bool     IsEmpty() const ;
    virtual unsigned GetFillStyleCount()   const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
    virtual unsigned GetStartingPos() const = 0;
    virtual void Rewind() const ;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};
}}
namespace Scaleform { namespace Render {
struct Scale9GridData;
struct Scale9GridInfo : public RefCountBase<Scale9GridInfo, StatRender_TreeCache_Mem>
{
    RectF               Scale9;
    Matrix2F            S9gMatrix;
    Matrix2F            ShapeMatrix;
    RectF               Bounds;
    RectF               ResultingGrid;
    Matrix2F            InverseMatrix;
    Matrix2F            ResultingMatrices[9];
    Scale9GridInfo(const Scale9GridData* s9g, const Matrix2F& viewMtx);
    unsigned    Transform(float* x, float* y) const;
};
}}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline void PointOnQuadCurve(CoordType x1, CoordType y1,
                             CoordType x2, CoordType y2,
                             CoordType x3, CoordType y3,
                             CoordType t,
                             CoordType* x, CoordType* y);
inline void PointOnCubicCurve(CoordType x1, CoordType y1,
                              CoordType x2, CoordType y2,
                              CoordType x3, CoordType y3,
                              CoordType x4, CoordType y4,
                              CoordType t,
                              CoordType* x, CoordType* y);
inline CoordType QuadCurveExtremum(CoordType x1, CoordType x2, CoordType x3);
inline void CubicCurveExtremum(CoordType x1, CoordType x2, CoordType x3, CoordType x4, CoordType* t1, CoordType* t2);
}}}
namespace Scaleform { namespace Render {
struct StrokeGenerator;
class MeshProvider
{
public:
    virtual RectF   GetCorrectBounds(const Matrix2F& m, float morphRatio, StrokeGenerator* gen, const ToleranceParams* tol) const;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    friend class MeshKeySet;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
}}
namespace Scaleform { namespace Render {
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    enum I9gType
    {
        I9gNone,
        I9gNormalSlice,
        I9gMergedSlice
    };
    struct DrawLayerType
    {
        unsigned StartPos;
        unsigned StartFill;
        unsigned FillCount;
        unsigned StrokeStyle;
        I9gType  Image9GridType;
    };
    unsigned GetLayerStartPos(unsigned drawLayer) const { return DrawLayers[drawLayer].StartPos; }
private:
    void computeImgAdjustMatrix(const Scale9GridData* s9g, unsigned drawLayer,
                                unsigned imgFillStyle, Matrix2F* mtx);
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
};
}}
namespace Scaleform { namespace Render {
template<class Transformer>
void ExpandBoundsToPath(const ShapeDataInterface& shape, const Transformer& trans,
                        ShapePosInfo* pos, float* coord, RectF* bounds)
{
    trans.Transform(&coord[0], &coord[1]);
    bounds->ExpandToPoint(coord[0], coord[1]);
    float lastX = coord[0];
    float lastY = coord[1];
    PathEdgeType edgeType;
    while((edgeType = shape.ReadEdge(pos, coord)) != Edge_EndPath)
    {
        if(edgeType == Edge_LineTo)
        {
            trans.Transform(&coord[0], &coord[1]);
            bounds->ExpandToPoint(coord[0], coord[1]);
            lastX = coord[0];
            lastY = coord[1];
        }
        else
        if(edgeType == Edge_QuadTo)
        {
            trans.Transform(&coord[0], &coord[1]);
            trans.Transform(&coord[2], &coord[3]);
            float x, y, t;
            t = Math2D::QuadCurveExtremum(lastX, coord[0], coord[2]);
            if (t > 0 && t < 1)
            {
                Math2D::PointOnQuadCurve(lastX, lastY,
                                         coord[0], coord[1],
                                         coord[2], coord[3],
                                         t, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            t = Math2D::QuadCurveExtremum(lastY, coord[1], coord[3]);
            if (t > 0 && t < 1)
            {
                Math2D::PointOnQuadCurve(lastX, lastY,
                                         coord[0], coord[1],
                                         coord[2], coord[3],
                                         t, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            bounds->ExpandToPoint(coord[2], coord[3]);
            lastX = coord[2];
            lastY = coord[3];
        }
        else
        if(edgeType == Edge_CubicTo)
        {
            trans.Transform(&coord[0], &coord[1]);
            trans.Transform(&coord[2], &coord[3]);
            trans.Transform(&coord[3], &coord[4]);
            float x, y, t1, t2;
            Math2D::CubicCurveExtremum(lastX, coord[0], coord[2], coord[4], &t1, &t2);
            if (t1 > 0 && t1 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t1, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            if (t2 > 0 && t2 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t2, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            Math2D::CubicCurveExtremum(lastY, coord[1], coord[3], coord[5], &t1, &t2);
            if (t1 > 0 && t1 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t1, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            if (t2 > 0 && t2 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t2, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            bounds->ExpandToPoint(coord[4], coord[5]);
            lastX = coord[4];
            lastY = coord[5];
        }
    }
}
}}
namespace Scaleform { namespace Render {
void ShapeMeshProvider::computeImgAdjustMatrix(const Scale9GridData* s9g,
                                               unsigned drawLayer, unsigned imgFillStyle,
                                               Matrix2F* mtx)
{
    ShapePosInfo pos(GetLayerStartPos(drawLayer));
    ShapePathType pathType;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    Matrix2F im;
    while((pathType = pShapeData->ReadPathInfo(&pos, coord, styles)) != Shape_EndShape)
    {
        if (!first && pathType == Shape_NewLayer)
            break;
        first = false;
        if (styles[0] == imgFillStyle || styles[1] == imgFillStyle)
        {
            ExpandBoundsToPath(*pShapeData, im, &pos, coord, &bounds);
        }
        else
        {
            pShapeData->SkipPathData(&pos);
        }
    }
    mtx->SetIdentity();
    if (bounds.x1 < bounds.x2 && bounds.y1 < bounds.y2)
    {
        Scale9GridInfo s(s9g, Matrix2F());
        float p[6] = { bounds.x1, bounds.y1, bounds.x2, bounds.y1, bounds.x2, bounds.y2 };
        s.Transform(&p[0], &p[1]);
        s.Transform(&p[2], &p[3]);
        s.Transform(&p[4], &p[5]);
        mtx->SetRectToParl(bounds.x1, bounds.y1, bounds.x2, bounds.y2, p);
    }
}
}}
}   // namespace f4m_1421dca70

// @f4 0x1421de450
// Scaleform::Render::ShapeMeshProvider::generateImage9Grid   render_shapemeshprovider.cpp:1517
namespace f4m_1421de460 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421de460
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Scaleform_RefCountImpl_Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return Scaleform_Memory_pGlobalHeap; }
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<class T, int StaticSize, int SID=Stat_Default_Mem> class ArrayStaticBuffPOD
{
public:
    typedef T ValueType;
    ~ArrayStaticBuffPOD()
    {
        Clear();
    }
    void Clear()
    {
        if (Data != Static)
            Scaleform::Memory::Free((Data));
        Data = Static;
        Size = 0;
    }
    UPInt GetSize() const
    {
        return Size;
    }
          T& operator [] (UPInt i)       { return Data[i]; }
private:
    MemoryHeap* pHeap;
    UPInt       Size;
    UPInt       Reserved;
    ValueType   Static[StaticSize];
    ValueType*  Data;
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Scaleform_RefCountImpl_Release();
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Scaleform_RefCountImpl_Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
};
template<class C>
class StrideArray
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
class TextureManager;
class ThreadCommandQueue
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
    };
    List<ContextNode>   ActiveContextSet;
    ThreadCommandQueue* pRTCommandQueue;
    class ServiceCommand : public ThreadCommand
    {
        RenderNotify* pNotify;
    };
    ServiceCommand ServiceCommandInstance;
    virtual void    ServiceQueues();
};
class Context
{
public:
    typedef ContextImpl::RenderNotify   RenderNotify;
};
}}}
namespace Scaleform { namespace Render {
class Color
{
public:
    inline Color(UInt32 raw32)                                                ;
};
}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    static Matrix2x4    Render_Matrix2x4_Identity;
    enum NoInitType { NoInit };
    inline Matrix2x4();
    inline Matrix2x4(NoInitType) {  }
     void     SetIdentity();
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
typedef Rect<UInt32> ImageRect;
class Palette
{
};
class ImageData
{
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdate;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
    enum ImageType
    {
        Type_ImageBase,
        Type_Image,
        Type_RawImage,
        Type_GradientImage,
        Type_TextureImage,
        Type_SubImage,
        Type_DrawableImage,
        Type_Other
    };
    virtual ImageType       GetImageType() const  ;
    virtual ImageFormat     GetFormat() const   = 0;
    virtual unsigned        GetMipmapCount() const = 0;
    typedef void (__stdcall *  CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size,
                                                  Palette* psrcColorMap, void* arg);
    static void __stdcall  CopyScanlineDefault(UByte* pd, const UByte* ps,
                                                UPInt size, Palette*, void*);
    virtual bool    Decode(ImageData* pdest, CopyScanlineFunc copyScanline = CopyScanlineDefault,
                           void* arg = 0) const;
    virtual Image* GetAsImage() = 0;
    virtual bool IsDelegate() const ;
};
class Image : public ImageBase
{
public:
    virtual Image*          CreateSubImage(const ImageRect& rect,
                                           MemoryHeap* pheap = Memory::GetGlobalHeap());
    virtual unsigned        GetUse() const = 0;
    virtual ImageSize       GetSize() const     = 0;
    virtual ImageRect       GetRect() const ;
    virtual void            SetMatrix(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual void            GetMatrix(Matrix2F* mat) const;
    virtual void            SetMatrixInverse(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual bool            GetMatrixInverse(Matrix2F* mat) const;
    virtual bool            Map(ImageData* pdata, unsigned levelIndex = 0, unsigned levelCount = 0);
    virtual bool            Unmap() ;
    virtual bool    Update();
    virtual bool   Update(ImageUpdate* pupdate);
    virtual Texture*        GetTexture(TextureManager* pmanager);
    virtual void    GetUVGenMatrix(Matrix2F* mat, TextureManager* manager);
    virtual void    GetUVNormMatrix(Matrix2F* mat, TextureManager* manager);
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform { namespace Render {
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
    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0),         FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};
enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};
enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
    Ptr<Image>          pImage;
    Matrix2F            ImageMatrix;
};
struct FillStyleType
{
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
};
struct StrokeStyleType
{
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
public:
    virtual bool     IsEmpty() const ;
    virtual unsigned GetFillStyleCount()   const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
    virtual unsigned GetStartingPos() const = 0;
    virtual void Rewind() const ;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;
};
}}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {
struct Scale9GridInfo : public RefCountBase<Scale9GridInfo, StatRender_TreeCache_Mem>
{
};
struct Image9GridVertex
{
    float   x,y;
    float   u,v;
    static VertexFormat  Render_Image9GridVertex_Format;
};
struct Scale9GridTess
{
public:
    Scale9GridTess(MemoryHeap* heap, const Scale9GridInfo& info, const RectF& imgRect,
                   const Matrix2F& uvMatrix, const Matrix2F& fillMatrix);
    unsigned      GetVertexCount()  const { return VerCount; }
    Image9GridVertex* GetVertices()       { return Vertices; }
    unsigned      GetIndexCount()   const { return (unsigned)Indices.GetSize(); }
    UInt16*       GetIndices()            { return &Indices[0]; }
private:
    Image9GridVertex                Vertices[24];
    unsigned                        VerCount;
    ArrayStaticBuffPOD<UInt16, 8*9> Indices;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
class RenderTarget : public RenderBuffer
{
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
    friend struct DICommand;
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
    UPInt       StagingBufferSize;
    UPInt       StagingBufferOffset;
    UPInt       StagingBufferIndexOffset;
    unsigned    PinCount;
    unsigned    VertexCount;
    unsigned    IndexCount;
    virtual ~MeshStagingNode() ;
};
class MeshProvider
{
public:
    virtual unsigned    GetFillCount(unsigned layer, unsigned meshGenFlags) const;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
    Renderer2DImpl* pRenderer2D;
public:
    Renderer2DImpl* GetRenderer()     const { return pRenderer2D; }
};
class VertexOutput
{
public:
    virtual ~VertexOutput() ;
    struct Fill
    {
        unsigned            VertexCount;
        unsigned            IndexCount;
        const VertexFormat* pFormat;
        unsigned            FillIndex0, FillIndex1;
        unsigned            MergeFlags;
        unsigned            MeshIndex;
    };
    virtual bool    BeginOutput(const Fill* fills, unsigned fillCount,
                                const Matrix2F& vertexMatrix = Matrix2F::Render_Matrix2x4_Identity) = 0;
    virtual void    EndOutput() = 0;
    virtual void    SetVertices(unsigned fillIndex, unsigned vertexOffset,
                                void* pvertices, unsigned vertexCount) = 0;
    virtual void    SetIndices(unsigned fillIndex, unsigned indexOffset,
                               UInt16* pindices, unsigned indexCount) = 0;
};
struct PrimitiveFillData
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class RenderQueueItem
{
public:
    class Interface
    {
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
};
class ComplexMesh : public MeshBase
{
};
class MaskPrimitive : public RefCountBase<MaskPrimitive, StatRender_RenderPipeline_Mem>,
                      public RenderQueueItem::Interface
{
};
class CacheablePrimitive : public RefCountBase<CacheablePrimitive, StatRender_RenderPipeline_Mem>,
                           public RenderQueueItem::Interface
{
};
class FilterPrimitive : public CacheablePrimitive
{
};
class BlendPrimitive : public CacheablePrimitive
{
};
}}
namespace Scaleform { namespace Render {
class MeshKeySet;
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
}}
namespace Scaleform { namespace Render {
struct VertexBasic
{
};
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    enum I9gType
    {
        I9gNone,
        I9gNormalSlice,
        I9gMergedSlice
    };
    struct DrawLayerType
    {
        unsigned StartPos;
        unsigned StartFill;
        unsigned FillCount;
        unsigned StrokeStyle;
        I9gType  Image9GridType;
    };
private:
    RectF getLayerBounds(unsigned drawLayer) const;
    bool generateImage9Grid(Scale9GridInfo* s9g, MeshBase *mesh, VertexOutput* verOut, unsigned drawLayer);
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
    RectF                       IdentityBounds;
};
}}
namespace Scaleform { namespace Render {
enum DisplayPass
{
    Display_Prepass =   0x0001,
    Display_Final   =   0x0002,
    Display_All     =   0x0003
};
}}
namespace Scaleform { namespace Render {
class BundleIterator;
}}
namespace Scaleform { namespace Render {
enum EventType
{
    Event_InitHAL,
    Event_Frame,
    Event_Scene,
    Event_BeginScene,
    Event_Display,
    Event_Clear,
    Event_Mask,
    Event_PopMask,
    Event_MaskClear,
    Event_DrawPrimitive,
    Event_DrawComplex,
    Event_RenderTarget,
    Event_Filter,
    Event_ApplyBlend,
    Event_ApplyDepthStencil,
    Event_DrawableImage,
    Event_DICxform,
    Event_DICompare,
    Event_DICopyPixels,
    Event_DIMerge,
    Event_DIPaletteMap,
    Event_DIThreshold,
    Event_DICopyback,
    Event_Count
};
class RenderEvent
{
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
enum HALNotifyType
{
    HAL_Initialize,
    HAL_Shutdown,
    HAL_PrepareForReset,
    HAL_RestoreAfterReset,
    HAL_FinalPassBegin,
};
class HALNotify : public ListNode<HALNotify>
{
public:
    virtual void OnHALEvent(HALNotifyType type) = 0;
};
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
public:
    struct Stats
    {
    };
protected:
    virtual bool initHAL(const HALInitParams& params);
    virtual void initMatrices();
    virtual bool shutdownHAL();
public:
    virtual bool        IsInitialized() const ;
    virtual bool        BeginFrame();
    virtual void        EndFrame();
    virtual void        FinishFrame();
    virtual void        Flush();
    virtual bool        BeginScene();
    virtual bool        EndScene();
    virtual void        beginDisplay(BeginDisplayData* data);
    virtual void        endDisplay();
    virtual void        SetUserMatrix(const Matrix& m) ;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
    virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
    virtual Matrix2F    GetOrientationMatrix() const ;
    virtual void        updateViewport() = 0;
    virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
    virtual RenderBufferManager* GetRenderBufferManager() const ;
    virtual RenderTarget* GetDefaultRenderTarget();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil) = 0;
    virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
    virtual bool    SetRenderTarget(RenderTarget* target, bool setState = 1) = 0;
    virtual void    PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
    virtual void    PopRenderTarget(unsigned flags = 0) = 0;
    virtual bool    createDefaultRenderBuffer() = 0;
    virtual void    destroyRenderBuffers();
    virtual PrimitiveFill*  CreatePrimitiveFill(const PrimitiveFillData& data);
    virtual bool        IsPrepassRequired() const ;
    virtual void        SetDisplayPass(DisplayPass pass) ;
    virtual DisplayPass GetDisplayPass() const ;
    virtual void        DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
    virtual void        Draw(const RenderQueueItem& item);
    virtual void        DrawProcessedPrimitive(Primitive* pprimitive,
                                               PrimitiveBatch* pstart, PrimitiveBatch *pend) = 0;
    virtual void        DrawProcessedComplexMeshes(ComplexMesh* p,
                                                   const StrideArray<HMatrix> &matrices) = 0;
    virtual void        PushMask_BeginSubmit(MaskPrimitive* primitive);
    virtual void        EndMaskSubmit();
    virtual void        PopMask();
    virtual void          PushBlendMode(BlendPrimitive* prim);
    virtual void          PopBlendMode();
    virtual void          applyBlendModeEnable(bool enabled);
protected:
    virtual void          applyBlendModeImpl(BlendMode mode, bool sourceAc = false, bool forceAc = false) = 0;
    virtual void          applyBlendModeEnableImpl(bool enabled) ;
    virtual bool          shouldRenderTargetBlend(const BlendPrimitive*) const ;
public:
    enum RasterModeType
    {
        RasterMode_Solid,
        RasterMode_Wireframe,
        RasterMode_Point,
        RasterMode_Count,
        RasterMode_Default = RasterMode_Solid
    };
    virtual bool IsRasterModeSupported(RasterModeType mode) const   ;
public:
    virtual void        PrepareCacheable(CacheablePrimitive*, bool unprepare);
    struct FilterStackEntry;
    virtual void        PushFilters(FilterPrimitive*);
    virtual void        PopFilters();
    virtual void        drawUncachedFilter(const FilterStackEntry&)  ;
    virtual void        drawCachedFilter(FilterPrimitive*)           ;
    virtual unsigned    DrawableCommandGetFlags(const DICommand* pcmd) const;
    virtual void        DrawableCxform( Texture** tex, const Matrix2F* texgen, const Cxform* cx);
    virtual void        DrawableCompare( Texture** tex, const Matrix2F* texgen);
    virtual void        DrawableCopyChannel( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableMerge( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableCopyPixels( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            bool mergeAlpha, bool destAlpha );
    virtual void        DrawablePaletteMap( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            unsigned channelMask, const UInt32* values);
    virtual void        DrawableCopyback( Render::Texture* tex, const Matrix2F& mvp, const Matrix2F& texgen, unsigned flagMask = 0xFFFFFFFF );
    virtual void        GetStats(Stats* pstats, bool clear = true);
    virtual RenderEvent& GetEvent(EventType);
    virtual TextureManager*           GetTextureManager() const = 0;
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl : public NewOverrideBase<StatRender_Mem>,
                       public Context::RenderNotify, public HALNotify
{
    Ptr<HAL>                pHal;
public:
    HAL*                    GetHAL()        const { return pHal; }
};
}}
namespace Scaleform { namespace Render {
bool ShapeMeshProvider::generateImage9Grid(Scale9GridInfo* s9g, MeshBase *mesh, VertexOutput* verOut, unsigned drawLayer)
{
    I9gType i9g = DrawLayers[drawLayer].Image9GridType;
    RectF bounds = (i9g == I9gMergedSlice) ? IdentityBounds : getLayerBounds(drawLayer);
    const DrawLayerType& dl = DrawLayers[drawLayer];
    ShapePosInfo posInfo(dl.StartPos);
    ShapePathType pathType;
    float coords[Edge_MaxCoord];
    unsigned styles[3];
    pathType = pShapeData->ReadPathInfo(&posInfo, coords, styles);
    unsigned styleIdx = styles[0] ? styles[0] : styles[1];
    FillStyleType fill;
    pShapeData->GetFillStyle(styleIdx, &fill);
    Matrix2F uvGenMatrix(Matrix2F::NoInit);
    TextureManager* manager = mesh->GetRenderer()->GetHAL()->GetTextureManager();
    fill.pFill->pImage->GetUVNormMatrix(&uvGenMatrix, manager);
    Scale9GridTess tess(Memory::GetGlobalHeap(), *s9g, bounds, uvGenMatrix, fill.pFill->ImageMatrix);
    if (tess.GetIndexCount())
    {
        VertexOutput::Fill vfill = { tess.GetVertexCount(), tess.GetIndexCount(), &Image9GridVertex::Render_Image9GridVertex_Format, 0, 0, 0 };
        if (!verOut->BeginOutput(&vfill, 1, Matrix2F()))
            return false;
        verOut->SetVertices(0, 0, tess.GetVertices(), tess.GetVertexCount());
        verOut->SetIndices(0, 0, tess.GetIndices(), tess.GetIndexCount());
        verOut->EndOutput();
    }
    else
    {
        Image9GridVertex ver = { 0,0,0,0 };
        UInt16 tri[3];
        tri[0] = tri[1] = tri[2] = 0;
        VertexOutput::Fill vfill = { 1, 3, &Image9GridVertex::Render_Image9GridVertex_Format, 0, 0, 0 };
        if (!verOut->BeginOutput(&vfill, 1))
            return false;
        verOut->SetVertices(0, 0, &ver, 1);
        verOut->SetIndices(0, 0, tri, 3);
        verOut->EndOutput();
    }
    return true;
}
}}
}   // namespace f4m_1421de460

// @f4 0x1421dec70
// Scaleform::Render::ShapeMeshProvider::tessellateFill   render_shapemeshprovider.cpp:1224
namespace f4m_1421dec80 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421dec80
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
        UByte* pStart;
        UByte* pEnd;
        UByte* pFree;
    };
public:
    void ClearAndRelease()
    {
        if (MaxPages)
        {
            PageType* page = pPagePool + MaxPages - 1;
            while (MaxPages--)
            {
                if (page->pStart)
                {
                    pHeap->Free(page->pStart);
                }
                --page;
            }
            pHeap->Free(pPagePool);
        }
        pPagePool = pLastPage = 0;
        MaxPages  = 0;
    }
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    UPInt GetSize() const
    {
        return Size;
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
    struct ArrayType
    {
    };
private:
    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};
template<class T> class ArrayMatrix
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
class ThreadCommandQueue
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
    };
    List<ContextNode>   ActiveContextSet;
    ThreadCommandQueue* pRTCommandQueue;
    class ServiceCommand : public ThreadCommand
    {
        RenderNotify* pNotify;
    };
    ServiceCommand ServiceCommandInstance;
    virtual void    ServiceQueues();
};
class Context
{
public:
    typedef ContextImpl::RenderNotify   RenderNotify;
};
}}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafe :
    public ArrayUnsafeBase<T, AllocatorGH<T, SID> >
{
};
}
namespace Scaleform { namespace Render {
struct Scale9GridData;
struct Scale9GridInfo : public RefCountBase<Scale9GridInfo, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
    float      Epsilon;
    float      CurveTolerance;
    float      CollinearityTolerance;
    float      IntersectionEpsilon;
    float      FillLowerScale;
    float      FillUpperScale;
    float      FillAliasedLowerScale;
    float      FillAliasedUpperScale;
    float      StrokeLowerScale;
    float      StrokeUpperScale;
    float      HintedStrokeLowerScale;
    float      HintedStrokeUpperScale;
    float      Scale9LowerScale;
    float      Scale9UpperScale;
    float      EdgeAAScale;
    float      MorphTolerance;
    float      MinDet3D;
    float      MinScale3D;
    ToleranceParams() ;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class VertexOutput;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
    UPInt       StagingBufferSize;
    UPInt       StagingBufferOffset;
    UPInt       StagingBufferIndexOffset;
    unsigned    PinCount;
    unsigned    VertexCount;
    unsigned    IndexCount;
    virtual void OnStagingNodeEvict();
};
class MeshProvider
{
public:
    virtual void    Release() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
    Renderer2DImpl* pRenderer2D;
    Ptr<MeshProvider>   pProvider;
    Ptr<Scale9GridData> pScale9Grid;
    Matrix2F    ViewMatrix;
    float       MorphRatio;
public:
    Renderer2DImpl* GetRenderer()     const { return pRenderer2D; }
    const Matrix2F& GetViewMatrix()   const { return ViewMatrix; }
    float           GetMorphRatio()   const { return MorphRatio; }
};
enum MeshGenFlags
{
    Mesh_EdgeAA       = 0x0001,
    Mesh_Mask         = 0x0002,
    Mesh_Scale9       = 0x0008,
};
}}
namespace Scaleform { namespace Render {
class MeshKeySet;
class MeshKey : public ListNode<MeshKey>
{
public:
    enum { MaxKeySize = 20 };
    static bool     CalcMatrixKey(const Matrix2F& m, float* key, Matrix2F* m2);
};
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
}}
namespace Scaleform { namespace Render {
struct TessMesh
{
};
struct TessVertex
{
};
struct VertexBasic
{
};
struct PathBasic
{
};
class TessBase
{
public:
    virtual ~TessBase() ;
    virtual void        Clear() = 0;
    virtual CoordType   GetLastX() const = 0;
    virtual CoordType   GetLastY() const = 0;
    virtual void        AddVertex(CoordType x, CoordType y) = 0;
    virtual void        ClosePath() = 0;
    virtual void        FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                     bool leftComplex, bool rightComplex) = 0;
    virtual void        Transform(const Matrix2F& m) = 0;
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2) = 0;
    virtual unsigned    GetVertexCount() const = 0;
};
class VertexPath : public TessBase
{
public:
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
};
class TransformerBase
{
public:
    virtual ~TransformerBase() {}
};
}}
namespace Scaleform { namespace Render {
struct MeshGenerator;
template<class TransformerType>
class TransformerWrapper : public TransformerBase
{
public:
    const TransformerType* Tr;
    TransformerWrapper() : Tr(0) {}
    TransformerWrapper(const TransformerType* tr) : Tr(tr) {}
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    enum I9gType
    {
        I9gNone,
        I9gNormalSlice,
        I9gMergedSlice
    };
    struct DrawLayerType
    {
        unsigned StartPos;
        unsigned StartFill;
        unsigned FillCount;
        unsigned StrokeStyle;
        I9gType  Image9GridType;
    };
    unsigned GetLayerStartPos(unsigned drawLayer) const { return DrawLayers[drawLayer].StartPos; }
private:
    bool tessellateFill(const Scale9GridInfo* s9g, unsigned drawLayerIdx, MeshBase *pmesh,
                        VertexOutput* pout, unsigned meshGenFlags);
    bool createNullMesh(VertexOutput* pout, unsigned drawLayer, unsigned meshGenFlags);
    bool acquireTessMeshes(TessBase* tess, const Matrix2F& mtx, VertexOutput* pout,
                           unsigned drawLayerIdx, unsigned strokeStyleIdx, unsigned meshGenFlags,
                           float morphRatio);
    void addFill(MeshGenerator* gen, const ToleranceParams& param,
                 const TransformerBase* tr, unsigned startPos,
                 float morphRatio);
    ArrayLH_POD<DrawLayerType>  DrawLayers;
};
}}
namespace Scaleform { namespace Render {
class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };
    struct SrcVertexType
    {
    };
    struct MonoVertexType
    {
    };
    struct TriangleType
    {
    };
private:
    struct PathType
    {
    };
    struct EdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct BaseLineType
    {
    };
    struct MonotoneType
    {
    };
    struct ScanChainType
    {
    };
    struct PendingEndType
    {
    };
    struct EdgeAAType
    {
    };
    struct TmpEdgeAAType
    {
    };
    struct InnerQuadType
    {
    };
    struct OuterEdgeType
    {
    };
    struct StrokerEdgeType
    {
    };
    struct StarVertexType
    {
    };
public:
    void        SetFillRule(FillRuleType f);
    void        SetToleranceParam(const ToleranceParams& param);
    void        SetEdgeAAWidth(CoordType w);
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                     bool leftComplex, bool rightComplex);
    void        Tessellate(bool autoSplitMeshes=false);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    unsigned            GetVertexCount()  const ;
    unsigned                GetSrcVertexCount()  const { return (unsigned)SrcVertices.GetSize(); }
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    typedef ArrayPaged<MonoVertexType*, 4, 8>  ChainVertexArray;
    typedef ArrayJagged<TriangleType, 4, 16>   TriangleArray;
    typedef ArrayUnsafe<EdgeAAType>            EdgeFanArray;
    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    bool                                        StrokerMode;
    unsigned                                    VertexLimit;
    ArrayUnsafe<UInt32>                         ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    SrcVertexArray                              SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;
    ChainPtrArray                               ActiveChains;
    ChainPtrArray                               InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;
    ArrayUnsafe<int>                            StyleCounts;
    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;
    ScanChainArray                              ChainsBelow;
    ScanChainArray                              ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    PendingEndArray                             PendingEnds;
    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    MeshVertexArray                             MeshVertices;
    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    TriangleArray                               MeshTriangles;
    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;
    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    ChainVertexArray                            LeftChain;
    ChainVertexArray                            RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    EdgeFanArray                                EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;
    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;
    ArrayPaged<StarVertexType, 4, 16>           StarVertices;
    int                                         FakeVar;
};
}}
namespace Scaleform { namespace Render {
struct StrokeVertex
{
};
class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
private:
    ContainerType Path;
};
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};
class Stroker : public StrokerTypes, public TessBase
{
public:
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool) ;
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
private:
    LinearHeap*     pHeap;
    StrokePath      Path;
    CoordType       Width;
    LineJoinType    LineJoin;
    LineCapType     StartLineCap;
    LineCapType     EndLineCap;
    CoordType       MiterLimit;
    CoordType       CurveTolerance;
    CoordType       IntersectionEpsilon;
};
class StrokeSorter : public TessBase
{
    struct PathType
    {
    };
    struct SortedPathType
    {
    };
public:
    struct VertexType
    {
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        FinalizePath(unsigned closeFlag, unsigned, bool, bool);
    virtual void        ClosePath() ;
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
private:
    LinearHeap*                     pHeap;
    VertexArrayType                 SrcVertices;
    PathArrayType                   SrcPaths;
    ArrayUnsafe<SortedPathType>     SortedPaths;
    VertexArrayType                 OutVertices;
    PathArrayType                   OutPaths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
class StrokerAA : public StrokerTypes, public TessBase
{
public:
    struct VertexType
    {
    };
    struct TriangleType
    {
    };
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetVertexCount() const ;
private:
    LineJoinType                    LineJoin;
    LineCapType                     StartLineCap;
    LineCapType                     EndLineCap;
    CoordType                       MiterLimit;
    unsigned                        StyleLeft;
    unsigned                        StyleRight;
    CoordType                       WidthLeft;
    CoordType                       WidthRight;
    CoordType                       AaWidthLeft;
    CoordType                       AaWidthRight;
    CoordType                       Tolerance;
    CoordType                       IntersectionEpsilon;
    bool                            Closed;
    StrokePath                      Path;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayPaged<TriangleType, 4, 16> Triangles;
    unsigned                        SolidL;
    unsigned                        SolidR;
    unsigned                        TotalL;
    unsigned                        TotalR;
    CoordType                       MinX;
    CoordType                       MinY;
    CoordType                       MaxX;
};
}}
namespace Scaleform { namespace Render {
class Hairliner : public TessBase
{
public:
    struct SrcVertexType
    {
    };
    struct OutVertexType
    {
    };
    struct TriangleType
    {
    };
private:
    struct PathType
    {
    };
    struct SrcEdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct HorizontalEdgeType
    {
    };
    struct FanEdgeType
    {
    };
public:
    virtual void Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetVertexCount() const ;
private:
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    LinearHeap*                             pHeap;
    CoordType                               Epsilon;
    CoordType                               IntersectionEpsilon;
    CoordType                               Width;
    ArrayPaged<PathType, 4, 4>              Paths;
    SrcVertexArray                          SrcVertices;
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    ArrayPaged<TriangleType, 4, 16>         Triangles;
    unsigned                                LastVertex;
    ArrayPaged<SrcEdgeType, 4, 16>          SrcEdges;
    ArrayPaged<MonoChainType, 4, 8>         MonoChains;
    ChainPtrArray                           MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>             Scanbeams;
    ArrayPaged<HorizontalEdgeType, 2, 4>    HorizontalEdges;
    unsigned                                StartHorizontals;
    unsigned                                NumHorizontals;
    CoordType                               LastX;
    CoordType                               LastY;
    CoordType                               MinX;
    CoordType                               MinY;
    CoordType                               MaxX;
    ChainPtrArray                           ActiveChains;
    ChainPtrArray                           ChainsAtBottom;
    ArrayPaged<unsigned, 4, 16>             ValidChains;
    ArrayPaged<IntersectionType, 4, 4>      Intersections;
    ArrayPaged<unsigned, 4, 16>             ContourNodes;
    ArrayPaged<FanEdgeType, 4, 16>          FanEdges;
};
}}
namespace Scaleform { namespace Render {
struct MeshGenerator
{
    LinearHeap      Heap1;
    LinearHeap      Heap2;
    LinearHeap      Heap3;
    LinearHeap      Heap4;
    Tessellator     mTess;
    Stroker         mStroker;
    StrokeSorter    mStrokeSorter;
    Hairliner       mHairliner;
    StrokerAA       mStrokerAA;
    void Clear()
    {
        mTess.Clear();
        mStroker.Clear();
        mStrokeSorter.Clear();
        mHairliner.Clear();
        mStrokerAA.Clear();
        Heap1.ClearAndRelease();
        Heap2.ClearAndRelease();
        Heap3.ClearAndRelease();
        Heap4.ClearAndRelease();
    }
};
struct StrokeGenerator
{
    LinearHeap      Heap1;
    LinearHeap      Heap2;
    Stroker         mStroker;
    StrokeSorter    mStrokeSorter;
    VertexPath      mPath;
};
}}
namespace Scaleform { namespace Render {
class HALNotify : public ListNode<HALNotify>
{
public:
    virtual ~HALNotify() ;
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl : public NewOverrideBase<StatRender_Mem>,
                       public Context::RenderNotify, public HALNotify
{
    Ptr<HAL>                pHal;
    MeshGenerator           MeshGen;
    StrokeGenerator         StrokeGen;
    ToleranceParams         Tolerances;
public:
    MeshGenerator*          GetMeshGen()          { return &MeshGen; }
    const ToleranceParams&  GetToleranceParams() const { return Tolerances; }
};
}}
namespace Scaleform { namespace Render {
bool ShapeMeshProvider::tessellateFill(const Scale9GridInfo* s9g, unsigned drawLayerIdx,
                                       MeshBase *pmesh, VertexOutput* pout,
                                       unsigned meshGenFlags)
{
    Renderer2DImpl* ren = pmesh->GetRenderer();
    MeshGenerator*  gen = ren->GetMeshGen();
    const Matrix2F& mtx = pmesh->GetViewMatrix();
    float           morphRatio = pmesh->GetMorphRatio();
    ToleranceParams param = ren->GetToleranceParams();
    TransformerBase* tr = 0;
    TransformerWrapper<Matrix2F> trAffine;
    TransformerWrapper<Scale9GridInfo> trScale9;
    Matrix2F m2;
    if (s9g)
    {
        m2 = mtx;
        trScale9 = TransformerWrapper<Scale9GridInfo>(s9g);
        tr = &trScale9;
    }
    else
    {
        __declspec(align(16)) float key[MeshKey::MaxKeySize];
        bool mtxValid = MeshKey::CalcMatrixKey(mtx, key, &m2);
        if (!mtxValid)
        {
            return createNullMesh(pout, drawLayerIdx, meshGenFlags);
        }
        trAffine = TransformerWrapper<Matrix2F>(&m2);
        tr = &trAffine;
    }
    bool success = false;
    for(unsigned i = 0; i < 4; ++i)
    {
        gen->Clear();
        gen->mTess.SetFillRule(Tessellator::FillEvenOdd);
        gen->mTess.SetToleranceParam(param);
        if ((meshGenFlags & Mesh_EdgeAA) != 0 && (meshGenFlags & Mesh_Mask) == 0)
        {
            gen->mTess.SetEdgeAAWidth(0.5f * param.EdgeAAScale);
        }
        else
        {
            gen->mTess.SetEdgeAAWidth(0);
        }
        addFill(gen, param, tr, GetLayerStartPos(drawLayerIdx), morphRatio);
        if (meshGenFlags & Mesh_EdgeAA)
        {
            unsigned srcVer = gen->mTess.GetSrcVertexCount();
            if (srcVer >= 65536/2)
            {
                gen->Clear();
                gen->mTess.SetEdgeAAWidth(0);
                addFill(gen, param, tr, GetLayerStartPos(drawLayerIdx), morphRatio);
                meshGenFlags &= ~Mesh_EdgeAA;
            }
        }
        gen->mTess.Tessellate(false);
        if(gen->mTess.GetVertexCount() < 65535)
        {
            success = true;
                break;
        }
        meshGenFlags &= ~Mesh_EdgeAA;
        param.CurveTolerance *= 4;
    }
    if (success)
    {
        bool ret = acquireTessMeshes(&gen->mTess, m2, pout, drawLayerIdx, 0, meshGenFlags, morphRatio);
        gen->Clear();
        return ret;
    }
    gen->Clear();
    return createNullMesh(pout, drawLayerIdx, meshGenFlags);
}
}}
}   // namespace f4m_1421dec80

// @f4 0x1421df500
// Scaleform::Render::ShapeMeshProvider::tessellateStroke   render_shapemeshprovider.cpp:1318
namespace f4m_1421df510 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp:1325 (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421df510
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
    void    AddRef();
    void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    C* GetPtr() const { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
        UByte* pStart;
        UByte* pEnd;
        UByte* pFree;
    };
public:
    void ClearAndRelease()
    {
        if (MaxPages)
        {
            PageType* page = pPagePool + MaxPages - 1;
            while (MaxPages--)
            {
                if (page->pStart)
                {
                    pHeap->Free(page->pStart);
                }
                --page;
            }
            pHeap->Free(pPagePool);
        }
        pPagePool = pLastPage = 0;
        MaxPages  = 0;
    }
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    UPInt GetSize() const
    {
        return Size;
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
    struct ArrayType
    {
    };
private:
    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};
template<class T> class ArrayMatrix
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
class ThreadCommandQueue
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
    };
    List<ContextNode>   ActiveContextSet;
    ThreadCommandQueue* pRTCommandQueue;
    class ServiceCommand : public ThreadCommand
    {
        RenderNotify* pNotify;
    };
    ServiceCommand ServiceCommandInstance;
    virtual void    ServiceQueues();
};
class Context
{
public:
    typedef ContextImpl::RenderNotify   RenderNotify;
};
}}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
    // src: Render/Render_Matrix2x4.h:100
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
    // src: Render/Render_Matrix2x4.h:111 (Tx), :114 (Ty)
    T &Tx()     { return M[0][3]; }
    T &Ty()     { return M[1][3]; }
    const T &Tx()   const   { return M[0][3]; }
    const T &Ty()   const   { return M[1][3]; }
    // src: Render/Render_Matrix2x4.h:212 (GetScale), :223 (GetXScale), :225 (GetYScale)
    T       GetScale() const;
    T       GetXScale() const;
    T       GetYScale() const;
    // src: Render/Render_Matrix2x4.h:373
    static float _sqrt(float arg)
    {
        return sqrtf(arg);
    }
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
// src: Render/Render_Matrix2x4.h:395
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
// src: Render/Render_Matrix2x4.h:975
template<typename T>
T  Matrix2x4<T>::GetXScale() const
{
    return _sqrt((M[0][0]) * (M[0][0]) + (M[1][0]) * (M[1][0]));
}
// src: Render/Render_Matrix2x4.h:981
template<typename T>
T  Matrix2x4<T>::GetYScale() const
{
    return _sqrt((M[1][1]) * (M[1][1]) + (M[0][1]) * (M[0][1]));
}
// src: Render/Render_Matrix2x4.h:1012
template<typename T>
T Matrix2x4<T>::GetScale() const
{
    T x = 0.707106781f * M[0][0] + 0.707106781f * M[0][1];
    T y = 0.707106781f * M[1][0] + 0.707106781f * M[1][1];
    return _sqrt(x*x + y*y);
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafe :
    public ArrayUnsafeBase<T, AllocatorGH<T, SID> >
{
};
}
namespace Scaleform { namespace Render {
struct Scale9GridData;
struct Scale9GridInfo : public RefCountBase<Scale9GridInfo, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
// src: Render/Render_ShapeDataDefs.h:74
enum StrokeStyleFlags
{
    StrokeFlag_StrokeHinting  = 0x0001,
    StrokeScaling_Normal      = 0x0000,
    StrokeScaling_Horizontal  = 0x0002,
    StrokeScaling_Vertical    = 0x0004,
    StrokeScaling_None        = 0x0006,
    StrokeScaling_Mask        = 0x0006,
    StrokeFlag_ComplexFill    = 0x0008,
    StrokeJoin_Round          = 0x0000,
    StrokeJoin_Bevel          = 0x0010,
    StrokeJoin_Miter          = 0x0020,
    StrokeJoin_Mask           = 0x0030,
    StrokeCap_Round           = 0x0000,
    StrokeCap_None            = 0x0040,
    StrokeCap_Square          = 0x0080,
    StrokeCap_Mask            = 0x00C0,
    StrokeEndCap_Round        = 0x0000,
    StrokeEndCap_None         = 0x0100,
    StrokeEndCap_Square       = 0x0200,
    StrokeEndCap_Mask         = 0x0300
};
class Image;
class GradientData;
// src: Render/Render_ShapeDataDefs.h:111
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
    Ptr<Image>          pImage;
    Ptr<GradientData>   pGradient;
    Matrix2F            ImageMatrix;
    unsigned            FillMode;
    unsigned            BindIndex;
};
// src: Render/Render_ShapeDataDefs.h:136
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
    float    Dashes[16];
    float    DashStart;
    unsigned DashCount;
};
// src: Render/Render_ShapeDataDefs.h:160
struct StrokeStyleType
{
    float               Width;
    float               Units;
    unsigned            Flags;
    float               Miter;
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
    Ptr<DashArray>      pDashes;
};
}}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
    float      Epsilon;
    float      CurveTolerance;
    float      CollinearityTolerance;
    float      IntersectionEpsilon;
    float      FillLowerScale;
    float      FillUpperScale;
    float      FillAliasedLowerScale;
    float      FillAliasedUpperScale;
    float      StrokeLowerScale;
    float      StrokeUpperScale;
    float      HintedStrokeLowerScale;
    float      HintedStrokeUpperScale;
    float      Scale9LowerScale;
    float      Scale9UpperScale;
    float      EdgeAAScale;
    float      MorphTolerance;
    float      MinDet3D;
    float      MinScale3D;
    ToleranceParams() ;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class VertexOutput;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
    UPInt       StagingBufferSize;
    UPInt       StagingBufferOffset;
    UPInt       StagingBufferIndexOffset;
    unsigned    PinCount;
    unsigned    VertexCount;
    unsigned    IndexCount;
    virtual void OnStagingNodeEvict();
};
class MeshProvider
{
public:
    virtual void    Release() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
    Renderer2DImpl* pRenderer2D;
    Ptr<MeshProvider>   pProvider;
    Ptr<Scale9GridData> pScale9Grid;
    Matrix2F    ViewMatrix;
    float       MorphRatio;
public:
    Renderer2DImpl* GetRenderer()     const { return pRenderer2D; }
    const Matrix2F& GetViewMatrix()   const { return ViewMatrix; }
    float           GetMorphRatio()   const { return MorphRatio; }
};
enum MeshGenFlags
{
    Mesh_EdgeAA       = 0x0001,
    Mesh_Mask         = 0x0002,
    Mesh_Scale9       = 0x0008,
};
}}
namespace Scaleform { namespace Render {
class MeshKeySet;
class MeshKey : public ListNode<MeshKey>
{
public:
    enum { MaxKeySize = 20 };
    static bool     CalcMatrixKey(const Matrix2F& m, float* key, Matrix2F* m2);
};
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
}}
namespace Scaleform { namespace Render {
struct TessMesh
{
};
struct TessVertex
{
};
struct VertexBasic
{
};
struct PathBasic
{
};
class TessBase
{
public:
    virtual ~TessBase() ;
    virtual void        Clear() = 0;
    virtual CoordType   GetLastX() const = 0;
    virtual CoordType   GetLastY() const = 0;
    virtual void        AddVertex(CoordType x, CoordType y) = 0;
    virtual void        ClosePath() = 0;
    virtual void        FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                     bool leftComplex, bool rightComplex) = 0;
    virtual void        Transform(const Matrix2F& m) = 0;
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2) = 0;
    virtual unsigned    GetVertexCount() const = 0;
};
class VertexPath : public TessBase
{
public:
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
};
class TransformerBase
{
public:
    virtual ~TransformerBase() {}
};
}}
namespace Scaleform { namespace Render {
struct MeshGenerator;
template<class TransformerType>
class TransformerWrapper : public TransformerBase
{
public:
    const TransformerType* Tr;
    TransformerWrapper() : Tr(0) {}
    TransformerWrapper(const TransformerType* tr) : Tr(tr) {}
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    enum I9gType
    {
        I9gNone,
        I9gNormalSlice,
        I9gMergedSlice
    };
    struct DrawLayerType
    {
        unsigned StartPos;
        unsigned StartFill;
        unsigned FillCount;
        unsigned StrokeStyle;
        I9gType  Image9GridType;
    };
    unsigned GetLayerStartPos(unsigned drawLayer) const { return DrawLayers[drawLayer].StartPos; }
    void     GetStrokeStyle(unsigned idx, StrokeStyleType* p, float morphRatio) const;
private:
    bool tessellateStroke(const Scale9GridInfo* s9g, unsigned strokeStyleIdx, unsigned drawLayerIdx,
                          MeshBase *pmesh, VertexOutput* pout, unsigned meshGenFlags);
    bool createNullMesh(VertexOutput* pout, unsigned drawLayer, unsigned meshGenFlags);
    bool acquireTessMeshes(TessBase* tess, const Matrix2F& mtx, VertexOutput* pout,
                           unsigned drawLayerIdx, unsigned strokeStyleIdx, unsigned meshGenFlags,
                           float morphRatio);
    void addStroke(MeshGenerator* gen, const ToleranceParams& param,
                   const TransformerBase* tr, unsigned startPos,
                   unsigned strokeStyleIdx, float snapOffset,
                   float morphRatio);
    void addStroke(MeshGenerator* gen, TessBase* stroker, const ToleranceParams& param,
                   const TransformerBase* tr, unsigned startPos,
                   unsigned strokeStyleIdx, float snapOffset,
                   float morphRatio);
    ArrayLH_POD<DrawLayerType>  DrawLayers;
};
}}
namespace Scaleform { namespace Render {
class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };
    struct SrcVertexType
    {
    };
    struct MonoVertexType
    {
    };
    struct TriangleType
    {
    };
private:
    struct PathType
    {
    };
    struct EdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct BaseLineType
    {
    };
    struct MonotoneType
    {
    };
    struct ScanChainType
    {
    };
    struct PendingEndType
    {
    };
    struct EdgeAAType
    {
    };
    struct TmpEdgeAAType
    {
    };
    struct InnerQuadType
    {
    };
    struct OuterEdgeType
    {
    };
    struct StrokerEdgeType
    {
    };
    struct StarVertexType
    {
    };
public:
    void        SetFillRule(FillRuleType f);
    void        SetToleranceParam(const ToleranceParams& param);
    void        SetEdgeAAWidth(CoordType w);
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                     bool leftComplex, bool rightComplex);
    void        Tessellate(bool autoSplitMeshes=false);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    unsigned            GetVertexCount()  const ;
    unsigned                GetSrcVertexCount()  const { return (unsigned)SrcVertices.GetSize(); }
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    typedef ArrayPaged<MonoVertexType*, 4, 8>  ChainVertexArray;
    typedef ArrayJagged<TriangleType, 4, 16>   TriangleArray;
    typedef ArrayUnsafe<EdgeAAType>            EdgeFanArray;
    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    bool                                        StrokerMode;
    unsigned                                    VertexLimit;
    ArrayUnsafe<UInt32>                         ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    SrcVertexArray                              SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;
    ChainPtrArray                               ActiveChains;
    ChainPtrArray                               InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;
    ArrayUnsafe<int>                            StyleCounts;
    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;
    ScanChainArray                              ChainsBelow;
    ScanChainArray                              ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    PendingEndArray                             PendingEnds;
    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    MeshVertexArray                             MeshVertices;
    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    TriangleArray                               MeshTriangles;
    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;
    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    ChainVertexArray                            LeftChain;
    ChainVertexArray                            RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    EdgeFanArray                                EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;
    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;
    ArrayPaged<StarVertexType, 4, 16>           StarVertices;
    int                                         FakeVar;
};
}}
namespace Scaleform { namespace Render {
struct StrokeVertex
{
};
class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
private:
    ContainerType Path;
};
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};
class Stroker : public StrokerTypes, public TessBase
{
public:
    // src: Render/Render_Stroker.h:162
    void    SetToleranceParam(const ToleranceParams& param);
    // src: Render/Render_Stroker.h:163
    void    SetWidth(CoordType v)           { Width = v/2;  }
    void    SetLineJoin(LineJoinType v)     { LineJoin = v; }
    void    SetStartLineCap(LineCapType v)  { StartLineCap = v; }
    void    SetEndLineCap(LineCapType v)    { EndLineCap = v; }
    void    SetMiterLimit(CoordType v)      { MiterLimit = v; }
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool) ;
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
private:
    LinearHeap*     pHeap;
    StrokePath      Path;
    CoordType       Width;
    LineJoinType    LineJoin;
    LineCapType     StartLineCap;
    LineCapType     EndLineCap;
    CoordType       MiterLimit;
    CoordType       CurveTolerance;
    CoordType       IntersectionEpsilon;
};
class StrokeSorter : public TessBase
{
    struct PathType
    {
    };
    struct SortedPathType
    {
    };
public:
    struct VertexType
    {
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        FinalizePath(unsigned closeFlag, unsigned, bool, bool);
    virtual void        ClosePath() ;
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
private:
    LinearHeap*                     pHeap;
    VertexArrayType                 SrcVertices;
    PathArrayType                   SrcPaths;
    ArrayUnsafe<SortedPathType>     SortedPaths;
    VertexArrayType                 OutVertices;
    PathArrayType                   OutPaths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
class StrokerAA : public StrokerTypes, public TessBase
{
public:
    struct VertexType
    {
    };
    struct TriangleType
    {
    };
    // src: Render/Render_StrokerAA.h:62
    void        SetToleranceParam(const ToleranceParams& p);
    // src: Render/Render_StrokerAA.h:67
    void        SetSolidWidth(CoordType v)          { WidthLeft = WidthRight = v / 2; }
    // src: Render/Render_StrokerAA.h:71
    void        SetEdgeAAWidth(CoordType v)         { AaWidthLeft = AaWidthRight = v*2; }
    void        SetLineJoin(LineJoinType v)         { LineJoin = v; }
    void        SetStartLineCap(LineCapType v)      { StartLineCap = v; }
    void        SetEndLineCap(LineCapType v)        { EndLineCap = v; }
    void        SetMiterLimit(CoordType v)          { MiterLimit = v; }
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetVertexCount() const ;
private:
    LineJoinType                    LineJoin;
    LineCapType                     StartLineCap;
    LineCapType                     EndLineCap;
    CoordType                       MiterLimit;
    unsigned                        StyleLeft;
    unsigned                        StyleRight;
    CoordType                       WidthLeft;
    CoordType                       WidthRight;
    CoordType                       AaWidthLeft;
    CoordType                       AaWidthRight;
    CoordType                       Tolerance;
    CoordType                       IntersectionEpsilon;
    bool                            Closed;
    StrokePath                      Path;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayPaged<TriangleType, 4, 16> Triangles;
    unsigned                        SolidL;
    unsigned                        SolidR;
    unsigned                        TotalL;
    unsigned                        TotalR;
    CoordType                       MinX;
    CoordType                       MinY;
    CoordType                       MaxX;
};
}}
namespace Scaleform { namespace Render {
class Hairliner : public TessBase
{
public:
    struct SrcVertexType
    {
    };
    struct OutVertexType
    {
    };
    struct TriangleType
    {
    };
private:
    struct PathType
    {
    };
    struct SrcEdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct HorizontalEdgeType
    {
    };
    struct FanEdgeType
    {
    };
public:
    // src: Render/Render_Hairliner.h:120
    void SetToleranceParam(const ToleranceParams& param);
    // src: Render/Render_Hairliner.h:121
    void SetWidth(CoordType w) { Width = 2*w; }
    void Tessellate();
    virtual void Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetVertexCount() const ;
private:
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    LinearHeap*                             pHeap;
    CoordType                               Epsilon;
    CoordType                               IntersectionEpsilon;
    CoordType                               Width;
    ArrayPaged<PathType, 4, 4>              Paths;
    SrcVertexArray                          SrcVertices;
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    ArrayPaged<TriangleType, 4, 16>         Triangles;
    unsigned                                LastVertex;
    ArrayPaged<SrcEdgeType, 4, 16>          SrcEdges;
    ArrayPaged<MonoChainType, 4, 8>         MonoChains;
    ChainPtrArray                           MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>             Scanbeams;
    ArrayPaged<HorizontalEdgeType, 2, 4>    HorizontalEdges;
    unsigned                                StartHorizontals;
    unsigned                                NumHorizontals;
    CoordType                               LastX;
    CoordType                               LastY;
    CoordType                               MinX;
    CoordType                               MinY;
    CoordType                               MaxX;
    ChainPtrArray                           ActiveChains;
    ChainPtrArray                           ChainsAtBottom;
    ArrayPaged<unsigned, 4, 16>             ValidChains;
    ArrayPaged<IntersectionType, 4, 4>      Intersections;
    ArrayPaged<unsigned, 4, 16>             ContourNodes;
    ArrayPaged<FanEdgeType, 4, 16>          FanEdges;
};
}}
namespace Scaleform { namespace Render {
struct MeshGenerator
{
    LinearHeap      Heap1;
    LinearHeap      Heap2;
    LinearHeap      Heap3;
    LinearHeap      Heap4;
    Tessellator     mTess;
    Stroker         mStroker;
    StrokeSorter    mStrokeSorter;
    Hairliner       mHairliner;
    StrokerAA       mStrokerAA;
    void Clear();
};
struct StrokeGenerator
{
    LinearHeap      Heap1;
    LinearHeap      Heap2;
    Stroker         mStroker;
    StrokeSorter    mStrokeSorter;
    VertexPath      mPath;
};
}}
namespace Scaleform { namespace Render {
class HALNotify : public ListNode<HALNotify>
{
public:
    virtual ~HALNotify() ;
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl : public NewOverrideBase<StatRender_Mem>,
                       public Context::RenderNotify, public HALNotify
{
    Ptr<HAL>                pHal;
    MeshGenerator           MeshGen;
    StrokeGenerator         StrokeGen;
    ToleranceParams         Tolerances;
public:
    MeshGenerator*          GetMeshGen()          { return &MeshGen; }
    const ToleranceParams&  GetToleranceParams() const { return Tolerances; }
};
}}
namespace Scaleform { namespace Render {
// src: Render/Render_ShapeMeshProvider.cpp:1325
bool ShapeMeshProvider::tessellateStroke(const Scale9GridInfo* s9g,
                                         unsigned strokeStyleIdx, unsigned drawLayerIdx,
                                         MeshBase *pmesh, VertexOutput* pout,
                                         unsigned meshGenFlags)
{
    Renderer2DImpl* ren = pmesh->GetRenderer();
    MeshGenerator*  gen = ren->GetMeshGen();
    Matrix2F        mtx = pmesh->GetViewMatrix();
    float           morphRatio = pmesh->GetMorphRatio();
    const ToleranceParams& param = ren->GetToleranceParams();
    StrokeStyleType strokeStyle;
    GetStrokeStyle(strokeStyleIdx, &strokeStyle, morphRatio);
    unsigned startPos = GetLayerStartPos(drawLayerIdx);

    if (strokeStyle.Miter < 1.0f)
        strokeStyle.Miter = 1.0f;

    bool hinted = (strokeStyle.Flags & StrokeFlag_StrokeHinting) != 0;
    if (hinted)
    {
        mtx.Tx() = floorf(mtx.Tx() + ((mtx.Tx() < 0) ? -0.5f : +0.5f));
        mtx.Ty() = floorf(mtx.Ty() + ((mtx.Ty() < 0) ? -0.5f : +0.5f));
    }

    Matrix2F m2 = mtx;

    TransformerBase* tr = 0;
    TransformerWrapper<Matrix2F> trAffine;
    TransformerWrapper<Scale9GridInfo> trScale9;

    if (s9g)
    {
        trScale9 = TransformerWrapper<Scale9GridInfo>(s9g);
        tr = &trScale9;
    }
    else
    {
        trAffine = TransformerWrapper<Matrix2F>(&m2);
        tr = &trAffine;
    }

    gen->Clear();

    bool ret = true;
    float widthScale = strokeStyle.Units;
    if (s9g == 0)
    {
        switch(strokeStyle.Flags & StrokeScaling_Mask)
        {
        case StrokeScaling_Normal:      widthScale = mtx.GetScale();  break;
        case StrokeScaling_Horizontal:  widthScale = mtx.GetXScale(); break;
        case StrokeScaling_Vertical:    widthScale = mtx.GetYScale(); break;
        case StrokeScaling_None:                                      break;
        }
    }

    float screenWidth = strokeStyle.Width * widthScale;
    float edgeAAWidth = 0.5f;
    float offset = 0.5f;

    if ((meshGenFlags & Mesh_EdgeAA) == 0 || (meshGenFlags & Mesh_Mask) != 0)
    {
        edgeAAWidth = 0;
        screenWidth = floorf(screenWidth) + 1;
    }

    if (hinted)
    {
        offset = (screenWidth < 1.26f || (int(ceilf(screenWidth-0.25f)) & 1)) ? 0.5f : 0.0f;
    }
    else
    {
        float StrokeOffset = 0.25;
        offset = StrokeOffset;
    }

    bool useStrokerAA = ((strokeStyle.Color >> 24) >= 240) && (strokeStyle.pFill.GetPtr() == 0);
    if (meshGenFlags & Mesh_Mask)
        useStrokerAA = false;

    if (screenWidth < 1.25f && !useStrokerAA && edgeAAWidth > 0)
    {
        gen->mHairliner.SetWidth((screenWidth < 1) ? edgeAAWidth : screenWidth-1 + edgeAAWidth);
        gen->mHairliner.SetToleranceParam(param);
        addStroke(gen, &gen->mHairliner, param, tr, startPos, strokeStyleIdx, offset, morphRatio);
        gen->mHairliner.Tessellate();
        ret = acquireTessMeshes(&gen->mHairliner, m2, pout, drawLayerIdx, strokeStyleIdx,
                                meshGenFlags, morphRatio);
    }
    else
    {
        StrokerTypes::LineJoinType join     = StrokerTypes::RoundJoin;
        StrokerTypes::LineCapType  startCap = StrokerTypes::RoundCap;
        StrokerTypes::LineCapType  endCap   = StrokerTypes::RoundCap;

        switch(strokeStyle.Flags & StrokeJoin_Mask)
        {
        case StrokeJoin_Round: break;
        case StrokeJoin_Bevel: join = StrokerTypes::BevelJoin; break;
        case StrokeJoin_Miter: join = StrokerTypes::MiterJoin; break;
        }

        switch(strokeStyle.Flags & StrokeCap_Mask)
        {
        case StrokeCap_Round:  break;
        case StrokeCap_None:   startCap = StrokerTypes::ButtCap;   break;
        case StrokeCap_Square: startCap = StrokerTypes::SquareCap; break;
        }

        switch(strokeStyle.Flags & StrokeEndCap_Mask)
        {
        case StrokeEndCap_Round:  break;
        case StrokeEndCap_None:   endCap = StrokerTypes::ButtCap;   break;
        case StrokeEndCap_Square: endCap = StrokerTypes::SquareCap; break;
        }

        screenWidth -= 2*edgeAAWidth;
        if (screenWidth < 0.1f)
        {
            if (useStrokerAA)
            {
                screenWidth  = 0;
            }
            else
            {
                edgeAAWidth -= 0.05f;
                screenWidth  = 0.1f;
            }
        }

        if (useStrokerAA)
        {
            gen->mStrokerAA.SetSolidWidth(screenWidth);
            gen->mStrokerAA.SetEdgeAAWidth(edgeAAWidth * param.EdgeAAScale);
            gen->mStrokerAA.SetLineJoin(join);
            gen->mStrokerAA.SetStartLineCap(startCap);
            gen->mStrokerAA.SetEndLineCap(endCap);
            gen->mStrokerAA.SetMiterLimit(strokeStyle.Miter);
            gen->mStrokerAA.SetToleranceParam(param);
            addStroke(gen, &gen->mStrokerAA, param, tr, startPos, strokeStyleIdx, offset, morphRatio);
            ret = acquireTessMeshes(&gen->mStrokerAA, m2, pout, drawLayerIdx, strokeStyleIdx,
                                    meshGenFlags, morphRatio);
        }
        else
        {
            gen->mStroker.SetWidth(screenWidth);
            gen->mStroker.SetLineJoin(join);
            gen->mStroker.SetStartLineCap(startCap);
            gen->mStroker.SetEndLineCap(endCap);
            gen->mStroker.SetMiterLimit(strokeStyle.Miter);
            gen->mStroker.SetToleranceParam(param);
            gen->mTess.SetFillRule(Tessellator::FillStroker);
            gen->mTess.SetEdgeAAWidth(edgeAAWidth * param.EdgeAAScale);
            addStroke(gen, param, tr, startPos, strokeStyleIdx, offset, morphRatio);
            gen->mTess.Tessellate();
            ret = acquireTessMeshes(&gen->mTess, m2, pout, drawLayerIdx, strokeStyleIdx,
                                    meshGenFlags, morphRatio);
        }
    }
    gen->Clear();
    return ret;
}
}}
}   // namespace f4m_1421df510
