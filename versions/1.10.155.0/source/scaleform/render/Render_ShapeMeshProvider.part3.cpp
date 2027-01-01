#include "f4_common.h"
#include <math.h>
#include <string.h>

// @f4 0x1421d1070
// Scaleform::Render::ComputeBoundsRoundStroke<Scaleform::Render::Matrix2x4<float> >   render_boundbox.h:246
namespace f4m_1421d1080 {
namespace Scaleform
{
// src: PC_PDB_2019 (Scaleform::RefCountImplCore: vtable, then the count)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    int RefCount;   // 0x08
};

// src: PC_PDB_2019 (Scaleform::RefCountVImpl; Release 0x14210ec90)
class RefCountVImpl : public RefCountImplCore
{
public:
    void Release();
};

// src: Scaleform SDK (Ptr<C>: releases the object when it goes)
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

    C* pObject;
};

namespace Render
{
// src: Scaleform SDK (Rect<T>: x1, y1, x2, y2)
template <class T>
class Rect
{
public:
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

    T x1;
    T y1;
    T x2;
    T y2;
};
typedef Rect<float> RectF;

// src: Scaleform SDK (Matrix2x4<T>: two rows of four)
template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    // the element accessors return by value (a const reference gives another register order in GetYScale)
    T Sx() const { return this->M[0][0]; }
    T Shx() const { return this->M[0][1]; }
    T Shy() const { return this->M[1][0]; }
    T Sy() const { return this->M[1][1]; }
    T GetXScale() const { return sqrtf(Sx() * Sx() + Shy() * Shy()); }
    T GetYScale() const { return sqrtf(Sy() * Sy() + Shx() * Shx()); }
    T GetScale() const
    {
        T x = 0.707106781f * Sx() + 0.707106781f * Shx();
        T y = 0.707106781f * Shy() + 0.707106781f * Sy();
        return sqrtf(x * x + y * y);
    }
};

// src: Scaleform SDK (reference-counted fill and image objects of a stroke style)
class ComplexFill : public RefCountVImpl
{
};
class Image : public RefCountVImpl
{
};
struct ShapePosInfo;

// src: Scaleform SDK (stroke scaling bits of StrokeStyleType::Flags)
enum StrokeScalingType
{
    StrokeScaling_Normal = 0x00,
    StrokeScaling_Horizontal = 0x02,
    StrokeScaling_Vertical = 0x04,
    StrokeScaling_None = 0x06,
    StrokeScaling_Mask = 0x06
};

// src: Scaleform SDK (StrokeStyleType; layout reasoned from this function: the 8 bytes at 0x10 are not read here)
struct StrokeStyleType
{
    float Width;                // 0x00
    unsigned Color;             // 0x04
    unsigned Flags;             // 0x08
    float Miter;                // 0x0c
    unsigned __int64 uiPad10;   // 0x10 (not an array: the game has no security cookie for this local)
    Ptr<ComplexFill> pFill;     // 0x18
    Ptr<Image> pImage;          // 0x20
};

// src: PC_PDB_2019 (Scaleform::Render::ShapeDataInterface, 16 bytes; slot 5 reads a stroke style)
class ShapeDataInterface : public RefCountVImpl
{
public:
    virtual bool IsEmpty() const = 0;
    virtual unsigned GetFillStyleCount() const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, struct FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
};

template <class M>
void ExpandBoundsToPath(const ShapeDataInterface& shape, const M& trans, ShapePosInfo* pos, float* coord, RectF* bounds);

template <class M>
RectF ComputeBoundsRoundStroke(const ShapeDataInterface& shape, const M& trans, ShapePosInfo* pos, float* coord, unsigned* styles);

// src: PC_PDB_2019 0x1421d1080
template <class M>
RectF ComputeBoundsRoundStroke(const ShapeDataInterface& shape, const M& trans, ShapePosInfo* pos, float* coord, unsigned* styles)
{
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    StrokeStyleType strokeStyle;
    shape.GetStrokeStyle(styles[2], &strokeStyle);

    float scale = 1.0f;
    switch (strokeStyle.Flags & StrokeScaling_Mask)
    {
    case StrokeScaling_Normal: scale = trans.GetScale(); break;
    case StrokeScaling_Horizontal: scale = trans.GetXScale(); break;
    case StrokeScaling_Vertical: scale = trans.GetYScale(); break;
    }
    float sw = strokeStyle.Width * scale;

    ExpandBoundsToPath(shape, trans, pos, coord, &bounds);
    if (bounds.x2 >= bounds.x1 && bounds.y2 >= bounds.y1)
    {
        sw *= 0.5f;
        bounds.x1 -= sw;
        bounds.y1 -= sw;
        bounds.x2 += sw;
        bounds.y2 += sw;
    }
    return bounds;
}

