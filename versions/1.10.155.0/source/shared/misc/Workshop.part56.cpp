#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14020a390
// Workshop::StartWorkshop   workshop.cpp:12117
namespace f4m_14020a3a0 {
// Enters workshop mode at a workbench: resets the workshop state, sets up the workshop input layer, stores the
// workbench handle, makes sure the workbench carries its workshop extra data, then notifies the workshop systems.

// Reference count shared by handle-addressable objects (vtable at +0, count at +8).
class BSHandleRefObject
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount; // 08
};

// The read/write lock guarding an extra data list.
struct BSReadWriteLock
{
    uint32_t writerThread; // 00
    uint32_t lockCount;    // 04
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock); // lock for read
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock); // unlock read
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock); // lock for write
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock); // unlock write

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : m_lock(lock) { BSReadWriteLock_LockForRead(m_lock); }
    ~BSAutoReadLock()
    {
        if (m_lock)
            BSReadWriteLock_UnlockRead(m_lock);
    }

private:
    BSReadWriteLock* m_lock;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : m_lock(lock) { BSReadWriteLock_LockForWrite(m_lock); }
    ~BSAutoWriteLock()
    {
        if (m_lock)
            BSReadWriteLock_UnlockWrite(m_lock);
    }

private:
    BSReadWriteLock* m_lock;
};

class BSExtraData;

struct BaseExtraList
{
    void* head;    // 00
    void* tail;    // 08
    void* presence; // 10
};

bool BaseExtraList_HasExtra(BaseExtraList* list, uint8_t type);
BSExtraData* BaseExtraList_AddExtra(BaseExtraList* list, BSExtraData* extra);

struct ExtraDataList
{
    void* vtable;           // 00
    BaseExtraList extra;    // 08
    BSReadWriteLock lock;   // 20
};

enum
{
    kExtraType_Workshop = 0xBF,
};

class TESForm
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D(uint32_t flag); // 68

    void* sourceFiles;        // 08
    uint32_t flags;           // 10
    uint32_t formID;          // 14
    uint16_t inGameFormFlags; // 18
    uint8_t formType;         // 1A
};

class ObjectRefHandle
{
public:
    ObjectRefHandle() : handle(0) {}

    uint32_t handle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    ObjectRefHandle TESObjectREFR_GetHandle();

    void* unk30;                // 30
    void* unk38;                // 38
    void* unk40;                // 40
    void* unk48;                // 48
    void* unk50;                // 50
    void* unk58;                // 58
    void* unk60;                // 60
    void* unk68;                // 68
    void* unk70;                // 70
    void* unk78;                // 78
    void* unk80;                // 80
    void* unk88;                // 88
    void* unk90;                // 90
    void* unk98;                // 98
    void* unkA0;                // A0
    void* unkA8;                // A8
    void* unkB0;                // B0
    void* unkB8;                // B8
    void* unkC0;                // C0
    void* unkC8;                // C8
    void* unkD0;                // D0
    void* unkD8;                // D8
    void* unkE0;                // E0
    void* unkE8;                // E8
    void* unkF0;                // F0
    void* unkF8;                // F8
    ExtraDataList* extraList;   // 100
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_object(0) {}
    NiPointer(T* object) : m_object(object)
    {
        if (m_object)
            m_object->IncRefCount();
    }
    NiPointer(const NiPointer& other) : m_object(other.m_object)
    {
        if (m_object)
            m_object->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_object)
            m_object->DecRefCount();
    }

    T* operator->() const { return m_object; }
    operator T*() const { return m_object; }

private:
    T* m_object;
};

// A BSTArray of the workshop's: heap block, then the element count.
struct WorkshopArray
{
    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

// The event sent when workshop mode starts or ends.
struct WorkshopModeEvent
{
    WorkshopModeEvent(TESObjectREFR* a_workshop, bool a_start) : workshop(a_workshop), start(a_start) {}

    NiPointer<TESObjectREFR> workshop; // 00
    bool start;                        // 08
};

// Sets a flag through a pointer for each item visited.
struct SetFlagFunctor
{
    explicit SetFlagFunctor(bool* a_flag) : flag(a_flag) {}

