#include "f4_common.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"

// @f4 0x140f53b20
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140f53b30 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140f53b30

// @f4 0x140f53b40
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140f53b50 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f53b50

// @f4 0x140f53b80
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140f53b90 {
// lambda_3917b636_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f53b90 { int value; };
Self140f53b90* lambda_3917b636_ctor(Self140f53b90* self, Self140f53b90* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f53b90

// @f4 0x140f53b90
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f53ba0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f53ba0

// @f4 0x140f53be0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f53bf0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f53bf0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f53bf0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f53bf0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140f53bf0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140f53bf0** item)
{
    EntryManager140f53bf0* manager = DAT_1458cd0a0;
    Entry140f53bf0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f53bf0

// @f4 0x140f545e0
// FleePackage::FindTeleportDoor   fleepackage.cpp:105
namespace f4m_140f545f0 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;  // 08
};

class TESObjectCELL;

class TESObjectREFR
{
public:
    const void* const* vtable;          // 00
    uint8_t formData[0x18];             // 08
    BSHandleRefObject handleRefObject;  // 20
    uint8_t unk30[0x88];                // 30
    TESObjectCELL* parentCell;          // B8
    uint8_t unkC0[0x10];                // C0
    NiPoint3 position;                  // D0
};

class TES
{
public:
    void TESDataHandler_EnumReferencesCloseToPoint(TESObjectCELL* cell, const NiPoint3& origin, float radius, const NiPoint3* center, float range,
                       bool (*callback)(TESObjectREFR*, void*), void* data);
};

extern TES* DAT_1458cf080;
extern void* pcombatActor;
extern TESObjectREFR* spstaticTeleportDoor_f;
extern uint32_t BSUntypedPointerHandle_hNull;
extern const float DAT_142cf41fc;
bool TESObjectREFR_GetRefPersists(TESObjectREFR* ref);
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, TESObjectREFR* ref);
bool FleePackage_EvaluateReferenceforTeleportDoor(TESObjectREFR* ref, void* data);

struct Stand
{
    uint8_t unk00[0xF0];
    uint32_t targetHandle;  // F0
    uint32_t unkF4;         // F4
    bool enabled;           // F8

    bool FleePackage_FindTeleportDoor(TESObjectREFR* ref, void* context);
};

// Searches around the reference for the best candidate and stores its handle; returns whether one was found.
bool Stand::FleePackage_FindTeleportDoor(TESObjectREFR* ref, void* context)
{
    if (!enabled)
        return false;
    if (!context)
        return false;
    pcombatActor = context;
    if (TESObjectREFR_GetRefPersists(ref))
        DAT_1458cf080->TESDataHandler_EnumReferencesCloseToPoint(ref->parentCell, ref->position, DAT_142cf41fc, &ref->position, DAT_142cf41fc,
                                     FleePackage_EvaluateReferenceforTeleportDoor, ref);
    uint32_t handle;
    TESObjectREFR* best = spstaticTeleportDoor_f;
    if (best && (best->handleRefObject.refCount & 0x3FF) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
        BSPointerHandleManagerInterface_CreateHandle(&handle, best);
    targetHandle = handle;
    TESObjectREFR* found = spstaticTeleportDoor_f;
    bool result = found != 0;
    pcombatActor = 0;
    if (found)
    {
        spstaticTeleportDoor_f = 0;
        found->handleRefObject.DecRefHandle();
    }
    return result;
}
}   // namespace f4m_140f545f0

// @f4 0x140f54d20
// FleePackage::AddAvoidedRef   fleepackage.cpp:320
namespace f4m_140f54d30 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void AddUnique(void*);

void FleePackage_AddAvoidedRef(Object* apArg1)
{
    AddUnique(&apArg1->mc8);
}
}   // namespace f4m_140f54d30

// @f4 0x140f54d40
// FleePackage::RemoveAvoidedRef   fleepackage.cpp:326
namespace f4m_140f54d50 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long uiFormRefCount;

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&uiFormRefCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject kHandleRef;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
};

template <unsigned int BITS, unsigned int MASK>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : m_handle(rhs.m_handle) {}
    bool operator==(const BSUntypedPointerHandle& rhs) const { return m_handle == rhs.m_handle; }
    void SetInvalid() { m_handle = 0; }
};