template RectF ComputeBoundsRoundStroke<Matrix2x4<float> >(const ShapeDataInterface&, const Matrix2x4<float>&, ShapePosInfo*, float*, unsigned*);
}
}
}   // namespace f4m_1421d1080

// @f4 0x1421d52e0
// Scaleform::Render::MorphShapeData::MorphShapeData   render_shapemeshprovider.cpp:174
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421d52f0 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::MorphShapeData vftable
extern const void* const DAT_142ec97e8[];
// Render::ShapeDataFloatTempl<ArrayLH_POD<UByte> > vftable
extern const void* const DAT_142ec9790[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD
    {
    public:
        ArrayLH_POD() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    namespace Render
    {
        struct FillStyleType;
        struct StrokeStyleType;

        class SF_NOVTABLE ShapeDataInterface : public RefCountBaseStatImpl<RefCountVImpl, 71>
        {
        };

        // The game's ShapeDataFloatTempl vftable (DAT_142ec9790) has no symbol-map name,
        // so its ctor stores it by hand.
        template <class ContainerType>
        class SF_NOVTABLE ShapeDataFloatTempl : public ShapeDataInterface
        {
        public:
            enum DataStatus
            {
                Status_Clear
            };

            ShapeDataFloatTempl(ContainerType* data)
                : Status((*reinterpret_cast<const void* const**>(this) = DAT_142ec9790, Status_Clear)), Data(data), StartingPos(0), StartX(0), StartY(0), LastX(0), LastY(0) {}

            DataStatus Status;
            ArrayLH<FillStyleType, 2, ArrayDefaultPolicy> Fills;
            ArrayLH<StrokeStyleType, 2, ArrayDefaultPolicy> Strokes;
            ContainerType* Data;
            unsigned StartingPos;
            float StartX;
            float StartY;
            float LastX;
            float LastY;
        };

        // The game's MorphShapeData vftable (DAT_142ec97e8) has no symbol-map name,
        // so the ctor stores it by hand.
        struct SF_NOVTABLE MorphShapeData : public RefCountBase<MorphShapeData, 71>
        {
            MorphShapeData(ShapeDataInterface* morphTo);

            Ptr<ShapeDataInterface> pMorphTo;
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container1;
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container2;
            ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > ShapeData1;
            ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > ShapeData2;
        };

        // src: PC_PDB_2019 0x1421d52f0
        MorphShapeData::MorphShapeData(ShapeDataInterface* morphTo)
            : pMorphTo((*reinterpret_cast<const void* const**>(this) = DAT_142ec97e8, morphTo)), ShapeData1(&Container1), ShapeData2(&Container2)
        {
        }
    }
}
}   // namespace f4m_1421d52f0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421d5410
// Scaleform::Render::ShapeMeshProvider::ShapeMeshProvider   render_shapemeshprovider.cpp:180
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421d5420 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::MeshProvider_KeySupport vftables (RefCountBase part, MeshProvider part)
extern const void* const DAT_142ec96e0[];
extern const void* const DAT_142ec96f0[];
// Render::ShapeMeshProvider vftables (RefCountBase part, MeshProvider part)
extern const void* const DAT_142ec97f0[];
extern const void* const DAT_142ec9800[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        C* pObject;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() { this->Value = 0; }
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD
    {
    public:
        ArrayLH_POD() : Data(0), Size(0) {}
        // stand-in: an empty copy, so the ShapeMeshProvider ctor can store its vftables before DrawLayers
        ArrayLH_POD(const ArrayLH_POD&) : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    namespace Render
    {
        class MeshKeySet;

        template <class T>
        class __declspec(align(16)) Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };

        class SF_NOVTABLE MeshProvider
        {
        public:
            virtual ~MeshProvider();
        };

        class MeshProvider_KeySupport;
    }

    // The MeshProvider_KeySupport vftables (no symbol-map names) are stored by hand right after the
    // refcount base is built, where the compiler would store the real ones.
    template <>
    inline RefCountBase<Render::MeshProvider_KeySupport, 71>::RefCountBase();

    namespace Render
    {
        class SF_NOVTABLE MeshProvider_KeySupport : public RefCountBase<MeshProvider_KeySupport, 71>, public MeshProvider
        {
        public:
            MeshProvider_KeySupport() : pDelegate(0) {}

            AtomicPtr<MeshKeySet> hKeySet;
            void* pDelegate;
        };
    }

    template <>
    inline RefCountBase<Render::MeshProvider_KeySupport, 71>::RefCountBase()
    {
        Render::MeshProvider_KeySupport* self = static_cast<Render::MeshProvider_KeySupport*>(this);
        *reinterpret_cast<const void* const**>(static_cast<RefCountBase<Render::MeshProvider_KeySupport, 71>*>(self)) = DAT_142ec96e0;
        *reinterpret_cast<const void* const**>(static_cast<Render::MeshProvider*>(self)) = DAT_142ec96f0;
    }

    namespace Render
    {
        class ShapeDataInterface : public RefCountVImpl
        {
        };

        // stand-in with the PDB size (104 bytes)
        template <class C>
        class ShapeDataFloatTempl
        {
        public:
            UPInt unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60;
        };

        class MorphShapeData : public RefCountVImpl
        {
        public:
            MorphShapeData(ShapeDataInterface* shape);

            static void* operator new(UPInt size, const void* paddr) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(71)); }
            static void operator delete(void* p, const void* paddr);

            Ptr<ShapeDataInterface> pMorphTo;
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container1;
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container2;
            ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > ShapeData1;
            ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > ShapeData2;
        };

        // The game's ShapeMeshProvider vftables (DAT_142ec97f0 / DAT_142ec9800) have no symbol-map
        // names, so the ctor stores them by hand.
        class SF_NOVTABLE ShapeMeshProvider : public MeshProvider_KeySupport
        {
        public:
            struct DrawLayerType;

            ShapeMeshProvider(ShapeDataInterface* shape, ShapeDataInterface* shapeMorph);

        private:
            void createMorphData();
            void acquireShapeData();

        public:
            ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy> DrawLayers;
            ArrayLH_POD<unsigned int, 2, ArrayDefaultPolicy> FillToStyleTable;
            Ptr<ShapeDataInterface> pShapeData;
            Ptr<MorphShapeData> pMorphData;
            Rect<float> IdentityBounds;
            bool GradientMorph;
            bool Strokes;
        };

        // src: PC_PDB_2019 0x1421d5420
        ShapeMeshProvider::ShapeMeshProvider(ShapeDataInterface* shape, ShapeDataInterface* shapeMorph)
            : DrawLayers((*reinterpret_cast<const void* const**>(static_cast<RefCountBase<MeshProvider_KeySupport, 71>*>(this)) = DAT_142ec97f0,
                          *reinterpret_cast<const void* const**>(static_cast<MeshProvider*>(this)) = DAT_142ec9800,
                          ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy>())),
              pShapeData(shape), GradientMorph(false), Strokes(false)
        {
            if (shapeMorph)
            {
                pMorphData = *new (this) MorphShapeData(shapeMorph);
                createMorphData();
            }
            acquireShapeData();
        }
    }
}
}   // namespace f4m_1421d5420
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421d5aa0
// Scaleform::Render::MorphShapeData::~MorphShapeData
namespace f4m_1421d5ab0 {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountVImpl {
public:
    void Release();
};

template<typename T>
struct Ptr {
    T* pObject;
    ~Ptr() {
        if (pObject) pObject->Release();
    }
};

struct ArrayDefaultPolicy {};

template<typename T, int Stat>
struct AllocatorLH {};

template<typename T, typename Alloc, typename Policy>
struct ArrayDataBase {
    char pad[0x18];
    ~ArrayDataBase();
};

struct RawBuf {
    void* Data;
    char pad08[0x10];
    ~RawBuf() {
        Scaleform_Memory_pGlobalHeap->Free(Data);
    }
};

struct BaseObj {
    char pad[0x10];
    ~BaseObj();
};

void Scaleform_RefCountImplCore_dtor(BaseObj* p);
inline BaseObj::~BaseObj() { Scaleform_RefCountImplCore_dtor(this); }

namespace Render {
struct FillStyleType {};
struct StrokeStyleType {};

struct ShapeStyles {
    BaseObj Base;
    char pad10[8];
    ArrayDataBase<FillStyleType, AllocatorLH<FillStyleType, 2>, ArrayDefaultPolicy> Fills;
    ArrayDataBase<StrokeStyleType, AllocatorLH<StrokeStyleType, 2>, ArrayDefaultPolicy> Strokes;
};

struct MorphShapeData : public BaseObj {
    Ptr<RefCountVImpl> pRef;
    RawBuf Buf1;
    RawBuf Buf2;
    ShapeStyles StylesA;
    char pad90[0x20];
    ShapeStyles StylesB;