    bool* flag;
};

class WorkshopEventSource;

extern void* DAT_1458ceb28;
extern void* DAT_1458d0780;
extern void* Workshop_spInputLayer;
extern void* DAT_1458e0970;
extern bool Workshop_ExitSignaled;
extern bool Workshop_AllowReentryOnExit;
extern bool Workshop_bFirstPerson;
extern bool Workshop_ExpandActiveEditRequested;
extern bool Workshop_bEnabled;
extern bool DAT_146721f54;
extern bool Workshop_bEditMode;
extern float Workshop_BuildTimer;
extern float fPlayerOutsideBuildAreaTimer;
extern WorkshopArray Workshop_MovingStackedItemsA;
extern WorkshopArray Workshop_MovingStackedWiresA;
extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern ObjectRefHandle Workshop_hLastWorkshop;
extern float Workshop_PlacementItemTranslLS;
extern float DAT_1458dfe44;
extern float DAT_1458dfe48;
extern float NiPoint3_ZERO;
extern float DAT_145c08da8;
extern const float DAT_142c66a68;
extern char DAT_1438cc980;
extern int32_t DAT_1438cce00;

bool PlayerCamera_QCameraEquals(void* manager, bool enable);
void PlayerCamera_Force1stPerson(void* manager);
void PlayerCamera_SetAllowAutoVanityMode(void* manager, bool enable);
void VatsEffectControl_Enable(void* reference, bool enable);
void BSInputEnableManager_AllocateNewLayer(void* manager, void** layer, const char* name);
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t layerIndex, uint32_t flags, bool enable, int32_t context);
void Workshop_BuildWorkShopMenuNodeTree();
bool BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle& handle, NiPointer<TESObjectREFR>& reference);
void MemoryManager_UpdateInitState(void* memoryManager, int32_t* initState);
void* MemoryManager_Allocate(void* memoryManager, size_t size, uint32_t alignment, bool aligned);
BSExtraData* Workshop_ExtraData_ctor(void* memory);
void ExtraDataList_ForEachLinkedRefChild(ExtraDataList* list, SetFlagFunctor& functor, void* data);

// Runs the flag-setting visit over an extra data list.
inline void VisitSetFlag(ExtraDataList* list, bool* flag, void* data)
{
    SetFlagFunctor functor(flag);
    ExtraDataList_ForEachLinkedRefChild(list, functor, data);
}
void Workshop_CopyLinkedContainerContents(TESObjectREFR* workshop);
void Workshop_CreateSharedWorkshopContainer(TESObjectREFR* workshop);
void Workshop_Budget_Initialize(TESObjectREFR* workshop);
void WorkshopMenu_ShowWorkshopMenu();
void Workshop_CalculatePowerRating(TESObjectREFR* workshop);
void Workshop_RecalculateResources(TESObjectREFR* workshop);
WorkshopEventSource* Workshop_QSource();
void BSTEventSource_Notify(WorkshopEventSource* source, const WorkshopModeEvent& event);
void Workshop_CreatePhysicsForScrappableWorkshopReferences(NiPointer<TESObjectREFR>& workshop);

