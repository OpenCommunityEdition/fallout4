#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <utility>
#include <memory>
#include "BSFixedString.h"
#include <new>

// @f4 0x140a3bcc0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a3bcd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a3bcd0

// @f4 0x140a3bd10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a3bd20 {
struct QueuedEntry {
    char pad0[0xc];
    volatile uint32_t flags;
};

struct PendingEntryQueue {
    void* head;
};

struct EntryQueueOwner {
    char pad0[0x100];
    PendingEntryQueue pendingQueue;
};

extern EntryQueueOwner* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(PendingEntryQueue* queue, QueuedEntry* entry);

struct PendingEntryCollector {
    bool lambda_4b841932_op_call(QueuedEntry** entryRef);
};

// Queues the entry when its state bits read 1 or 2
// src: reasoned name
bool PendingEntryCollector::lambda_4b841932_op_call(QueuedEntry** entryRef)
{
    EntryQueueOwner* owner = DAT_1458cd0a0;
    QueuedEntry* entry = *entryRef;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&owner->pendingQueue, entry);
        state = entry->flags;
    }
    return true;
}
}   // namespace f4m_140a3bd20

// @f4 0x140a3bd60
// HUDMarkerUtils::GetLocationMaxDistance   hudmarkerutils.cpp:211
namespace f4m_140a3bd70 {
class ModeSource;

extern ModeSource* pPlayer_f;  // the object asked
extern float DAT_1437304a8;  // the value in mode 6
extern float DAT_143730310;  // the value otherwise

uint32_t PlayerCharacter_GetDifficultyLevel(ModeSource* source);  // the current mode

// src: reasoned name. Picks the setting for the current mode (6 or any other).
float HUDMarkerUtils_GetLocationMaxDistance()
{
    if (PlayerCharacter_GetDifficultyLevel(pPlayer_f) == 6) {
        return DAT_1437304a8;
    }
    return DAT_143730310;
}
}   // namespace f4m_140a3bd70

// @f4 0x140a3bda0
// HUDMarkerUtils::GetHostileEnemyMaxDistance   hudmarkerutils.cpp:218
namespace f4m_140a3bdb0 {
// src: PC_PDB_2019 0x140a3bdb0 (HUDMarkerUtils::GetHostileEnemyMaxDistance, Game/Interface/HUD/HUDMarkerUtils.cpp)
// How far away hostile enemies show on the compass: the player's Perception scaled by the compass game settings
// (the Survival ones on Survival difficulty).

enum DifficultyLevel
{
    DIFFICULTY_SURVIVAL = 6
};

class ActorValueInfo;

// src: PC_PDB_2019 (reduced: only the value this function reads)
class ActorValue
{
public:
    char pad000[0x170];
    ActorValueInfo* pPerception;  // 170
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (vtable order)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class PlayerCharacter
{
public:
    DifficultyLevel GetDifficultyLevel() const;

    char pad000[0x58];
    ActorValueOwner avOwner;  // 58
};

extern PlayerCharacter* pPlayer_f;   // the player singleton

extern SettingT<GameSettingCollection> fPerceptionCompassMult;
extern SettingT<GameSettingCollection> fPerceptionCompassBase;
extern SettingT<GameSettingCollection> fSurvivalPerceptionCompassMult;
extern SettingT<GameSettingCollection> fSurvivalPerceptionCompassBase;

namespace HUDMarkerUtils
{
    float GetHostileEnemyMaxDistance();
}

float HUDMarkerUtils::GetHostileEnemyMaxDistance()
{
    DifficultyLevel eDifficulty = pPlayer_f->GetDifficultyLevel();
    PlayerCharacter* pPlayer = pPlayer_f;
    const ActorValueInfo* pPerception;
    float fMult;
    float fBase;
    if (eDifficulty == DIFFICULTY_SURVIVAL) {
        pPerception = BSTSingletonImplicit<ActorValue>::QInstance().pPerception;
        fMult = fSurvivalPerceptionCompassMult.uValue.f;
        fBase = fSurvivalPerceptionCompassBase.uValue.f;
    }
    else {
        pPerception = BSTSingletonImplicit<ActorValue>::QInstance().pPerception;
        fMult = fPerceptionCompassMult.uValue.f;
        fBase = fPerceptionCompassBase.uValue.f;
    }
    return pPlayer->avOwner.GetActorValue(*pPerception) * fMult + fBase;
}
}   // namespace f4m_140a3bdb0

// @f4 0x140a3bfe0
// CalculateCompassMarkersFunctor::CalculateCompassMarkersFunctor   hudmarkerutils.cpp:57
namespace f4m_140a3bff0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

class Array_140a3bff0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00 {};

struct Node_140a3bff0
{
	Node_140a3bff0();

