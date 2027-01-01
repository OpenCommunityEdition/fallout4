#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "Setting.h"
#include <float.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14000b280
// BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius   bgsaiworldlocationrefradius.cpp:46
namespace f4m_14000b280 {
// src: RTTI (??_7BGSAIWorldLocationRefRadius@@6B@) and PDB 1.10.155
struct BGSAIWorldLocationRefRadius {
    virtual ~BGSAIWorldLocationRefRadius() {}

    uint64_t locationRef;
    uint64_t radius;
    bool enabled;

    BGSAIWorldLocationRefRadius();
};

BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius()
{
    memset(&locationRef, 0, sizeof(uint64_t));
    radius = 0;
    enabled = true;
}
}   // namespace f4m_14000b280

// @f4 0x14000b560
// BGSAIWorldLocationRefRadius::Clone   bgsaiworldlocationrefradius.cpp:197
namespace f4m_14000b560 {
// addr: 0x14000b560
// src: RTTI, PC_PDB_2019 0x14000b560

extern __declspec(thread) int etMemContextS;

struct BSHandleRefObject_14000b560
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_14000b560
{
    char pad00[0x20];
    BSHandleRefObject_14000b560 handleRefObject;

    void DecRefCount() throw()
    {
        BSHandleRefObject_14000b560* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
};

struct IAIWorldLocation_14000b560
{
    void* vftable;
};

struct BGSAIWorldLocationRefRadius_14000b560;

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, TESObjectREFR_14000b560** out) throw();
BGSAIWorldLocationRefRadius_14000b560* BGSAIWorldLocationRefRadius_Allocate(TESObjectREFR_14000b560** spref, float radius, float height) throw();

struct MemContextScope_14000b560
{
    int saved;
    MemContextScope_14000b560(int ctx) throw() : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemContextScope_14000b560() throw() { etMemContextS = saved; }
};

struct BGSAIWorldLocationRefRadius_14000b560 : IAIWorldLocation_14000b560
{
    uint32_t hRef;
    float fRadius;
    float fHeight;
    float fAngleTolerance;
    bool bPreferSoftPathing;

    IAIWorldLocation_14000b560* BGSAIWorldLocationRefRadius_Clone() const;
};


struct NiPointer_14000b560
{
    TESObjectREFR_14000b560* m_pObject;
    NiPointer_14000b560() throw() : m_pObject(0) {}
    ~NiPointer_14000b560() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    operator TESObjectREFR_14000b560*() const throw() { return m_pObject; }
};
IAIWorldLocation_14000b560* BGSAIWorldLocationRefRadius_14000b560::BGSAIWorldLocationRefRadius_Clone() const
{
    MemContextScope_14000b560 scope(0x70);
    TESObjectREFR_14000b560* spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&hRef, &spref);
    IAIWorldLocation_14000b560* result = 0;
    {
        NiPointer_14000b560 ref;
        ref.m_pObject = spref;
        if (ref)
            result = BGSAIWorldLocationRefRadius_Allocate(&spref, fRadius, fHeight);
    }
    return result;
}
}   // namespace f4m_14000b560

// @f4 0x14000b620
// BGSAIWorldLocationRefRadius::GetRefDistanceSqFrom   bgsaiworldlocationrefradius.cpp:214
namespace f4m_14000b620 {
struct ReferenceHandle
{
    virtual ~ReferenceHandle();
    virtual void DeleteThis();

    long references;

    void Release()
    {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Point3
{
    float x;
    float y;
    float z;

    float DistanceSquared(const Point3& other) const
    {
        const float dz = z - other.z;
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float zSquared = dz * dz;
        const float xSquared = dx * dx;
        const float ySquared = dy * dy;
        return ySquared + xSquared + zSquared;
    }
};

struct ObjectReference
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formRuntimeData;
    ReferenceHandle handle;
    const void* inactiveGraphEventVtable;
    const void* animationEventVtable;
    const void* inventoryEventVtable;
    const void* animationGraphManagerVtable;
    const void* keywordFormVtable;
    const void* actorValueOwnerVtable;
    const void* actorValueEventSourceVtable;
    uint64_t referenceStorage68;
    uint64_t referenceStorage70;
    uint64_t referenceStorage78;
    uint64_t referenceStorage80;
    uint64_t referenceStorage88;
    uint64_t referenceStorage90;
    uint64_t referenceStorage98;
    uint64_t referenceStorageA0;
    uint64_t referenceStorageA8;
    uint64_t referenceStorageB0;
    uint64_t referenceStorageB8;
    uint32_t referenceStorageC0;
    Point3 rotation;
    Point3 position;
};

struct ReferencePtr
{
    ObjectReference* reference;
};

struct BGSAIWorldLocationRefRadius
{
    virtual ~BGSAIWorldLocationRefRadius();
    virtual void Initialize();
    virtual void Clear();
    virtual bool Contains(const ObjectReference* reference);

    uint32_t centerHandle;

