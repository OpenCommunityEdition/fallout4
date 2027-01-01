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

// @f4 0x140008ee0
// BGSAIWorldLocationPrimitive::GetLocationCoord   bgsaiworldlocationprimitive.cpp:217
namespace f4m_140008ee0 {
extern "C" {
    void BGSAIWorldLocationPrimitive_Resolve(void*);
}

struct Self {
    char pad0[0x18];
    float value;      // 0x18
    char pad1[0x70 - 0x1c];
    uint8_t flag;     // 0x70
};

float* BGSAIWorldLocationPrimitive_GetLocationCoord(Self* self)
{
    if (self->flag == 0)
        BGSAIWorldLocationPrimitive_Resolve(self);
    return &self->value;
}
}   // namespace f4m_140008ee0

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

// @f4 0x140009240
// BGSAIWorldLocationPrimitive::GetPathingOrientAtEndTolerance   bgsaiworldlocationprimitive.cpp:315
namespace f4m_140009240 {
extern float DAT_14371c308, DEG_TO_RAD;

// Angle tolerance in radians, from a base value the base class stores in degrees.
float BGSAIWorldLocationPrimitive_GetPathingOrientAtEndTolerance()
{
    return (DEG_TO_RAD * DAT_14371c308);
}
}   // namespace f4m_140009240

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

// @f4 0x1400093c0
// BGSAIWorldLocationPrimitive::IsSpherical   bgsaiworldlocationprimitive.cpp:340
namespace f4m_1400093c0 {
// Always false (a trivial override).
bool BGSAIWorldLocationPrimitive_IsSpherical()
{
    return false;
}
}   // namespace f4m_1400093c0

// @f4 0x1400093d0
// BGSAIWorldLocationPrimitive::GetPreferSoftPathing   bgsaiworldlocationprimitive.cpp:346
namespace f4m_1400093d0 {
// Always reports true; BGSAIWorldLocationPrimitive virtual slot 14.
bool BGSAIWorldLocationPrimitive_GetPreferSoftPathing()
{
	return true;
}
}   // namespace f4m_1400093d0

// @f4 0x140009510
// BGSAIWorldLocationPrimitive::LoadGame   bgsaiworldlocationprimitive.cpp:377
namespace f4m_140009510 {
extern "C" {
void BGSLoadGameBuffer_LoadFormID(void* context, void* member);
void BGSLoadGameBuffer_LoadDataEndian(void* context, void* member, uint32_t first, uint32_t second);
}

void FUN_140009f10_wrapper(uint8_t* self, void* context)
{
    BGSLoadGameBuffer_LoadFormID(context, self + 0x08);
    BGSLoadGameBuffer_LoadDataEndian(context, self + 0x70, 1, 1);
}
}   // namespace f4m_140009510

// @f4 0x140009560
// BGSAIWorldLocationPrimitive::InitLoadGame   bgsaiworldlocationprimitive.cpp:385
namespace f4m_140009560 {
extern "C" void BGSAIWorldLocationPrimitive_Setup(void* self);

// src: PC_PDB_2019 0x140009560
void BGSAIWorldLocationPrimitive_InitLoadGame(void* self, void* aBuffer)
{
    BGSAIWorldLocationPrimitive_Setup(self);
}
}   // namespace f4m_140009560

// @f4 0x140009570
// BGSAIWorldLocationPrimitive::Allocate   bgsaiworldlocationprimitive.cpp:65
namespace f4m_140009570 {
struct ObjectRefHandle
{
	uint32_t handle;  // 00
};

class TESObjectREFR
{
public:
	ObjectRefHandle* TESObjectREFR_GetHandle(ObjectRefHandle* a_out) throw();  // the reference's handle
};

struct HandleTask
{
	void BGSAIWorldLocationPrimitive_Setup() throw();  // queue

	uint64_t        unk00;   // 00
	ObjectRefHandle target;  // 08
};

class ITaskFactory
{
public:
	virtual void Unk00();
	virtual HandleTask* Create();  // 08
};

extern ITaskFactory* BGSAIWorldLocationPrimitive_LocFactory;

// src: reasoned - creates a task aimed at the reference and queues it.
struct TaskRequest
{
	HandleTask* BGSAIWorldLocationPrimitive_Allocate();

	TESObjectREFR* ref;  // 00
};

HandleTask* TaskRequest::BGSAIWorldLocationPrimitive_Allocate()
{
	HandleTask* task = BGSAIWorldLocationPrimitive_LocFactory->Create();
	ObjectRefHandle handle;
	task->target = *ref->TESObjectREFR_GetHandle(&handle);
	task->BGSAIWorldLocationPrimitive_Setup();
	return task;
}
}   // namespace f4m_140009570

// @f4 0x140009c40
// <lambda_d221eec02a943e76c817959d2cd9f861>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140009c40 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d221eec0_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140009c40

// @f4 0x140009cc0
// <lambda_79b9f86e4cc283d4403a566193a3eb3e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140009cc0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_79b9f86e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140009cc0

// @f4 0x140009d90
// <lambda_903e78beefff8d8eda96d6241ef15b1c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140009d90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_903e78be_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140009d90

// @f4 0x140009de0
// <lambda_903e78beefff8d8eda96d6241ef15b1c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140009de0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_903e78be(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140009de0

// @f4 0x140009e60
// <lambda_4634837b9eceb41208e74eb6e46218e6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140009e60 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_4634837b_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140009e60

// @f4 0x140009e80
// <lambda_4634837b9eceb41208e74eb6e46218e6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140009e80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4634837b(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140009e80