void Workshop_StartWorkshop(TESObjectREFR* workbench) throw()
{
    Workshop_ExitSignaled = false;
    Workshop_AllowReentryOnExit = false;
    Workshop_BuildTimer = 0.0f;
    Workshop_ExpandActiveEditRequested = false;
    Workshop_bFirstPerson = PlayerCamera_QCameraEquals(DAT_1458ceb28, false);
    PlayerCamera_Force1stPerson(DAT_1458ceb28);
    PlayerCamera_SetAllowAutoVanityMode(DAT_1458ceb28, false);

    if (Workshop_MovingStackedItemsA.allocator.data) {
        Workshop_MovingStackedItemsA.allocator.Deallocate();
        Workshop_MovingStackedItemsA.base.size = 0;
    }
    if (Workshop_MovingStackedWiresA.allocator.data) {
        Workshop_MovingStackedWiresA.allocator.Deallocate();
        Workshop_MovingStackedWiresA.base.size = 0;
    }

    VatsEffectControl_Enable(0, true);
    DAT_146721f54 = false;

    BSInputEnableManager_AllocateNewLayer(DAT_1458d0780, &Workshop_spInputLayer, "Workshop Input Layer");
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *static_cast<uint32_t*>(Workshop_spInputLayer), 0xFFFFFFFF, false, 2);
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x1, true, 2);
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x2, true, 2);
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x8, true, 2);
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x10, true, 2);
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x100, false, 2);
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x400, true, 2);

    Workshop_hCurrentWorkshop = workbench ? workbench->TESObjectREFR_GetHandle() : Workshop_hLastWorkshop;
    Workshop_BuildWorkShopMenuNodeTree();
    Workshop_hLastWorkshop = Workshop_hCurrentWorkshop;

    NiPointer<TESObjectREFR> workshop;
    BSPointerHandleManagerInterface_GetSmartPointer(Workshop_hCurrentWorkshop, workshop);
    workshop->Unk_0D(0x80000000);
    workshop->Unk_0D(0x200);

    bool hasWorkshopExtra;
    {
        ExtraDataList* list = workshop->extraList;
        BSAutoReadLock locker(&list->lock);
        hasWorkshopExtra = BaseExtraList_HasExtra(&list->extra, kExtraType_Workshop);
    }
    if (!hasWorkshopExtra) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        BSExtraData* extra = memory ? Workshop_ExtraData_ctor(memory) : 0;
        ExtraDataList* list = workshop->extraList;
        BSAutoWriteLock locker(&list->lock);
        BaseExtraList_AddExtra(&list->extra, extra);
    }

    bool flag = true;
    if (DAT_1458e0970) {
        VisitSetFlag(workshop->extraList, &flag, DAT_1458e0970);
    }

    Workshop_CopyLinkedContainerContents(workshop);
    Workshop_CreateSharedWorkshopContainer(workshop);
    Workshop_Budget_Initialize(workshop);
    WorkshopMenu_ShowWorkshopMenu();
    Workshop_CalculatePowerRating(workshop);
    Workshop_RecalculateResources(workshop);

    Workshop_bEditMode = true;
    Workshop_PlacementItemTranslLS = NiPoint3_ZERO;
    DAT_1458dfe48 = DAT_145c08da8;
    DAT_1458dfe44 = DAT_142c66a68;
    Workshop_bEnabled = true;
    fPlayerOutsideBuildAreaTimer = 0.0f;

    BSTEventSource_Notify(Workshop_QSource(), WorkshopModeEvent(workshop, true));
    Workshop_CreatePhysicsForScrappableWorkshopReferences(workshop);
}
}   // namespace f4m_14020a3a0

// @f4 0x14020a7a0
// Workshop::RequestExitWorkshop   workshop.cpp:12201
namespace f4m_14020a7b0 {

extern bool Workshop_ExitSignaled;
extern uint8_t Workshop_AllowReentryOnExit;

void Workshop_RequestExitWorkshop(uint8_t value)
{
    Workshop_ExitSignaled = true;
    Workshop_AllowReentryOnExit = value;
}
}   // namespace f4m_14020a7b0

// @f4 0x1402100e0
// Workshop::IsMovingItem   workshop.cpp:6300
namespace f4m_1402100f0 {
extern "C" uint8_t Workshop_bEnabled;
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" uint32_t Workshop_hPlacementItem;
extern "C" bool Workshop_IsWorkshopItem();
extern "C" uint32_t* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" bool Workshop_IsMovingStackedItem(void* self);

extern "C" bool Workshop_IsMovingItem(void* self)
{
    uint32_t tmp;
    if (Workshop_bEnabled == 0) {
        goto fail;
    }
    if (!Workshop_IsWorkshopItem()) {
        goto fail;
    }
    if (Workshop_hPlacementItem == BSUntypedPointerHandle_hNull) {
        goto fail;
    }
    {
        uint32_t* p = TESObjectREFR_GetHandle(self, &tmp);
        if (*p != Workshop_hPlacementItem) {
            if (!Workshop_IsMovingStackedItem(self)) {
                goto fail;
            }
        }
    }
    return true;
fail:
    return false;
}
}   // namespace f4m_1402100f0

// @f4 0x140210150
// Workshop::IsInteractionBlocked   workshop.cpp:6320
namespace f4m_140210160 {
struct Interface
{
    virtual void unknown000();
    virtual bool unknown008(void* pointer, uint32_t value);
};

struct Object
{
    uint8_t unknown000[0x50];
    Interface unknown050;
};

extern void* DAT_1458e0800;

bool Workshop_IsInteractionBlocked(Object* object)
{
    void* pointer = DAT_1458e0800;
    if (pointer != NULL && object->unknown050.unknown008(pointer, 0))
        return true;
    return false;
}
}   // namespace f4m_140210160

