#include "f4_common.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1400089f0
// BGSAIWorldLocationPrimitive::BGSAIWorldLocationPrimitive   bgsaiworldlocationprimitive.cpp:48
namespace f4m_1400089f0 {
extern "C" float NiPoint3_INFINITY_POINT3;  // src: global data, FLT_MAX
extern "C" float DAT_1438487e4;  // src: global data, FLT_MAX
extern "C" float DAT_1438487e8;  // src: global data, FLT_MAX
extern "C" __m128 NiTransform_IDENTITY;  // src: zero-filled global data
extern "C" __m128 DAT_145c08dc0;  // src: zero-filled global data
extern "C" __m128 DAT_145c08dd0;  // src: zero-filled global data
extern "C" __m128 DAT_145c08de0;  // src: zero-filled global data

class BGSAIWorldLocationPrimitive  // src: RTTI ??_7BGSAIWorldLocationPrimitive@@6B@
{
public:
    BGSAIWorldLocationPrimitive();
    virtual ~BGSAIWorldLocationPrimitive() {}

    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    float radiusInner;
    float radiusOuter;
    float radiusFallback;
    uint8_t pad24[0x0c];
    __m128 m30;
    __m128 m40;
    __m128 m50;
    union
    {
        __m128 m60;
        struct
        {
            uint8_t pad60[0x0c];
            float unit;
        } split;
    } u60;
    uint8_t flag70;
};

BGSAIWorldLocationPrimitive::BGSAIWorldLocationPrimitive()
{
    unk08 = 0;
    unk10 = 0;
    radiusInner = NiPoint3_INFINITY_POINT3;
    radiusOuter = DAT_1438487e4;
    radiusFallback = DAT_1438487e8;
    _mm_store_ps((float*)&m30, NiTransform_IDENTITY);
    _mm_store_ps((float*)&m40, DAT_145c08dc0);
    _mm_store_ps((float*)&m50, DAT_145c08dd0);
    u60.split.unit = 1.0f;
    _mm_store_ps((float*)&u60.m60, DAT_145c08de0);
    flag70 = 0;
}

// BGSAIWorldLocationPrimitive_ctor: construct a world-location primitive.
BGSAIWorldLocationPrimitive* BGSAIWorldLocationPrimitive_ctor(BGSAIWorldLocationPrimitive* self)
{
    self->BGSAIWorldLocationPrimitive::BGSAIWorldLocationPrimitive();
    return self;
}
}   // namespace f4m_1400089f0

// @f4 0x140008a70
// BGSAIWorldLocationPrimitive::BGSAIWorldLocationPrimitive   bgsaiworldlocationprimitive.cpp:58
namespace f4m_140008a70 {
struct BGSAIWorldLocationPrimitive;

extern "C" {
    extern const uintptr_t DAT_142c49078[];
    extern const float NiPoint3_INFINITY_POINT3;
    extern const float DAT_1438487e4;
    extern const float DAT_1438487e8;
    extern const __m128 NiTransform_IDENTITY;
    extern const __m128 DAT_145c08dc0;
    extern const __m128 DAT_145c08dd0;
    extern const __m128 DAT_145c08de0;

    void TESObjectREFR_GetHandle(void* source, void* destination);
    void BGSAIWorldLocationPrimitive_Setup(BGSAIWorldLocationPrimitive* self);
}

struct BGSAIWorldLocationPrimitive {
    const uintptr_t* vtable;
    void* reference;
    void* primitive;
    float x;
    float y;
    float z;
    __m128 transform[4];
    uint8_t flags;
};

// src: BGSAIWorldLocationPrimitive vtable
BGSAIWorldLocationPrimitive* ConstructBGSAIWorldLocationPrimitive(
    BGSAIWorldLocationPrimitive* self, void* const* source)
{
    self->vtable = DAT_142c49078;
    TESObjectREFR_GetHandle(*source, &self->reference);
    self->primitive = 0;
    self->x = NiPoint3_INFINITY_POINT3;
    self->y = DAT_1438487e4;
    self->z = DAT_1438487e8;
    self->transform[0] = NiTransform_IDENTITY;
    self->transform[1] = DAT_145c08dc0;
    self->transform[2] = DAT_145c08dd0;
    self->transform[3].m128_f32[3] = 1.0f;
    self->transform[3] = DAT_145c08de0;
    self->flags = 0;
    BGSAIWorldLocationPrimitive_Setup(self);
    return self;
}
}   // namespace f4m_140008a70