    ~MorphShapeData();
};

MorphShapeData::~MorphShapeData() {
}

}
}
}   // namespace f4m_1421d5ab0

// @f4 0x1421d7e00
// Scaleform::Render::MorphInterpolator::GetStartingPos   render_shapemeshprovider.cpp:86
namespace f4m_1421d7e10 {
namespace Scaleform {

class RefCountVImpl {
public:
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void* GetVal() { return 0; } // +0x30

    void AddRef();
    void Release();
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(T* p) {
        if (p)
            p->AddRef();
        pObject = p;
    }
    Ptr(const Ptr& src) {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    operator T*() const { return pObject; }
};

struct ParentObj {
    char pad00[0x48];
    RefCountVImpl Bag; // +0x48
};

class Obj_1421d7e10 {
public:
    char pad00[0x10];
    Ptr<RefCountVImpl> pBag; // +0x10
    ParentObj* pParent; // +0x18

    void* GetVal_1421d7e10();
};

void* Obj_1421d7e10::GetVal_1421d7e10() {
    RefCountVImpl* p = pParent ? Ptr<RefCountVImpl>(&pParent->Bag) : pBag;
    return p->GetVal();
}

}
}   // namespace f4m_1421d7e10

// @f4 0x1421d7ed0
// Scaleform::Render::MorphInterpolator::GetStrokeStyle   render_shapemeshprovider.cpp:67
namespace f4m_1421d7ee0 {
namespace Scaleform {
namespace Render {

void Scaleform_RefCountImpl_Release(void* obj);   // Scaleform::RefCountVImpl::Release (not in symbol map)

template <class T>
class Ptr
{
public:
    Ptr() throw() : pObject(0) {}
    ~Ptr() throw() { if (pObject) Scaleform_RefCountImpl_Release(pObject); }
    T* operator->() const throw() { return pObject; }
    operator bool() const throw() { return pObject != 0; }
    T* pObject;
};

class Color
{
public:
    Color() throw() {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
    static Color Blend(Color c1, Color c2, float ratio) throw();
    uint32_t Raw;
};

class ComplexFill;
class DashArray;

struct StrokeStyleType
{
    float Width;
    float Units;
    unsigned Flags;
    float Miter;
    Color color;
    Ptr<ComplexFill> pFill;
    Ptr<DashArray> pDashes;
};

class ShapeDataInterface
{
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* s) const = 0;
    char pad[8];
};

class MorphShapeData
{
public:
    char pad[0x10];
    Ptr<ShapeDataInterface> pShape;
};

class MorphInterpolator : public ShapeDataInterface
{
public:
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* s1) const;
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
    float MorphRatio;
};

// src: PC_PDB_2019 0x1421d7ee0
void MorphInterpolator::GetStrokeStyle(unsigned idx, StrokeStyleType* s1) const
{
    pShapeData->GetStrokeStyle(idx, s1);
    if (pMorphData && MorphRatio != 0.0f)
    {
        StrokeStyleType s2;
        pMorphData->pShape->GetStrokeStyle(idx, &s2);
        s1->Width = s1->Width + (s2.Width - s1->Width) * MorphRatio;
        if (!s1->pFill)
            s1->color = Color::Blend(s1->color, s2.color, MorphRatio);
    }
}

} }
}   // namespace f4m_1421d7ee0