// @f4 0x140210190
// Workshop::HasEnoughBeds   workshop.cpp:6330
namespace f4m_1402101a0 {
// What a rate is asked about. Only pointers to it are passed around and nothing here reads
// through them, so it stays opaque.
struct RateSubject;

// The part of the object that answers for a subject, reached through its own vtable; the slot
// at +0x18 is the one asked for a rate. The three slots above it are not called here (Q5).
struct RateConsumer
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual float rate(RateSubject* subject); // +0x18
};

// The object this runs for, with that part at +0x58.
struct RateOwner
{
    uint8_t gap00[0x58];  // +0x00
    RateConsumer consumer; // +0x58
};

// The shared object the accessor underneath hands back; the subject it currently works for is
// at +0x370, and only that field is read here (Q5).
struct RateService
{
    uint8_t gap00[0x370]; // +0x00
    RateSubject* subject; // +0x370
};

// The shared service, waiting while another thread is still building it.
extern RateService* BSTSingletonImplicit_QInstance();

// The two subjects weighed against the service's own; either can be unset.
extern RateSubject* DAT_1459dc670;
extern RateSubject* DAT_1459dc6a8;

// Whether the service's own subject is at least as good as the difference between the first
// of the two subjects and the second. Without the first subject there is nothing to compare,
// and without a difference - which needs the second subject to be set at all - there is
// nothing to clear, so both cases are satisfied.
bool Workshop_HasEnoughBeds(RateOwner* owner)
{
    RateService* service = BSTSingletonImplicit_QInstance();
    float own = owner->consumer.rate(service->subject);

    if (DAT_1459dc670 != 0) {
        float difference = owner->consumer.rate(DAT_1459dc670);
        if (DAT_1459dc6a8 != 0) {
            difference -= owner->consumer.rate(DAT_1459dc6a8);
        }

        if (difference > 0.0f) {
            return own >= difference;
        }
    }
    return true;
}
}   // namespace f4m_1402101a0

// @f4 0x140210230
// Workshop::HandleTurretLifeStateChange   workshop.cpp:6355
namespace f4m_140210240 {
class Actor;
class ActorValueInfo;
class BGSKeyword;
class TESObjectREFR;

class ActorValue {
public:
  char earlierInfos[0xd8];
  ActorValueInfo *pHealth;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};

class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
  float GetValue(const ActorValueInfo &arInfo) const throw() { return GetActorValue(arInfo); }
};

class TESForm {
public:
  void **methods;
  void *pSourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
class ActorValueInfo : public TESForm {
public:
  char infoData[0x14c];
  unsigned int uFlags;
  bool GetFlag(unsigned int auMask) const { return (uFlags & auMask) != 0; }
  int eAVType;
};
class ExtraDataList {
public:
  TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword, bool abWarn) const throw();
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Storage = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Storage {
public:
  BSPointerHandle() {}
};
class TESObjectREFR : public TESForm {
public:
  char refBases[0x38];
  ActorValueOwner avOwner;
  char refData[0xa0];
  ExtraDataList *pExtraList;
  BSPointerHandle<TESObjectREFR> GetHandle() throw();
};
class Actor : public TESObjectREFR {
public:
  bool IsImmobile() const throw();
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *begin() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(this->data);
    return first;
  }
  T *end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(this->data) + size;
    return last;
  }
};

class TESDataHandler {
public:
  char earlierArrays[0x998];
  BSTArray<ActorValueInfo *> actorValueInfos;
};

class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator> &arArray, const T &arValue) throw();

extern BGSKeyword *DAT_1458dff40;
extern TESDataHandler *DAT_1458cf080;
extern BSReadWriteLock Workshop_RecalculateResourcesALock;
extern BSTArray<BSPointerHandle<TESObjectREFR> > Workshop_RecalculateResourcesA;
extern float Workshop_RecalculateResourcesTimer;
extern float DAT_1436dc158;

struct TurretLifeStateFunctor {
  TESObjectREFR &rTurret;
  bool &rDestroyed;
};
extern int lambda_fda6ddcd_op_call(TurretLifeStateFunctor *self, ActorValueInfo *apInfo) throw();