class HandleManager;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(Allocator::data)[i]; }
    uint32_t count() const { return BSTArrayBase::size; }
};

template <class T, class Alloc, class Key>
bool RemoveFirstEqual(BSTArray<T, Alloc>& arArray, const Key& akKey);

class PackageLocation {
public:
    void SetLocReference(TESObjectREFR* apRef);
};

class FleePackage;

class PackageTarget {
    friend class FleePackage;
public:
    void SetTargReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SetTargReference(TESObjectREFR* apRef);
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargReference() const;
};

class TESPackage {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarg;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
};

class FleePackage : public TESPackage {
public:
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AvoidRefsA;
    float pFleePointX, pFleePointY, pFleePointZ, fFleeTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTeleportDoor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefFleeTo;

    void RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};
template <class T>
struct NiPointerHolder {
    T* ptr;
    void Release() {
        if (ptr) {
            ptr->kHandleRef.DecRefCount();
        }
    }
};

// src: PC_PDB_2019 0x140f54d50
void FleePackage::RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    RemoveFirstEqual(AvoidRefsA, ahRef);
    if (pPackTarg && pPackTarg->GetTargReference() == ahRef) {
        if (AvoidRefsA.count() != 0) {
            pPackTarg->SetTargReference(AvoidRefsA[0]);
            NiPointer<TESObjectREFR> spRef;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(AvoidRefsA[0], spRef);
            NiPointerHolder<TESObjectREFR> holder = { spRef.m_pObject };
            pPackLoc->SetLocReference(holder.ptr);
            holder.Release();
        } else {
            pPackTarg->SetTargReference((TESObjectREFR*)0);
            pPackLoc->SetLocReference(0);
        }
    }
    if (ahRef == hRefFleeTo) {
        hRefFleeTo.SetInvalid();
    }
}
}   // namespace f4m_140f54d50

// @f4 0x140f54e20
// FleePackage::FindGuardFriend   fleepackage.cpp:490
namespace f4m_140f54e30 {
// src: PC_PDB_2019 0x140f54e30
// Searches the references around the actor for a guard or friend to flee to and keeps a
// handle to the one the search callback picked.

class TESObjectREFR
{
public:
    uint8_t header[0x28];
    uint32_t uiRefCountAndFlags;
    uint8_t body[0xd0 - 0x2c];
    struct NiPoint3
    {
        float x, y, z;
    } location;
};

class Actor : public TESObjectREFR
{
};

class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class TESDataHandler;

void TESDataHandler_EnumReferencesCloseToRef(TESDataHandler* apDataHandler, TESObjectREFR* apRef, float afSearchRadius,
                   const TESObjectREFR::NiPoint3* apCenter, float afRadius,
                   bool (*apCallback)(TESObjectREFR*, __int64), __int64 aiData);

extern TESDataHandler* DAT_1458cf080;
extern float DAT_142d4aaa0;
extern TESObjectREFR* pstaticActor;
extern unsigned int BSUntypedPointerHandle_hNull;

class FleePackage
{
public:
    void FindGuardFriend(Actor* apActor);
    static bool EvaluateReferenceforGuardorFriend(TESObjectREFR* apRef, __int64 aiData);

    uint8_t package[0xf4];
    BSPointerHandle<TESObjectREFR> hRefFleeTo;
};

void FleePackage::FindGuardFriend(Actor* apActor)
{
    float fRadius = DAT_142d4aaa0;
    TESDataHandler_EnumReferencesCloseToRef(DAT_1458cf080, apActor, fRadius, &apActor->location, fRadius,
                                            &FleePackage::EvaluateReferenceforGuardorFriend,
                                            reinterpret_cast<__int64>(apActor));
    TESObjectREFR* found = pstaticActor;
    BSPointerHandle<TESObjectREFR> handle;
    if (found && !(found->uiRefCountAndFlags & 0x3ff))
    {
        handle.uiHandle = BSUntypedPointerHandle_hNull;
    }
    else
    {
        BSPointerHandle<TESObjectREFR> created = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(found);
        handle.uiHandle = created.uiHandle;
    }
    pstaticActor = 0;
    hRefFleeTo.uiHandle = handle.uiHandle;
}
}   // namespace f4m_140f54e30

