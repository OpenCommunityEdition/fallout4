#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x1401f4000
// Workshop::RegisterForPowerOff   workshop.cpp:16766
namespace f4m_1401f4010 {
struct Object;
struct Owner;
Owner* Workshop_QSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForPowerOff(Object* object)
{
    BSTEventSource_RegisterSink(Workshop_QSource(object), object);
}
}   // namespace f4m_1401f4010

// @f4 0x1401f4030
// Workshop::UnregisterForPowerOff   workshop.cpp:16773
namespace f4m_1401f4040 {
struct Object;
struct Owner;
Owner* Workshop_QSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForPowerOff(Object* object)
{
    BSTEventSource_UnregisterSink(Workshop_QSource(object), object);
}
}   // namespace f4m_1401f4040

// @f4 0x1401f4060
// Workshop::RegisterForBuildableAreaEvent   workshop.cpp:16780
namespace f4m_1401f4070 {
struct Object;
struct Owner;
Owner* Workshop_QSource_2(Object* object);
void BSTEventSource_RegisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForBuildableAreaEvent(Object* object)
{
    BSTEventSource_RegisterSink_2(Workshop_QSource_2(object), object);
}
}   // namespace f4m_1401f4070

// @f4 0x1401f4090
// Workshop::UnregisterForBuildableAreaEvent   workshop.cpp:16787
namespace f4m_1401f40a0 {
struct Object;
struct Owner;
Owner* Workshop_QSource_2(Object* object);
void BSTEventSource_UnregisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForBuildableAreaEvent(Object* object)
{
    BSTEventSource_UnregisterSink_2(Workshop_QSource_2(object), object);
}
}   // namespace f4m_1401f40a0