// @f4 0x140009eb0
// BGSLoadGameBuffer::LoadFormID<TESObjectREFR>   bgsloadgamebuffer.h:123
namespace f4m_140009eb0 {
// RTTI type descriptors present in the executable; stand-in class shapes only
// need to be polymorphic for the dynamic_cast.  src: RTTI (type descriptors)
class TESForm {
public:
    virtual void v00();
};

// Stand-in owner of BGSLoadGameBuffer_LoadFormID_2.  src: reasoned (staging file, no RTTI for it yet)
class ResolveHelper {
public:
    bool BGSLoadGameBuffer_LoadFormID_2(TESObjectREFR** out);
};

// Placeholder callees (Q9 debt): bound by address, signatures inferred from this call site.
extern bool     BGSLoadGameBuffer_LoadFormID_3(ResolveHelper* helper, uint32_t* outHandle);
extern TESForm* TESForm_GetFormByNumericID(uint32_t handle);

bool ResolveHelper::BGSLoadGameBuffer_LoadFormID_2(TESObjectREFR** out)
{
    uint32_t handle = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID_3(this, &handle);
    TESForm* form = TESForm_GetFormByNumericID(handle);
    *out = dynamic_cast<TESObjectREFR*>(form);
    return ok;
}
}   // namespace f4m_140009eb0

// @f4 0x140009f10
// BGSLoadGameBuffer::LoadFormID<TESObjectREFR,BSUntypedPointerHandle<21,5> >   bgsloadgamebuffer.h:136
namespace f4m_140009f10 {
struct TESForm;

// The reference the cast produces; only the flag word at +0x28 is looked at.
struct TESObjectREFR_140009f10
{
    char unk00[0x28];
    unsigned int flags28;
};

// The game's own type descriptors: TESForm (the source type) and the target type.
extern "C" const unsigned char DAT_1436cb140[];
extern "C" const unsigned char DAT_1436cb328[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
// Value written when the object carries none of the flags below.
extern "C" int BSUntypedPointerHandle_hNull;
extern "C" bool BGSLoadGameBuffer_LoadFormID_3(void* a_object, int* a_id);
extern "C" TESForm* TESForm_GetFormByNumericID(int a_id);
extern "C" void BSPointerHandleManagerInterface_CreateHandle(int* a_out, void* a_ref);

// Writes the value that goes with this object into a_out; a_id comes back from the object.
bool BGSLoadGameBuffer_LoadFormID(void* a_object, int* a_out)
{
    int* dst = a_out;
    int id = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID_3(a_object, &id);
    TESObjectREFR_140009f10* ref = (TESObjectREFR_140009f10*)RTDynamicCast(
        TESForm_GetFormByNumericID(id), 0, (const void*)DAT_1436cb140, (const void*)DAT_1436cb328, 0);
    if (ref && (ref->flags28 & 0x3ff) == 0) {
        *dst = BSUntypedPointerHandle_hNull;
        return ok;
    }
    int value;
    BSPointerHandleManagerInterface_CreateHandle(&value, ref);
    *dst = value;
    return ok;
}
}   // namespace f4m_140009f10

// @f4 0x140009fb0
// BGSSaveGameBuffer::SaveFormID<TESObjectREFR,BSUntypedPointerHandle<21,5> >   bgssavegamebuffer.h:139
namespace f4m_140009fb0 {
class HandleManager;

class TESForm {
public:
	virtual ~TESForm();
};

// Intrusive handle-ref base at +0x20 in TESObjectREFR.  src: PC_PDB_2019 0x140009fb0
class BSHandleRefObject {
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	uint32_t m_uiRefCount;
};

class TESObjectREFR : public TESForm {
public:
	char _pad[0x18];
	BSHandleRefObject handleRef;
};

template <class T>
class NiPointer {
public:
	T* m_pObject;
};

template <uint32_t FREE, uint32_t AGE>
class BSUntypedPointerHandle {
public:
	// Non-trivial copy forces MSVC x64 to pass this UDT by invisible reference.
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}

	uint32_t m_bits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
	// noalias: Library L0335 — game treats the out-pointer as not escaping.
	__declspec(noalias) static bool GetSmartPointer(
		BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
		NiPointer<T>& aspPointer);
};

// src: PC_PDB_2019 0x140009fb0
class BGSSaveGameBuffer {
public:
	virtual ~BGSSaveGameBuffer();

	void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

	template <class T, class Handle>
	void SaveFormID(BSPointerHandle<T, Handle> ahHandle, unsigned int aiUnusuedMetaDataArg);

	char Buffer[8];
	unsigned int iBufferSize;
	unsigned int iBufferPosition;
};

// Resolves the handle to a smart pointer, writes its form id, then releases.
// src: PC_PDB_2019 0x140009fb0
template <>
void BGSSaveGameBuffer::SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahHandle,
	unsigned int aiUnusuedMetaDataArg)
{
	NiPointer<TESObjectREFR> spForm;
	spForm.m_pObject = 0;
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spForm);
	TESObjectREFR* pObject = spForm.m_pObject;
	SaveFormID(pObject, aiUnusuedMetaDataArg);
	if (pObject) {
		BSHandleRefObject* pRef = &pObject->handleRef;
		uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pRef->m_uiRefCount));
		if ((uiNewRefCount & 0x3FF) == 0) {
			pRef->DeleteThis();
		}
	}
}
}   // namespace f4m_140009fb0

// @f4 0x14000a030
// BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy>::BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy>   bsautolock.h:99
namespace f4m_14000a030 {
extern "C" {
    void BSReadWriteLock_LockForWrite(void*);
}

struct Holder {
    void* ptr;
};

Holder* BSAutoLock_ctor(Holder* self, void* p)
{
    self->ptr = p;
    BSReadWriteLock_LockForWrite(p);
    return self;
}
}   // namespace f4m_14000a030

