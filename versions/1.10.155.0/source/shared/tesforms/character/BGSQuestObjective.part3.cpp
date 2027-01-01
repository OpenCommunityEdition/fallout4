#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405772a0
// QuestTargetArray::QuestTargetArray   bgsquestobjective.cpp:365
namespace f4m_1405772b0 {
uint64_t BSTArray_ctor();

extern uint32_t DAT_143714118;

uint64_t QuestTargetArray_ctor(uint64_t arg1)
{
    BSTArray_ctor();
    const uint64_t callResult2 = GetTickCount64();
    const uint32_t value3 = DAT_143714118;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = (static_cast<uint64_t>((value3 * 0x3e8)) + callResult2);
    return arg1;
}
}   // namespace f4m_1405772b0

// @f4 0x1405772e0
// QuestTargetArray::CheckRepath   bgsquestobjective.cpp:372
namespace f4m_1405772f0 {
extern uint32_t DAT_143714118;

uint8_t QuestTargetArray_CheckRepath(uint64_t arg1)
{
    const uint64_t callResult1 = GetTickCount64();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(callResult1 < value2)) {
        const uint32_t value3 = DAT_143714118;
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = (static_cast<uint64_t>((value3 * 0x3e8)) + callResult1);
        return 1;
    }
    return 0;
}
}   // namespace f4m_1405772f0

// @f4 0x140577640
// BGSQuestObjective::RemoveTarget   bgsquestobjective.cpp:174
namespace f4m_140577650 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

struct ListItem {
    void TESQuestTarget_dtor();
};

struct ItemList {
    void* unk00;
    void* unk08;
    ListItem** items;
    uint32_t count;

    void BGSQuestObjective_RemoveTarget(ListItem* item);
};

// Removes the item from the list, destroys it, and frees the list storage once it is empty.
void ItemList::BGSQuestObjective_RemoveTarget(ListItem* item)
{
    if (count == 0)
        return;
    bool notFound = true;
    uint32_t i = 0;
    for (i = 0; i < count && notFound; ++i)
        notFound = item != items[i];
    if (!notFound) {
        for (; i < count; ++i)
            items[i - 1] = items[i];
        if (item) {
            item->TESQuestTarget_dtor();
            FreeMemory(item);
        }
        if (--count == 0) {
            FreeMemory(items);
            items = 0;
        }
    }
}
}   // namespace f4m_140577650

// @f4 0x140577830
// BGSQuestObjective::SetState   bgsquestobjective.cpp:275
namespace f4m_140577840 {
class StateTarget
{
public:
    virtual ~StateTarget();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13(uint32_t flags);

    uint32_t GetID() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x50); }
    uint16_t GetFlags() const { return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const uint8_t*>(this) + 0xF4); }
    uint8_t GetKind() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xF7); }
    bool IsFlag0() const { return GetFlags() & 1; }
    bool IsFlag1() const { return (GetFlags() >> 1) & 1; }
    bool IsFlag7() const { return (GetFlags() >> 7) & 1; }
};

class StateOwner;

struct StateChangeEvent
{
    int32_t oldState;
    int32_t newState;
    StateOwner* owner;
};

class BSTEventSource_140577cd0;
BSTEventSource_140577cd0* GetEventSource_140577cd0();
void BSTEventSource_Notify(BSTEventSource_140577cd0* source, const StateChangeEvent* event);
void TESQuest_OnObjectiveDisplayed(StateTarget* target);
void PlayerCharacter_UpdateInstancedQuestObjective(void* manager, StateOwner* owner, uint32_t id);
extern void* pPlayer;

class StateOwner
{
public:
    void* unk00;
    StateTarget* target;
    void* unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1A;
    uint8_t unk1B;
    uint8_t unk1C;
    uint8_t unk1D;
    uint8_t unk1E;
    int8_t state;

    void BGSQuestObjective_SetState(uint32_t newState);
    void BGSQuestObjective_SetORedObjectiveStates(uint32_t newState);
    void SendHUDMessage_DisplayObjectiveStarted();
    void SendHUDMessage_DisplayObjectiveComplete();
    void SendHUDMessage_DisplayObjectiveFailed();
};

// Switches the owner to a new state, runs the per-state hooks and sends the change event.
void StateOwner::BGSQuestObjective_SetState(uint32_t newState)
{
    StateTarget* current = target;
    if (current && (current->IsFlag0() || current->IsFlag7()))
    {
        current->V13(0x20000000);
        if (newState != 1)
        {
            if (newState - 2 <= 3)
                BGSQuestObjective_SetORedObjectiveStates(newState);
        }
        else
        {
            TESQuest_OnObjectiveDisplayed(current);
            SendHUDMessage_DisplayObjectiveStarted();
        }
        if (state == 1 && (!current->IsFlag1() || current->GetKind() == 6))
        {
            if (newState == 3)
                SendHUDMessage_DisplayObjectiveComplete();
            else if (newState == 5)
                SendHUDMessage_DisplayObjectiveFailed();
        }
        StateChangeEvent event = { state, static_cast<int32_t>(newState), this };
        BSTEventSource_Notify(GetEventSource_140577cd0(), &event);
        state = static_cast<int8_t>(newState);
        PlayerCharacter_UpdateInstancedQuestObjective(pPlayer, this, current->GetID());
    }
}
}   // namespace f4m_140577840