// @f4 0x1421dcd60
// Scaleform::Render::ShapeMeshProvider::countComplexFills   render_shapemeshprovider.cpp:431
namespace f4m_1421dcd70 {
namespace Scaleform {

class MemoryHeap {
    virtual ~MemoryHeap();
    virtual void HeapSlot01() = 0;
    virtual void HeapSlot02() = 0;
    virtual void HeapSlot03() = 0;
    virtual void HeapSlot04() = 0;
    virtual void HeapSlot05() = 0;
    virtual void HeapSlot06() = 0;
    virtual void HeapSlot07() = 0;
    virtual void HeapSlot08() = 0;
    virtual void HeapSlot09() = 0;

public:
    struct AllocInfo;
    virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* memory, size_t size) = 0;
    virtual void Free(void* memory) = 0;
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountVImpl {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorLH_POD;

struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    Policy SizePolicy;

    void Reserve(const void* heapAddress, size_t capacity);

    void ResizeNoConstruct(const void* heapAddress, size_t newSize) {
        if (newSize < Size) {
            if (newSize < (SizePolicy.Capacity >> 1))
                Reserve(heapAddress, newSize);
        } else if (newSize > SizePolicy.Capacity) {
            Reserve(heapAddress, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
    void PushBack(const T& value) {
        const size_t newSize = this->Size + 1;
        this->ResizeNoConstruct(this, newSize);
        this->Data[newSize - 1] = value;
    }
};

template <class DataType>
class ArrayBase {
protected:
    DataType Data;

public:
    size_t GetSize() const { return Data.Size; }
};

template <class T, int Stat, class Policy = ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Stat>, Policy> > {
public:
    void PushBack(const T& value) { this->Data.PushBack(value); }
};

template <class T, int StaticCount, int Stat>
class ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size;
    size_t Capacity;
    T StaticBuffer[StaticCount];
    T* Data;

public:
    const T& operator[](size_t index) const { return Data[index]; }
};

namespace Render {

struct ComplexFill : RefCountVImpl {};

struct FillStyleType {
    unsigned Color;
    Ptr<ComplexFill> pFill;
};

class ShapeDataInterface {
public:
    virtual ~ShapeDataInterface();
    virtual unsigned GetFillStyleCount() const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual unsigned GetStartingPos() const = 0;
    virtual void GetFillStyle(unsigned style, FillStyleType* fill) const = 0;
};

class BitSet {
    unsigned Size;
    unsigned StaticWord;
    unsigned* Data;
    MemoryHeap* pHeap;

    void resize(unsigned size) {
        const unsigned oldWords = (Size + 31) >> 5;
        unsigned newWords = (size + 31) >> 5;
        if (newWords < oldWords * 2)
            newWords = oldWords * 2;
        if (newWords > oldWords) {
            if (Data == &StaticWord) {
                Data = static_cast<unsigned*>(pHeap->Alloc(newWords * sizeof(*Data)));
                Data[0] = StaticWord;
            } else {
                Data = static_cast<unsigned*>(pHeap->Realloc(Data, newWords * sizeof(*Data)));
            }
            memset(Data + oldWords, 0, (newWords - oldWords) * sizeof(*Data));
            Size = newWords << 5;
        }
    }

public:
    BitSet() : Size(32), StaticWord(0), Data(&StaticWord), pHeap(Scaleform_Memory_pGlobalHeap) {}
    ~BitSet() {
        if (Data != &StaticWord)
            pHeap->Free(Data);
    }
    unsigned Get(unsigned bit) const {
        return bit < Size ? (1u << (bit & 31)) & Data[bit >> 5] : 0u;
    }
    void Set(unsigned bit) {
        if (bit >= Size)
            resize(bit + 1);
        Data[bit >> 5] |= 1u << (bit & 31);
    }
};

class ShapeMeshProvider {
    struct TmpPathInfoType {
        unsigned PathType;
        unsigned Pos;
        unsigned Styles[3];
        unsigned EdgeCount;
    };
    struct DrawLayerType {
        unsigned StartPos;
        unsigned FillOffset;
        unsigned FillCount;
        unsigned StrokeStyle;
        unsigned Scale9GridType;
    };

    unsigned char MeshProviderState[0x28];
    ArrayLH_POD<DrawLayerType, 2> DrawLayers;
    ArrayLH_POD<unsigned, 2> FillToStyle;
    ShapeDataInterface* pShapeData;

    void countComplexFills(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths, size_t start,
                           size_t end, DrawLayerType* layer);
};

// src: PC_PDB_2019 0x1421dcd70
void ShapeMeshProvider::countComplexFills(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths,
                                          size_t start, size_t end, DrawLayerType* layer) {
    BitSet usedFills;
    const unsigned fillOffset = static_cast<unsigned>(FillToStyle.GetSize());
    layer->FillCount = 0;
    layer->FillOffset = fillOffset;

    for (size_t i = start; i < end; ++i) {
        unsigned style = paths[i].Styles[0];
        if (style == paths[i].Styles[1])
            continue;

        FillStyleType fill;
        if (style) {
            pShapeData->GetFillStyle(style, &fill);
            const unsigned fillIndex = fill.pFill.GetPtr() ? style : 0;
            if (!usedFills.Get(fillIndex)) {
                FillToStyle.PushBack(fillIndex);
                ++layer->FillCount;
                usedFills.Set(fillIndex);
            }
        }

        style = paths[i].Styles[1];
        if (style) {
            pShapeData->GetFillStyle(style, &fill);
            const unsigned fillIndex = fill.pFill.GetPtr() ? style : 0;
            if (!usedFills.Get(fillIndex)) {
                FillToStyle.PushBack(fillIndex);
                ++layer->FillCount;
                usedFills.Set(fillIndex);
            }
        }
    }
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_1421dcd70

// @f4 0x1421dd0c0
// Scaleform::Render::ShapeMeshProvider::createDrawLayers   render_shapemeshprovider.cpp:474
namespace f4m_1421dd0d0 {
// src: PC_PDB_2019 0x1421dd0d0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumerator and helper names, layouts, base classes, virtual slots,
// template arguments)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (GetGlobalHeap)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    };

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, operator[]): a few elements in place, more on the heap
    template <class T, int Count, int Id>
    class ArrayStaticBuffPOD
    {
    public:
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

    private:
        MemoryHeap* pHeap;
        unsigned __int64 Size;
        unsigned __int64 Reserved;
        T Static[Count];
        T* Data;
    };

    // src: PDB 1.10.155 (Release): the plain reference count's release, out of line
    class RefCountImpl
    {
    public:
        void Release();
    };

    // src: PDB 1.10.155 (member, constructor, destructor, operator->, GetPtr)
    template <class Pointee>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        Pointee* operator->() const { return pObject; }
        Pointee* GetPtr() const { return pObject; }

    private:
        Pointee* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (base)
        struct ComplexFill : public RefCountImpl
        {
        };

        // src: PDB 1.10.155 (members)
        struct FillStyleType
        {
            unsigned long Color;
            Ptr<ComplexFill> pFill;
        };

        // src: PDB 1.10.155 (slots 0 to 4)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned int GetFillStyleCount() const = 0;
            virtual unsigned int GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned int index, FillStyleType* style) const = 0;
        };

        // src: PDB 1.10.155 (members, constructor, destructor, Set, Clr, operator[], resize): a set of bits whose
        // first 32 live in the object itself; it grows on the heap it is given
        class BitSet
        {
        public:
            BitSet(MemoryHeap* growHeap) : Size(32), Local(0), pData(&Local), pHeap(growHeap) {}

            ~BitSet()
            {
                if (pData != &Local)
                {
                    pHeap->Free(pData);
                }
            }

            void Set(unsigned int bitIndex)
            {
                if (bitIndex >= Size)
                {
                    resize(bitIndex + 1);
                }
                pData[bitIndex >> 5] |= 1 << (bitIndex & 31);
            }

            void Clr(unsigned int bitIndex)
            {
                if (bitIndex >= Size)
                {
                    resize(bitIndex + 1);
                }
                pData[bitIndex >> 5] &= ~(1 << (bitIndex & 31));
            }

            unsigned long operator[](unsigned int bitIndex) const
            {
                return (bitIndex < Size) ? (pData[bitIndex >> 5] & (1 << (bitIndex & 31))) : 0;
            }

        private:
            // at least doubles the words in use; the new words start clear
            void resize(unsigned int newSize)
            {
                unsigned int usedWords = (Size + 31) >> 5;
                unsigned int wantedWords = (newSize + 31) >> 5;

                if (wantedWords < usedWords * 2)
                {
                    wantedWords = usedWords * 2;
                }

                if (wantedWords > usedWords)
                {
                    if (pData == &Local)
                    {
                        pData = (unsigned long*)pHeap->Alloc(wantedWords * sizeof(unsigned long));
                        *pData = Local;
                    }
                    else
                    {
                        pData = (unsigned long*)pHeap->Realloc(pData, wantedWords * sizeof(unsigned long));
                    }
                    memset(pData + usedWords, 0, (wantedWords - usedWords) * sizeof(unsigned long));
                    Size = wantedWords * 32;
                }
            }

            unsigned int Size;
            unsigned long Local;
            unsigned long* pData;
            MemoryHeap* pHeap;
        };

        // src: PDB 1.10.155 (class, members, the types, createDrawLayers, countComplexFills and their parameters)
        class ShapeMeshProvider
        {
        public:
            enum I9gType
            {
                I9gNone = 0,
                I9gNormalSlice = 1,
                I9gMergedSlice = 2
            };

            struct DrawLayerType
            {
                unsigned int StartPos;
                unsigned int StartFill;
                unsigned int FillCount;
                unsigned int StrokeStyle;
                I9gType Image9GridType;
            };

            struct TmpPathInfoType
            {
                unsigned int ShapeLayer;
                unsigned int Pos;
                unsigned int Styles[3];
                unsigned int EdgeCount;
            };

        private:
            void createDrawLayers(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths, unsigned __int64 i1,
                                  unsigned __int64 i2);
            void countComplexFills(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths, unsigned __int64 i1,
                                   unsigned __int64 i2, DrawLayerType* dl);

            uint8_t unknown000[0x28];
            ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy> DrawLayers;
            ArrayLH_POD<unsigned int, 2, ArrayDefaultPolicy> FillToStyleTable;
            Ptr<ShapeDataInterface> pShapeData;
            uint8_t unknown060[0x21];
            bool Strokes;
        };

        // Counts the fill styles of the paths i1 to i2 - 1 that need a fill of their own (a gradient or an image;
        // all solid colours share entry 0) and appends each new one to the fill-to-style table.
        // countComplexFills is defined here, written inline only so the checker accepts a second definition; the
        // original unit defined it beside createDrawLayers, and the compiler keeps it out of line as in the game.
        inline void ShapeMeshProvider::countComplexFills(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths,
                                                         unsigned __int64 i1, unsigned __int64 i2, DrawLayerType* dl)
        {
            unsigned __int64 index;
            BitSet fills(Memory::GetGlobalHeap());
            unsigned int styleIndex;
            unsigned int fillEntry;
            dl->StartFill = (unsigned int)FillToStyleTable.Data.Size;
            dl->FillCount = 0;
            for (index = i1; index < i2; ++index)
            {
                if (paths[index].Styles[0] != paths[index].Styles[1])
                {
                    FillStyleType fill;
                    styleIndex = paths[index].Styles[0];
                    if (styleIndex)
                    {
                        pShapeData->GetFillStyle(styleIndex, &fill);
                        fillEntry = fill.pFill.GetPtr() ? styleIndex : 0;
                        if (fills[fillEntry] == 0)
                        {
                            FillToStyleTable.PushBack(fillEntry);
                            dl->FillCount++;
                            fills.Set(fillEntry);
                        }
                    }
                    styleIndex = paths[index].Styles[1];
                    if (styleIndex)
                    {
                        pShapeData->GetFillStyle(styleIndex, &fill);
                        fillEntry = fill.pFill.GetPtr() ? styleIndex : 0;
                        if (fills[fillEntry] == 0)
                        {
                            FillToStyleTable.PushBack(fillEntry);
                            dl->FillCount++;
                            fills.Set(fillEntry);
                        }
                    }
                }
            }
        }

        // Builds the draw layers of the paths i1 to i2 - 1, which share one start position: one fill layer if any
        // path has two different fill styles (its complex fills counted), then one layer for each stroke style used.
        void ShapeMeshProvider::createDrawLayers(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths,
                                                 unsigned __int64 i1, unsigned __int64 i2)
        {
            if (i2 > i1)
            {
                DrawLayerType dl;
                BitSet styles(Memory::GetGlobalHeap());
                unsigned int layerStart = paths[i1].Pos;
                unsigned __int64 index;

                // the fill layer, once; and every stroke style the paths use (bit 0 marks the fill layer)
                for (index = i1; index < i2; ++index)
                {
                    if (paths[index].Styles[0] != paths[index].Styles[1])
                    {
                        if (styles[0] == 0)
                        {
                            countComplexFills(paths, i1, i2, &dl);
                            dl.StartPos = layerStart;
                            dl.StrokeStyle = 0;
                            dl.Image9GridType = I9gNone;
                            DrawLayers.PushBack(dl);
                            styles.Set(0);
                        }
                    }

                    if (paths[index].Styles[2])
                    {
                        styles.Set(paths[index].Styles[2]);
                    }
                }

                // one stroke layer per stroke style, at its first path; a stroke's fill is worked out directly
                for (index = i1; index < i2; ++index)
                {
                    unsigned int stroke = paths[index].Styles[2];
                    if (stroke && styles[stroke])
                    {
                        dl.FillCount = 1;
                        dl.StartFill = 0;
                        dl.StartPos = layerStart;
                        dl.StrokeStyle = stroke;
                        dl.Image9GridType = I9gNone;
                        DrawLayers.PushBack(dl);
                        styles.Clr(stroke);
                        Strokes = true;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421dd0d0

// @f4 0x1421dea30
// Scaleform::Render::ShapeMeshProvider::getMorphMatrix   render_shapemeshprovider.cpp:1635
namespace f4m_1421dea40 {
namespace Scaleform {
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

private:
    unsigned RefCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template<class T> class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

private:
    T* pObject;
};

template<class T> struct ShapeArray {
    T* Data;
    size_t Size;
    size_t Capacity;
};

namespace Render {
template<class T> class Matrix2x4Data {
public:
    T M[2][4];
};

template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() {
        this->M[0][0] = 1;
        this->M[0][1] = 0;
        this->M[0][2] = 0;
        this->M[0][3] = 0;
        this->M[1][0] = 0;
        this->M[1][1] = 1;
        this->M[1][2] = 0;
        this->M[1][3] = 0;
    }

    Matrix2x4(const Matrix2x4& src) {
        this->M[0][0] = src.M[0][0];
        this->M[0][1] = src.M[0][1];
        this->M[0][2] = src.M[0][2];
        this->M[0][3] = src.M[0][3];
        this->M[1][0] = src.M[1][0];
        this->M[1][1] = src.M[1][1];
        this->M[1][2] = src.M[1][2];
        this->M[1][3] = src.M[1][3];
    }
};

class ComplexFill : public RefCountVImpl {
    unsigned char ResourceState[0x10];
public:
    Matrix2x4<float> ImageMatrix;
};

class DashArray : public RefCountVImpl {};

struct FillStyleType {
    unsigned Color;
    Ptr<ComplexFill> pFill;
};

struct StrokeStyleType {
    float Width;
    float Units;
    unsigned Flags;
    float Miter;
    unsigned Color;
    Ptr<ComplexFill> pFill;
    Ptr<DashArray> pDashes;
};

class ShapeDataInterface : public RefCountVImpl {
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned index, FillStyleType* style) const;
    virtual void GetStrokeStyle(unsigned index, StrokeStyleType* style) const;
};

struct MorphShapeData : RefCountVImpl {
public:
    Ptr<ShapeDataInterface> pShape2;
};

class ShapeMeshProvider {
    struct DrawLayerType {
        unsigned StartPos;
        unsigned FillToStyleTable;
        unsigned FillCount;
        unsigned StrokeStyle;
        unsigned Image9GridType;
    };

    unsigned char MeshProviderState[0x28];
    ShapeArray<DrawLayerType> DrawLayers;
    ShapeArray<unsigned> FillToStyleTable;
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;

    Matrix2x4<float> getMorphMatrix(unsigned drawLayer, unsigned fillIndex) const;
};

// src: PC_PDB_2019 0x1421dea40
Matrix2x4<float> ShapeMeshProvider::getMorphMatrix(unsigned drawLayer, unsigned fillIndex) const {
    unsigned strokeStyle = DrawLayers.Data[drawLayer].StrokeStyle;
    if (!strokeStyle) {
        unsigned styleIndex = FillToStyleTable.Data[DrawLayers.Data[drawLayer].FillToStyleTable + fillIndex];
        FillStyleType fillStyle;
        pMorphData->pShape2->GetFillStyle(styleIndex, &fillStyle);
        return fillStyle.pFill->ImageMatrix;
    }

    StrokeStyleType stroke;
    pMorphData->pShape2->GetStrokeStyle(strokeStyle, &stroke);
    if (stroke.pFill)
        return stroke.pFill->ImageMatrix;
    return Matrix2x4<float>();
}
}
}
}   // namespace f4m_1421dea40
