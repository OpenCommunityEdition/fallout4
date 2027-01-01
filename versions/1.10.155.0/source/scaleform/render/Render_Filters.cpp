#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <math.h>
#include <stddef.h>
#include <new>

// @f4 0x1423276d0
// Scaleform::Ptr<Scaleform::Render::Filter>::Ptr<Scaleform::Render::Filter><Scaleform::Render::CacheAsBitmapFilter>   sf_refcount.h:409
namespace f4m_1423276e0 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_ctor(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_ctor(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1423276e0

// @f4 0x142327790
// Scaleform::Ptr<Scaleform::Render::CacheAsBitmapFilter>::Ptr<Scaleform::Render::CacheAsBitmapFilter>   sf_refcount.h:397
namespace f4m_1423277a0 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_ctor_2(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_ctor_2(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    object = other;
    return this;
}
}   // namespace f4m_1423277a0

// @f4 0x142327800
// Scaleform::Render::BevelFilter::BevelFilter   render_filters.h:247
namespace f4m_142327810 {
// The virtual function tables of the two filter classes; the shared symbols do not name them.
extern const void* const DAT_142ee01c8[];
extern const void* const DAT_142eeaf98[];

extern "C" float cosf(float);
extern "C" float sinf(float);

namespace Scaleform {

// The root of the counted classes.  The count is volatile in the library's own declaration (SF_RefCount.h:70).
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

    RefCountImplCore() : RefCount(1) {}

    volatile int32_t RefCount;
};

namespace Render {

template <class T>
class Point {
public:
    T x;
    T y;

    Point() {}
    Point(T px, T py) : x(px), y(py) {}
    Point(const Point& p) { SetPoint(p.x, p.y); }
    Point& operator=(const Point& p) { x = p.x; y = p.y; return *this; }
    void SetPoint(T px, T py) { x = px; y = py; }
};

struct Color {
    uint32_t Raw;
    Color() {}
    Color(const Color& c) : Raw(c.Raw) {}
};

struct BlurFilterParams {
    uint32_t Mode;
    uint32_t Passes;
    float BlurX;
    float BlurY;
    Point<float> Offset;
    float Strength;
    Color Colors[2];
};

class __declspec(novtable) FilterImpl : public RefCountImplCore {
public:
    FilterImpl(uint32_t type) : Type(type), Frozen(false) {}

    uint32_t Type;
    bool Frozen;
};

// Stands for BlurFilterImpl's own virtual function table, which the shared symbols do not name: sets it where
// the compiler would.
class __declspec(novtable) BlurFilterImplTable : public FilterImpl {
public:
    BlurFilterImplTable(uint32_t type) : FilterImpl(type)
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142ee01c8;
    }
};

class __declspec(novtable) BlurFilterImpl : public BlurFilterImplTable {
public:
    BlurFilterImpl(uint32_t type, const BlurFilterParams& params)
        : BlurFilterImplTable(type), Params(params), Distance(0.0f), Angle(0.0f) {}

    BlurFilterParams Params;
    float Distance;
    float Angle;
};

// Stands for BevelFilter's own virtual function table in the same way.
class __declspec(novtable) BevelFilterTable : public BlurFilterImpl {
public:
    BevelFilterTable(const BlurFilterParams& params) : BlurFilterImpl(3, params)
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142eeaf98;
    }
};

class __declspec(novtable) BevelFilter : public BevelFilterTable {
public:
    BevelFilter(const BlurFilterParams& params, float angle, float dist);
};

// src: PC_PDB_2019 0x142327810
BevelFilter::BevelFilter(const BlurFilterParams& params, float angle, float dist)
    : BevelFilterTable(params)
{
    Angle = angle;
    Distance = dist * 20.0f;
    Params.Offset = Point<float>(cosf(Angle) * Distance, sinf(Angle) * Distance);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142327810

// @f4 0x142327a40
// Scaleform::Render::ColorMatrixFilter::ColorMatrixFilter   render_filters.cpp:110
namespace f4m_142327a50 {
struct ColorMatrixFilter;

struct ColorMatrixFilter
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0x3];
    float m18; // +0x18
    uint8_t pad1c[0xc];
    float m28; // +0x28
    uint8_t pad2c[0xc];
    float m38; // +0x38
    uint8_t pad3c[0xc];
    float m48; // +0x48
    uint8_t pad4c[0xc];
    float m58; // +0x58
};


extern __m128 ColorMatrix_Identity_f;
extern __m128 DAT_143872860;
extern __m128 DAT_143872870;
extern __m128 DAT_143872880;
extern __m128 DAT_143872890;
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eeafb8[];

ColorMatrixFilter* Render_ColorMatrixFilter_ctor(ColorMatrixFilter* apThis)
{
    apThis->m10 = 8;
    apThis->m14 = 0;
    (&apThis->m0)[0] = DAT_142d274a0;
    apThis->m8 = 1;
    apThis->m0 = DAT_142eeafb8;
    _mm_storeu_ps(&apThis->m18, ColorMatrix_Identity_f);
    _mm_storeu_ps(&apThis->m28, DAT_143872860);
    _mm_storeu_ps(&apThis->m38, DAT_143872870);
    _mm_storeu_ps(&apThis->m48, DAT_143872880);
    _mm_storeu_ps(&apThis->m58, DAT_143872890);
    return apThis;
}
}   // namespace f4m_142327a50

// @f4 0x142327ab0
// Scaleform::Render::DisplacementMapFilter::DisplacementMapFilter   render_filters.cpp:159
namespace f4m_142327ac0 {
// src: PC_PDB_2019 0x142327ac0

extern "C" char DAT_142d274a0[]; // ??_7RefCountImplCore@Scaleform@@6B@
extern "C" char DAT_142eeaff8[]; // DisplacementMapFilter vftable

namespace Scaleform {
namespace Render {

class Image;

template <class T> class Point {
public:
    Point() : X(T(0)), Y(T(0)) {}
    Point(const Point& o) : X(o.X), Y(o.Y) {}
    T X, Y;
};

namespace DrawableImage { enum ChannelBits { CHANNEL_BITS_0 = 0 }; }

namespace DisplacementMapFilterNS { enum DisplacementMode { DISPLACEMENT_MODE_0 = 0 }; }

class Color {
public:
    Color() : Value(0) {}
    Color(const Color& o) : Value(o.Value) {}
    unsigned int Value;
};

struct RefCountImplCore {
    void* vptr;                                    // 0x00
    volatile int RefCount;                         // 0x08
    int pad0C;                                     // 0x0c
};

template <class T> struct Ptr {
    T* p;
};

struct DisplacementMapFilter : RefCountImplCore {
    int Type;                                      // 0x10
    bool Frozen;                                   // 0x14
    // 0x15..0x17 padding
    Ptr<Image> DisplacementMap;                    // 0x18
    float MapPointX;                               // 0x20
    float MapPointY;                               // 0x24
    int ComponentX;                                // 0x28
    int ComponentY;                                // 0x2c
    int Mode;                                      // 0x30
    float ScaleX;                                  // 0x34
    float ScaleY;                                  // 0x38
    unsigned int ColorValue;                       // 0x3c

    DisplacementMapFilter(Image* mapBitmap, Point<float> mapPoint,
                          DrawableImage::ChannelBits compx,
                          DrawableImage::ChannelBits compy,
                          DisplacementMapFilterNS::DisplacementMode mode,
                          float scaleX, float scaleY, Color color);
};

// src: PC_PDB_2019 0x142327ac0  (Scaleform::Render::DisplacementMapFilter::DisplacementMapFilter)
DisplacementMapFilter::DisplacementMapFilter(Image* mapBitmap, Point<float> mapPoint,
                                              DrawableImage::ChannelBits compx,
                                              DrawableImage::ChannelBits compy,
                                              DisplacementMapFilterNS::DisplacementMode mode,
                                              float scaleX, float scaleY, Color color)
{
    this->vptr = DAT_142d274a0;
    this->RefCount = 1;
    this->Type = 0xa;
    this->vptr = DAT_142eeaff8;
    this->Frozen = false;

    if (mapBitmap) {
        void** vt = *(void***)mapBitmap;
        ((void (__fastcall *)(void*))vt[1])(mapBitmap);
    }

    float py = mapPoint.Y;
    this->MapPointX = mapPoint.X;     // +0x20
    this->MapPointY = py;             // +0x24

    Image** pDisp = &this->DisplacementMap.p;
    *pDisp = mapBitmap;                          // +0x18
    this->ComponentY = (int)compy;              // +0x2c
    float* pSX = &this->ScaleX;
    float* pSY = &this->ScaleY;
    *pSX = scaleX;                              // +0x34
    *pSY = scaleY;                              // +0x38
    this->Mode = (int)mode;                     // +0x30
    this->ComponentX = (int)compx;              // +0x28
    this->ColorValue = color.Value;             // +0x3c
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142327ac0

// @f4 0x142327b60
// Scaleform::Render::FilterSet::FilterSet   render_filters.cpp:175
namespace f4m_142327b70 {
// The reference-count core's vtable and this class's own vtable.  src: RTTI
extern "C" {
extern void* DAT_142d274a0;
extern void* DAT_142eeb020;
}

namespace Scaleform { namespace Render {

class Filter;

// A set of filters owned by one render node.  src: PC_PDB_2019 0x142327b70
class FilterSet {
public:
    void* volatile vtable;              // +0x00
    volatile int RefCount;              // +0x08
    int pad0c;                          // +0x0c
    void* FiltersData;                  // +0x10
    uint64_t FiltersSize;               // +0x18
    uint64_t FiltersCapacity;           // +0x20
    bool Frozen;                        // +0x28
    bool CacheAsBitmap;                 // +0x29
    void* pCacheAsBitmapFilter;         // +0x30

    FilterSet(Filter* filter);
    void AddFilter(Filter* filter);
};

// Installs the base vtable and count, then the final vtable, and clears every
// field before adding the first filter.  src: PC_PDB_2019 0x142327b70
FilterSet::FilterSet(Filter* filter)
{
    vtable = &DAT_142d274a0;
    RefCount = 1;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    vtable = &DAT_142eeb020;
    FiltersData = 0;
    FiltersSize = 0;
    FiltersCapacity = 0;
    Frozen = false;
    CacheAsBitmap = false;
    pCacheAsBitmapFilter = 0;
    if (filter)
        AddFilter(filter);
}

} } // namespace Scaleform::Render
}   // namespace f4m_142327b70

// @f4 0x142327c30
// Scaleform::Render::ShadowFilter::ShadowFilter   render_filters.h:184
namespace f4m_142327c40 {
// Scaleform::RefCountImplCore vftable
extern const void* const DAT_142d274a0[];
// Scaleform::Render::BlurFilterImpl vftable
extern const void* const DAT_142ee01c8[];
// Scaleform::Render::ShadowFilter vftable
extern const void* const DAT_142ee0208[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void* Alloc(UPInt size, unsigned flags);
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

        volatile  int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void Release();
    };

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() : x(0), y(0) {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point(const Point& o) { SetPoint(o.x, o.y); }
            void SetPoint(T x_, T y_) { x = x_; y = y_; }
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            Color(const Color& c) { Raw = c.Raw; }
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_Blur,
            Filter_Shadow,
            Filter_Glow,
            Filter_Bevel
        };

        enum
        {
            BlurFilterParams_FilterTypeMask = 7,
            BlurFilterParams_Inner = 0x20,
            BlurFilterParams_Highlight = 0x80
        };

        struct BlurFilterParams
        {
            BlurFilterParams(unsigned mode = Filter_Blur, unsigned passes = 1, float blurx = 100, float blury = 100, float strength = 1.0f)
                : Mode(mode), Passes(passes), BlurX(blurx), BlurY(blury), Strength(strength)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        class __declspec(novtable) BlurFilterImpl : public Filter
        {
        public:
            // DAT_142ee01c8 (BlurFilterImpl vftable) has no symbol-map name: it is stored by hand before Params is copied.
            BlurFilterImpl(FilterType type, const BlurFilterParams& params) : Filter(type), Params((*reinterpret_cast<const void* const**>(this) = DAT_142ee01c8, params))
            {
            }
            BlurFilterImpl(FilterType type) : Filter(type), Params(), Distance(0), Angle(0)
            {
                Params.Mode = (Params.Mode & ~BlurFilterParams_FilterTypeMask) | type;
            }

            void SetAngleDistance(float angle, float distance)
            {
                Angle = angle;
                Distance = distance;
                Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
            }

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        // The game's Render::ShadowFilter vftable (DAT_142ee0208) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7ShadowFilter.
        class __declspec(novtable) ShadowFilter : public BlurFilterImpl
        {
        public:
            ShadowFilter(const BlurFilterParams& params, float angle, float dist);
        };
    }
}

namespace Scaleform
{
    namespace Render
    {
        // src: PC_PDB_2019 0x142327c40
        ShadowFilter::ShadowFilter(const BlurFilterParams& params, float angle, float dist) : BlurFilterImpl(Filter_Shadow, params)
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ee0208;
            SetAngleDistance(angle, dist * 20.0f);
        }
    }
}
}   // namespace f4m_142327c40

// @f4 0x142327d10
// Scaleform::Array<Scaleform::Ptr<Scaleform::Render::Filter>,2,Scaleform::ArrayDefaultPolicy>::~Array<Scaleform::Ptr<Scaleform::Render::Filter>,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_142327d20 {
void Scaleform_RefCountImpl_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_Array_dtor(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_RefCountImpl_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_142327d20

// @f4 0x142327d80
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>,2>,Scaleform::ArrayDefaultPolicy> >::~ArrayBase<Sca
namespace f4m_142327d90 {
// Scaleform::Render::Filter; the array stores Ptr<Filter> elements. // src: PDB 1.10.155
struct Filter;

// Scaleform::Ptr<Scaleform::Render::Filter>: a strong pointer to one filter. // src: PDB 1.10.155
struct FilterPtr
{
    Filter* pObject;
};

// Scaleform::ArrayData<Ptr<Filter>, ...>: element array followed by its count. // src: PDB 1.10.155
struct FilterArrayData
{
    FilterPtr* Data;
    size_t Size;
};

// Global heap: the Free virtual sits at vtable offset 0x60.
struct GlobalHeapVtable
{
    char pad0[0x60];
    void (*Free)(void* heap, void* block);
};

struct GlobalHeap
{
    GlobalHeapVtable* vtable;
};

extern unsigned __int64 Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap // src: PDB 1.10.155
extern void Scaleform_RefCountImpl_Release(Filter* pObject); // Scaleform::RefCountImpl::Release // src: PDB 1.10.155

// Scaleform::ArrayBase<ArrayData<Ptr<Filter>, ...> >::~ArrayBase // src: PDB 1.10.155
void Scaleform_ArrayBase_dtor(FilterArrayData* self)
{
    size_t size = self->Size;
    FilterPtr* data = self->Data;
    FilterPtr* item = &data[size - 1];
    for (; size != 0; --size)
    {
        if (item->pObject != nullptr)
            Scaleform_RefCountImpl_Release(item->pObject);
        --item;
    }
    if (self->Data != nullptr)
    {
        GlobalHeap* heap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
        heap->vtable->Free(heap, self->Data);
    }
}
}   // namespace f4m_142327d90

// @f4 0x142327df0
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Ptr<Scaleform::
namespace f4m_142327e00 {
void Scaleform_RefCountImpl_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_RefCountImpl_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_142327e00

// @f4 0x142327e60
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Filter>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Ptr<Sca   sf_array.h:94
namespace f4m_142327e70 {
void Scaleform_RefCountImpl_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_RefCountImpl_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_142327e70

// @f4 0x142327f20
// Scaleform::Render::DisplacementMapFilter::~DisplacementMapFilter
namespace f4m_142327f30 {
struct Object;
class Type1_18;

struct Object
{
	char pad00[0x18];
	Type1_18* p18;
};

class Type1_18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

void Scaleform_RefCountImplCore_dtor(Object*);

void Render_DisplacementMapFilter_dtor(Object* apThis)
{
	Type1_18* v0 = apThis->p18;
	if (v0)
	{
	v0->V2();
	}
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace f4m_142327f30

// @f4 0x142327f50
// Scaleform::Render::FilterSet::~FilterSet   render_filters.cpp:180
namespace f4m_142327f60 {
// Scaleform's reference-counted core: a vtable pointer followed by the count.
// src: RTTI (??_7RefCountImplCore@Scaleform@@6B@ seen on the base destructor).
struct RefCountImplCore {
    void* vtbl;
    int32_t refCount;
};

// Decrements the reference count and destroys at zero.  src: RTTI (the only
// callee that touches [rcx+8] with a locked decrement).
void Scaleform_RefCountImpl_Release(RefCountImplCore* obj);

// Base destructor: reinstalls the RefCountImplCore vtable.  src: RTTI.
void Scaleform_RefCountImplCore_dtor(RefCountImplCore* obj);

// The derived class's vtable, kept as data.  src: RTTI.
extern char DAT_142eeb020;

// The allocator functor used by the array.  src: RTTI (its virtual
// deallocate is slot 12, at offset 0x60 in the vtable).
class IArrayAllocator {
public:
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void Deallocate(void* block) = 0;
};

// The global functor instance.  src: the code that loads it as a virtual call.
extern IArrayAllocator* Scaleform_Memory_pGlobalHeap;

// One graph node: a vtable, the array of owned children and one owned child.
// src: reasoned (layout from the destructor's field accesses).
struct GraphNode {
    void* vtbl;                     // +0x00
    int32_t refCount;               // +0x08
    int32_t pad0c;                  // +0x0c
    RefCountImplCore** children;    // +0x10
    uint64_t childCount;            // +0x18
    void* pad20;                    // +0x20
    void* pad28;                    // +0x28
    RefCountImplCore* extraChild;   // +0x30
};

// Tears the node down: reinstall its vtable, release the extra child, release
// every owned child back to front, free the array, then run the base destructor.
// src: reasoned (destructor-shaped teardown of a Scaleform ref-counted child array)
void ReleaseGraphNodeChildren(GraphNode* self)
{
    self->vtbl = &DAT_142eeb020;

    if (self->extraChild)
        Scaleform_RefCountImpl_Release(self->extraChild);

    uint64_t count = self->childCount;
    RefCountImplCore** children = self->children;
    RefCountImplCore** last = children + (count - 1);
    if (count) {
        do {
            RefCountImplCore* child = *last;
            if (child)
                Scaleform_RefCountImpl_Release(child);
            --last;
        } while (--count);
    }

    if (self->children)
        Scaleform_Memory_pGlobalHeap->Deallocate(self->children);

    Scaleform_RefCountImplCore_dtor((RefCountImplCore*)self);
}
}   // namespace f4m_142327f60

// @f4 0x142327fe0
// Scaleform::Ptr<Scaleform::Render::CacheAsBitmapFilter>::operator=   sf_refcount.h:462
namespace f4m_142327ff0 {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_142327ff0

// @f4 0x142328090
// Scaleform::Ptr<Scaleform::Render::Filter>::`scalar deleting destructor'
namespace f4m_1423280a0 {
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);
extern "C" void op_delete(void* ptr);

struct Cls_142075910 {
    void* unk00;
};

extern "C" Cls_142075910* Scaleform_Ptr_scalar_deleting_destructor(Cls_142075910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        Scaleform_RefCountImpl_Release(self->unk00);
    }
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1423280a0

// @f4 0x1423280d0
// Scaleform::RefCountBase<Scaleform::Render::FilterSet,2>::`scalar deleting destructor'
namespace f4m_1423280e0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423280e0

// @f4 0x142328110
// Scaleform::Render::BevelFilter::`scalar deleting destructor'
namespace f4m_142328120 {
class Heap_142328120
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Free(void* memory);   // 0x60
};

extern Heap_142328120* Scaleform_Memory_pGlobalHeap;

// Stand-in for the destroyed type; its destructor is Scaleform_RefCountImplCore_dtor.
class Object_FUN_14210ead0
{
public:
    ~Object_FUN_14210ead0();

    static void operator delete(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }

    void* Render_BevelFilter_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: destroys the object and frees it through the heap when bit 0 of the flags is set.
void* Object_FUN_14210ead0::Render_BevelFilter_scalar_deleting_destructor(uint32_t flags)
{
    this->Object_FUN_14210ead0::~Object_FUN_14210ead0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142328120

// @f4 0x142328150
// Scaleform::Render::CacheAsBitmapFilter::`scalar deleting destructor'
namespace f4m_142328160 {
struct FUN_142328160_Heap {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Deallocate(void* block);
};

struct FUN_142328160_Object;

void Scaleform_RefCountImplCore_dtor(FUN_142328160_Object* object);

extern FUN_142328160_Heap* Scaleform_Memory_pGlobalHeap;

// Scalar deleting destructor: runs the destructor body and frees the object on request.
FUN_142328160_Object* Render_CacheAsBitmapFilter_scalar_deleting_destructor(FUN_142328160_Object* object, uint32_t flags)
{
    Scaleform_RefCountImplCore_dtor(object);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Deallocate(object);
    }
    return object;
}
}   // namespace f4m_142328160

// @f4 0x142328190
// Scaleform::Render::ColorMatrixFilter::`scalar deleting destructor'
namespace f4m_1423281a0 {
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* DAT_142eeafb8;

struct Cls_1423281a0 {
    void* vtable;
};

extern "C" Cls_1423281a0* Render_ColorMatrixFilter_scalar_deleting_destructor(Cls_1423281a0* self, uint32_t flags)
{
    self->vtable = &DAT_142eeafb8;
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vt = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vt[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace f4m_1423281a0

// @f4 0x1423281e0
// Scaleform::Render::DisplacementMapFilter::`scalar deleting destructor'
namespace f4m_1423281f0 {
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls_1423281f0 {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" Cls_1423281f0* Render_DisplacementMapFilter_scalar_deleting_destructor(Cls_1423281f0* self, uint32_t flags)
{
    void* p = self->ptr18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[2])(p);
    }
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void** vt = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
        reinterpret_cast<void(*)(void*, void*)>(vt[12])(Scaleform_Memory_pGlobalHeap, self);
    }
    return self;
}
}   // namespace f4m_1423281f0

// @f4 0x142328230
// Scaleform::Render::FilterSet::`scalar deleting destructor'
namespace f4m_142328240 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

struct GraphNode;

void ReleaseGraphNodeChildren(GraphNode* node);

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the node's children, then frees it from the global heap when flag bit 0 is set)
void* GraphNode_Destroy_142328240(GraphNode* object, unsigned int flags)
{
    ReleaseGraphNodeChildren(object);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142328240

// @f4 0x142328270
// Scaleform::Render::FilterSet::AddFilter   render_filters.cpp:214
namespace f4m_142328280 {
void Scaleform_RefCountImpl_AddRef(void* object) throw();     // IncRef
void Scaleform_RefCountImpl_Release(void* object) throw();     // DecRef

struct Value_142328280
{
    char pad00[0x10];
    int type;           // 0x10
};

struct ValueArray_142328280
{
    Value_142328280** data;     // 0x00
    uint64_t count;             // 0x08
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(ValueArray_142328280* array, ValueArray_142328280* same, uint64_t newCount);

struct Owner_142328280
{
    char pad00[0x10];
    ValueArray_142328280 values;    // 0x10

    void Render_FilterSet_AddFilter(Value_142328280* value);
};

void Owner_142328280::Render_FilterSet_AddFilter(Value_142328280* value)
{
    if (values.count == 1)
    {
        Value_142328280** slot = values.data;
        if ((*slot)->type == 0xb)
        {
            if (value)
                Scaleform_RefCountImpl_AddRef(value);
            if (*slot)
                Scaleform_RefCountImpl_Release(*slot);
            *slot = value;
            return;
        }
    }
    if (value)
        Scaleform_RefCountImpl_AddRef(value);
    Scaleform_ArrayDataBase_ResizeNoConstruct(&values, &values, values.count + 1);
    Value_142328280** last = values.data + (values.count - 1);
    if (last)
    {
        if (value)
            Scaleform_RefCountImpl_AddRef(value);
        *last = value;
    }
    if (value)
        Scaleform_RefCountImpl_Release(value);
}
}   // namespace f4m_142328280

// @f4 0x142328330
// Scaleform::Render::BevelFilter::CanCacheAcrossTransform   render_filters.cpp:92
namespace f4m_142328340 {
extern "C" bool Render_BevelFilter_CanCacheAcrossTransform(void* arg1, void* arg2, uint8_t arg3, uint8_t arg4)
{
    if (arg3 != 0 || arg4 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_142328340

// @f4 0x142328340
// Scaleform::Render::BlurFilterImpl::CanCacheAcrossTransform   render_filters.cpp:23
namespace f4m_142328350 {
// Returns true when the low byte of the fourth argument is zero.
bool Render_BlurFilterImpl_CanCacheAcrossTransform(int a1, int a2, int a3, unsigned char a4)
{
    return a4 == 0;
}
}   // namespace f4m_142328350

// @f4 0x142328350
// Scaleform::Render::CacheAsBitmapFilter::CanCacheAcrossTransform   render_filters.h:316
namespace f4m_142328360 {
bool Render_CacheAsBitmapFilter_CanCacheAcrossTransform(const void*, const void*, const void*, unsigned char value)
{
    return value == 0;
}
}   // namespace f4m_142328360

// @f4 0x142328360
// Scaleform::Render::ColorMatrixFilter::CanCacheAcrossTransform   render_filters.h:297
namespace f4m_142328370 {
bool Render_ColorMatrixFilter_CanCacheAcrossTransform(const void*, const void*, const void*, unsigned char value)
{
    return value == 0;
}
}   // namespace f4m_142328370

// @f4 0x142328370
// Scaleform::Render::DisplacementMapFilter::CanCacheAcrossTransform   render_filters.h:339
namespace f4m_142328380 {
bool Render_DisplacementMapFilter_CanCacheAcrossTransform(const void*, const void*, const void*, unsigned char value)
{
    return value == 0;
}
}   // namespace f4m_142328380

// @f4 0x142328380
// Scaleform::Render::FilterSet::CanCacheAcrossTransform   render_filters.cpp:331
namespace f4m_142328390 {
class ChildVisitor14232 {
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual bool Visit(bool a, bool b, bool c);
};

struct ChildList14232 {
    void* vtable;
    void* owner;
    ChildVisitor14232** children;
    uint64_t count;
};

// src: reasoned name (asks every child in turn, stopping at the first that refuses)
bool Render_FilterSet_CanCacheAcrossTransform(ChildList14232* list, bool a, bool b, bool c)
{
    for (uint32_t i = 0; i < list->count; ++i) {
        ChildVisitor14232* child = list->children[i];
        if (child && !child->Visit(a, b, c))
            return false;
    }
    return true;
}
}   // namespace f4m_142328390

// @f4 0x142328410
// Scaleform::Render::ShadowFilter::CanCacheAcrossTransform   render_filters.cpp:57
namespace f4m_142328420 {
extern "C" bool Render_ShadowFilter_CanCacheAcrossTransform(void* arg1, void* arg2, uint8_t arg3, uint8_t arg4)
{
    if (arg3 != 0 || arg4 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_142328420

// @f4 0x142328420
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>,2>,Scaleform::ArrayDefaultPolicy> >::Clear   sf_array.h:457
namespace f4m_142328430 {
void Scaleform_ArrayDataBase_ResizeNoConstruct(void*, void*, int);

void Scaleform_ArrayBase_Clear(void* apArg1)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct(apArg1, apArg1, 0);
}
}   // namespace f4m_142328430

// @f4 0x142328430
// Scaleform::Render::BevelFilter::Clone   render_filters.cpp:79
namespace f4m_142328440 {
class ShaderAllocator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void* Allocate(size_t size, uint32_t flags);
};

struct GeometryDesc;

class ShaderManager {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual ShaderAllocator* GetAllocator(GeometryDesc* desc);
};

extern ShaderManager* Scaleform_Memory_pGlobalHeap;
extern float DAT_142c54428;

struct GeometryDesc {
    void Render_BevelFilter_Clone(ShaderAllocator* allocator);

    uint8_t unk00[0x18];
    uint8_t shape[0x24];
    float radius;
    float height;
};

void Render_BevelFilter_ctor(void* object, uint8_t* shape, float height, float radius);

// Creates the geometry object for the description.
void GeometryDesc::Render_BevelFilter_Clone(ShaderAllocator* allocator) {
    if (!allocator) {
        allocator = Scaleform_Memory_pGlobalHeap->GetAllocator(this);
    }
    void* memory = allocator->Allocate(0x48, 0);
    if (memory) {
        Render_BevelFilter_ctor(memory, shape, height, radius * 0.05f);
    }
}
}   // namespace f4m_142328440

// @f4 0x142328560
// Scaleform::Render::CacheAsBitmapFilter::Clone   render_filters.cpp:138
namespace f4m_142328570 {
// src: PC_PDB_2019 0x142328570

extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" char DAT_142d274a0[];   // ??_7RefCountImplCore@Scaleform@@6B@
extern "C" char DAT_142eeafd8[];   // CacheAsBitmapFilter vtable

typedef void* (__fastcall *AllocFn)(void* self, unsigned __int64 size, unsigned flags);
typedef void* (__fastcall *GetHeapFn)(void* self, const void* filter);

struct FilterLayout {
    void* vptr;
    volatile unsigned int RefCount;
    unsigned int gap;
    unsigned int Type;
    bool Frozen;
};

class CacheAsBitmapFilter {
public:
    void* Clone(void* pheap) const;
};

// src: PC_PDB_2019 0x142328570
void* CacheAsBitmapFilter::Clone(void* pheap) const
{
    if (!pheap)
        pheap = ((GetHeapFn)(*(void***)Scaleform_Memory_pGlobalHeap)[15])(Scaleform_Memory_pGlobalHeap, this);
    void* mem = ((AllocFn)(*(void***)pheap)[10])(pheap, sizeof(FilterLayout), 0);
    if (mem) {
        FilterLayout* p = (FilterLayout*)mem;
        p->Type = 0xb;
        p->Frozen = false;
        p->vptr = DAT_142d274a0;
        p->RefCount = 1;
        p->vptr = DAT_142eeafd8;
        return mem;
    }
    return 0;
}
}   // namespace f4m_142328570

// @f4 0x1423285d0
// Scaleform::Render::ColorMatrixFilter::Clone   render_filters.cpp:123
namespace f4m_1423285e0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Filters.cpp, ColorMatrixFilter::Clone
// src: PC_PDB_2019 0x1423285e0
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).

extern "C" void* memcpy(void*, const void*, size_t);
inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}
extern const __declspec(align(16)) float ColorMatrix_Identity_f[20];   // ColorMatrix_Identity
extern "C" char DAT_142d274a0[];

namespace Scaleform { class GlobalHeap; }
extern Scaleform::GlobalHeap* Scaleform_Memory_pGlobalHeap;
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void ph0(); virtual void ph1(); virtual void ph2(); virtual void ph3();
    virtual void ph4(); virtual void ph5(); virtual void ph6(); virtual void ph7();
    virtual void ph8(); virtual void ph9();
    virtual void* Alloc(size_t size, const void* info);
};

class GlobalHeap
{
public:
    virtual void ph0(); virtual void ph1(); virtual void ph2(); virtual void ph3();
    virtual void ph4(); virtual void ph5(); virtual void ph6(); virtual void ph7();
    virtual void ph8(); virtual void ph9(); virtual void ph10(); virtual void ph11();
    virtual void ph12(); virtual void ph13(); virtual void ph14();
    virtual MemoryHeap* GetHeapByAddress(const void* addr);
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore() {}
    volatile int RefCount;
    RefCountImplCore() : RefCount(1) {}
};

namespace Render {

class Filter : public RefCountImplCore
{
public:
    Filter(int type) : Type(type), Frozen(false) {}
    virtual Filter* Clone(MemoryHeap* heap = 0) const = 0;
protected:
    int  Type;
    bool Frozen;
};

class ColorMatrixFilter : public Filter
{
public:
    ColorMatrixFilter() : Filter(8) { memcpy(MatrixData, ColorMatrix_Identity_f, sizeof(MatrixData)); }
    virtual Filter* Clone(MemoryHeap* heap = 0) const;
    float MatrixData[20];
};

Filter* ColorMatrixFilter::Clone(MemoryHeap* heap) const
{
    if (!heap)
        heap = Scaleform_Memory_pGlobalHeap->GetHeapByAddress(this);

    ColorMatrixFilter* newFilter = new (heap->Alloc(sizeof(ColorMatrixFilter), 0)) ColorMatrixFilter();
    if (newFilter)
    {
        memcpy(newFilter->MatrixData, MatrixData, sizeof(MatrixData));
    }
    return newFilter;
}

}}
}   // namespace f4m_1423285e0

// @f4 0x142328980
// Scaleform::Render::ShadowFilter::Clone   render_filters.cpp:45
namespace f4m_142328990 {
// Scaleform::Render::ShadowFilter::Clone  // src: PDB 1.10.155 (Render_Filters.obj)

namespace Scaleform
{
    namespace Render
    {
        // Scaleform::MemoryHeap  // src: PDB 1.10.155
        // Filter clones are allocated through the heap that owns the filter;
        // when no heap is passed, the global heap resolves it for the object.
        struct MemoryHeap
        {
            virtual void reserved00();
            virtual void reserved01();
            virtual void reserved02();
            virtual void reserved03();
            virtual void reserved04();
            virtual void reserved05();
            virtual void reserved06();
            virtual void reserved07();
            virtual void reserved08();
            virtual void reserved09();
            virtual void* Alloc(unsigned int size, unsigned int flags); // src: PDB 1.10.155
            virtual void reserved11();
            virtual void reserved12();
            virtual void reserved13();
            virtual void reserved14();
            virtual MemoryHeap* GetAllocHeap(void* user); // src: PDB 1.10.155
        };

        // Scaleform::Render::ShadowFilter  // src: PDB 1.10.155
        struct ShadowFilter
        {
            unsigned char pad00[0x18];   // Filter base  // src: reasoned
            unsigned char Params[0x24];  // 0x18: filter parameters block  // src: PDB 1.10.155
            float Distance;              // 0x3c  // src: PDB 1.10.155
            float Angle;                 // 0x40  // src: PDB 1.10.155
            unsigned int pad44;          // 0x44  // src: reasoned

            ShadowFilter* Clone(MemoryHeap* heap); // src: PDB 1.10.155
        };

        // ShadowFilter placement constructor: builds the clone from the source
        // filter's parameters, angle and scaled distance.  // src: PDB 1.10.155
        extern ShadowFilter* Render_ShadowFilter_ctor(
            void* mem, void* params, float angle, float scaledDistance);

        extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

        ShadowFilter* ShadowFilter::Clone(MemoryHeap* heap)
        {
            if (heap == nullptr)
                heap = Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
            ShadowFilter* clone = reinterpret_cast<ShadowFilter*>(heap->Alloc(0x48, 0));
            if (clone != nullptr)
                return Render_ShadowFilter_ctor(clone, Params, Angle, Distance * 0.05f);
            return clone;
        }
    }
}
}   // namespace f4m_142328990

// @f4 0x142328a00
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Filter> >::Construct   sf_allocator.h:326
namespace f4m_142328a10 {
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);

extern "C" void Scaleform_ConstructorMov_Construct(void** self, void** src)
{
    if (self == nullptr) {
        return;
    }
    void* ptr = *src;
    if (ptr != nullptr) {
        Scaleform_RefCountImpl_AddRef(ptr);
    }
    *self = *src;
}
}   // namespace f4m_142328a10

// @f4 0x142328a90
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Filter> >::DestructArray   sf_allocator.h:365
namespace f4m_142328aa0 {
// Releases a counted array of referenced objects in reverse order, skipping empty slots.
void Scaleform_RefCountImpl_Release(void* object);

void Scaleform_ConstructorMov_DestructArray(void** items, size_t count)
{
    void** entry = items + count - 1;
    while (count != 0) {
        void* object = *entry;
        if (object)
            Scaleform_RefCountImpl_Release(object);
        --entry;
        --count;
    }
}
}   // namespace f4m_142328aa0

// @f4 0x142328af0
// Scaleform::Render::FilterSet::Freeze   render_filters.cpp:184
namespace f4m_142328b00 {
struct FUN_142328b00_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void** unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

extern "C" void Render_FilterSet_Freeze(FUN_142328b00_Struct* self)
{
    if (self->unk28 == 0) {
        for (uint64_t i = 0; i < self->unk18; ++i) {
            uint8_t* item = reinterpret_cast<uint8_t*>(self->unk10[i]);
            item[0x14] = 1;
        }
        self->unk28 = 1;
    }
}
}   // namespace f4m_142328b00

// @f4 0x142328b30
// Scaleform::Render::FilterSet::GetCacheAsBitmap   render_filters.cpp:267
namespace f4m_142328b40 {
// Owner of a one-byte flag at 0x29; the class is not identified yet.
class Unknown142328b40 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    unsigned char unk28;
    bool unk29;

    bool Render_FilterSet_GetCacheAsBitmap();
};

// Returns the flag stored at 0x29.
bool Unknown142328b40::Render_FilterSet_GetCacheAsBitmap()
{
    return unk29;
}
}   // namespace f4m_142328b40

// @f4 0x142328b40
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Filter>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_142328b50 {
// Owner of an 8-byte pointer at 0x10; the class is not identified yet.
class Unknown142328b50 {
public:
    void* unk00;
    void* unk08;
    void* unk10;

    void* Scaleform_ArrayDataBase_GetCapacity();
};

// Returns the pointer stored at 0x10.
void* Unknown142328b50::Scaleform_ArrayDataBase_GetCapacity()
{
    return unk10;
}
}   // namespace f4m_142328b50

// @f4 0x142328b50
// Scaleform::Render::FilterSet::GetFilter   render_filters.cpp:201
namespace f4m_142328b60 {
struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t* arr;
};

uint64_t Render_FilterSet_GetFilter(Holder* self, size_t idx) {
    return self->arr[idx];
}
}   // namespace f4m_142328b60

// @f4 0x142328b60
// Scaleform::Render::FilterSet::GetFilterCount   render_filters.cpp:195
namespace f4m_142328b70 {
struct Object_142328b70
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t Render_FilterSet_GetFilterCount(const Object_142328b70* object)
{
    return object->value;
}
}   // namespace f4m_142328b70

// @f4 0x142328b70
// Scaleform::Ptr<Scaleform::Render::Filter>::GetPtr   sf_refcount.h:530
namespace f4m_142328b80 {
struct Object_142328b80
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_Ptr_GetPtr(const Object_142328b80* object)
{
    return object->value;
}
}   // namespace f4m_142328b80

// @f4 0x142328b80
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>,2>,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_array.h:451
namespace f4m_142328b90 {
// Scaleform_ArrayBase_GetSize: returns the pointer field at offset 8 of the object.
// The owning class is not declared by the pack, so a stand-in type is used.
struct Struct_142328b90
{
    int unk00;
    void * ptr08;
};

void * Scaleform_ArrayBase_GetSize(Struct_142328b90 * a)
{
    return a->ptr08;
}
}   // namespace f4m_142328b90

// @f4 0x142328c60
// Scaleform::Render::FilterSet::InsertFilterAt   render_filters.cpp:224
namespace f4m_142328c70 {
struct Object_142328c70
{
    char pad00[0x10];
    int type;               // 0x10
};

void Scaleform_RefCountImpl_AddRef(void* obj) throw();      // add ref
void Scaleform_RefCountImpl_Release(void* obj) throw();      // release

struct Ref_142328c70
{
    Object_142328c70* ptr;
};

struct Slot_142328c70
{
    Object_142328c70* ptr;
};

void Scaleform_ArrayBase_InsertAt(void* list, uint64_t key, Ref_142328c70* ref) throw();

struct Holder_142328c70
{
    char pad00[0x10];
    Slot_142328c70* slots;      // 0x10
    uint64_t count;             // 0x18

    void Render_FilterSet_InsertFilterAt(uint64_t key, Object_142328c70* value);
};

void Holder_142328c70::Render_FilterSet_InsertFilterAt(uint64_t key, Object_142328c70* value)
{
    if (count == 1)
    {
        Slot_142328c70* slot = slots;
        if (slot->ptr->type == 0xb)
        {
            if (value)
                Scaleform_RefCountImpl_AddRef(value);
            if (slot->ptr)
                Scaleform_RefCountImpl_Release(slot->ptr);
            slot->ptr = value;
            return;
        }
    }
    if (value)
        Scaleform_RefCountImpl_AddRef(value);
    Ref_142328c70 ref = { value };
    Scaleform_ArrayBase_InsertAt(&slots, key, &ref);
    if (value)
        Scaleform_RefCountImpl_Release(value);
}
}   // namespace f4m_142328c70

// @f4 0x142328d00
// Scaleform::Render::BevelFilter::IsContributing   render_filters.cpp:86
namespace f4m_142328d10 {
// Stand-in for the object whose state is inspected. Fields are named at their byte offsets.
struct RefState {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t count1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint8_t unk34;
    uint8_t unk35;
    uint8_t unk36;
    uint8_t flag37;
    uint8_t unk38;
    uint8_t unk39;
    uint8_t unk3a;
    uint8_t flag3b;
};

bool Render_BevelFilter_IsContributing(RefState* state)
{
    return (state->flag37 > 0 || state->flag3b > 0) && state->count1c > 0;
}
}   // namespace f4m_142328d10

// @f4 0x142328d20
// Scaleform::Render::BlurFilter::IsContributing   render_filters.cpp:38
namespace f4m_142328d30 {
struct Object;

struct Object
{
	char pad00[0x1c];
	unsigned int u1c;
	float f20;
	float f24;
};



unsigned char Render_BlurFilter_IsContributing(Object* apThis)
{
	float v0 = apThis->f24;
	if (apThis->f20 > 20.0f || v0 > 20.0f)
	{
	if (apThis->u1c > 0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_142328d30

// @f4 0x142328d50
// Scaleform::Render::CacheAsBitmapFilter::IsContributing   render_filters.h:315
namespace f4m_142328d60 {
// Always true (a trivial override).
bool Render_CacheAsBitmapFilter_IsContributing()
{
    return true;
}
}   // namespace f4m_142328d60

// @f4 0x142328d60
// Scaleform::Render::ColorMatrixFilter::IsContributing   render_filters.cpp:118
namespace f4m_142328d70 {
uint64_t memcmp(uint64_t, uint64_t, uint32_t, uint64_t);

extern unsigned char ColorMatrix_Identity_f[];

bool Render_ColorMatrixFilter_IsContributing(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = memcmp((arg1 + 0x18), reinterpret_cast<uintptr_t>(ColorMatrix_Identity_f), 0x50, arg4);
    return static_cast<uint32_t>(value1) != 0;
}
}   // namespace f4m_142328d70

// @f4 0x142328d90
// Scaleform::Render::DisplacementMapFilter::IsContributing   render_filters.h:338
namespace f4m_142328da0 {
// Always true (a trivial override).
bool Render_DisplacementMapFilter_IsContributing()
{
    return true;
}
}   // namespace f4m_142328da0

// @f4 0x142328da0
// Scaleform::Render::FilterSet::IsContributing   render_filters.cpp:313
namespace f4m_142328db0 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual bool unknown010();
};

struct Container
{
    uint8_t unknown000[0x10];
    Element** elements;
    uint64_t count;
    uint8_t unknown020[9];
    uint8_t flag029;
};

bool Render_FilterSet_IsContributing(Container* object)
{
    if (object->flag029)
        return true;

    for (uint32_t i = 0; i < object->count; ++i)
    {
        Element* element = object->elements[i];
        if (element && element->unknown010())
            return true;
    }
    return false;
}
}   // namespace f4m_142328db0

// @f4 0x142328e10
// Scaleform::Render::GlowFilter::IsContributing   render_filters.cpp:72
namespace f4m_142328e20 {
struct Object;

struct Object
{
	char pad00[0x1c];
	unsigned int u1c;
	char pad20[0x17];
	unsigned char u37;
};



unsigned char Render_GlowFilter_IsContributing(Object* apThis)
{
	if (apThis->u37 > 0)
	{
	if (apThis->u1c > 0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_142328e20

// @f4 0x142328e30
// Scaleform::Render::ShadowFilter::IsContributing   render_filters.cpp:52
namespace f4m_142328e40 {
// Reasoned: whether both the byte at 0x37 and the count at 0x1c are nonzero.
struct FUN_142328e40_Object
{
    bool Render_ShadowFilter_IsContributing() const;

    uint8_t  unk00[0x1c];
    uint32_t count;  // 0x1c
    uint8_t  unk20[0x17];
    uint8_t  level;  // 0x37
};

bool FUN_142328e40_Object::Render_ShadowFilter_IsContributing() const
{
    if (level > 0 && count > 0)
        return true;
    return false;
}
}   // namespace f4m_142328e40

// @f4 0x142328e50
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Filter> >::IsMovable   sf_allocator.h:381
namespace f4m_142328e60 {
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable()
{
    return true;
}
}   // namespace f4m_142328e60

// @f4 0x142328e60
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>,2>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_142328e70 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* target, uint64_t count);
void Scaleform_RefCountImpl_AddRef(void* source);

void Scaleform_ArrayBase_PushBack(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            Scaleform_RefCountImpl_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_142328e70

// @f4 0x142328ec0
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_142328ed0 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* target, uint64_t count);
void Scaleform_RefCountImpl_AddRef(void* source);

void Scaleform_ArrayData_PushBack(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            Scaleform_RefCountImpl_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_142328ed0

// @f4 0x142328f20
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>,2>,Scaleform::ArrayDefaultPolicy> >::RemoveAt   sf_array.h:578
namespace f4m_142328f30 {
// The block move from the C runtime; declared here so it binds to this image.
extern "C" void* memmove(void* dst, const void* src, size_t count);

// A heap array of reference counted objects.  src: reasoned name
struct PtrList {
    void** data;     // 0x00
    size_t count;    // 0x08
};

extern "C" void Scaleform_RefCountImpl_Release(void* object);
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct(PtrList* list, PtrList* source, size_t index);

// Removes the element at index: releases it, shifts the rest down and drops the count.
// src: reasoned name
void RemovePointerAt(PtrList* self, size_t index)
{
    if (self->count == 1)
        return Scaleform_ArrayDataBase_ResizeNoConstruct(self, self, 0);
    void* item = self->data[index];
    if (item)
        Scaleform_RefCountImpl_Release(item);
    memmove(&self->data[index], &self->data[index + 1],
            (self->count - index - 1) * sizeof(void*));
    --self->count;
}
}   // namespace f4m_142328f30

// @f4 0x142329240
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Filter>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142329250 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { class Filter; }
	template <class C>
	class Ptr {
	public:
		C* pObject;
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x142329250
	template <>
	void ArrayDataBase<Ptr<Render::Filter>, AllocatorGH<Ptr<Render::Filter>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<Ptr<Render::Filter>, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Ptr<Render::Filter>*)AllocatorGH<Ptr<Render::Filter>, 2>::Realloc(Data, sizeof(Ptr<Render::Filter>) * newCapacity);
			else
				Data = (Ptr<Render::Filter>*)AllocatorGH<Ptr<Render::Filter>, 2>::Alloc(pheapAddr, sizeof(Ptr<Render::Filter>) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_142329250

// @f4 0x1423292e0
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_1423292f0 {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1423292f0

// @f4 0x142329340
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Filter>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_142329350 {
extern void Scaleform_RefCountImpl_Release(void* ptr);

struct PointerArray;
extern void Scaleform_ArrayDataBase_Reserve(PointerArray* arr, void* allocator, size_t newCapacity);

struct PointerItem {
    void* ptr;

    ~PointerItem() {
        if (ptr) {
            Scaleform_RefCountImpl_Release(ptr);
        }
    }
};

struct PointerArray {
    PointerItem* data;
    size_t size;
    size_t capacity;
};

static void DestructArray(PointerItem* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p) {
        p->~PointerItem();
    }
}

void Scaleform_ArrayDataBase_ResizeNoConstruct(PointerArray* arr, void* allocator, size_t newSize) {
    size_t oldSize = arr->size;
    if (newSize < oldSize) {
        DestructArray(arr->data + newSize, oldSize - newSize);
        if (newSize < (arr->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve(arr, allocator, newSize);
        }
    } else if (newSize > arr->capacity) {
        Scaleform_ArrayDataBase_Reserve(arr, allocator, newSize + (newSize >> 2));
    }
    arr->size = newSize;
}
}   // namespace f4m_142329350

// @f4 0x1423293f0
// Scaleform::Render::FilterSet::SetCacheAsBitmap   render_filters.cpp:272
namespace f4m_142329400 {
extern "C" {
void Scaleform_RefCountImpl_Release(void* oldObject);
void Render_FilterSet_AddFilter(void* self, void* object);
void Scaleform_ArrayBase_RemoveAt(void* self, void* arg);
}

extern char DAT_142d274a0;
extern char DAT_142eeafd8;
extern void* Scaleform_Memory_pGlobalHeap;

struct AllocatorBase {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void slot5() {}
    virtual void slot6() {}
    virtual void slot7() {}
    virtual void slot8() {}
    virtual void slot9() {}
    virtual void* Allocate(unsigned int size, unsigned int flags) { return 0; }
};

struct BaseVptr {
    void* volatile ptr;
};

union ObjectVptr {
    void* vptr;
    BaseVptr base;
};

struct RefCountedObject {
    ObjectVptr header;
    int refCount;
    int unused0C;
    int typeId;
    char flag;
};

struct Wrapper {
    RefCountedObject* obj;
};

struct Holder {
    Wrapper* wrapper;
};

struct Handler {
    void* unused00;
    void* unused08;
    Holder holder;
    int state;
    int unused1C;
    int unused20;
    int unused24;
    char unused28;
    bool enabled;
    char unused2A, unused2B, unused2C, unused2D, unused2E, unused2F;
    RefCountedObject* object;
};

void Render_FilterSet_SetCacheAsBitmap(Handler* self, bool enable) {
    self->enabled = enable;
    if (enable) {
        if (self->state != 0)
            return;
        if (!self->object) {
            AllocatorBase* allocator = (AllocatorBase*)Scaleform_Memory_pGlobalHeap;
            void* memory = allocator->Allocate(0x18, 0);
            RefCountedObject* object;
            if (memory) {
                object = (RefCountedObject*)memory;
                object->header.base.ptr = &DAT_142d274a0;
                object->typeId = 11;
                object->flag = 0;
                object->refCount = 1;
                object->header.vptr = &DAT_142eeafd8;
            } else {
                object = 0;
            }
            if (self->object)
                Scaleform_RefCountImpl_Release(self->object);
            self->object = object;
        }
        return Render_FilterSet_AddFilter(self, self->object);
    }
    if (self->state != 1)
        return;
    Wrapper* wrapper = self->holder.wrapper;
    if (wrapper->obj->typeId != 11)
        return;
    return Scaleform_ArrayBase_RemoveAt(&self->holder, 0);
}
}   // namespace f4m_142329400

// @f4 0x1423294c0
// Scaleform::Render::FilterSet::SetFilter   render_filters.cpp:207
namespace f4m_1423294d0 {
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);

extern "C" void Render_FilterSet_SetFilter(void* self, uint64_t index, void* value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** table = *reinterpret_cast<void***>(p + 0x10);
    void** slot = &table[index];
    if (value != nullptr) {
        Scaleform_RefCountImpl_AddRef(value);
    }
    void* old = *slot;
    if (old != nullptr) {
        Scaleform_RefCountImpl_Release(old);
    }
    *slot = value;
}
}   // namespace f4m_1423294d0