	void* head;			// 0x00
	void* self;			// 0x08
	void* f10;
	void* f18;
	void* f20;
	void* f28;
	uint32_t f30;
	Array_140a3bff0 arr;
	uint32_t size;
};

Node_140a3bff0::Node_140a3bff0() : head(0), self(this), f10(0), f18(0), f20(0), f28(0), f30(0), size(0)
{
}
}   // namespace f4m_140a3bff0

// @f4 0x140a3c140
// CalculateCompassMarkersFunctor::operator()   hudmarkerutils.cpp:76
namespace f4m_140a3c150 {
// addr: 0x140a3c150
// src: PC_PDB_2019 0x140a3c150
// src: public symbol name, PC_PDB_2019 0x140a3c150

// BSContainer::ForEachResult
enum ForEachResult_140a3c150 {
    kStop_140a3c150 = 0,
    kContinue_140a3c150 = 1
};

// TESQuest
class TESQuest_140a3c150 {
public:
    // GetActive
    bool TESQuest_GetActive() const;
};

// quest target record: flags and a list of target references
struct TESQuestTarget_140a3c150 {
    uint8_t flags;
    char reserved0[0x1F];
    BSTArrayHeapAllocator targets;
    uint32_t uiTargetCount;
    char reserved1[4];

    void** begin() const { return uiTargetCount == 0 ? nullptr : reinterpret_cast<void**>(targets.data); }
    void** end() const { return uiTargetCount == 0 ? nullptr : reinterpret_cast<void**>(targets.data) + uiTargetCount; }
};

// array of quest targets
struct QuestTargetArray_140a3c150 {
    BSTArrayHeapAllocator allocator;
    uint32_t uiCount;
    char reserved0[4];
    uint64_t uiNextRepath;

    TESQuestTarget_140a3c150** begin() const { return uiCount == 0 ? nullptr : reinterpret_cast<TESQuestTarget_140a3c150**>(allocator.data); }
    TESQuestTarget_140a3c150** end() const { return uiCount == 0 ? nullptr : reinterpret_cast<TESQuestTarget_140a3c150**>(allocator.data) + uiCount; }
};

// forward iterator over a pointer array
template <class T>
struct ArrayIterator_140a3c150 {
    T* p;
    ArrayIterator_140a3c150(T* ap) : p(ap) {}
    T& operator*() const { return *p; }
    ArrayIterator_140a3c150& operator++() { ++p; return *this; }
    bool operator!=(const ArrayIterator_140a3c150& r) const { return p != r.p; }
};

// captured state handed to the per-target visitor
struct CompassTargetVisitor_140a3c150 {
    CompassTargetVisitor_140a3c150(bool& arHostile, void* apFunctor) : pHostile(&arHostile), pFunctor(apFunctor) {}
    bool* pHostile;
    void* pFunctor;
};

extern bool DAT_143782598;
// per-target visitor body
extern ForEachResult_140a3c150 lambda_a1f1457e_op_call(CompassTargetVisitor_140a3c150* pVisitor, void* pTargetRef);

template <class F>
inline void ForEachRef_140a3c150(TESQuestTarget_140a3c150* apTarget, const F& afFunctor)
{
    for (ArrayIterator_140a3c150<void*> ref = apTarget->begin(), refEnd = apTarget->end(); ref != refEnd; ++ref) {
        if (lambda_a1f1457e_op_call(const_cast<F*>(&afFunctor), *ref) != kContinue_140a3c150)
            break;
    }
}

// CalculateCompassMarkersFunctor
class CalculateCompassMarkersFunctor_140a3c150 {
public:
    // operator()
    ForEachResult_140a3c150 CalculateCompassMarkersFunctor_op_call(TESQuest_140a3c150* const& arQuest, QuestTargetArray_140a3c150* apTargetList);
private:
    char reserved0[0x30];
    uint32_t uiActiveMarkerCount;
    char reserved1[0x24];
};

ForEachResult_140a3c150 CalculateCompassMarkersFunctor_140a3c150::CalculateCompassMarkersFunctor_op_call(TESQuest_140a3c150* const& arQuest, QuestTargetArray_140a3c150* apTargetList)
{
    for (ArrayIterator_140a3c150<TESQuestTarget_140a3c150*> it = apTargetList->begin(), last = apTargetList->end(); it != last; ++it) {
        if (!DAT_143782598 || uiActiveMarkerCount >= 0x10)
            break;
        if (arQuest->TESQuest_GetActive()) {
            TESQuestTarget_140a3c150* pTarget = *it;
            bool hostile = (pTarget->flags & 2) > 0;
            ForEachRef_140a3c150(pTarget, CompassTargetVisitor_140a3c150(hostile, this));
        }
    }
    return kContinue_140a3c150;
}
}   // namespace f4m_140a3c150