// @f4 0x14000a080
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >::BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >   bspointerhandlesmartpointer.h:69
namespace f4m_14000a080 {
extern "C" {
    void BSPointerHandleManagerInterface_GetSmartPointer_2(void*, void*);
}

struct Holder {
    void* ptr;
};

Holder* BSPointerHandleSmartPointer_ctor(Holder* self, void* arg)
{
    self->ptr = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_2(arg, self);
    return self;
}
}   // namespace f4m_14000a080

// @f4 0x14000a0b0
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >::BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >   bspointerhandlesmartpointer.h:79
namespace f4m_14000a0b0 {
void BSPointerHandleManagerInterface_GetSmartPointer(void* obj, void* out);

struct Holder0b0 {
    void* ptr;
};

Holder0b0* BSPointerHandleSmartPointer_ctor_2(Holder0b0* self, void* obj)
{
    self->ptr = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(obj, self);
    return self;
}
}   // namespace f4m_14000a0b0

// @f4 0x14000a2c0
// NiPointer<TESObjectREFR>::~NiPointer<TESObjectREFR>   nismartpointer.h:119
namespace f4m_14000a2c0 {
struct HandleReference
{
    virtual void Destroy();
    virtual void DeleteThis();
    long referenceState;
};

struct ObjectReference
{
    HandleReference* GetHandleReference()
    {
        const size_t handleReferenceOffset = 0x20;
        return reinterpret_cast<HandleReference*>(
            reinterpret_cast<char*>(this) + handleReferenceOffset);
    }
};

void NiPointer_dtor(ObjectReference* const* reference)
{
    ObjectReference* object = *reference;
    if (object)
    {
        HandleReference* handle = object->GetHandleReference();
        const long countMask = 0x3ff;
        long state = _InterlockedExchangeAdd(&handle->referenceState, -1) - 1;
        if ((state & countMask) == 0)
            return handle->DeleteThis();
    }
}
}   // namespace f4m_14000a2c0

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

// @f4 0x14000a300
// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry::~Entry
namespace f4m_14000a300 {
struct RefObj_a300 {
    virtual void vfunc0();
    virtual void vfunc1();
    volatile long refCount;
};

struct Holder_a300 {
    void* pad;
    RefObj_a300* obj;
};

void BSPointerHandleManager_Entry_dtor(Holder_a300* self)
{
    RefObj_a300* ref = self->obj;
    if (!ref)
        return;
    long n = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
    if ((n & 0x3ff) != 0)
        return;
    ref->vfunc1();
}
}   // namespace f4m_14000a300

// @f4 0x14000a330
// FindTriangleForLocationFilter::~FindTriangleForLocationFilter   bspathfind.h:124
namespace f4m_14000a330 {
// The destructor of FindTriangleForLocationFilter: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class FindTriangleForLocationFilter {
public:
    virtual ~FindTriangleForLocationFilter();
};

FindTriangleForLocationFilter::~FindTriangleForLocationFilter()
{
}
}   // namespace f4m_14000a330

// @f4 0x14000a340
// FindTriangleForLocationFilterCheckDeltaZ::~FindTriangleForLocationFilterCheckDeltaZ
namespace f4m_14000a340 {
// Object whose vtable is installed here (src: RTTI FindTriangleForLocationFilter).
struct FindTriangleForLocationFilter {
    const void* const* vtable;
};

// vtable of FindTriangleForLocationFilter (src: RTTI .?AUFindTriangleForLocationFilter@@)
extern const void* const DAT_142c49158[];

// src: RTTI (constructor of FindTriangleForLocationFilter with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructFindTriangleForLocationFilter_14000a340(FindTriangleForLocationFilter* object)
{
    object->vtable = DAT_142c49158;
}
}   // namespace f4m_14000a340

// @f4 0x14000a350
// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >::operator=   bspointerhandle.h:283
namespace f4m_14000a350 {
// Copies a 32-bit value from source to destination and returns the destination.
uint32_t* BSPointerHandle_op_assign(uint32_t* destination, const uint32_t* source)
{
    *destination = *source;
    return destination;
}
}   // namespace f4m_14000a350

// @f4 0x14000a360
// NiPointer<BSHandleRefObject>::operator=   nismartpointer.h:155
namespace f4m_14000a360 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

class BSHandleRefObjectPtr
{
public:
    BSHandleRefObjectPtr& operator=(BSHandleRefObject* object);

    BSHandleRefObject* object;
};

// src: reasoned name (smart-pointer assignment; the handle count lives in the low 10 bits of the reference count)
BSHandleRefObjectPtr& BSHandleRefObjectPtr::operator=(BSHandleRefObject* newObject)
{
    BSHandleRefObject* oldObject = object;
    if (oldObject != newObject) {
        if (newObject) {
            newObject->IncRefCount();
        }
        object = newObject;
        if (oldObject) {
            oldObject->DecRefCount();
        }
    }
    return *this;
}
}   // namespace f4m_14000a360

// @f4 0x14000a3b0
// NiPointer<TESObjectREFR>::operator=   nismartpointer.h:155
namespace f4m_14000a3b0 {
struct Ref3b0 {
    virtual void f0() {}
    virtual void f1() {}
    long refcount;
};

struct Big3b0 {
    char pad[0x20];
    Ref3b0 ref;
};

struct Holder3b0 {
    Big3b0* ptr;
};

Holder3b0* NiPointer_op_assign(Holder3b0* self, Big3b0* obj)
{
    Big3b0* old = self->ptr;
    if (old == obj)
        return self;
    if (obj)
        _InterlockedIncrement(&obj->ref.refcount);
    self->ptr = obj;
    if (!old)
        return self;
    Ref3b0* r = &old->ref;
    long n = _InterlockedDecrement(&r->refcount);
    if ((n & 0x3ff) == 0)
        r->f1();
    return self;
}
}   // namespace f4m_14000a3b0