// @f4 0x140008e70
// BGSAIWorldLocationPrimitive::GetOrientation   bgsaiworldlocationprimitive.cpp:210
namespace f4m_140008e70 {
extern "C" {
    void BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
}

struct Ref {
    virtual void f0() {}
    virtual void f1() {}
    long refs;    // 0x08
};

struct PObj {
    char pad[0x20];
    Ref ref;                 // 0x20
    char pad2[0xc8 - 0x30];
    float value;             // 0xc8
};

float BGSAIWorldLocationPrimitive_GetOrientation(void* self)
{
    PObj* p = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer((char*)self + 8, &p);
    float v = 0.0f;
    if (p) {
        Ref* r = &p->ref;
        v = p->value;
        long old = _InterlockedExchangeAdd(&r->refs, -1);
        if (((old - 1) & 0x3ff) == 0)
            r->f1();
    }
    return v;
}
}   // namespace f4m_140008e70

// @f4 0x140008f10
// BGSAIWorldLocationPrimitive::GetParentCell   bgsaiworldlocationprimitive.cpp:228
namespace f4m_140008f10 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);

struct Cls_140008f10 {
    uint8_t unk00[8];
    uint8_t unk08[0xb0];
    void* unk_b8;
};

struct RefCounted_140008f10 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void* BGSAIWorldLocationPrimitive_GetParentCell(Cls_140008f10* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(self->unk08, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0xb8);
        RefCounted_140008f10* rc = reinterpret_cast<RefCounted_140008f10*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return rbx;
    }
    return nullptr;
}
}   // namespace f4m_140008f10

// @f4 0x140009230
// BGSAIWorldLocationPrimitive::GetAsRef   bgsaiworldlocationprimitive.cpp:304
namespace f4m_140009230 {
// BGSAIWorldLocationPrimitive_GetAsRef: returns the 32-bit handle at +0x08 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140009230 {
    Handle_140009230(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140009230 {
    uint64_t unk00;  // 00
    uint32_t handle;  // 08

    Handle_140009230 BGSAIWorldLocationPrimitive_GetAsRef();
};

Handle_140009230 Object_140009230::BGSAIWorldLocationPrimitive_GetAsRef()
{
    return Handle_140009230(handle);
}
}   // namespace f4m_140009230

// @f4 0x140009260
// BGSAIWorldLocationPrimitive::GetWorldLocation   bgsaiworldlocationprimitive.cpp:326
namespace f4m_140009260 {
extern float NiPoint3_INFINITY_POINT3;
extern float DAT_1438487e4;
extern float DAT_1438487e8;

struct Counter {
    virtual void Func0() throw();
    virtual void Func1() throw();
    long count;
};

struct Obj {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    Counter counter;
};

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Result {
    Vec3 v;
    uint8_t padc[0x4];
    void* q;
};

struct Ptr {
    Obj* ptr;
    Ptr(Obj* p) throw() : ptr(p) {}
    ~Ptr() throw() {
        if (ptr) {
            Counter* c = &ptr->counter;
            if ((_InterlockedDecrement(&c->count) & 0x3ff) == 0) {
                c->Func1();
            }
        }
    }
};

void BSPointerHandleManagerInterface_GetSmartPointer(void* self, Obj** out) throw();
Result* TESObjectREFR_GetWorldLocation(Obj* obj, Result* tmp) throw();

class Target {
public:
    bool BGSAIWorldLocationPrimitive_GetWorldLocation(Result& out);
};

bool Target::BGSAIWorldLocationPrimitive_GetWorldLocation(Result& out)
{
    Obj* raw = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer((uint8_t*)this + 8, &raw);
    Ptr h(raw);
    Result tmp;
    Result tmp2;
    Result* src;
    if (h.ptr) {
        src = TESObjectREFR_GetWorldLocation(h.ptr, &tmp2);
    } else {
        tmp.v.x = NiPoint3_INFINITY_POINT3;
        tmp.v.y = DAT_1438487e4;
        tmp.v.z = DAT_1438487e8;
        tmp.q = nullptr;
        src = &tmp;
    }
    out.v = src->v;
    out.q = src->q;
    return h.ptr != nullptr;
}
}   // namespace f4m_140009260

// @f4 0x140009330
// BGSAIWorldLocationPrimitive::IsValid   bgsaiworldlocationprimitive.cpp:334
namespace f4m_140009330 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    bool SameAge(const BSUntypedPointerHandle& other) const
    {
        return ((value ^ other.value) & (((1u << AgeBits) - 1) << IndexBits)) == 0;
    }
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;
template <class T, class Handle = UntypedHandle> class BSPointerHandle : public Handle {};

struct HandleEntry {
    enum { kInUse = 1u << 26 };
    UntypedHandle handle;
    BSHandleRefObject* object;
};

extern "C" HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool IsValid(const BSPointerHandle<T>& handle)
    {
        const uint32_t index = handle.Index();
        const HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        bool valid = false;
        if ((entry.handle.value & HandleEntry::kInUse) && entry.handle.SameAge(handle))
            valid = entry.object->HandleIndex() == index;
        return valid;
    }
};