// @f4 0x140f54eb0
// FleePackage::SetRefFleeTo   fleepackage.cpp:261
namespace f4m_140f54ec0 {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

// An object with flag bits at +0x28.  src: reasoned name
struct Target {
    char unknown000[0x28];
    uint32_t flags;
};

extern Handle BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(Handle* handle, Target* target);

// An object holding a handle at +0xf4.  src: reasoned name
struct HandleHolder {
    char unknown000[0xf4];
    Handle handle;

    void FleePackage_SetRefFleeTo(Target* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void HandleHolder::FleePackage_SetRefFleeTo(Target* target)
{
    HandleHolder* self = this;
    if (target && !(target->flags & 0x3ff)) {
        self->handle = BSUntypedPointerHandle_hNull;
    } else {
        Handle made;
        BSPointerHandleManagerInterface_CreateHandle(&made, target);
        self->handle = made;
    }
}
}   // namespace f4m_140f54ec0

// @f4 0x140f55140
// FleePackage::EvaluateReferenceforGuardorFriend   fleepackage.cpp:384
namespace f4m_140f55150 {
class Actor;
class CombatController;
class TESObjectCELL;
class TESObjectREFR;

extern bool CombatController_IsActoraCombatTarget(CombatController const *self, Actor *apActor) throw();
extern bool Actor_DoesSwim(Actor const *self) throw();
extern bool Actor_IsAllowedToSwim(Actor const *self) throw();
extern bool Actor_SwimsOnly(Actor const *self) throw();
extern float TESObjectREFR_GetRelevantWaterHeight(TESObjectREFR const *self) throw();

struct RefMethods {
    void *pad[0x600 / 8];
    bool (*IsDead)(TESObjectREFR *, bool);
    void *pad608[(0x7f0 - 0x608) / 8];
    bool (*IsInCombat)(TESObjectREFR *);
};

class TESObjectREFR {
public:
    RefMethods *vtable;
    char pad08[0x10 - 8];
    unsigned int formFlags;
    char pad14[0x1a - 0x14];
    unsigned char formType;
    char pad1b[0xb8 - 0x1b];
    TESObjectCELL *parentCell;
    char padc0[0xd0 - 0xc0];
    float location[3];