// @f4 0x1401f40c0
// Workshop::RegisterForPickRefChangeEvent   workshop.cpp:16794
namespace f4m_1401f40d0 {
struct Object;
struct Owner;
Owner* Workshop_QSource_3(Object* object);
void BSTEventSource_RegisterSink_3(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForPickRefChangeEvent(Object* object)
{
    BSTEventSource_RegisterSink_3(Workshop_QSource_3(object), object);
}
}   // namespace f4m_1401f40d0

// @f4 0x1401f40f0
// Workshop::UnregisterForPickRefChangeEvent   workshop.cpp:16801
namespace f4m_1401f4100 {
struct Object;
struct Owner;
Owner* Workshop_QSource_3(Object* object);
void BSTEventSource_UnregisterSink_3(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForPickRefChangeEvent(Object* object)
{
    BSTEventSource_UnregisterSink_3(Workshop_QSource_3(object), object);
}
}   // namespace f4m_1401f4100

// @f4 0x1401f4120
// Workshop::RegisterForItemScrappedEvent   workshop.cpp:16808
namespace f4m_1401f4130 {
struct Object;
struct Owner;
Owner* Workshop_QSource_4(Object* object);
void BSTEventSource_RegisterSink_4(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemScrappedEvent(Object* object)
{
    BSTEventSource_RegisterSink_4(Workshop_QSource_4(object), object);
}
}   // namespace f4m_1401f4130

// @f4 0x1401f4150
// Workshop::UnregisterForItemScrappedEvent   workshop.cpp:16815
namespace f4m_1401f4160 {
struct Object;
struct Owner;
Owner* Workshop_QSource_4(Object* object);
void BSTEventSource_UnregisterSink_4(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemScrappedEvent(Object* object)
{
    BSTEventSource_UnregisterSink_4(Workshop_QSource_4(object), object);
}
}   // namespace f4m_1401f4160

// @f4 0x1401f4180
// Workshop::RegisterForWorkshopModeEvent   workshop.cpp:16824
namespace f4m_1401f4190 {
struct Object;
struct Owner;
Owner* Workshop_QSource_5(Object* object);
void BSTEventSource_RegisterSink_5(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForWorkshopModeEvent(Object* object)
{
    BSTEventSource_RegisterSink_5(Workshop_QSource_5(object), object);
}
}   // namespace f4m_1401f4190

// @f4 0x1401f41b0
// Workshop::UnregisterForWorkshopModeEvent   workshop.cpp:16833
namespace f4m_1401f41c0 {
struct Object;
struct Owner;
Owner* Workshop_QSource_5(Object* object);
void BSTEventSource_UnregisterSink_5(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForWorkshopModeEvent(Object* object)
{
    BSTEventSource_UnregisterSink_5(Workshop_QSource_5(object), object);
}
}   // namespace f4m_1401f41c0

// @f4 0x1401f41e0
// Workshop::RegisterForPlacementStatusEvent   workshop.cpp:16843
namespace f4m_1401f41f0 {
struct Object;
struct Owner;
Owner* Workshop_QSource_6(Object* object);
void BSTEventSource_RegisterSink_6(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForPlacementStatusEvent(Object* object)
{
    BSTEventSource_RegisterSink_6(Workshop_QSource_6(object), object);
}
}   // namespace f4m_1401f41f0

// @f4 0x1401f4210
// Workshop::UnregisterForPlacementStatusEvent   workshop.cpp:16852
namespace f4m_1401f4220 {
struct Object;
struct Owner;
Owner* Workshop_QSource_6(Object* object);
void BSTEventSource_UnregisterSink_6(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForPlacementStatusEvent(Object* object)
{
    BSTEventSource_UnregisterSink_6(Workshop_QSource_6(object), object);
}
}   // namespace f4m_1401f4220

// @f4 0x1401f44c0
// Workshop::HandleReferenceEvent   workshop.cpp:6388
#pragma push_macro("BSExtraData_1401f44d0")
#pragma push_macro("BSPointerHandle_1401f44d0")
#pragma push_macro("BSReadWriteLock_1401f44d0")
#pragma push_macro("BSTArray_1401f44d0")
#pragma push_macro("BSUntypedPointerHandle_1401f44d0")
#pragma push_macro("BaseExtraList_1401f44d0")
#pragma push_macro("ExtraDataList_1401f44d0")
#pragma push_macro("GridIter_1401f44d0")
#pragma push_macro("PowerGrid_1401f44d0")
#pragma push_macro("ReadGuard_1401f44d0")
#pragma push_macro("ReferenceHandle_1401f44d0")
#pragma push_macro("TESObjectREFR_1401f44d0")
#pragma push_macro("WorkshopState_1401f44d0")
namespace f4m_1401f44d0 {
// addr: 0x1401f44d0
// src: public symbol, PC_PDB_2019 0x1401f44d0

#define BSReadWriteLock_1401f44d0 BSReadWriteLock
#define BaseExtraList_1401f44d0 BaseExtraList
#define BSExtraData_1401f44d0 BSExtraData
#define PowerGrid_1401f44d0 PowerGrid
#define GridIter_1401f44d0 GridIter
#define ExtraDataList_1401f44d0 ExtraDataList
#define WorkshopState_1401f44d0 WorkshopState
#define BSUntypedPointerHandle_1401f44d0 BSUntypedPointerHandle
#define BSPointerHandle_1401f44d0 BSPointerHandle
#define ReferenceHandle_1401f44d0 ReferenceHandle
#define BSTArray_1401f44d0 BSTArray
#define TESObjectREFR_1401f44d0 TESObjectREFR
#define ReadGuard_1401f44d0 ReadGuard

class PowerGrid_1401f44d0;

class BSReadWriteLock_1401f44d0 {
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
    uint32_t value;
};

class BSExtraData_1401f44d0;

class BaseExtraList_1401f44d0 {
public:
    // src: PC_PDB_2019 0x140080680
    BSExtraData_1401f44d0* GetExtraData(unsigned char aType) const;
    char storage[0x18];
};

// A pointer-like cursor over the power-grid list held by the extra data.
class GridIter_1401f44d0 {
public:
    PowerGrid_1401f44d0** p;
    GridIter_1401f44d0(PowerGrid_1401f44d0** ap) : p(ap) {}
    PowerGrid_1401f44d0* operator*() const { return *p; }
    GridIter_1401f44d0& operator++() { ++p; return *this; }
    bool operator!=(const GridIter_1401f44d0& o) const { return p != o.p; }
};

// src: PC_PDB_2019 0x140080680
class BSExtraData_1401f44d0 {
public:
    char pad0[0x20];
    PowerGrid_1401f44d0** items;
    char pad1[8];
    uint32_t count;
    GridIter_1401f44d0 begin() const { PowerGrid_1401f44d0** r = 0; if (count) r = items; return GridIter_1401f44d0(r); }
    GridIter_1401f44d0 end() const { PowerGrid_1401f44d0** r = 0; if (count) r = items + count; return GridIter_1401f44d0(r); }
};

class ExtraDataList_1401f44d0 {
public:
    char pad0[8];
    BaseExtraList_1401f44d0 data;
    BSReadWriteLock_1401f44d0 lock;
};

class WorkshopState_1401f44d0 {
public:
    char pad0[0x360];
    uint32_t flags;
};

template <int A, int B>
class BSUntypedPointerHandle_1401f44d0 {
public:
    uint32_t bits;
};

class TESObjectREFR_1401f44d0;

template <class T, class U>
class BSPointerHandle_1401f44d0 {
public:
    BSPointerHandle_1401f44d0() {}
    BSPointerHandle_1401f44d0(const BSPointerHandle_1401f44d0&) {}
    uint32_t raw;
    uint32_t salt;
};

typedef BSPointerHandle_1401f44d0<TESObjectREFR_1401f44d0, BSUntypedPointerHandle_1401f44d0<21, 5> > ReferenceHandle_1401f44d0;

template <class T, class U>
class BSTArray_1401f44d0 {
public:
    char storage[32];
};

template <class T, class U>
unsigned int AddUnique(BSTArray_1401f44d0<T, U>& aArray, const T& aValue);

class TESObjectREFR_1401f44d0 {
public:
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void updateRefs(unsigned int) = 0;