class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class NiPoint3;
class BGSWorldLocation;

// Interface prefix through IsValid. The unnamed accessors are identified by
// their implementations in the two reference-backed location classes.
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsRefInSameCellOrWorld(TESObjectREFR* ref) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* ref) const;
    virtual bool IsRefAt(TESObjectREFR* ref) const;
    virtual float GetHeading() const;
    virtual const NiPoint3& GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float GetRadius() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual bool UsesMinimumRadius() const;
    virtual float GetAngleTolerance() const;
    virtual bool GetWorldLocation(BGSWorldLocation& location) const;
    virtual bool IsRadiusLocation() const;
    virtual BSPointerHandle<TESObjectREFR> GetRefHandle() const;
    virtual bool IsValid() const;
};

class BGSAIWorldLocation : public IAIWorldLocation {};
template <class T, class Base> class BGSTypedItem : public Base {};

class BGSPrimitive;

class BGSAIWorldLocationPrimitive : public BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation> {
public:
    virtual bool IsValid() const;
private:
    BSPointerHandle<TESObjectREFR> refHandle;
    BGSPrimitive* primitive;
};

// src: PC_PDB_2019 0x140009330
bool BGSAIWorldLocationPrimitive::IsValid() const
{
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(refHandle) &&
        (GetWorldSpace() || GetCell()) && primitive;
}
}   // namespace f4m_140009330

// @f4 0x14000a2f0
// BGSAIWorldLocationPrimitive::~BGSAIWorldLocationPrimitive
namespace f4m_14000a2f0 {
extern "C" void BGSAIWorldLocation_dtor(void* self);

// src: PC_PDB_2019 0x14000a2f0
void BGSAIWorldLocationPrimitive_dtor(void* self)
{
    BGSAIWorldLocation_dtor(self);
}
}   // namespace f4m_14000a2f0

// @f4 0x14000a6a0
// BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>::`scalar deleting destructor'
namespace f4m_14000a6a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14000a6a0

// @f4 0x14000a700
// BGSAIWorldLocationPrimitive::`scalar deleting destructor'
namespace f4m_14000a700 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAIWorldLocationPrimitive_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14000a700

// @f4 0x14000b1b0
// DirectX::XMLoadFloat4A   directxmathconvert.inl:728
namespace f4m_14000b1b0 {
// Returns the 128-bit vector stored at the argument.
__m128 DirectX_XMLoadFloat4A(__m128* p)
{
    return *p;
}
}   // namespace f4m_14000b1b0

// @f4 0x14000b1c0
// DirectX::XMStoreFloat4A   directxmathconvert.inl:1611
namespace f4m_14000b1c0 {
void DirectX_XMStoreFloat4A(__m128* destination, const __m128* source)
{
    *destination = *source;
}
}   // namespace f4m_14000b1c0

// @f4 0x14299ff30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_14299ff40 {
void destroy_MaxKeyValue_4();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_4()
{
    return atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_14299ff40

// @f4 0x142b51700
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b51710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b51710