    float BGSAIWorldLocationRefRadius_GetRefDistanceSqFrom(const ObjectReference* candidate);
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, ReferencePtr* result);

float BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius_GetRefDistanceSqFrom(const ObjectReference* candidate)
{
    float distance = FLT_MAX;
    ReferencePtr center = {nullptr};
    BSPointerHandleManagerInterface_GetSmartPointer(&centerHandle, &center);
    ObjectReference* reference = center.reference;
    if (reference)
    {
        if (Contains(candidate))
            distance = reference->position.DistanceSquared(candidate->position);
        reference->handle.Release();
    }
    return distance;
}
}   // namespace f4m_14000b620

// @f4 0x14000b7e0
// BGSAIWorldLocationRefRadius::GetOrientation   bgsaiworldlocationrefradius.cpp:249
namespace f4m_14000b7e0 {
// BGSAIWorldLocationRefRadius, virtual function slot 6 (RTTI). Resolves the
// world-location reference to a radius value; returns 0.0f when unresolved.

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(void* handle, void** result);

// Ref-counted header at +0x20 of the resolved reference: vtable at +0x00,
// 32-bit reference count at +0x08; releasing the last count calls slot 1.
struct RefCountedPart {
    virtual void slot0() {}
    virtual void releaseHook() {}
    long refCount;   // +0x08
};

// The resolved world-location reference object.
struct ResolvedRef {
    int unk00;   // +0x00
    int unk04;   // +0x04
    int unk08;   // +0x08
    int unk0c;   // +0x0c
    int unk10;   // +0x10
    int unk14;   // +0x14
    int unk18;   // +0x18
    int unk1c;   // +0x1c
    RefCountedPart counter;   // +0x20 (vtable +0x20, refCount +0x28)
    int unk30;   // +0x30
    int unk34;   // +0x34
    int unk38;   // +0x38
    int unk3c;   // +0x3c
    int unk40;   // +0x40
    int unk44;   // +0x44
    int unk48;   // +0x48
    int unk4c;   // +0x4c
    int unk50;   // +0x50
    int unk54;   // +0x54
    int unk58;   // +0x58
    int unk5c;   // +0x5c
    int unk60;   // +0x60
    int unk64;   // +0x64
    int unk68;   // +0x68
    int unk6c;   // +0x6c
    int unk70;   // +0x70
    int unk74;   // +0x74
    int unk78;   // +0x78
    int unk7c;   // +0x7c
    int unk80;   // +0x80
    int unk84;   // +0x84
    int unk88;   // +0x88
    int unk8c;   // +0x8c
    int unk90;   // +0x90
    int unk94;   // +0x94
    int unk98;   // +0x98
    int unk9c;   // +0x9c
    int unka0;   // +0xa0
    int unka4;   // +0xa4
    int unka8;   // +0xa8
    int unkac;   // +0xac
    int unkb0;   // +0xb0
    int unkb4;   // +0xb4
    int unkb8;   // +0xb8
    int unkbc;   // +0xbc
    int unkc0;   // +0xc0
    int unkc4;   // +0xc4
    float radius;   // +0xc8
};

struct BGSAIWorldLocationRefRadius {
    int unk00;   // +0x00 (vtable pointer)
    int unk04;   // +0x04
    unsigned int handle;   // +0x08
};

extern "C" float BGSAIWorldLocationRefRadius_GetOrientation(BGSAIWorldLocationRefRadius* self) {
    ResolvedRef* ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&self->handle, (void**)&ref);
    if (ref) {
        RefCountedPart* counter = &ref->counter;
        float radius = ref->radius;
        long oldCount = _InterlockedExchangeAdd(&counter->refCount, -1);
        if (((oldCount - 1) & 0x3ff) == 0) {
            counter->releaseHook();
        }
        return radius;
    }
    return 0.0f;
}
}   // namespace f4m_14000b7e0

// @f4 0x14000b8c0
// BGSAIWorldLocationRefRadius::GetParentCell   bgsaiworldlocationrefradius.cpp:263
namespace f4m_14000b8c0 {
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

extern "C" void* BGSAIWorldLocationRefRadius_GetParentCell(Cls_140008f10* self)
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
}   // namespace f4m_14000b8c0

// @f4 0x14000bae0
// BGSAIWorldLocationRefRadius::GetWorldLocation   bgsaiworldlocationrefradius.cpp:336
namespace f4m_14000bae0 {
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
    bool BGSAIWorldLocationRefRadius_GetWorldLocation(Result& out);
};

bool Target::BGSAIWorldLocationRefRadius_GetWorldLocation(Result& out)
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
}   // namespace f4m_14000bae0

// @f4 0x14000bc40
// BGSAIWorldLocationRefRadius::IsAirborne   bgsaiworldlocationrefradius.cpp:356
namespace f4m_14000bc40 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);

struct Cls_14000bc40 {
    uint8_t unk00[8];
    uint8_t unk08[0x18];
};

struct RefCounted_14000bc40 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool BGSAIWorldLocationRefRadius_IsAirborne(Cls_14000bc40* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(self->unk08, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        bool r = reinterpret_cast<bool(*)(void*)>(vtbl[0x5a])(ptr);
        RefCounted_14000bc40* rc = reinterpret_cast<RefCounted_14000bc40*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
        return r;
    }
    return false;
}
}   // namespace f4m_14000bc40