    bool IsDead(bool abNotEssential) { return vtable->IsDead(this, abNotEssential); }
    bool IsInCombat() { return vtable->IsInCombat(this); }
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDisabled() const { return (formFlags >> 11) & 1; }
    bool IsIgnored() const { return (formFlags >> 14) & 1; }
};

class Actor : public TESObjectREFR {
public:
    char pade0[0x2d0 - 0xe0];
    unsigned int niFlags;
    char pad2d4[0x328 - 0x2d4];
    CombatController *pCombatController;
    bool IsFlag30Set() const { return (niFlags >> 30) & 1; }
};

extern Actor *TESObjectREFR_pPlayerRefr;
extern TESObjectREFR *pstaticActor;

class FleePackage {
public:
    static bool EvaluateReferenceforGuardorFriend(TESObjectREFR *apRef, __int64 aiFilterData);
};

// src: PC_PDB_2019 0x140f55150
bool FleePackage::EvaluateReferenceforGuardorFriend(TESObjectREFR *apRef, __int64 aiFilterData)
{
    Actor *pFleeingActor = (Actor *)aiFilterData;
    if (!apRef || apRef->IsDead(false) || apRef->IsDeleted() || apRef->IsIgnored() || apRef->IsDisabled())
        return false;
    if (!pFleeingActor)
        return false;

    Actor *pActor = apRef->formType == 0x41 ? (Actor *)apRef : 0;
    bool bHostile = false;
    if (!pActor)
        return false;
    if (pActor->IsInCombat())
        bHostile = true;
    else if (pFleeingActor->IsInCombat()) {
        if (CombatController_IsActoraCombatTarget(pFleeingActor->pCombatController, pActor))
            bHostile = true;
    }

    if (pActor == pFleeingActor || pFleeingActor == TESObjectREFR_pPlayerRefr || bHostile || pActor->IsDisabled()
        || pActor->IsDead(false) || pActor->IsDeleted() || !pActor->IsFlag30Set())
        return false;

    float fZ = pActor->location[2];
    if (Actor_DoesSwim(pFleeingActor) && Actor_IsAllowedToSwim(pFleeingActor)) {
        if (Actor_SwimsOnly(pFleeingActor) && pActor->parentCell && !(TESObjectREFR_GetRelevantWaterHeight(pActor) >= fZ))
            return false;
    } else if (pActor->parentCell && TESObjectREFR_GetRelevantWaterHeight(pActor) > fZ)
        return false;
    pstaticActor = pActor;
    return true;

}
}   // namespace f4m_140f55150

// @f4 0x140f552f0
// FleePackage::SetTeleportDoor   fleepackage.cpp:254
namespace f4m_140f55300 {
extern int BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(int* out);

struct Obj_140f55300 {
    char pad[0x28];
    uint32_t flags;
};

struct Holder_140f55300 {
    char pad[0xF0];
    int value;
    void FleePackage_SetTeleportDoor(Obj_140f55300* obj);
};
void Holder_140f55300::FleePackage_SetTeleportDoor(Obj_140f55300* obj) {
    int v;
    if (obj && (obj->flags & 0x3ff) == 0) {
        v = BSUntypedPointerHandle_hNull;
    } else {
        BSPointerHandleManagerInterface_CreateHandle(&v);
    }
    value = v;
}
}   // namespace f4m_140f55300

// @f4 0x140f55530
// FleePackage::SaveGame   fleepackage.cpp:562
namespace f4m_140f55540 {
// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct ObjectRefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline ObjectRefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    ObjectRefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: symbol map (BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>)
class ObjectRefHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ObjectRefHandle& operator[](uint32_t index) const { return static_cast<ObjectRefHandle*>(data)[index]; }
};

// src: PC_PDB_2019 (TESPackage)
class TESPackage : public TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad20[0xc8 - 0x20];
};

// src: PC_PDB_2019 (FleePackage)
class FleePackage : public TESPackage
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    // src: reasoned name (saves the form ID of the reference behind a handle)
    static void SaveRef(BGSSaveFormBuffer* buffer, const ObjectRefHandle& handle)
    {
        ObjectRefPointer ref = LookupRef(handle);
        buffer->SaveFormID(ref.m_pointer, 0);
        if (ref.m_pointer)
            ref.m_pointer->DecRefCount();
    }

    ObjectRefHandleArray AvoidRefsA;        // c8
    NiPoint3 pFleePoint;                    // e0
    float fFleeTimer;                       // ec
    ObjectRefHandle hTeleportDoor;          // f0
    ObjectRefHandle hRefFleeTo;             // f4
    bool bEvaluatePoint;                    // f8
    bool bCombatMode;                       // f9
    bool bFleeSucceeded;                    // fa
    bool bknowstarget;                      // fb
    bool busehorse;                         // fc
};

// src: PC_PDB_2019 0x140f55540
void FleePackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESPackage::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bEvaluatePoint);
    apSaveGameBuffer->Write(bCombatMode);
    apSaveGameBuffer->Write(pFleePoint);
    apSaveGameBuffer->Write(fFleeTimer);
    apSaveGameBuffer->Write(bFleeSucceeded);
    apSaveGameBuffer->Write(bknowstarget);
    apSaveGameBuffer->Write(busehorse);
    SaveRef(apSaveGameBuffer, hTeleportDoor);
    SaveRef(apSaveGameBuffer, hRefFleeTo);
    const ObjectRefHandleArray* refs = &AvoidRefsA;
    const uint32_t count = refs ? AvoidRefsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveRef(apSaveGameBuffer, (*refs)[i]);
}
}   // namespace f4m_140f55540

