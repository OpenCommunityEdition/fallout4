#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <math.h>
#include <stddef.h>
#include <new>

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