    char pad0[0x100 - 8];
    ExtraDataList_1401f44d0* spExtraList;

    // src: PC_PDB_2019 0x140411410
    ReferenceHandle_1401f44d0 GetHandle();
};

extern WorkshopState_1401f44d0* pSaveLoadGame;
extern BSReadWriteLock_1401f44d0 Workshop_RecalculateResourcesALock;
extern BSTArray_1401f44d0<ReferenceHandle_1401f44d0, BSTArrayHeapAllocator> Workshop_RecalculateResourcesA;
extern int DAT_1458e0788;
extern float Workshop_RecalculateResourcesTimer;

// src: PC_PDB_2019 0x140210480
extern "C" int lambda_9dd53f43_op_call(TESObjectREFR_1401f44d0** aRef, PowerGrid_1401f44d0* aGrid);

namespace TerminalUtils {
// src: PC_PDB_2019 0x140204610
void EstablishTerminalLinks(TESObjectREFR_1401f44d0& aRef);
}

namespace Workshop {

// Holds the read lock while the extra data is consulted.
class ReadGuard_1401f44d0 {
public:
    BSReadWriteLock_1401f44d0* pLock;
};

// src: public symbol, PC_PDB_2019 0x1401f44d0
void Workshop_HandleReferenceEvent(TESObjectREFR_1401f44d0& arWorkshop, TESObjectREFR_1401f44d0& arReference, bool aDeactivated);

}

// src: public symbol, PC_PDB_2019 0x1401f44d0
void Workshop::Workshop_HandleReferenceEvent(TESObjectREFR_1401f44d0& arWorkshop, TESObjectREFR_1401f44d0& arReference, bool aDeactivated)
{
    ExtraDataList_1401f44d0* extras = arWorkshop.spExtraList;
    ReadGuard_1401f44d0 guard = { &extras->lock };
    guard.pLock->LockForRead();
    BSExtraData_1401f44d0* extra = extras->data.GetExtraData(0xBF);
    if (guard.pLock)
        guard.pLock->UnlockRead();

    if (extra && !((static_cast<unsigned char>(pSaveLoadGame->flags >> 1)) & 1)) {
        TESObjectREFR_1401f44d0* ref = &arReference;
        GridIter_1401f44d0 it = extra->begin();
        GridIter_1401f44d0 end = extra->end();
        for (; it != end; ++it) {
            if (!lambda_9dd53f43_op_call(&ref, *it))
                break;
        }
    }

    arWorkshop.updateRefs(0x200);

    Workshop_RecalculateResourcesALock.LockForWrite();
    if (DAT_1458e0788 == 0)
        Workshop_RecalculateResourcesTimer = 0.5f;
    AddUnique(Workshop_RecalculateResourcesA, arWorkshop.GetHandle());
    Workshop_RecalculateResourcesALock.UnlockWrite();

    TerminalUtils::EstablishTerminalLinks(arWorkshop);
}
}   // namespace f4m_1401f44d0
#pragma pop_macro("BSExtraData_1401f44d0")
#pragma pop_macro("BSPointerHandle_1401f44d0")
#pragma pop_macro("BSReadWriteLock_1401f44d0")
#pragma pop_macro("BSTArray_1401f44d0")
#pragma pop_macro("BSUntypedPointerHandle_1401f44d0")
#pragma pop_macro("BaseExtraList_1401f44d0")
#pragma pop_macro("ExtraDataList_1401f44d0")
#pragma pop_macro("GridIter_1401f44d0")
#pragma pop_macro("PowerGrid_1401f44d0")
#pragma pop_macro("ReadGuard_1401f44d0")
#pragma pop_macro("ReferenceHandle_1401f44d0")
#pragma pop_macro("TESObjectREFR_1401f44d0")
#pragma pop_macro("WorkshopState_1401f44d0")

// @f4 0x1401f45e0
// Workshop::HandleReferenceDestructionEvent   workshop.cpp:6433
namespace f4m_1401f45f0 {
struct ActorValueInfo;

struct ActorValue
{
    uint8_t pad00[0x340];
    ActorValueInfo* powerGenerated; // +0x340
    ActorValueInfo* powerRequired;  // +0x348
};

struct ActorValueOwner
{
    virtual ~ActorValueOwner();
    virtual void Unk01();
    virtual void Unk02();
    virtual float GetValue(const ActorValueInfo* apValue) const; // +0x18
};

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& arOther) : handle(arOther.handle) {}
};

struct TESObjectREFR
{
    uint8_t pad00[0x58];
    ActorValueOwner avOwner; // +0x58