// @f4 0x140f55810
// FleePackage::LoadGame   fleepackage.cpp:584
namespace f4m_140f55820 {
// src: checked FO4 Buffer field serialization reference; target offsets, array resize and element loop independently recovered.
struct Buffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID(unsigned*);unsigned BGSLoadGameBuffer_LoadVariableSizedValue();};struct Point{float x,y,z;};struct Array{unsigned* data;unsigned count,capacity;void BSTArray_SetSize(unsigned);};
struct Object{void* unk00;void* unk08;void* unk10;void* unk18;void* unk20;void* unk28;void* unk30;void* unk38;void* unk40;void* unk48;void* unk50;void* unk58;void* unk60;void* unk68;void* unk70;void* unk78;void* unk80;void* unk88;void* unk90;void* unk98;void* unka0;void* unka8;void* unkb0;void* unkb8;void* unkc0;Array array;void* unkD8;Point fieldE0;unsigned fieldEC,fieldF0,fieldF4;unsigned char fieldF8,fieldF9,fieldFA,fieldFB,fieldFC;void TESPackage_LoadGame(Buffer*);void FleePackage_LoadGame(Buffer*);};
void Object::FleePackage_LoadGame(Buffer* buffer){TESPackage_LoadGame(buffer);buffer->BGSLoadGameBuffer_LoadDataEndian(&fieldF8,1,1);buffer->BGSLoadGameBuffer_LoadDataEndian(&fieldF9,1,1);buffer->BGSLoadGameBuffer_LoadDataEndian(&fieldE0,12,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&fieldEC,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&fieldFA,1,1);buffer->BGSLoadGameBuffer_LoadDataEndian(&fieldFB,1,1);buffer->BGSLoadGameBuffer_LoadDataEndian(&fieldFC,1,1);buffer->BGSLoadGameBuffer_LoadFormID(&fieldF0);buffer->BGSLoadGameBuffer_LoadFormID(&fieldF4);unsigned n=buffer->BGSLoadGameBuffer_LoadVariableSizedValue();array.BSTArray_SetSize(n);for(unsigned i=0;i<n;++i)buffer->BGSLoadGameBuffer_LoadFormID(&array.data[i]);}
}   // namespace f4m_140f55820

// @f4 0x140f55970
// <lambda_eaee3ad7d9aae565b35584dba8b68536>::operator()   aiprocess.h:1380
namespace f4m_140f55980 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_eaee3ad7_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140f55980

// @f4 0x140f559a0
// <lambda_8ad563ef60bd954166ce57bf1e834198>::operator()   aiprocess.h:1395
namespace f4m_140f559b0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_8ad563ef_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140f559b0

// @f4 0x140f55cb0
// <lambda_741ba3c72ff1bd8b52b6f7519e7fc694>::operator()   fleepackage.cpp:503
namespace f4m_140f55cc0 {
// Handle-counted base of a reference: the low ten bits of refCount count the strong references.
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR {
    virtual ~TESObjectREFR();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual void UnkB2();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void UnkB7();
    virtual void UnkB8();
    virtual void UnkB9();
    virtual void UnkBA();
    virtual void UnkBB();
    virtual void UnkBC();
    virtual void UnkBD();
    virtual void UnkBE();
    virtual void UnkBF();
    virtual bool IsDead(bool notEssential);

    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    BSHandleRefObject handleRef;

    bool IsDeleted() const { return (flags >> 5) & 1; }
};

struct RefPointer {
    TESObjectREFR* object;
};

struct Timestamp {
    float seconds;
};

struct TrackedData {
    Timestamp GetLastSeen() const { return *reinterpret_cast<const Timestamp*>(reinterpret_cast<const uint8_t*>(this) + 0x44); }
};

struct ActorOwner {
    bool IsEnabled() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xf9) != 0; }
};

struct Tracker;

extern float AITimer_fTimer;
void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t& handle, RefPointer& reference);
TrackedData* Actor_RequestDetectionState(Tracker* tracker, TESObjectREFR* actor, uint32_t kind);

struct StaleActorCheck {
    ActorOwner* owner;
    Tracker* tracker;
    const float* maxAge;

    int lambda_741ba3c7_op_call(const uint32_t& handle, bool& stale);
};