// @f4 0x140a3c900
// CalculateCompassMarkersFunctor::ClearParamList   hudmarkerutils.cpp:258
namespace f4m_140a3c910 {
struct Page_140a3c910
{
    char data[0xa80];
    Page_140a3c910* next;
};

struct Arena_140a3c910
{
    Page_140a3c910* head;
    Page_140a3c910** tailLink;
    Page_140a3c910* tail;
    Page_140a3c910* freePages;
    char* first;
    char* cursor;
    unsigned int count;

    void ReleaseHeadPage()
    {
        Page_140a3c910* next = head->next;
        if (head == tail)
        {
            first = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        }
        else
        {
            cursor = next->data;
        }
        head->next = freePages;
        freePages = head;
        head = next;
    }

    void PopFront()
    {
        cursor += 0x38;
        if (cursor >= reinterpret_cast<char*>(&head->next))
        {
            ReleaseHeadPage();
        }
        --count;
    }

};

// src: PC_PDB_2019 CalculateCompassMarkersFunctor
class CalculateCompassMarkersFunctor
{
public:
    Arena_140a3c910 HUDMarkerDataA;

    void ClearParamList();
};

// src: PC_PDB_2019 0x140a3c910
void CalculateCompassMarkersFunctor::ClearParamList()
{
    while (HUDMarkerDataA.count)
    {
        HUDMarkerDataA.PopFront();
    }
    while (HUDMarkerDataA.head)
    {
        HUDMarkerDataA.ReleaseHeadPage();
    }
    HUDMarkerDataA.tailLink = &HUDMarkerDataA.head;
    HUDMarkerDataA.tail = 0;
    HUDMarkerDataA.first = 0;
    HUDMarkerDataA.cursor = 0;
}
}   // namespace f4m_140a3c910

// @f4 0x140a3c9c0
// <lambda_ac010ba8c96cdab648ece3ca03334491>::operator()   bgsbasealias.h:166
namespace f4m_140a3c9d0 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t lambda_ac010ba8_op_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::lambda_ac010ba8_op_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_140a3c9d0

// @f4 0x140a3c9f0
// <lambda_ac010ba8c96cdab648ece3ca03334491>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140a3ca00 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t lambda_ac010ba8(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_140a3ca00

// @f4 0x140a3ccf0
// <lambda_67e68ebd926fb6a7f16723fd06bb4fee>::operator()   hudmarkerutils.cpp:232
namespace f4m_140a3cd00 {
// A form.
class TESForm {
public:
    virtual void Unk00() throw();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// The counted part of an object that handles can refer to; the low ten bits of the count are the holders.
class BSHandleRefObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void DecRef() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// src: RTTI
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A handle to a reference.
struct ObjectRefHandle {
    ObjectRefHandle(const ObjectRefHandle& other) throw() : value(other.value) {}