namespace Workshop {
bool IsMannequin(const TESObjectREFR *apItem) throw();
const Actor *IsTurret(const TESObjectREFR *apItem) throw();

static inline Actor *AsActor(TESObjectREFR *apRef) {
  if (!apRef)
    return 0;
  return apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}

template <class F> static inline void ForEachResourceValue(F &arFunctor) {
  BSTArray<ActorValueInfo *> &rInfos = DAT_1458cf080->actorValueInfos;
  for (ActorValueInfo **pIter = rInfos.begin(), **pEnd = rInfos.end(); pIter != pEnd; ++pIter) {
    ActorValueInfo *pInfo = *pIter;
    if (pInfo && pInfo->eAVType == 9 && !pInfo->GetFlag(2)) {
      if (!lambda_fda6ddcd_op_call(&arFunctor, pInfo))
        break;
    }
  }
}

// src: PC_PDB_2019 0x140210240
void HandleTurretLifeStateChange(TESObjectREFR &arTurret) {
  Actor *pActor = AsActor(&arTurret);
  if (pActor && pActor->IsImmobile() && !IsMannequin(&arTurret)) {
    TESObjectREFR *pWorkshop = arTurret.pExtraList->GetLinkedRef(DAT_1458dff40, true);
    if (pWorkshop) {
      const Actor *pTurret = IsTurret(&arTurret);
      bool destroyed = pTurret && !(pTurret->avOwner.GetValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) > 0.0f);
      TurretLifeStateFunctor functor = {arTurret, destroyed};
      ForEachResourceValue(functor);
      Workshop_RecalculateResourcesALock.LockForWrite();
      if (!Workshop_RecalculateResourcesA.size)
        Workshop_RecalculateResourcesTimer = DAT_1436dc158;
      AddUnique(Workshop_RecalculateResourcesA, pWorkshop->GetHandle());
      Workshop_RecalculateResourcesALock.UnlockWrite();
    }
  }
}
} // namespace Workshop
}   // namespace f4m_140210240

// @f4 0x140210740
// Workshop::SetSnapInfo   workshop.cpp:6486
namespace f4m_140210750 {
extern uint32_t Workshop_hSnappedReference;
uint32_t* TESObjectREFR_GetHandle(void*, void*);

void Workshop_SetSnapInfo(void* a, void* b, void* c)
{
    uint32_t d;
    Workshop_hSnappedReference = *TESObjectREFR_GetHandle(a, &d);
}
}   // namespace f4m_140210750

// @f4 0x140210790
// Workshop::GetPlayerInPlayableArea   workshop.cpp:6509
namespace f4m_1402107a0 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" bool Workshop_IsReferenceWithinBuildableArea(void* self, void* arg);
extern "C" void* Workshop_hLastWorkshop;
extern "C" void* pPlayer;

struct RefCounted_1402107a0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool Workshop_GetPlayerInPlayableArea()
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&Workshop_hLastWorkshop, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        bool r = Workshop_IsReferenceWithinBuildableArea(ptr, pPlayer);
        RefCounted_1402107a0* rc = reinterpret_cast<RefCounted_1402107a0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return r;
    }
    return false;
}
}   // namespace f4m_1402107a0

// @f4 0x140210940
// <lambda_4ff8b4087a7adaef93d630946c8b9e06>::operator()   workshop.cpp:6665
namespace f4m_140210950 {
// src: reasoned name unknown; kept as the placeholder.

class ActorValueInfo;

// The actor value interface of an actor.
class ValueOwner140210950 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void SetValue(ActorValueInfo* apInfo, float afValue);
    virtual void V05(); virtual void V06();
    virtual float GetModifier(int aiModifier, ActorValueInfo* apInfo);
    virtual void ModValue(ActorValueInfo* apInfo, float afDelta);
};

struct Actor140210950 {
    uint8_t unk00[0x58];
    ValueOwner140210950 ValueOwner;
};

// Clears one actor value on the actor: removes its damage modifier, then zeroes it. Always continues.
struct ResetValue140210950 {
    Actor140210950* pActor;

    uint32_t lambda_4ff8b408_op_call(ActorValueInfo* apInfo);
};

uint32_t ResetValue140210950::lambda_4ff8b408_op_call(ActorValueInfo* apInfo)
{
    pActor->ValueOwner.ModValue(apInfo, -pActor->ValueOwner.GetModifier(2, apInfo));
    pActor->ValueOwner.SetValue(apInfo, 0.0f);
    return 1;
}
}   // namespace f4m_140210950