int StaleActorCheck::lambda_741ba3c7_op_call(const uint32_t& handle, bool& stale)
{
    RefPointer reference = {0};
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, reference);
    TESObjectREFR* ref = reference.object;
    stale = !ref || ref->IsDead(false) || ref->IsDeleted();
    if (!stale && owner->IsEnabled()) {
        TESObjectREFR* actor = ref->formType == 0x41 ? ref : 0;
        if (actor) {
            TrackedData* data = Actor_RequestDetectionState(tracker, actor, 3);
            if (data) {
                Timestamp lastSeen = data->GetLastSeen();
                stale = AITimer_fTimer - lastSeen.seconds > *maxAge;
            }
        } else {
            stale = true;
        }
    }
    if (ref)
        ref->handleRef.DecRefHandle();
    return 1;
}
}   // namespace f4m_140f55cc0

// @f4 0x140f55db0
// <lambda_de502824523905a90720c8ef44f47a5d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f55dc0 {
struct ReferenceRegistry {};
struct ObjectReference;

struct ReferenceManager
{
    uintptr_t managerState[64];
    ReferenceRegistry registry;
};

extern ReferenceManager* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(ReferenceRegistry* registry, ObjectReference* reference, uint32_t group);

struct ReferenceVisitor
{
    uint32_t group;

    bool lambda_de502824_op_call(ObjectReference* const& entry) const;
};

bool ReferenceVisitor::lambda_de502824_op_call(ObjectReference* const& entry) const
{
    if (entry)
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->registry, entry, group);
    return false;
}
}   // namespace f4m_140f55dc0

// @f4 0x140f55e30
// <lambda_b15994cacb696462c823453091d5acfb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f55e40 {
struct Item;

struct Registry {
    void BSResource_Streamer_RescheduleEntry_3(Item* item, uint32_t value);
};

struct Manager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    Registry registry;
};

extern Manager* DAT_1438ccfd0;

// Visits items and records each one with the visitor's value.
struct RecordVisitor {
    bool lambda_b15994ca_op_call(Item** item);

    uint32_t value;
};

// Records the item, when there is one, with the visitor's value in the manager's registry; always returns false so
// the walk goes on.
bool RecordVisitor::lambda_b15994ca_op_call(Item** item)
{
    Item* current = *item;
    if (current) {
        DAT_1438ccfd0->registry.BSResource_Streamer_RescheduleEntry_3(current, value);
    }
    return false;
}
}   // namespace f4m_140f55e40

// @f4 0x140f55ec0
// <lambda_a9ba16e0cbc7f745e12111ea1fc1bfc3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f55ed0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a9ba16e0_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f55ed0

// @f4 0x140f55ee0
// <lambda_a9ba16e0cbc7f745e12111ea1fc1bfc3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f55ef0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_a9ba16e0(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f55ef0

// @f4 0x140f55f30
// <lambda_30032062a8263634e772e36b90a9f9c2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f55f40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_30032062_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f55f40

// @f4 0x140f55f80
// <lambda_30032062a8263634e772e36b90a9f9c2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f55f90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_30032062(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f55f90

// @f4 0x140f56020
// <lambda_5217a6a1ed0bd052645a82317f426c11>::operator()   aiprocess.h:1441
namespace f4m_140f56030 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_5217a6a1_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f56030

// @f4 0x140f56060
// <lambda_9781e8c85aedad32c69dab2daa8bba94>::operator()   aiprocess.h:1453
namespace f4m_140f56070 {
void BSTArray_Add_2(void* apArg1);

int lambda_9781e8c8_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140f56070

// @f4 0x140f560a0
// <lambda_528704a549ff249d58b954e17beb4db5>::operator()   aiprocess.h:1441
namespace f4m_140f560b0 {
struct Form_140f560b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f560b0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140f560b0** form);

struct Functor_140f560b0
{
    const uint8_t* formType;
    Collector_140f560b0** collector;