    uint32_t value;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle* handle, TESObjectREFR** reference) throw();

// The reference a handle stands for, with one count taken on it; null when it is gone.
inline TESObjectREFR* Resolve(const ObjectRefHandle& handle) throw()
{
    TESObjectREFR* reference = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &reference);
    return reference;
}

// Keeps the count taken on a resolved reference and gives it back at the end.
struct ResolvedReference {
    ResolvedReference(TESObjectREFR* reference) throw() : reference(reference) {}
    ~ResolvedReference() throw()
    {
        if (reference) {
            reference->DecRef();
        }
    }

    TESObjectREFR* reference;
};

bool ActorUtils_IsReconScopeTarget(TESObjectREFR* reference) throw();

// What the visited references are handed to.
struct Receiver {
    void CalculateCompassMarkersFunctor_CalculateCompassAngle(ObjectRefHandle handle, uint32_t kind, bool special, bool notify) throw();
};

// Hands up to sixteen references to a receiver, one per call.
struct CollectFunctor {
    uint32_t lambda_67e68ebd_op_call(const ObjectRefHandle& handle) throw();

    uint32_t* count;
    Receiver* receiver;
};

// Hands the reference behind the handle to the receiver while fewer than sixteen were collected; returns whether
// there is still room.
uint32_t CollectFunctor::lambda_67e68ebd_op_call(const ObjectRefHandle& handle) throw()
{
    ResolvedReference resolved(Resolve(handle));
    TESObjectREFR* reference = resolved.reference;
    if (reference && *count < 0x10) {
        bool special = ActorUtils_IsReconScopeTarget(reference);
        receiver->CalculateCompassMarkersFunctor_CalculateCompassAngle(handle, special ? 10 : 4, special, true);
    }
    return *count < 0x10;
}
}   // namespace f4m_140a3cd00

// @f4 0x140a3cdc0
// <lambda_5b45d9f59a2128755cb0eb861fba1b32>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a3cdd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_5b45d9f5_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a3cdd0

// @f4 0x140a3ce40
// <lambda_5c9cb2aba44bd3fe3ab1b9e79fa75adc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a3ce50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_5c9cb2ab_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a3ce50

// @f4 0x140a3ced0
// <lambda_82d2024c82be19c0827cfad2dae8b19f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a3cee0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_82d2024c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a3cee0

// @f4 0x140a3cef0
// <lambda_82d2024c82be19c0827cfad2dae8b19f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a3cf00 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_82d2024c(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a3cf00

// @f4 0x140a3cf40
// <lambda_ad717e75655348e2c7edf3ef75b34246>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a3cf50 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a3cf50 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a3cf50 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a3cf50* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140a3cf50* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_ad717e75_op_call(void* context, Entry140a3cf50** item)
{
    EntryManager140a3cf50* manager = DAT_1438ccfd0;
    Entry140a3cf50* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a3cf50

// @f4 0x140a3cf90
// <lambda_ad717e75655348e2c7edf3ef75b34246>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a3cfa0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ad717e75(ManagedObject* const& object)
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
}   // namespace f4m_140a3cfa0

// @f4 0x140a3cff0
// ArrayPartitionRecursive<unsigned int,CompassLocationComparator,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140a3d000 {
class CompassLocationComparator;
extern int CompassLocationComparator_op_call(CompassLocationComparator const* self, unsigned int auiIndex1, unsigned int auiIndex2);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