    float GetActorValue(const ActorValueInfo* apValue) const
    {
        return avOwner.GetValue(apValue);
    }

    ObjectRefHandle TESObjectREFR_GetHandle(); // GetHandle
};

struct ScriptEventItem
{
    uint8_t pad00[0x16c];
    uint32_t flags; // +0x16c
    uint32_t state; // +0x170

    bool IsFlag1() const
    {
        return (static_cast<uint8_t>(flags >> 1) & 1) != 0;
    }
};

template <class T>
struct HeapAllocator
{
    T* data;
    uint32_t capacity;
};

template <class T>
struct SimpleArray
{
    HeapAllocator<T> allocator;
    uint32_t size;

    T* begin()
    {
        T* p = 0;
        if (size)
            p = allocator.data;
        return p;
    }

    T* end()
    {
        T* p = 0;
        if (size)
            p = allocator.data + size;
        return p;
    }
};

struct DestructionFunctor
{
    TESObjectREFR& reference;
    bool& destroyed;
    bool& repaired;

    DestructionFunctor(TESObjectREFR& arRef, bool& abDestroyed, bool& abRepaired)
        : reference(arRef), destroyed(abDestroyed), repaired(abRepaired)
    {
    }

    int32_t lambda_73807de3_op_call(ScriptEventItem* apItem) const;
};

struct DataHandler
{
    uint8_t pad00[0x998];
    SimpleArray<ScriptEventItem*> items; // +0x998, size at +0x9a8

    template <class F>
    void ForEachItem(const F& func)
    {
        for (ScriptEventItem* item : items)
        {
            if (item && item->state == 9 && !item->IsFlag1())
            {
                if (func.lambda_73807de3_op_call(item) == 0)
                    break;
            }
        }
    }
};

struct BSReadWriteLock
{
    uint32_t writerThread;
    volatile uint32_t lockCount;