// @f4 0x14000a490
// NiMatrix3::operator*   nimatrix3.inl:274
namespace f4m_14000a490 {
// src: RTTI (NiMatrix3Array allocates 0x30-byte elements); three rows of
// four floats, the fourth lane padding each row to a 16-byte stride.
struct NiMatrix3
{
    float row0[4];
    float row1[4];
    float row2[4];

    NiPoint3 operator*(const NiPoint3& v) const;
};

// Matrix times column vector.
NiPoint3 NiMatrix3::operator*(const NiPoint3& v) const
{
    NiPoint3 out;
    out.x = row0[0] * v.x + row1[0] * v.y + row2[0] * v.z;
    out.y = row0[1] * v.x + row1[1] * v.y + row2[1] * v.z;
    out.z = row0[2] * v.x + row1[2] * v.y + row2[2] * v.z;
    return out;
}
}   // namespace f4m_14000a490

// @f4 0x14000a540
// NiTransform::operator*   nitransform.h:193
namespace f4m_14000a540 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float x;
    float y;
    float z;
};

// A point padded and aligned for packed arithmetic.
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& akPoint) : NiPoint3(akPoint.x, akPoint.y, akPoint.z) {}
    NiPoint3A(float afX, float afY, float afZ) : NiPoint3(afX, afY, afZ) {}
    NiPoint3A(const __m128& akQuad) { _mm_store_ps(&x, akQuad); }

    __m128 Quad() const { return _mm_load_ps(&x); }

    NiPoint3A operator+(const NiPoint3A& akOther) const { return NiPoint3A(_mm_add_ps(Quad(), akOther.Quad())); }
    NiPoint3A operator*(float afScale) const { return NiPoint3A(_mm_mul_ps(_mm_set1_ps(afScale), Quad())); }
};

class NiMatrix3 {
public:
    NiPoint3A operator*(const NiPoint3& akPoint) const
    {
        NiPoint3A kResult;
        kResult.x = akPoint.x * m_pEntry[0][0] + akPoint.y * m_pEntry[1][0] + akPoint.z * m_pEntry[2][0];
        kResult.y = akPoint.x * m_pEntry[0][1] + akPoint.y * m_pEntry[1][1] + akPoint.z * m_pEntry[2][1];
        kResult.z = akPoint.x * m_pEntry[0][2] + akPoint.y * m_pEntry[1][2] + akPoint.z * m_pEntry[2][2];
        return kResult;
    }

    __declspec(align(16)) float m_pEntry[3][4];
};

class NiTransform {
public:
    NiPoint3A operator*(const NiPoint3& arPoint) const;

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 0x14000a540
NiPoint3A NiTransform::operator*(const NiPoint3& arPoint) const
{
    return NiPoint3A(m_Rotate * arPoint) * m_fScale + NiPoint3A(m_Translate);
}
}   // namespace f4m_14000a540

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

// @f4 0x14000a760
// FindTriangleForLocationFilter::`scalar deleting destructor'
namespace f4m_14000a760 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49158;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FindTriangleForLocationFilter_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49158;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14000a760

// @f4 0x14000a7b0
// FindTriangleForLocationFilterCheckDeltaZ::`scalar deleting destructor'
namespace f4m_14000a7b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49158;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FindTriangleForLocationFilterCheckDeltaZ_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49158;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14000a7b0

// @f4 0x14000a800
// `vector constructor iterator'
namespace f4m_14000a800 {
typedef void (*ElementConstructor)(void* element);

void vector_constructor_iterator(void* storage, size_t elementSize, int32_t count,
                   ElementConstructor construct)
{
    char* current = static_cast<char*>(storage);
    while (--count >= 0)
    {
        construct(current);
        current += elementSize;
    }
}
}   // namespace f4m_14000a800

// @f4 0x14000a8a0
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::CreateHandle   bspointerhandlemanager.h:269
namespace f4m_14000a8a0 {
struct VolU32_14000a8a0 {
    volatile uint32_t v;
};

struct HandleEntry_14000a8a0 {
    union {
        uint32_t uiEntryBits;
        struct {
            uint32_t uiNextFree : 21;
            uint32_t uiAge : 5;
            uint32_t bInUse : 1;
        };
    };
    uint32_t pad04;
    void* pObject;