// src: PC_PDB_2019 0x140a3d000
template <>
unsigned ArrayPartitionRecursive<unsigned, CompassLocationComparator, BSTArrayHeapAllocator>(
    BSTArray<unsigned,BSTArrayHeapAllocator>& arArray, const CompassLocationComparator& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const unsigned& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && CompassLocationComparator_op_call(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && CompassLocationComparator_op_call(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            unsigned* buffer = arArray.QBuffer();
            unsigned* lower = buffer + left;
            unsigned* upper = buffer + last;
            unsigned temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    unsigned& first = arArray[aiLowIndex];
    unsigned& end = arArray[last];
    unsigned temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_140a3d000

// @f4 0x140a3d0e0
// ArrayQuickSortRecursive<unsigned int,CompassLocationComparator,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140a3d0f0 {
// BSTArray<T, BSTArrayHeapAllocator> with 8-byte items.
struct SortableArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

uint32_t ArrayPartitionRecursive_f(SortableArray* array, void* compare, uint32_t first, uint32_t last);

// Quicksort of the items in [first, last]: partitions, then sorts each side.
void ArrayQuickSortRecursive_f(SortableArray* array, void* compare, uint32_t first, uint32_t last)
{
    if (first < last) {
        uint32_t pivot = ArrayPartitionRecursive_f(array, compare, first, last);
        if (pivot != 0)
            ArrayQuickSortRecursive_f(array, compare, first, pivot - 1);
        if (pivot < array->size - 1)
            ArrayQuickSortRecursive_f(array, compare, pivot + 1, last);
    }
}
}   // namespace f4m_140a3d0f0

// @f4 0x140a3d170
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_e16ddf2766488de3515c3a6b5dab2970> >   bstarray.h:614
namespace f4m_140a3d180 {
extern "C" int lambda_e16ddf27_op_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_140a3d180 : public BSTArrayHeapAllocator, public BSTArrayBase {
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

struct UInt32EndIter_140a3d180 {
    uint32_t* ptr;
    UInt32EndIter_140a3d180(const UInt32Array_140a3d180* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_140a3d180() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_140a3d180::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_140a3d180(this).ptr && result == 1) {
        removeItem = false;
        result = lambda_e16ddf27_op_call(ctx, it, &removeItem);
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
}   // namespace f4m_140a3d180

// @f4 0x140a3d2e0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_67e68ebd926fb6a7f16723fd06bb4fee> >   bstarray.h:676
namespace f4m_140a3d2f0 {
class Visitor
{
public:
    uint32_t lambda_67e68ebd_op_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->lambda_67e68ebd_op_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140a3d2f0

// @f4 0x140a3d360
// BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>::ForEach<<lambda_a1f1457ea9b2191ce6ebf992608a68a1> >   bstarray.h:712
namespace f4m_140a3d370 {
class WalkedElement;

// src: reasoned name. The visitor each element is handed to; it returns 1 to go on.
class ElementWalker {
public:
    uint32_t lambda_a1f1457e_op_call(WalkedElement* element);
};

// A BSTArray of element pointers.
struct WalkedElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each element to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach_2(WalkedElementArray* array, ElementWalker* walker)
{
    WalkedElement** it = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data);
    WalkedElement** end = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data) + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->lambda_a1f1457e_op_call(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140a3d370

// @f4 0x140a3d3d0
// PlayerCharacter::ForEachActorToDisplayOnTheHUD<<lambda_67e68ebd926fb6a7f16723fd06bb4fee> >   playercharacter.h:728
namespace f4m_140a3d3e0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a spin lock at +0x628 and the part worked on under it at +0xc80.
struct LockedWorkOwner_628_c80 {
    char unk000[0x628];
    BSSpinLock lock;  // 628
    char unk630[0x650];
    char part[8];  // C80
};

void BSTArray_ForEach(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x140a3d2f0 on the part at +0xc80 with the argument while
// holding the object's lock.
void PlayerCharacter_ForEachActorToDisplayOnTheHUD(LockedWorkOwner_628_c80* owner, void* argument)
{
    BSAutoSpinLock locker(&owner->lock);
    BSTArray_ForEach(owner->part, argument);
}
}   // namespace f4m_140a3d3e0

// @f4 0x140a3d460
// QuickSort<unsigned int,CompassLocationComparator,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140a3d470 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140a3d470

// @f4 0x140a3d530
// BSTObjectArena<HUDMarkerData,BSTObjectArenaHeapAlloc,48>::~BSTObjectArena<HUDMarkerData,BSTObjectArenaHeapAlloc,48>   bstobjectarena.h:149
namespace f4m_140a3d540 {
struct Slot_140a3d540 {
    uint64_t f0, f1, f2, f3, f4, f5, f6;
};

struct Block_140a3d540 {
    Slot_140a3d540 slots[48];
    Block_140a3d540* next;
};

struct BlockQueue_140a3d540 {
    Block_140a3d540* head;
    Block_140a3d540** tailPtr;
    Block_140a3d540* tail;
    Block_140a3d540* freeList;
    Slot_140a3d540* writeCur;
    Slot_140a3d540* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block_140a3d540* blk);
    void BSTObjectArena_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_140a3d540::BSTObjectArena_dtor() {
    while (count != 0) {
        ++readCur;
        Slot_140a3d540* end = reinterpret_cast<Slot_140a3d540*>(&head->next);
        if (readCur >= end) {
            Block_140a3d540* next = *reinterpret_cast<Block_140a3d540**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_140a3d540* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_140a3d540* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace f4m_140a3d540

// @f4 0x140a3d630
// BSTObjectArena<HUDMarkerData,BSTObjectArenaHeapAlloc,48>::Add   bstobjectarena.h:185
namespace f4m_140a3d640 {
struct Block {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

struct Entry {
    Block blk;
    uint64_t e;
    uint32_t f;
    uint32_t g;
    uint32_t h;
    uint32_t i;
    uint32_t j;
    uint32_t k;
    uint32_t l;
    uint8_t m;
    uint8_t n;
};

struct Container {
    uint8_t pad0[0x30];
    int32_t count;
};

extern "C" Entry* BSTObjectArena_Reserve(Container* c);

int BSTObjectArena_Add(Container* self, Entry* src)
{
    Entry* dst = BSTObjectArena_Reserve(self);
    if (dst) {
        dst->blk = src->blk;
        dst->e = src->e;
        dst->f = src->f;
        dst->g = src->g;
        dst->h = src->h;
        dst->i = src->i;
        dst->j = src->j;
        dst->k = src->k;
        dst->l = src->l;
        dst->m = src->m;
        dst->n = src->n;
    }
    return self->count - 1;
}
}   // namespace f4m_140a3d640

// @f4 0x140a3d6c0
// BSTObjectArena<HUDMarkerData,BSTObjectArenaHeapAlloc,48>::Clear   bstobjectarena.h:367
namespace f4m_140a3d6d0 {
struct QueueElem_140a3d6d0 {
    uint64_t payload[7];
};

struct QueuePage_140a3d6d0 {
    QueueElem_140a3d6d0 items[48];
    QueuePage_140a3d6d0* next;
};

struct PagedQueue_140a3d6d0 {
    QueuePage_140a3d6d0* headPage;
    QueuePage_140a3d6d0** tailNextPtr;
    QueuePage_140a3d6d0* tailPage;
    QueuePage_140a3d6d0* freePages;
    QueueElem_140a3d6d0* writePtr;
    QueueElem_140a3d6d0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140a3d6d0* queue, QueuePage_140a3d6d0* page);

inline void PagedQueue_140a3d6d0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a3d6d0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_140a3d6d0(PagedQueue_140a3d6d0* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 48) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140a3d6d0* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140a3d6d0

// @f4 0x140a3d7f0
// BSTObjectArena<HUDMarkerData,BSTObjectArenaHeapAlloc,48>::ClearFront   bstobjectarena.h:346
namespace f4m_140a3d800 {
struct QueueRecord
{
    void* recipient;
    void* callback;
    void* context;
    const void* data;
    size_t dataSize;
    uint64_t sequence;
    uint64_t flags;
};

struct QueuePage
{
    QueueRecord records[48];
    QueuePage* next;
};

struct PagedQueue
{
    QueuePage* firstPage;
    QueuePage** appendLink;
    QueuePage* lastPage;
    QueuePage* freePages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;
    uint32_t count;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

void BSTObjectArena_ClearFront(PagedQueue* queue, bool releasePage)
{
    ++queue->readCursor;
    QueuePage*& head = queue->firstPage;
    QueuePage* page = head;
    if (queue->readCursor < page->records + 48)
    {
        --queue->count;
        return;
    }
    QueuePage* next = page->next;
    if (page == queue->lastPage)
    {
        queue->appendLink = &head;
        queue->writeCursor = 0;
        queue->readCursor = 0;
        queue->lastPage = 0;
    }
    else
    {
        queue->readCursor = next->records;
    }

    if (releasePage)
    {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        --queue->count;
        queue->firstPage = next;
    }
    else
    {
        page->next = queue->freePages;
        std::swap(head, next);
        queue->freePages = next;
        --queue->count;
    }
}
}   // namespace f4m_140a3d800

// @f4 0x140a3d8d0
// BSTArray<unsigned int,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140a3d8e0 {
template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<unsigned, BSTArrayHeapAllocator> UnsignedArray;
typedef BSTArrayIterator<unsigned> UnsignedIterator;

template<>
// src: PC_PDB_2019 0x140a3d8e0
UnsignedIterator UnsignedArray::RemoveFast(UnsignedIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(unsigned));
    --size;
    return UnsignedIterator(*this, index);
}
}   // namespace f4m_140a3d8e0

// @f4 0x140a3d960
// BSTObjectArena<HUDMarkerData,BSTObjectArenaHeapAlloc,48>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140a3d970 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0xa80];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_140a3d970

// @f4 0x140a3d9e0
// BSTObjectArena<HUDMarkerData,BSTObjectArenaHeapAlloc,48>::Reserve   bstobjectarena.h:72
namespace f4m_140a3d9f0 {
struct Record
{
    uint64_t storage[7];
};

struct RecordBlock
{
    Record records[48];
    RecordBlock* next;
};

struct RecordPool
{
    void* allocatorState;
    RecordBlock** tailLink;
    RecordBlock* activeBlock;
    RecordBlock* spareBlocks;
    Record* cursor;
    RecordBlock* firstBlock;
    uint32_t count;

    RecordBlock* BSTObjectArenaHeapAlloc_Allocate(size_t size);
    Record* BSTObjectArena_Reserve();
};

Record* RecordPool::BSTObjectArena_Reserve()
{
    if (!activeBlock ||
        cursor == reinterpret_cast<Record*>(&activeBlock->next))
    {
        RecordBlock* block = spareBlocks;
        if (block)
            spareBlocks = block->next;
        else
            block = BSTObjectArenaHeapAlloc_Allocate(sizeof(RecordBlock));

        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }

        activeBlock = block;
        cursor = reinterpret_cast<Record*>(block);
        if (!firstBlock)
            firstBlock = block;
    }

    Record* record = cursor;
    ++count;
    ++cursor;
    return record;
}
}   // namespace f4m_140a3d9f0

// @f4 0x142a7a8e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a7a8f0 {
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
}   // namespace f4m_142a7a8f0

// @f4 0x142a7a910
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a7a920 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a7a920

// @f4 0x142a7a920
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_142a7a930 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a7a930()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a7a930

// @f4 0x142a7a970
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a7a980 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a7a980

// @f4 0x142a7a980
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a7a990 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a7a990

// @f4 0x142a7a990
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a7a9a0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a7a9a0

// @f4 0x142a7a9a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a7a9b0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a7a9b0

// @f4 0x142a7a9c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a7a9d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a7a9d0

// @f4 0x142a7a9e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a7a9f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a7a9f0

// @f4 0x142a7a9f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a7aa00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a7aa00

// @f4 0x142a7aa10
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a7aa20 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a7aa20

// @f4 0x142a7aa30
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a7aa40 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a7aa40

// @f4 0x142a7aa50
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a7aa60 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a7aa60

// @f4 0x142a7aa70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a7aa80 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a61b54;
extern float DAT_145a61b58;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a61b54 = fBS2HkScaleSC_f;
	DAT_145a61b58 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a7aa80

// @f4 0x142a7aaa0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a7aab0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a61b44;
extern float DAT_145a61b48;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a61b44 = fHk2BSScaleSC;
	DAT_145a61b48 = fHk2BSScaleSC;
}
}   // namespace f4m_142a7aab0

// @f4 0x142bc94f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc9500 {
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
void DestroyNiPtrArray_142bc9500() {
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
}   // namespace f4m_142bc9500

// @f4 0x142bc9550
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc9560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc9560

// @f4 0x142bc9560
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc9570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc9570

// @f4 0x142bc9570
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc9580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc9580