    void BSReadWriteLock_LockForWrite(); // LockForWrite
    void BSReadWriteLock_UnlockWrite(); // UnlockWrite
};

extern DataHandler* DAT_1458cf080;
extern BSReadWriteLock Workshop_RecalculateResourcesALock;
extern SimpleArray<ObjectRefHandle> Workshop_RecalculateResourcesA;
extern float Workshop_RecalculateResourcesTimer;
extern float DAT_1436dc158;

extern void Workshop_HandleReferenceEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arReference, bool abDestroyed);
extern ActorValue& BSTSingletonImplicit_QInstance();
extern void Workshop_CalculatePowerRating(const TESObjectREFR& arWorkshop);
extern uint32_t AddUnique_f(SimpleArray<ObjectRefHandle>& arArray, const ObjectRefHandle& arHandle);

namespace Workshop
{
// src: PC_PDB_2019 0x1401f45f0
void HandleReferenceDestructionEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arReference, bool aDestroyed, bool aRepaired)
{
    DataHandler* dh = DAT_1458cf080;
    dh->ForEachItem(DestructionFunctor(arReference, aDestroyed, aRepaired));

    Workshop_HandleReferenceEvent(arWorkshop, arReference, aDestroyed);

    if (arReference.GetActorValue(BSTSingletonImplicit_QInstance().powerGenerated) > 0.0f ||
        arReference.GetActorValue(BSTSingletonImplicit_QInstance().powerRequired) > 0.0f)
    {
        Workshop_CalculatePowerRating(arWorkshop);
        Workshop_RecalculateResourcesALock.BSReadWriteLock_LockForWrite();
        if (Workshop_RecalculateResourcesA.size == 0)
        {
            Workshop_RecalculateResourcesTimer = DAT_1436dc158;
        }
        AddUnique_f(Workshop_RecalculateResourcesA, arWorkshop.TESObjectREFR_GetHandle());
        Workshop_RecalculateResourcesALock.BSReadWriteLock_UnlockWrite();
    }
}
} // namespace Workshop
}   // namespace f4m_1401f45f0

// @f4 0x1401f4740
// Workshop::AutoItemRecipeMaps::AutoItemRecipeMaps   workshop.cpp:7562
namespace f4m_1401f4750 {
void Workshop_InitItemRecipeMaps(void* apThis);

void* Workshop_AutoItemRecipeMaps_ctor(void* apThis)
{
	Workshop_InitItemRecipeMaps(apThis);
	return apThis;
}
}   // namespace f4m_1401f4750

// @f4 0x1401f4770
// Workshop::HasRecipe   workshop.cpp:7928
namespace f4m_1401f4780 {
// Resolves the object for the given owner.  src: traced callee
extern "C" void* TESObjectREFR_GetOriginalObjectReference(void* self);

// The resolved object's flag byte.  src: reasoned name
struct Resolved {
    uint8_t m_pad00[0x18];
    uint8_t m_ucFlags18;   // +0x18
};

// The owner object.  src: reasoned name
struct Owner {
    uint8_t m_pad00[0x1a];
    uint8_t m_ucKind1a;   // +0x1a
    uint8_t m_pad1b[0xc5];
    Resolved* m_pFieldE0;   // +0xe0
};

// Returns the low flag bit of the resolved object.  src: reasoned name
uint8_t Workshop_HasRecipe(Owner* self)
{
    Owner* pKind = (self->m_ucKind1a == 0x41) ? self : 0;
    Resolved* pResolved = pKind ? (Resolved*)TESObjectREFR_GetOriginalObjectReference(self) : self->m_pFieldE0;

    bool bInverse = !(bool)(pResolved->m_ucFlags18 & 1);
    return (uint8_t)!bInverse;
}
}   // namespace f4m_1401f4780

// @f4 0x1401f4950
// Workshop::IsReferenceWithinBuildableArea   workshop.cpp:11454
namespace f4m_1401f4960 {
class TESWorldSpace;
class NiPoint3;
class TESObjectCELL {
public:
    TESWorldSpace* GetWorldSpace() const {
        const uint16_t flags = *reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + 0x40);
        return flags & 1 ? 0 : *reinterpret_cast<TESWorldSpace* const*>(reinterpret_cast<const char*>(this) + 0xc8);
    }
    bool InSameSpace(const TESObjectCELL* other) const {
        const TESWorldSpace* otherWorld = other ? other->GetWorldSpace() : 0;
        const TESWorldSpace* world = GetWorldSpace();
        bool sameSpace = false;
        if (world)
            sameSpace = world == otherWorld;
        else
            sameSpace = !otherWorld && this == other;
        return sameSpace;
    }
};
class TESObjectREFR {
public:
    const TESObjectCELL* ParentCell() const {
        return *reinterpret_cast<TESObjectCELL* const*>(reinterpret_cast<const char*>(this) + 0xb8);
    }
    const NiPoint3& Position() const {
        return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const char*>(this) + 0xd0);
    }
};
namespace Workshop {
    bool IsLocationWithinBuildableArea(const TESObjectREFR&, const NiPoint3&);