    uint32_t GetAge() const { return uiAge << 21; }
    uint32_t GetNextFree() const { return uiEntryBits & 0x1FFFFFu; }
    void SetInUse() {
        uiEntryBits = (((uiEntryBits + 0x200000u) & 0x3E00000u) | (uiEntryBits & 0xFC1FFFFFu)) | 0x04000000u;
    }
};

struct BSHandleRefObject_14000a8a0 {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Object_14000a8a0 {
    uint8_t pad00[0x20];
    BSHandleRefObject_14000a8a0 kRefObj;
};

struct BSPointerHandle_14000a8a0 {
    uint32_t uiHandle;
    BSPointerHandle_14000a8a0() : uiHandle(0) {}
    BSPointerHandle_14000a8a0(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle_14000a8a0& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle_14000a8a0& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32_14000a8a0 BSPointerHandleManager_iFreeListHead;
extern uint32_t BSPointerHandleManager_iFreeListTail;
extern uint8_t BSPointerHandleManager_HandleManagerLock[];
extern HandleEntry_14000a8a0 BSPointerHandleManager_HandleEntries_2[];
extern BSPointerHandle_14000a8a0 BSUntypedPointerHandle_hNull_2;
void __fastcall BSReadWriteLock_LockForWrite(void* lock);
void __fastcall BSReadWriteLock_UnlockWrite(void* lock);
void __fastcall NiPointer_op_assign_2(void** dst, BSHandleRefObject_14000a8a0* obj);
}

__forceinline BSPointerHandle_14000a8a0 GetHandle_14000a8a0(Object_14000a8a0* apObject) {
    BSPointerHandle_14000a8a0 h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = BSPointerHandleManager_HandleEntries_2[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x14000a8a0
BSPointerHandle_14000a8a0 __fastcall CreateHandle_14000a8a0(Object_14000a8a0* apObject) {
    BSPointerHandle_14000a8a0 outHandle;
    if (apObject) {
        outHandle = GetHandle_14000a8a0(apObject);
        if (outHandle == BSUntypedPointerHandle_hNull_2) {
            BSReadWriteLock_LockForWrite(BSPointerHandleManager_HandleManagerLock);

            outHandle = GetHandle_14000a8a0(apObject);
            if (outHandle == BSUntypedPointerHandle_hNull_2) {
                if (BSPointerHandleManager_iFreeListHead.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry_14000a8a0& entry = BSPointerHandleManager_HandleEntries_2[BSPointerHandleManager_iFreeListHead.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = BSPointerHandleManager_iFreeListHead.v | age;
                    NiPointer_op_assign_2(&entry.pObject, &apObject->kRefObj);
                    apObject->kRefObj.SetHandleEntryIndex(BSPointerHandleManager_iFreeListHead.v);
                    uint32_t nextFree = BSPointerHandleManager_HandleEntries_2[BSPointerHandleManager_iFreeListHead.v].GetNextFree();
                    if (nextFree == BSPointerHandleManager_iFreeListHead.v) {
                        BSPointerHandleManager_iFreeListHead.v = 0xFFFFFFFFu;
                        BSPointerHandleManager_iFreeListTail = 0xFFFFFFFFu;
                    } else {
                        BSPointerHandleManager_iFreeListHead.v = nextFree;
                    }
                }
            }

            BSReadWriteLock_UnlockWrite(BSPointerHandleManager_HandleManagerLock);
        }
    }
    return outHandle;
}
}   // namespace f4m_14000a8a0

// @f4 0x14000aac0
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetHandle   bspointerhandlemanager.h:534
namespace f4m_14000aac0 {
extern "C" uint32_t BSUntypedPointerHandle_hNull;

struct RefObjAac0 {
    char pad[0x28];
    uint32_t ref;
};

struct SelfAac0 {
    uint32_t field;
};

void BSPointerHandleManagerInterface_CreateHandle(SelfAac0* self);

SelfAac0* BSPointerHandleManagerInterface_GetHandle(SelfAac0* self, RefObjAac0* obj)
{
    if (!obj || (obj->ref & 0x3ff)) {
        BSPointerHandleManagerInterface_CreateHandle(self);
        return self;
    }
    self->field = BSUntypedPointerHandle_hNull;
    return self;
}
}   // namespace f4m_14000aac0

// @f4 0x14000ab60
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer   bspointerhandlemanager.h:460
namespace f4m_14000ab60 {
// src: PC_PDB_2019 0x14000ab60

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};

class TESForm
{
public:
	virtual void Unk_00();
	char pad08[0x18];	// 0x08
};

// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

// Owns the slot table BSPointerHandleManager_HandleEntries; the lookup is done in the interface below.
class HandleManager
{
};

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &BSPointerHandleManager_HandleEntries[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<TESObjectREFR*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace f4m_14000ab60

// @f4 0x14000ac90
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer   bspointerhandlemanager.h:427
namespace f4m_14000ac90 {
struct RefBase_14000ac90 {
    virtual ~RefBase_14000ac90();
    virtual void DeleteThis();
    volatile long refCount;

    void IncRef() {
        _InterlockedIncrement(&refCount);
    }

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj_14000ac90 {
    uint8_t pad[0x20];
    RefBase_14000ac90 ref;
};

struct HandleEntry_14000ac90 {
    uint32_t flags;
    uint32_t pad;
    RefBase_14000ac90* objRef;
};

extern HandleEntry_14000ac90 BSPointerHandleManager_HandleEntries[];

struct SmartPtr_14000ac90 {
    TargetObj_14000ac90* ptr;

    void Assign(TargetObj_14000ac90* p) {
        TargetObj_14000ac90* old = ptr;
        if (old != p) {
            if (p) {
                p->ref.IncRef();
            }
            ptr = p;
            if (old) {
                old->ref.DecRef();
            }
        }
    }

    void Clear() {
        TargetObj_14000ac90* old = ptr;
        ptr = NULL;
        if (old) {
            old->ref.DecRef();
        }
    }
};

// Resolves a handle into a ref-counted smart pointer and clears stale entries.
// src: reasoned name
bool __fastcall ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out) {
    uint32_t id = *handle;
    if (id != 0) {
        uint32_t index = id & 0x1FFFFF;
        uint32_t age = id & 0x3E00000;
        HandleEntry_14000ac90* entry = &BSPointerHandleManager_HandleEntries[index];
        RefBase_14000ac90* r = entry->objRef;
        TargetObj_14000ac90* target = r ? reinterpret_cast<TargetObj_14000ac90*>(reinterpret_cast<uintptr_t>(r) - 0x20) : NULL;
        out.Assign(target);
        uint32_t flags = entry->flags;
        if ((flags & 0x4000000) == 0 || (flags & 0x3E00000) != age || (static_cast<uint32_t>(out.ptr->ref.refCount) >> 11) != index) {
            out.Assign(NULL);
        }
    } else {
        if (out.ptr) {
            out.Clear();
        }
    }
    return out.ptr != NULL;
}
}   // namespace f4m_14000ac90

// @f4 0x14000aef0
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::IsValid   bspointerhandlemanager.h:502
namespace f4m_14000aef0 {
extern "C" char BSPointerHandleManager_HandleEntries[];

struct HandleEntry_aef0 {
    uint32_t flags;
    uint32_t pad;
    void* ptr;
};

bool BSPointerHandleManagerInterface_IsValid(uint32_t* handlePtr)
{
    uint32_t h = *handlePtr;
    uint32_t idx = h & 0x1fffff;
    HandleEntry_aef0* entry = (HandleEntry_aef0*)(BSPointerHandleManager_HandleEntries + (uint64_t)idx * 16);
    uint32_t flags = entry->flags;
    if ((flags & (1u << 26)) == 0 || ((flags ^ h) & 0x3e00000) != 0)
        return false;
    uint32_t v = *(uint32_t*)((char*)entry->ptr + 8);
    return (v >> 11) == idx ? true : false;
}
}   // namespace f4m_14000aef0

// @f4 0x14000af40
// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry::IsValid   bspointerhandlemanager.h:193
namespace f4m_14000af40 {
bool BSPointerHandleManager_Entry_IsValid(uint32_t* handlePtr, uint32_t idx)
{
    uint32_t v = *handlePtr;
    if ((v & (1u << 26)) == 0 || (v & 0x3e00000) != idx)
        return false;
    return true;
}
}   // namespace f4m_14000af40

// @f4 0x14000af90
// BSAutoLockWriteLockPolicy<BSReadWriteLock>::Lock   bsautolock.h:79
namespace f4m_14000af90 {
class BSReadWriteLock
{
public:
    void LockForWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy;

template <>
struct BSAutoLockWriteLockPolicy<BSReadWriteLock>
{
    static void Lock(BSReadWriteLock& aLock);
};

// src: PC_PDB_2019 0x14000af90
void BSAutoLockWriteLockPolicy<BSReadWriteLock>::Lock(BSReadWriteLock& aLock)
{
    aLock.LockForWrite();
}
}   // namespace f4m_14000af90

// @f4 0x14000afb0
// BSUntypedPointerHandle<21,5>::QAge   bspointerhandle.h:186
namespace f4m_14000afb0 {
// A 32-bit flags word.
struct Flags14000afb0 {
    uint32_t flags;

    uint32_t BSUntypedPointerHandle_QAge() const;
};

// Returns bits 21-25 of the flags word, left in place.
uint32_t Flags14000afb0::BSUntypedPointerHandle_QAge() const
{
    return flags & 0x3E00000;
}
}   // namespace f4m_14000afb0

// @f4 0x14000afc0
// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry::QAge   bspointerhandlemanager.h:196
namespace f4m_14000afc0 {
// Returns bits 21-25 of a 32-bit flags word, left in place.
uint32_t BSPointerHandleManager_Entry_QAge(const uint32_t* flags)
{
    return *flags & 0x3E00000;
}
}   // namespace f4m_14000afc0

// @f4 0x14000afd0
// TESObjectREFR::QExtra   tesobjectrefr.h:675
namespace f4m_14000afd0 {
// Returns the pointer stored at offset 0x100 of an object.
void* TESObjectREFR_QExtra(void* const* object)
{
    return object[0x100 / sizeof(void*)];
}
}   // namespace f4m_14000afd0

// @f4 0x14000afe0
// BSHandleRefObject::QHandleEntryIndex   bshandlerefobject.inl:130
namespace f4m_14000afe0 {
struct Self14000afe0 {
    void* f000;
    unsigned int value;
};

// src: reasoned - shift of the dword at 0x8
unsigned int BSHandleRefObject_QHandleEntryIndex(Self14000afe0* self)
{
    return self->value >> 0xb;
}
}   // namespace f4m_14000afe0

// @f4 0x14000aff0
// BSUntypedPointerHandle<21,5>::QIndex   bspointerhandle.h:189
namespace f4m_14000aff0 {
// Returns the low 21 bits of a 32-bit flags word.
uint32_t BSUntypedPointerHandle_QIndex(const uint32_t* flags)
{
    return *flags & 0x1FFFFF;
}
}   // namespace f4m_14000aff0

// @f4 0x14000b000
// BSTSingletonSDM<Pathing,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_14000b000 {
extern void* DAT_1458cd038;

// Returns the global pointer stored at DAT_1458cd038.
void* BSTSingletonSDM_QInstance()
{
    return DAT_1458cd038;
}
}   // namespace f4m_14000b000

// @f4 0x14000b010
// BSTSingletonSDMBase<BSTSDMTraits<Pathing,BSTSingletonSDMOpStaticBuffer<Pathing> > >::QInstance   bstsingleton.h:138
namespace f4m_14000b010 {
extern void* DAT_1458cd038;

// Returns the global pointer stored at DAT_1458cd038.
void* BSTSingletonSDMBase_QInstance()
{
    return DAT_1458cd038;
}
}   // namespace f4m_14000b010

// @f4 0x14000b020
// BSTSingletonSDMBase<BSTSDMTraits<Pathing,BSTSingletonSDMOpStaticBuffer<Pathing> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_14000b020 {
extern void* DAT_1458cd038;

// Returns the address of the global slot DAT_1458cd038.
void** BSTSingletonSDMBase_QInstancePtr()
{
    return &DAT_1458cd038;
}
}   // namespace f4m_14000b020

// @f4 0x14000b030
// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry::QNextFreeEntry   bspointerhandlemanager.h:211
namespace f4m_14000b030 {
// Returns the low 21 bits of a 32-bit flags word.
uint32_t BSPointerHandleManager_Entry_QNextFreeEntry(const uint32_t* flags)
{
    return *flags & 0x1FFFFF;
}
}   // namespace f4m_14000b030

// @f4 0x14000b040
// BGSPrimitive::QRadii   bgsprimitive.h:82
namespace f4m_14000b040 {
struct Object_14000b040
{
    uint8_t unk00[0xC];
    uint8_t value; // 0x0C
};

// Returns the address of the member at offset 0xC.
uint8_t* BGSPrimitive_QRadii(Object_14000b040* object)
{
    return &object->value;
}
}   // namespace f4m_14000b040

// @f4 0x14000b050
// BSHandleRefObject::QRefCount   bshandlerefobject.inl:120
namespace f4m_14000b050 {
// Returns the low 10 bits of the word stored at offset 8.
struct Unk14000b050 {
    void* unk00;
    unsigned int unk08;
};

unsigned int BSHandleRefObject_QRefCount(Unk14000b050* obj) {
    return obj->unk08 & 0x3ff;
}
}   // namespace f4m_14000b050

// @f4 0x14000b060
// NiTransform::QTranslateScale   nitransform.h:86
namespace f4m_14000b060 {
struct Record_14000b060
{
    __m128 field00, field10, field20;
    __m128 value;
};

// src: reasoned - copies the record's aligned vector to the destination.
__m128* CopyRecordVector(const Record_14000b060* record, __m128* destination)
{
    *destination = record->value;
    return destination;
}
}   // namespace f4m_14000b060

// @f4 0x14000b070
// BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>::QType   bgstypeditem.h:46
namespace f4m_14000b070 {
struct StaticTypeIdentity;
extern const StaticTypeIdentity BGSTypedItem_TypeName;

class BGSAIWorldLocationPrimitive;
class BGSAIWorldLocation;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation> {
public:
    virtual const void* BGSTypedItem_QType() const;
};

const void* BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation>::BGSTypedItem_QType() const
{
    return &BGSTypedItem_TypeName;
}
}   // namespace f4m_14000b070

// @f4 0x14000b080
// NiMatrix3::QXMCol   nimatrix3.h:217
namespace f4m_14000b080 {
void* NiMatrix3_QXMCol(__m128* src, void* dest, uint32_t idx)
{
    __m128 v = src[idx];
    _mm_store_ps((float*)dest, v);
    return dest;
}
}   // namespace f4m_14000b080

// @f4 0x14000b0a0
// NiPoint4::QXMVector   nipoint4.h:79
namespace f4m_14000b0a0 {
void* NiPoint4_QXMVector(const float* source, float* destination)
{
    _mm_store_ps(destination, _mm_load_ps(source));
    return destination;
}
}   // namespace f4m_14000b0a0

// @f4 0x14000b0b0
// NiPointer<BSHandleRefObject>::Release   nismartpointer.h:82
namespace f4m_14000b0b0 {
struct RefObj_b0b0 {
    virtual void vfunc0();
    virtual void vfunc1();
    volatile long refCount;
};

void NiPointer_Release(void* unused, RefObj_b0b0* obj)
{
    if (!obj)
        return;
    long n = _InterlockedExchangeAdd(&obj->refCount, -1) - 1;
    if ((n & 0x3ff) != 0)
        return;
    obj->vfunc1();
}
}   // namespace f4m_14000b0b0

// @f4 0x14000b0e0
// NiPointer<TESObjectREFR>::Release   nismartpointer.h:82
namespace f4m_14000b0e0 {
struct RefObj_b0e0 {
    virtual void vfunc0();
    virtual void vfunc1();
    volatile long refCount;
};

struct Holder_b0e0 {
    char pad[0x20];
    RefObj_b0e0 ref;
};

void NiPointer_Release_2(void* unused, Holder_b0e0* holder)
{
    if (!holder)
        return;
    RefObj_b0e0* ref = &holder->ref;
    long n = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
    if ((n & 0x3ff) != 0)
        return;
    ref->vfunc1();
}
}   // namespace f4m_14000b0e0

// @f4 0x14000b110
// BSUntypedPointerHandle<21,5>::Set   bspointerhandle.h:203
namespace f4m_14000b110 {
// BSUntypedPointerHandle_Set: OR two masks and store to the out dword.
// src: reasoned â€” register operands show a plain int-or combine.
void BSUntypedPointerHandle_Set(int* out, int a, int b) { *out = a | b; }
}   // namespace f4m_14000b110

// @f4 0x14000b120
// BSUntypedPointerHandle<21,5>::SetBitwiseNull   bspointerhandle.h:196
namespace f4m_14000b120 {
struct Obj {
    int m_value;
};

void BSUntypedPointerHandle_SetBitwiseNull(Obj* self) { self->m_value = 0; }
}   // namespace f4m_14000b120

// @f4 0x14000b130
// BSHandleRefObject::SetHandleEntryIndex   bshandlerefobject.inl:141
namespace f4m_14000b130 {
struct Holder130a { void* ptr; uint32_t raw; };

void BSHandleRefObject_SetHandleEntryIndex(Holder130a* self, uint32_t value)
{
    self->raw &= 0x3ff;
    self->raw |= (value << 11) | (1u << 10);
}
}   // namespace f4m_14000b130

// @f4 0x14000b150
// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry::SetInUse   bspointerhandlemanager.h:202
namespace f4m_14000b150 {
struct Self14000b150 {
    
    unsigned int value;
};

// src: reasoned - sets flag bits in the dword at 0x0
void BSPointerHandleManager_Entry_SetInUse(Self14000b150* self)
{
    self->value |= 0x4000000;
}
}   // namespace f4m_14000b150

// @f4 0x14000b160
// NiTransform::SetTranslateScale   nitransform.h:87
namespace f4m_14000b160 {
struct VectorHolder
{
    uint8_t header[0x30];
    __m128 value;   // 0x30
};

// Stores a 16-byte aligned vector into the member at offset 0x30.
void NiTransform_SetTranslateScale(VectorHolder* holder, const __m128* value)
{
    holder->value = *value;
}
}   // namespace f4m_14000b160

// @f4 0x14000b170
// NiMatrix3::SetXMCol   nimatrix3.h:224
namespace f4m_14000b170 {
// Stores the vector at index.
void NiMatrix3_SetXMCol(__m128* vectors, uint32_t index, const __m128& value)
{
    vectors[index] = value;
}
}   // namespace f4m_14000b170

// @f4 0x14000b180
// NiPoint4::SetXMVector   nipoint4.h:87
namespace f4m_14000b180 {
// NiPoint4_SetXMVector: copy one aligned 16-byte SSE vector from src to dst.
void NiPoint4_SetXMVector(__m128* dst, const __m128* src) {
    *dst = *src;
}
}   // namespace f4m_14000b180

// @f4 0x14000b190
// BSAutoLockWriteLockPolicy<BSReadWriteLock>::Unlock   bsautolock.h:80
namespace f4m_14000b190 {
class BSReadWriteLock
{
public:
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy;

template <>
struct BSAutoLockWriteLockPolicy<BSReadWriteLock>
{
    static void Unlock(BSReadWriteLock& aLock);
};

// src: PC_PDB_2019 0x14000b190
void BSAutoLockWriteLockPolicy<BSReadWriteLock>::Unlock(BSReadWriteLock& aLock)
{
    aLock.UnlockWrite();
}
}   // namespace f4m_14000b190

// @f4 0x14000b1a0
// NiMatrix3::Verify   nimatrix3.h:258
namespace f4m_14000b1a0 {
// Does nothing (an empty override or callback).
void NiMatrix3_Verify()
{
}
}   // namespace f4m_14000b1a0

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

// @f4 0x14000b1d0
// DirectX::XMVectorAdd   directxmathvector.inl:2737
namespace f4m_14000b1d0 {
__m128 DirectX_XMVectorAdd(const __m128* left, const __m128* right)
{
    return _mm_add_ps(*left, *right);
}
}   // namespace f4m_14000b1d0

// @f4 0x14000b1e0
// DirectX::XMVectorMultiply   directxmathvector.inl:2907
namespace f4m_14000b1e0 {
__m128 DirectX_XMVectorMultiply(const __m128* left, const __m128* right)
{
    return _mm_mul_ps(*left, *right);
}
}   // namespace f4m_14000b1e0

// @f4 0x14000b1f0
// DirectX::XMVectorReplicate   directxmathvector.inl:99
namespace f4m_14000b1f0 {
// Broadcast a scalar float across all four lanes of the vector.
__m128 DirectX_XMVectorReplicate(float f)
{
    return _mm_set1_ps(f);
}
}   // namespace f4m_14000b1f0

// @f4 0x14000b200
// NiPointer<BSHandleRefObject>::getPtr   nismartpointer.h:191
namespace f4m_14000b200 {
// Holds one pointer as its first member.
struct FirstPointer
{
    void* unk00;   // 00
};

void* NiPointer_getPtr(FirstPointer* self)
{
    return self->unk00;
}
}   // namespace f4m_14000b200

// @f4 0x14299fec0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_14299fed0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void destroy_HandleEntries();
void atexit_f(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void init_HandleEntries()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_14299fed0

// @f4 0x14299fef0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_14299ff00 {
extern uint8_t BSPointerHandleManager_HandleManagerLock_2;

void BSReadWriteLock_ctor(void* object);

// Forwards the address of a global object to BSReadWriteLock_ctor in tail position.
void init_HandleManagerLock() {
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock_2);
}
}   // namespace f4m_14299ff00

// @f4 0x14299ff00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_14299ff10 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_14299ff10

// @f4 0x14299ff10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_14299ff20 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_14299ff20

// @f4 0x14299ff20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_14299ff30 {
void destroy_MaxKeyValue_3();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_14299ff30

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

// @f4 0x14299ff40
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_14299ff50 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_14299ff50

// @f4 0x14299ff60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_14299ff70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_14299ff70

// @f4 0x142b51670
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b51680 {
// Reference-counted object: virtual slots, then a 32-bit count.
struct CountedObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long refCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    CountedObject* object;
    uint64_t field_8;
};

extern CountedEntry DAT_1458cd038;

// Walks the table backwards from its end, releasing each object reference.
void destroy_HandleEntries() {
    int index = 0x1fffff;
    CountedEntry* cursor = &DAT_1458cd038;
    for (; index >= 0; --index) {
        --cursor;
        CountedObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace f4m_142b51680

// @f4 0x142b516d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b516e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b516e0

// @f4 0x142b516e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b516f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b516f0

// @f4 0x142b516f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b51700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b51700

// @f4 0x142b51700
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b51710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b51710

// @f4 0x142b51710
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>::TypeName''
namespace f4m_142b51720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142b51720