// @f4 0x140577a30
// BGSQuestObjective::SetORedObjectiveStates   bgsquestobjective.cpp:338
namespace f4m_140577a40 {
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : private Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned size;
  BSTObjectArena()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~BSTObjectArena() throw();
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *value, Page *page) : value(value), page(page) {}
    void advance() {
      ++value;
      if (value >= page->entries + N) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    T *current = endPos;
    if (tail && current >= tail->entries + N && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};

class BGSQuestObjective;
class TESQuest {
public:
  char pad0[0x50];
  unsigned int uiInstanceID;
  void GetObjectiveORBlock(
      BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32> &arArray,
      BGSQuestObjective *apObjective) throw();
};
class PlayerCharacter {
public:
  void UpdateInstancedQuestObjective(BGSQuestObjective *apObj,
                                     unsigned int auiInstanceID) throw();
};
extern PlayerCharacter *pPlayer;

enum QUEST_OBJECTIVE_STATE {
  QOS_DORMANT = 0,
  QOS_DISPLAYED = 1,
  QOS_COMPLETED = 2,
  QOS_COMPLETED_DISPLAYED = 3,
  QOS_FAILED = 4,
  QOS_FAILED_DISPLAYED = 5,
  QOS_DISPLAYED_ALL = 7
};

class BGSQuestObjective {
public:
  const char *strDisplayText;
  TESQuest *pOwnerQuest;
  void **pTargetsA;
  unsigned int uiNumTargets;
  unsigned short usIndex;
  bool bInitialized;
  char cState;
  unsigned int uiFlags;

  static bool IsDisplayed(QUEST_OBJECTIVE_STATE aeState) {
    return (aeState == QOS_DISPLAYED || aeState == QOS_COMPLETED_DISPLAYED ||
            aeState == QOS_FAILED_DISPLAYED);
  }
  bool IsStateDisplayed() const {
    return (cState == QOS_DISPLAYED || cState == QOS_COMPLETED_DISPLAYED ||
            cState == QOS_FAILED_DISPLAYED);
  }
  void SetORedObjectiveStates(QUEST_OBJECTIVE_STATE aeNewState);
};

// src: PC_PDB_2019 0x140577a40
void BGSQuestObjective::SetORedObjectiveStates(QUEST_OBJECTIVE_STATE aeNewState) {
  BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32> objectivesA;
  bool bDisplayed = IsDisplayed(aeNewState);
  pOwnerQuest->GetObjectiveORBlock(objectivesA, this);
  BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator it =
      objectivesA.begin();
  BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator end =
      objectivesA.end();
  for (; it.value != end.value; it.advance()) {
    BGSQuestObjective *pObjective = *it.value;
    if (pObjective && pObjective != this &&
        pObjective->IsStateDisplayed() == bDisplayed) {
      pObjective->cState = (char)aeNewState;
      pPlayer->UpdateInstancedQuestObjective(
          pObjective, pObjective->pOwnerQuest->uiInstanceID);
    }
  }
}
}   // namespace f4m_140577a40

// @f4 0x140577c20
// ObjectiveState::NotifyOfObjectiveState   bgsquestobjective.cpp:51
namespace f4m_140577c30 {
uint64_t ObjectiveState_QEventSource();
uint64_t BSTEventSource_Notify(uint64_t, uint64_t);

void ObjectiveState_NotifyOfObjectiveState(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    if (arg1 == 0) {
        return;
    }
    localState1.value1 = static_cast<uint32_t>(arg2);
    localState1.value2 = static_cast<uint32_t>(arg3);
    localState1.value3 = arg1;
    const uint64_t callResult1 = ObjectiveState_QEventSource();
    BSTEventSource_Notify(callResult1, reinterpret_cast<uintptr_t>(&localState1));
    return;
}
}   // namespace f4m_140577c30

// @f4 0x140577cc0
// ObjectiveState::`anonymous namespace'::QEventSource   bgsquestobjective.cpp:34
namespace f4m_140577cd0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140577cd0 {
public:
    BSTEventSource_140577cd0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_1459da808;
extern BSTEventSource_140577cd0 evtSource_f;
void QEventSource_2_destroy_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140577cd0* GetEventSource_140577cd0()
{
    if (!(DAT_1459da808 & 1)) {
        DAT_1459da808 |= 1;
        evtSource_f.BSTEventSource_140577cd0::BSTEventSource_140577cd0();
        atexit_f(QEventSource_2_destroy_evtSource);
    }
    return &evtSource_f;
}
}   // namespace f4m_140577cd0

// @f4 0x140578870
// BSTEventSource<ObjectiveState::Event>::~BSTEventSource<ObjectiveState::Event>
namespace f4m_140578880 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140578880

// @f4 0x1405791d0
// BSTObjectArena<BGSQuestObjective *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1405791e0 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1405791e0

// @f4 0x1429d4490
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d44a0 {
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
}   // namespace f4m_1429d44a0

// @f4 0x1429d44c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d44d0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d44d0

// @f4 0x142b6d890
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6d8a0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142b6d8a0

// @f4 0x142b6d920
// `ObjectiveState::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142b6d930 {
// A BSTArray laid out as its heap block followed by the array base.
struct StaticArray142b6d930 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern StaticArray142b6d930 DAT_1459da7b8;
extern StaticArray142b6d930 DAT_1459da7d0;
extern StaticArray142b6d930 DAT_1459da7e8;

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

inline void DestroyArray(StaticArray142b6d930& array)
{
    if (array.allocator.data) {
        BSTArray_DestructItems(&array.allocator, 0, array.base.size);
        array.allocator.Deallocate();
        array.base.size = 0;
    }
    BSTArrayBase_dtor(&array.base);
    BSTArrayHeapAllocator_dtor(&array.allocator);
}

// Exit-time cleanup of the three static arrays, last one first.
void QEventSource_2_destroy_evtSource()
{
    DestroyArray(DAT_1459da7e8);
    DestroyArray(DAT_1459da7d0);
    DestroyArray(DAT_1459da7b8);
}
}   // namespace f4m_142b6d930