    // src: PC_PDB_2019 0x1401f4960
    bool IsReferenceWithinBuildableArea(const TESObjectREFR& workshop, const TESObjectREFR& reference)
    {
        const TESObjectCELL* cell = reference.ParentCell();
        bool inArea = false;
        if (!cell || cell->InSameSpace(workshop.ParentCell()))
            inArea = IsLocationWithinBuildableArea(workshop, reference.Position());
        return inArea;
    }
}
}   // namespace f4m_1401f4960

// @f4 0x1401f49c0
// Workshop::WorkshopCanSelectRef   workshop.cpp:7640
namespace f4m_1401f49d0 {
// Base form fields used here.
struct BaseForm
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
};

struct ObjectReference
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t reserved1b[0xc5];
    BaseForm* baseForm;
};

// One slot of the form-ID set; an unused slot has no next pointer.
struct FormIDEntry
{
    uint32_t formID;
    FormIDEntry* next;
};

extern uint32_t DAT_1436dbd84;     // capacity of the excluded form-ID set
extern FormIDEntry* DAT_1436dbd90; // end-of-chain sentinel of the set
extern FormIDEntry* DAT_1436dbda0; // slots of the set

BaseForm* TESObjectREFR_GetOriginalObjectReference(ObjectReference* reference);
void BSCRC32_GenerateCRC(uint32_t* checksum, uint32_t key, uint32_t seed);

// Returns false when the reference's base form is in the excluded form-ID set.
bool Workshop_WorkshopCanSelectRef(ObjectReference* reference)
{
    ObjectReference* actor = reference->formType == 0x41 ? reference : 0;
    BaseForm* base;
    if (actor)
    {
        base = TESObjectREFR_GetOriginalObjectReference(reference);
    }
    else
    {
        base = reference->baseForm;
    }
    uint32_t formID = base->formID;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, formID, 0);
    if (DAT_1436dbda0)
    {
        FormIDEntry* entry = &DAT_1436dbda0[hash & (DAT_1436dbd84 - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->formID == formID)
                {
                    return false;
                }
                entry = entry->next;
            } while (entry && entry != DAT_1436dbd90);
        }
    }
    return true;
}
}   // namespace f4m_1401f49d0

// @f4 0x1401f4a50
// Workshop::WorkshopCanScrapRef   workshop.cpp:7808
namespace f4m_1401f4a60 {
struct BGSKeyword;
struct TESBoundObject;
struct TESObjectREFR;

extern unsigned __int64 DAT_1458dfb28;  // WorkshopNoScrapKeyword_DO.pForm  // src: PDB 1.10.155

extern "C"
{
    bool TESContainer_ContainerCanHoldForm(TESBoundObject* apForm);   // TESContainer::ContainerCanHoldForm  // src: PDB 1.10.155
    bool Workshop_HasRecipe(TESObjectREFR* arRef);     // Workshop::HasRecipe  // src: PDB 1.10.155
    void* ExtraDataList_GetExtraData(void* apExtraList, unsigned char aType);  // ExtraDataList::GetExtraData  // src: PDB 1.10.155
}

struct IKeywordFormBase  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, void* apArgument);  // src: PDB 1.10.155
};

struct REFRVtbl  // src: reasoned
{
    char pad0[0x5a8];
    TESBoundObject* (*IsProjectile)(TESObjectREFR* apSelf);  // src: PDB 1.10.155
};

struct TESBoundObject  // src: PDB 1.10.155
{
    char pad0[0x1a];
    unsigned char cFormType;  // src: PDB 1.10.155
    char pad1[0x158 - 0x1b];
    unsigned __int64 unk158;  // src: PDB 1.10.155
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    REFRVtbl* vtbl;                    // 0x00
    char pad08[0x50 - 0x08];
    IKeywordFormBase keywordForm;      // 0x50
    char pad58[0xe0 - 0x58];
    TESBoundObject* pObjectReference;  // 0xe0
    char padE8[0x100 - 0xe8];
    void* pExtraList;                  // 0x100
};

// Workshop::WorkshopCanScrapRef  // src: PDB 1.10.155
bool Workshop_WorkshopCanScrapRef(TESObjectREFR* arRef, bool aIgnoreInventory)
{
    TESBoundObject* pObject = arRef->pObjectReference;
    bool hasRecipe = false;
    if (pObject == nullptr)
        goto done;

    unsigned char cFormType = pObject->cFormType;
    bool formAllowed;
    switch (cFormType)
    {
    case 29:
    case 35:
    case 43:
        formAllowed = true;
        break;
    default:
        formAllowed = false;
        break;
    }

    bool noProjectile = arRef->vtbl->IsProjectile(arRef) == nullptr;
    bool canHold = TESContainer_ContainerCanHoldForm(arRef->pObjectReference);
    bool inventoryOk = canHold && noProjectile;

    if (DAT_1458dfb28 != 0)
    {
        if (arRef->keywordForm.HasKeyword(reinterpret_cast<BGSKeyword*>(DAT_1458dfb28), nullptr))
            goto done;
    }

    if (aIgnoreInventory)
    {
        if (inventoryOk)
            goto done;
    }
    else if (inventoryOk && !formAllowed)
    {
        goto done;
    }

    hasRecipe = Workshop_HasRecipe(arRef);
    if (!hasRecipe)
    {
        TESBoundObject* bound = arRef->pObjectReference;
        if (bound != nullptr && bound->cFormType == 0x23 && bound->unk158 != 0)
        {
            hasRecipe = true;
            goto done;
        }

        hasRecipe = false;
        if (inventoryOk && !aIgnoreInventory)
            hasRecipe = ExtraDataList_GetExtraData(arRef->pExtraList, 0x35) != nullptr;
    }

done:
    return hasRecipe;
}
}   // namespace f4m_1401f4a60