    uint32_t operator()(Form_140f560b0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_528704a5_op_call(Functor_140f560b0* self, Form_140f560b0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f560b0

// @f4 0x140f560d0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_41e3272f1f56f0340fab86ef8250fa28> >   bstarray.h:614
namespace f4m_140f560e0 {
extern "C" int lambda_41e3272f_op_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_140f560e0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_140f560e0 {
    uint32_t* ptr;
    UInt32EndIter_140f560e0(const UInt32Array_140f560e0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_140f560e0() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_140f560e0::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_140f560e0(this).ptr && result == 1) {
        removeItem = false;
        result = lambda_41e3272f_op_call(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140f560e0

// @f4 0x140f56240
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_741ba3c72ff1bd8b52b6f7519e7fc694> >   bstarray.h:614
namespace f4m_140f56250 {
extern "C" int lambda_741ba3c7_op_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_140f56250 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_140f56250 {
    uint32_t* ptr;
    UInt32EndIter_140f56250(const UInt32Array_140f56250* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_140f56250() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_140f56250::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_140f56250(this).ptr && result == 1) {
        removeItem = false;
        result = lambda_741ba3c7_op_call(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140f56250

// @f4 0x140f563b0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_9205c370d64fcd64ccb339ac30703676> >   bstarray.h:614
namespace f4m_140f563c0 {
extern "C" int lambda_9205c370_op_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_140f563c0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_140f563c0 {
    uint32_t* ptr;
    UInt32EndIter_140f563c0(const UInt32Array_140f563c0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_140f563c0() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_140f563c0::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_140f563c0(this).ptr && result == 1) {
        removeItem = false;
        result = lambda_9205c370_op_call(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140f563c0

// @f4 0x140f56520
// FleePackage::`scalar deleting destructor'
namespace f4m_140f56530 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class FleePackage;

void FleePackage_dtor(FleePackage* object);  // FleePackage's destructor

// src: RTTI (slot 0 of FleePackage's vtable, .?AVFleePackage@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FleePackage* object, unsigned int flags)
{
    FleePackage_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f56530

// @f4 0x140f565f0
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140f56600 {
struct BSPathingAvoidNode;  // BSPathingAvoidNode
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPathingAvoidNodeArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 36  /* sizeof(BSPathingAvoidNode) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 36  /* sizeof(BSPathingAvoidNode) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140f56600

// @f4 0x142ab1d00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab1d10 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ab1d10

// @f4 0x142ab1d30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab1d40 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab1d40

// @f4 0x142ab1d40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab1d50 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab1d50

// @f4 0x142ab1d50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab1d60 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab1d60

// @f4 0x142ab1d60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab1d70 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab1d70

// @f4 0x142ab1d70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab1d80 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab1d80

// @f4 0x142ab1d80
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab1d90 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab1d90

// @f4 0x142ab1da0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab1db0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab1db0

// @f4 0x142ab1dc0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab1dd0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab1dd0

// @f4 0x142ab1dd0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab1de0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab1de0

// @f4 0x142ab1df0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab1e00 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab1e00

// @f4 0x142ab1e10
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab1e20 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab1e20

// @f4 0x142ab1e30
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab1e40 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab1e40

// @f4 0x142ab1e50
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab1e60 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab1e60

// @f4 0x142ab1e70
// `dynamic initializer for 'spstaticTeleportDoor''   fleepackage.cpp:41
namespace f4m_142ab1e80 {
void atexit_f(void (*)());
void destroy_spstaticTeleportDoor();

void init_spstaticTeleportDoor()
{
    atexit_f(destroy_spstaticTeleportDoor);
}
}   // namespace f4m_142ab1e80

// @f4 0x142ab1e80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab1e90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad4724;
extern float DAT_145ad4728;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad4724 = fBS2HkScaleSC_f;
    DAT_145ad4728 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab1e90

// @f4 0x142ab1eb0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab1ec0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad4714;
extern float DAT_145ad4718;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad4714 = fHk2BSScaleSC;
    DAT_145ad4718 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab1ec0

// @f4 0x142be6780
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be6790 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be6790() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be6790

// @f4 0x142be67e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be67f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be67f0

// @f4 0x142be67f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be6800 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be6800

// @f4 0x142be6800
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be6810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be6810

// @f4 0x142be6810
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be6820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be6820

// @f4 0x142be6820
// `dynamic atexit destructor for 'spstaticTeleportDoor''
namespace f4m_142be6830 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> spstaticTeleportDoor_f;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void destroy_spstaticTeleportDoor()
{
    spstaticTeleportDoor_f.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142be6830