// @f4 0x1402109e0
// <lambda_b936e10c806ebe91ac6aee7897ab0cd1>::operator()   workshop.cpp:6695
namespace f4m_1402109f0 {
struct TESBoundObject;
struct BGSKeyword;
struct BGSKeywordForm;
struct InventoryStack;

struct InventoryItem
{
    TESBoundObject* object;
    InventoryStack* stacks;
};

struct KeywordCounts
{
    const BGSKeyword* const* primaryKeyword;
    uint32_t* primaryCount;
    const BGSKeyword* const* secondaryKeyword;
    uint32_t* secondaryCount;
};

struct StackKeywordVisitor
{
    BGSKeywordForm** keywordForm;
    KeywordCounts counts;
};

BGSKeywordForm* BGSKeywordForm_GetFormAsKeywordForm(TESBoundObject* object);
uint32_t BGSInventoryItem_ForEachStack(InventoryItem* item, StackKeywordVisitor* visitor);

uint32_t lambda_b936e10c_op_call(const KeywordCounts* counts, InventoryItem* item)
{
    BGSKeywordForm* keywordForm = BGSKeywordForm_GetFormAsKeywordForm(item->object);
    if (keywordForm)
    {
        StackKeywordVisitor visitor = { &keywordForm, *counts };
        BGSInventoryItem_ForEachStack(item, &visitor);
    }
    return 1;
}
}   // namespace f4m_1402109f0

// @f4 0x140210a90
// <lambda_2a35e3c5a5c689ce0ad149c5a7e31f8e>::operator()   workshop.cpp:6701
namespace f4m_140210aa0 {
struct Matcher_140210aa0
{
    virtual uint64_t unk00();
    virtual bool unk08(void* first, void* second);
};

struct Node_140210aa0
{
    uint64_t unk00;                       
    Matcher_140210aa0 matcher;            
};

struct Source_140210aa0
{
    Node_140210aa0* node;                 
};

struct Value_140210aa0
{
    void* value;                          
};

struct Target_140210aa0
{
    Source_140210aa0* unk00;              
    Value_140210aa0* unk08;               
    uint32_t* unk10;                      
    Value_140210aa0* unk18;               
    uint32_t* unk20;                      
};

struct Context_140210aa0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    void* unk18;                          
    uint32_t amount;                      
};

void* ExtraDataList_GetInstanceData(void* key, void* scope);

int lambda_2a35e3c5_op_call(Target_140210aa0* target, Context_140210aa0* context)
{
    uint32_t* destination;
    if (target->unk00->node->matcher.unk08(
            target->unk08->value,
            ExtraDataList_GetInstanceData(context->unk18, context)))
        destination = target->unk10;
    else if (target->unk00->node->matcher.unk08(
            target->unk18->value,
            ExtraDataList_GetInstanceData(context->unk18, target->unk00->node)))
        destination = target->unk20;
    else
        return 1;

    *destination += context->amount;
    return 1;
}
}   // namespace f4m_140210aa0

// @f4 0x140210b50
// <lambda_cd295c8aa0760c305ad28b707ea851ed>::operator()   workshop.cpp:6747
namespace f4m_140210b60 {
struct HandleRefObject_140210b60
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;             // 0x08 in this base: low 10 bits are the count
};

class Component_140210b60
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual float GetValue(uint32_t kind, void* argument);   // 0x38
};

class Reference_140210b60
{
public:
    virtual void Unknown00();

    char pad008[0x18];
    HandleRefObject_140210b60 handleRef;     // 0x20
    char pad030[0x58 - 0x30];
    Component_140210b60 component;           // 0x58
};

struct Visitor_140210b60
{
    float* total;
    void* argument;

    int lambda_cd295c8a_op_call(const uint32_t* handle);
};

struct ReferencePtr_140210b60
{
    Reference_140210b60* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, ReferencePtr_140210b60* reference);

int Visitor_140210b60::lambda_cd295c8a_op_call(const uint32_t* handle)
{
    ReferencePtr_140210b60 found;
    found.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &found);
    Reference_140210b60* reference = found.pointer;
    if (reference)
    {
        float value = reference->component.GetValue(2, argument);
        *total += value < 0.0f ? -value : value;
        HandleRefObject_140210b60* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return 1;
}
}   // namespace f4m_140210b60