// @f4 0x1401f4b80
// Workshop::CollectScrapRewards   workshop.cpp:7848
namespace f4m_1401f4b90 {
uint64_t Workshop_FreeBuild();
uint64_t Workshop_ForEachScrapRewardItem(uint64_t, uint32_t, uint64_t);

uint64_t Workshop_CollectScrapRewards(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t callResult1 = Workshop_FreeBuild();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return callResult1;
    }
    outputValue1 = arg2;
    const uint64_t callResult2 = Workshop_ForEachScrapRewardItem(arg1, 0, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_1401f4b90

// @f4 0x1401f4bc0
// Workshop::IsScrappingBlocked   workshop.cpp:7655
namespace f4m_1401f4bd0 {
extern void *DAT_1458dfb28;
// src: reasoned — dispatches the embedded interface to the current global
// observer.
bool DispatchToCurrentObserver(void *object) {
  if (DAT_1458dfb28) {
    void *component = static_cast<uint8_t *>(object) + 0x50;
    typedef bool (*Dispatch)(void *, void *, uint32_t);
    Dispatch *methods = *static_cast<Dispatch **>(component);
    return methods[1](component, DAT_1458dfb28, 0);
  }
  return false;
}
}   // namespace f4m_1401f4bd0

// @f4 0x1401f4bf0
// Workshop::WorkshopCanCreateRef   workshop.cpp:8033
#pragma push_macro("REFERENCE_VIRTUAL_SLOT")
#pragma push_macro("REFERENCE_VIRTUAL_TEN")
namespace f4m_1401f4c00 {
class Actor;
class BGSKeyword;
class TBO_InstanceData;

enum FormType : uint8_t { kActorReference = 0x41, kFormList = 0x5e };

class TESForm {
public:
    virtual ~TESForm();
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* formData;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class TESBoundObject : public TESForm {};
class BSHandleRefObject {
protected:
    virtual ~BSHandleRefObject();
    long refCount;
};

template <class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T> class BSTEventSource {
    BSSpinLock lock;
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};
    SinkArray sinks, pendingRegisters, pendingUnregisters;
    bool notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

class IAnimationGraphManagerHolder {
protected:
    virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class TESObjectCELL;
struct OBJ_REFR {
    __m128 angles;
    __m128 position;
    TESBoundObject* objectReference;
};

#define REFERENCE_VIRTUAL_SLOT(n) virtual void UnmodeledVirtual##n();
#define REFERENCE_VIRTUAL_TEN(n) REFERENCE_VIRTUAL_SLOT(n##0) REFERENCE_VIRTUAL_SLOT(n##1) REFERENCE_VIRTUAL_SLOT(n##2) REFERENCE_VIRTUAL_SLOT(n##3) REFERENCE_VIRTUAL_SLOT(n##4) REFERENCE_VIRTUAL_SLOT(n##5) REFERENCE_VIRTUAL_SLOT(n##6) REFERENCE_VIRTUAL_SLOT(n##7) REFERENCE_VIRTUAL_SLOT(n##8) REFERENCE_VIRTUAL_SLOT(n##9)
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    REFERENCE_VIRTUAL_TEN(0) REFERENCE_VIRTUAL_TEN(1) REFERENCE_VIRTUAL_TEN(2)
    REFERENCE_VIRTUAL_TEN(3) REFERENCE_VIRTUAL_TEN(4) REFERENCE_VIRTUAL_TEN(5)
    REFERENCE_VIRTUAL_TEN(6) REFERENCE_VIRTUAL_TEN(7) REFERENCE_VIRTUAL_TEN(8)
    REFERENCE_VIRTUAL_TEN(9) REFERENCE_VIRTUAL_TEN(10) REFERENCE_VIRTUAL_TEN(11)
    REFERENCE_VIRTUAL_TEN(12) REFERENCE_VIRTUAL_TEN(13) REFERENCE_VIRTUAL_TEN(14)
    REFERENCE_VIRTUAL_TEN(15) REFERENCE_VIRTUAL_TEN(16) REFERENCE_VIRTUAL_TEN(17)
    virtual const Actor* GetActorReference() const;

    TESBoundObject* GetOriginalObjectReference() const;
    TESBoundObject* GetWorkshopBase() const {
        const TESObjectREFR* actorReference = formType == kActorReference ? this : 0;
        return actorReference ? GetOriginalObjectReference() : data.objectReference;
    }

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

#undef REFERENCE_VIRTUAL_TEN
#undef REFERENCE_VIRTUAL_SLOT

class TESContainer {
public:
    static bool ContainerCanHoldForm(const TESForm*);
};
class BGSListForm : public TESForm {
public:
    int GetItemIndex(const TESForm*) const;
};
class TESCondition {
public:
    bool IsTrue(TESObjectREFR* actionRef, TESObjectREFR* targetRef) const;

private:
    void* head;
};
class BGSSoundDescriptorForm;
class BGSPickupPutdownSounds {
protected:
    virtual ~BGSPickupPutdownSounds();
    BGSSoundDescriptorForm* pickupSound;
    BGSSoundDescriptorForm* putdownSound;
};
class TESDescription {
protected:
    virtual ~TESDescription();
    unsigned char descriptionData[0x10];
};
class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription {
public:
    void* pRequiredItemA;
    TESCondition Conditions;
    TESForm* pCreatedItem;
    BGSKeyword* pBenchKeyword;
};

extern TESObjectREFR* pPlayer;

namespace Workshop {
BGSConstructibleObject* GetRecipe(unsigned int formID);
unsigned int GetStoredItemCount(const TESForm& item);

// src: PC_PDB_2019 0x1401f4c00
bool WorkshopCanCreateRef(const TESObjectREFR* apWorkshop, const TESObjectREFR& arRef) {
    bool canCreate = false;
    const bool isNotActor = arRef.GetActorReference() == 0;
    if (!TESContainer::ContainerCanHoldForm(arRef.data.objectReference) || !isNotActor) {
        const TESForm* base = arRef.GetWorkshopBase();
        if (base) {
            const BGSConstructibleObject* recipe = GetRecipe(arRef.GetWorkshopBase()->formID);
            if (recipe && !recipe->IsDeleted() && recipe->pCreatedItem &&
                (!apWorkshop || apWorkshop->HasKeyword(recipe->pBenchKeyword, 0)) &&
                (GetStoredItemCount(*base) || recipe->Conditions.IsTrue(pPlayer, pPlayer))) {
                const TESForm* createdItem = recipe->pCreatedItem;
                canCreate = base == createdItem;
                if (!canCreate && createdItem && createdItem->formType == kFormList) {
                    canCreate = static_cast<const BGSListForm*>(createdItem)->GetItemIndex(base) >= 0;
                }
            }
        }
    }
    return canCreate;
}
}
}   // namespace f4m_1401f4c00
#pragma pop_macro("REFERENCE_VIRTUAL_SLOT")
#pragma pop_macro("REFERENCE_VIRTUAL_TEN")

// @f4 0x1401f4dc0
// Workshop::CanSelectPlacementRef   workshop.cpp:7979
namespace f4m_1401f4dd0 {
struct HandleRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long referenceCount;

    void Release()
    {
        uint32_t previous = _InterlockedExchangeAdd(&referenceCount, -1);
        if (((previous - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct WorldReference
{
    const void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
    HandleRefObject handle;
};

struct ReferenceHandle
{
    uint32_t id;
};

extern ReferenceHandle Workshop_hPlacementItem;
bool BSPointerHandleManagerInterface_GetSmartPointer(const ReferenceHandle* handle, WorldReference** result);
bool Workshop_WorkshopCanSelectRef(WorldReference* reference);

struct ResolvedReference
{
    WorldReference* pointer;

    ResolvedReference() : pointer(0) {}

    bool Matches() const
    {
        return pointer && Workshop_WorkshopCanSelectRef(pointer);
    }

    void Release() const
    {
        if (pointer)
            pointer->handle.Release();
    }
};

bool Workshop_CanSelectPlacementRef()
{
    ResolvedReference reference;
    BSPointerHandleManagerInterface_GetSmartPointer(&Workshop_hPlacementItem, &reference.pointer);
    ResolvedReference resolved = reference;
    bool result = resolved.Matches();
    resolved.Release();
    return result;
}
}   // namespace f4m_1401f4dd0
