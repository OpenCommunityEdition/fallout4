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

// @f4 0x140577140
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140577150 {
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
}   // namespace f4m_140577150

// @f4 0x140577190
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405771a0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405771a0

// @f4 0x140577200
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140577210 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140577210

// @f4 0x140577260
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140577270 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140577270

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

// @f4 0x140577320
// BGSQuestObjective::BGSQuestObjective   bgsquestobjective.cpp:59
namespace f4m_140577330 {
// Constructors/helpers called by this initializer.
extern "C" {
void BGSLocalizedString_ctor(void* p);
void BGSLocalizedString_SetString(void* p, const char* name);
extern const char DAT_142c4bb83[];
}

// Stand-in layout for the object this initializer resets.
struct Obj {
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    uint64_t unk10;   // 0x10
    uint32_t unk18;   // 0x18
    uint16_t unk1c;   // 0x1c
    uint16_t unk1e;   // 0x1e
    uint32_t unk20;   // 0x20
};

Obj* BGSQuestObjective_ctor(Obj* self) {
    BGSLocalizedString_ctor(self);
    self->unk1c = 0;
    BGSLocalizedString_SetString(self, DAT_142c4bb83);
    self->unk1e = 0;
    self->unk08 = 0;
    self->unk20 = 0;
    self->unk18 = 0;
    self->unk10 = 0;
    return self;
}
}   // namespace f4m_140577330

// @f4 0x140577370
// BGSQuestObjective::~BGSQuestObjective   bgsquestobjective.cpp:64
namespace f4m_140577380 {
void BGSQuestObjective_ClearTargetList(void*);
void BSFixedStringCS_dtor(void*);

void BGSQuestObjective_dtor(void* apArg1)
{
    BGSQuestObjective_ClearTargetList(apArg1);
    BSFixedStringCS_dtor(apArg1);
}
}   // namespace f4m_140577380

// @f4 0x1405773a0
// BGSQuestObjective::InitializeData   bgsquestobjective.cpp:69
namespace f4m_1405773b0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned short u1c;
	unsigned short u1e;
	unsigned int u20;
};

extern char DAT_142c4bb83[];
unsigned __int64 BGSLocalizedString_SetString(Object*, void*);

void BGSQuestObjective_InitializeData(Object* apThis)
{
	apThis->u1c = 0;
	unsigned __int64 r0 = BGSLocalizedString_SetString(apThis, DAT_142c4bb83);
	unsigned __int64 v0 = r0;
	apThis->u1e = 0;
	apThis->u8 = 0;
	apThis->u20 = 0;
	apThis->u18 = 0;
	apThis->u10 = 0;
}
}   // namespace f4m_1405773b0

// @f4 0x140577400
// BGSQuestObjective::InitItem   bgsquestobjective.cpp:86
namespace f4m_140577410 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void** items;
    uint32_t count;
    uint8_t unknown01c[0x2];
    uint8_t unknown01e;
};

void TESQuestTarget_InitItem(void* item, void* value);

void BGSQuestObjective_InitItem(Object* object, void* value)
{
    if (object->unknown01e == 0)
    {
        object->unknown008 = value;
        for (uint32_t i = 0; i < object->count; ++i)
            TESQuestTarget_InitItem(object->items[i], value);
        object->unknown01e = 1;
    }
}
}   // namespace f4m_140577410

// @f4 0x140577470
// BGSQuestObjective::Load   bgsquestobjective.cpp:113
namespace f4m_140577480 {
struct Reader_140577480 {
    uint8_t unk00[0x2b8];    
    uint32_t unk2b8;         
};

struct Target_140577480 {
    uint8_t unk00[0x1c];     
    uint16_t unk1c;          
    uint32_t unk20;          
};

uint32_t TESFile_GetTESChunk(Reader_140577480* reader);
void TESFile_GetChunkData(Reader_140577480* reader, void* buffer, uint32_t size);
bool TESFile_NextChunk(Reader_140577480* reader);
void BGSLocalizedString_LoadChunk(Target_140577480* target, Reader_140577480* reader);

void BGSQuestObjective_Load(Target_140577480* target, Reader_140577480* reader)
{
    uint32_t tag = TESFile_GetTESChunk(reader);
    if (tag == 0)
        return;

    for (;;) {
        switch (tag) {
        case 0x4A424F51u:
            if (reader->unk2b8 == 4) {
                uint32_t buffer = 0;
                TESFile_GetChunkData(reader, &buffer, 4);
                target->unk1c = (uint16_t)buffer;
            } else {
                TESFile_GetChunkData(reader, &target->unk1c, 2);
            }
            break;
        case 0x4D414E46u:
            TESFile_GetChunkData(reader, &target->unk20, 4);
            break;
        case 0x4D414E4Eu:
            BGSLocalizedString_LoadChunk(target, reader);
            return;
        }
        if (!TESFile_NextChunk(reader))
            return;
        tag = TESFile_GetTESChunk(reader);
        if (tag == 0)
            return;
    }
}
}   // namespace f4m_140577480

// @f4 0x140577540
// BGSQuestObjective::AddTarget   bgsquestobjective.cpp:147
namespace f4m_140577550 {
extern "C" {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

__int64 MemoryManager_Allocate(__int64, __int64, int, int);  // MemoryManager::Allocate
void MemoryManager_Deallocate(__int64, __int64, int);         // MemoryManager::Deallocate
void MemoryManager_UpdateInitState(__int64, __int64);              // MemoryManager::UpdateInitState
}

inline void* operator new[](size_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)&DAT_1438cce00);
    return (void*)MemoryManager_Allocate((__int64)DAT_1438cc980, count, 0, 0);
}

struct TESQuest;        // src: PDB 1.10.155
struct TESQuestTarget;  // src: PDB 1.10.155

struct BGSQuestObjective  // src: PDB 1.10.155
{
    char strDisplayText[8];
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    unsigned int uiNumTargets;
    unsigned short usIndex;
    bool bInitialized;
    char cState;
    unsigned int uiFlags;

    void AddTarget(TESQuestTarget* apTarget);  // src: PC_PDB_2019 0x140577550
};

void BGSQuestObjective::AddTarget(TESQuestTarget* apTarget)
{
    if (apTarget == nullptr)
        return;

    TESQuestTarget** newTargets = new TESQuestTarget*[uiNumTargets + 1];

    for (unsigned int i = 0; i < uiNumTargets; ++i)
        newTargets[i] = pTargetsA[i];
    newTargets[uiNumTargets] = apTarget;
    ++uiNumTargets;

    TESQuestTarget** oldTargets = pTargetsA;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)&DAT_1438cce00);
    MemoryManager_Deallocate((__int64)DAT_1438cc980, (__int64)oldTargets, 0);
    pTargetsA = newTargets;
}
}   // namespace f4m_140577550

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

// @f4 0x140577750
// BGSQuestObjective::ClearTargetList   bgsquestobjective.cpp:161
namespace f4m_140577760 {
struct BGSQuestObjective
{
    uint8_t pad0[0x10];
    void* pTargetsA;
    unsigned int uiNumTargets;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void TESQuestTarget_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BGSQuestObjective_ClearTargetList(BGSQuestObjective* apThis)
{
    if (apThis->pTargetsA != 0)
    {
        unsigned int i = 0;
        if (i < apThis->uiNumTargets)
        {
            do
            {
                void* target = ((void**)apThis->pTargetsA)[i];
                if (target != 0)
                {
                    TESQuestTarget_dtor(target);
                    if (DAT_1438cce00 != 2)
                    {
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(DAT_1438cc980, target, 0);
                }
                ++i;
            } while (i < apThis->uiNumTargets);
        }
        void* targets = apThis->pTargetsA;
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, targets, 0);
        apThis->pTargetsA = 0;
        apThis->uiNumTargets = 0;
    }
}
}   // namespace f4m_140577760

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

// @f4 0x140577930
// BGSQuestObjective::UpdateCurrentTargetList   bgsquestobjective.cpp:246
namespace f4m_140577940 {
struct Scratch_FUN_140577940 {
    void* field0;
    void* field8;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    uint32_t field60;
    uint32_t field64;
};

uint8_t* ConditionCheckParams_ctor(uint8_t* buf);
void ConditionCheckParams_InitFromForm(uint8_t* buf, void* arg);

struct Job_FUN_140577940 {
    void* source;
    void* target;
    uint8_t* buffer;
    uint8_t flag;
};

struct Holder_FUN_140577940 {
    void* field0;
    void* field8;
    void* field10;
    uint32_t field18;
    uint16_t field1c;
    uint8_t field1e;
    uint8_t mode;
    void BGSQuestObjective_UpdateCurrentTargetList(void* source, uint8_t flag);
};

void BGSQuestObjective_VisitTargets(Holder_FUN_140577940* self, Job_FUN_140577940* job);

void Holder_FUN_140577940::BGSQuestObjective_UpdateCurrentTargetList(void* source, uint8_t flag)
{
    if (mode == 1) {
        Scratch_FUN_140577940 scratch;
        uint8_t* buf = (uint8_t*)&scratch;
        ConditionCheckParams_ctor(buf);
        ConditionCheckParams_InitFromForm(buf, field8);
        Job_FUN_140577940 job;
        job.source = source;
        job.target = field8;
        job.buffer = buf;
        job.flag = flag;
        BGSQuestObjective_VisitTargets(this, &job);
    }
}
}   // namespace f4m_140577940

// @f4 0x1405779b0
// BGSQuestObjective::UpdateCurrentTargetList   bgsquestobjective.cpp:261
namespace f4m_1405779c0 {
struct TESQuest {};
struct TESQuestTarget {};

template <class T>
struct BSScrapArray
{
    void* elems;
    unsigned int count;
    unsigned int capacity;
};

struct ConditionCheckParams
{
    unsigned char data[0x70];
};

struct TargetListUpdater
{
    BSScrapArray<TESQuestTarget*>* ArrayToFill; // 0x00
    TESQuest* pOwnerQuest;                     // 0x08
    ConditionCheckParams* ParamData;           // 0x10
    bool bPath;                                // 0x18
};

extern "C" void ConditionCheckParams_ctor(ConditionCheckParams* params);
extern "C" void ConditionCheckParams_InitFromForm(ConditionCheckParams* params, TESQuest* quest);
extern "C" void BGSQuestObjective_VisitTargets_2(void* self, TargetListUpdater* updater);

struct BGSQuestObjective
{
    unsigned char strDisplayText[8]; // 0x00
    TESQuest* pOwnerQuest;           // 0x08
    TESQuestTarget** pTargetsA;      // 0x10
    unsigned int uiNumTargets;       // 0x18
    unsigned short usIndex;          // 0x1c
    bool bInitialized;               // 0x1e
    char cState;                     // 0x1f
    unsigned int uiFlags;            // 0x20

    void UpdateCurrentTargetList(BSScrapArray<TESQuestTarget*>& arTargetArray, bool abPath);
};

// src: PC_PDB_2019 0x1405779c0
void BGSQuestObjective::UpdateCurrentTargetList(BSScrapArray<TESQuestTarget*>& arTargetArray, bool abPath)
{
    if (cState == 1)
    {
        ConditionCheckParams paramdata;
        ConditionCheckParams_ctor(&paramdata);
        ConditionCheckParams_InitFromForm(&paramdata, pOwnerQuest);

        TargetListUpdater updater;
        updater.pOwnerQuest = pOwnerQuest;
        updater.ArrayToFill = &arTargetArray;
        updater.bPath = abPath;
        updater.ParamData = &paramdata;
        BGSQuestObjective_VisitTargets_2(this, &updater);
    }
}
}   // namespace f4m_1405779c0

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

// @f4 0x140577bc0
// ObjectiveState::RegisterSink   bgsquestobjective.cpp:41
namespace f4m_140577bd0 {
struct Object;
struct Owner;
Owner* ObjectiveState_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ObjectiveState_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(ObjectiveState_QEventSource(object), object);
}
}   // namespace f4m_140577bd0

// @f4 0x140577bf0
// ObjectiveState::UnregisterSink   bgsquestobjective.cpp:46
namespace f4m_140577c00 {
struct Object;
struct Owner;
Owner* ObjectiveState_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ObjectiveState_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(ObjectiveState_QEventSource(object), object);
}
}   // namespace f4m_140577c00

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

// @f4 0x140577c60
// <lambda_76a9ebff6fc01197867e8a4c2c7a5d48>::operator()   bgsbasealias.h:166
namespace f4m_140577c70 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_76a9ebff_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140577c70

// @f4 0x140577c90
// <lambda_76a9ebff6fc01197867e8a4c2c7a5d48>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140577ca0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_76a9ebff(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140577ca0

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

// @f4 0x140577d70
// <lambda_d30750f99abb1ac3c30bfce4fd03c059>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140577d80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d30750f9_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140577d80

// @f4 0x140577df0
// <lambda_b6841fac1a026b6a05da3aee8473e898>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140577e00 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b6841fac_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140577e00

// @f4 0x140577e80
// <lambda_ef926fefb086460d58c189e0d6a7cc62>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140577e90 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_ef926fef_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140577e90

// @f4 0x140577ed0
// <lambda_ef926fefb086460d58c189e0d6a7cc62>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140577ee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ef926fef(ManagedObject* const& object)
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
}   // namespace f4m_140577ee0

// @f4 0x140577f50
// <lambda_1415c2d6ffc711469b88fc55673d1724>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140577f60 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_1415c2d6_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140577f60

// @f4 0x140577f70
// <lambda_1415c2d6ffc711469b88fc55673d1724>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140577f80 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_1415c2d6(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140577f80

// @f4 0x140577fa0
// BSTArray<TESQuestTarget *,BSTArrayHeapAllocator>::BSTArray<TESQuestTarget *,BSTArrayHeapAllocator><TESQuestTarget *,BSScrapArrayAllocator>   bstarray.inl:121
namespace f4m_140577fb0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class TESQuestTarget;

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140577fb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140577fb0Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<TESQuestTarget*, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x140577fb0
class Unknown140577fb0Source {
public:
    TESQuestTarget* const* begin() const
    {
        TESQuestTarget* const* first = nullptr;
        if (base.size) {
            first = static_cast<TESQuestTarget* const*>(allocator.data);
        }
        return first;
    }
    TESQuestTarget* const* end() const
    {
        TESQuestTarget* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESQuestTarget* const*>(allocator.data) + base.size;
        }
        return last;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<TESQuestTarget*> on the heap allocator.  src: PC_PDB_2019 0x140577fb0
class Unknown140577fb0 {
public:
    // The copy constructor from a scrap array.  src: PC_PDB_2019 0x140577fb0
    Unknown140577fb0* BSTArray_ctor(const Unknown140577fb0Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown140577fb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(TESQuestTarget*));
    }

    void Add(TESQuestTarget* const& item)
    {
        Unknown140577fb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(TESQuestTarget*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<TESQuestTarget**>(allocator.data) + index) TESQuestTarget*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown140577fb0* Unknown140577fb0::BSTArray_ctor(const Unknown140577fb0Source& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    TESQuestTarget* const* item = aCopy.begin();
    TESQuestTarget* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_140577fb0

// @f4 0x140578120
// Find<BSTEventSink<ObjectiveState::Event> *,ArrayEqualFunctor<BSTEventSink<ObjectiveState::Event> *,BSTEventSink<ObjectiveState::Event> *>,BSTArrayHeapAllocator,BSTEventSink<ObjectiveState::Event> *>   bstarrayalg.h:197
namespace f4m_140578130 {
struct ReferenceArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocator;
    uint32_t size;
};

uint32_t Find_f(const ReferenceArray* references, void* const& target, uint32_t first)
{
    const uint32_t missing = uint32_t(-1);
    uint32_t result = missing;
    const uint32_t count = references->size;
    for (uint32_t index = first; index < count && result == missing; ++index)
    {
        if (references->entries[index] == target)
        {
            result = index;
        }
    }
    return result;
}
}   // namespace f4m_140578130

// @f4 0x140578170
// Find<BSTEventSink<ObjectiveState::Event> *,BSTArrayHeapAllocator,BSTEventSink<ObjectiveState::Event> *>   bstarrayalg.h:220
namespace f4m_140578180 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140578180

// @f4 0x1405781c0
// Find<TESQuestTarget *,ArrayEqualFunctor<TESQuestTarget *,TESQuestTarget *>,BSScrapArrayAllocator,TESQuestTarget *>   bstarrayalg.h:197
namespace f4m_1405781d0 {
int32_t Find_3(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1405781d0

// @f4 0x140578210
// Find<TESQuestTarget *,ArrayEqualFunctor<TESQuestTarget *,TESQuestTarget *>,BSTArrayHeapAllocator,TESQuestTarget *>   bstarrayalg.h:197
namespace f4m_140578220 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_4(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140578220

// @f4 0x140578260
// Find<TESQuestTarget *,BSScrapArrayAllocator,TESQuestTarget *>   bstarrayalg.h:215
namespace f4m_140578270 {
int32_t Find_5(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140578270

// @f4 0x1405782b0
// Find<TESQuestTarget *,BSTArrayHeapAllocator,TESQuestTarget *>   bstarrayalg.h:215
namespace f4m_1405782c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_6(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405782c0

// @f4 0x140578300
// IsInArray<BSTEventSink<ObjectiveState::Event> *,ArrayEqualFunctor<BSTEventSink<ObjectiveState::Event> *,BSTEventSink<ObjectiveState::Event> *>,BSTArrayHeapAllocator,BSTEventSink<ObjectiveState::Event>   bstarrayalg.h:305
namespace f4m_140578310 {
struct Arr_140578310
{
    void** elems;             // 0x00
    unsigned long long pad;   // 0x08
    unsigned int count;       // 0x10
};

// src: PDB 1.10.155
bool IsInArray_f(Arr_140578310* self, void** item)
{
    unsigned int count = self->count;
    int found = -1;
    for (unsigned int i = 0; i < count && found == -1; ++i)
    {
        if (self->elems[i] == *item)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_140578310

// @f4 0x140578360
// IsInArray<BSTEventSink<ObjectiveState::Event> *,BSTArrayHeapAllocator,BSTEventSink<ObjectiveState::Event> *>   bstarrayalg.h:310
namespace f4m_140578370 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_2(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140578370

// @f4 0x1405783c0
// BGSQuestObjective::VisitTargets<`anonymous namespace'::TargetListUpdater<TESQuestTarget *,BSScrapArrayAllocator> >   bgsquestobjective.h:77
namespace f4m_1405783d0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1405783d0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class TESQuest;
class TESQuestTarget;
struct ConditionCheckParams;

// A BSTArray of quest targets.  src: PC_PDB_2019 (BSTArray<TESQuestTarget*, BSScrapArrayAllocator>)
class Unknown1405783d0Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(TESQuestTarget* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<TESQuestTarget**>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(TESQuestTarget* const& item)
    {
        Unknown1405783d0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(TESQuestTarget*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<TESQuestTarget**>(pBuffer) + index) TESQuestTarget*(item);
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(pBuffer, index, size - moved, moved, sizeof(TESQuestTarget*));
        --size;
    }
};

// A target of a quest objective.  src: PC_PDB_2019 (layout)
class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& arQuest, ConditionCheckParams* apParams, bool abForce);

    uint8_t cFlags;
    void* objConditions;
    uint32_t uiTargetAlias;
    void* pKeyword;
    BSTArrayHeapAllocator TargetAllocator;
    BSTArrayBase TargetA;
};

// Keeps a list of the targets that currently have references (TargetListUpdater, a functor in the game's code).
struct Unknown1405783d0Updater {
    void operator()(TESQuestTarget* apTarget) const
    {
        uint32_t index = pList->GetItemIndex(apTarget);
        apTarget->UpdateTargetArray(*pQuest, pParams, bForce);
        if (apTarget->TargetA.size) {
            if (index == (uint32_t)-1) {
                pList->Add(apTarget);
            }
        } else if (index != (uint32_t)-1) {
            pList->RemoveFast(index);
        }
    }

    Unknown1405783d0Array* pList;
    const TESQuest* pQuest;
    ConditionCheckParams* pParams;
    bool bForce;
};

// An objective of a quest.  src: PC_PDB_2019 (layout)
class BGSQuestObjective {
public:
    // BGSQuestObjective::VisitTargets<TargetListUpdater<TESQuestTarget*, BSScrapArrayAllocator>>.  src: PC_PDB_2019 0x1405783d0
    void BGSQuestObjective_VisitTargets_2(Unknown1405783d0Updater& arFunc);

    const char* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    uint32_t uiNumTargets;
    uint16_t usIndex;
    bool bInitialized;
    int8_t cState;
    uint32_t uiFlags;
};

// Calls the functor on every target of the objective.
void BGSQuestObjective::BGSQuestObjective_VisitTargets_2(Unknown1405783d0Updater& arFunc)
{
    for (uint32_t i = 0; i < uiNumTargets; ++i) {
        arFunc(pTargetsA[i]);
    }
}
}   // namespace f4m_1405783d0

// @f4 0x140578510
// BGSQuestObjective::VisitTargets<`anonymous namespace'::TargetListUpdater<TESQuestTarget *,BSTArrayHeapAllocator> >   bgsquestobjective.h:77
namespace f4m_140578520 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];


// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140578520Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESQuest;
class TESQuestTarget;
struct ConditionCheckParams;

// A BSTArray of quest targets.  src: PC_PDB_2019 (BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>)
class Unknown140578520Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(TESQuestTarget* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<TESQuestTarget**>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(TESQuestTarget* const& item)
    {
        Unknown140578520Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESQuestTarget*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<TESQuestTarget**>(data) + index) TESQuestTarget*(item);
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(TESQuestTarget*));
        --size;
    }
};

// A target of a quest objective.  src: PC_PDB_2019 (layout)
class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& arQuest, ConditionCheckParams* apParams, bool abForce);

    uint8_t cFlags;
    void* objConditions;
    uint32_t uiTargetAlias;
    void* pKeyword;
    BSTArrayHeapAllocator TargetAllocator;
    BSTArrayBase TargetA;
};

// Keeps a list of the targets that currently have references (TargetListUpdater, a functor in the game's code).
struct Unknown140578520Updater {
    void operator()(TESQuestTarget* apTarget) const
    {
        uint32_t index = pList->GetItemIndex(apTarget);
        apTarget->UpdateTargetArray(*pQuest, pParams, bForce);
        if (apTarget->TargetA.size) {
            if (index == (uint32_t)-1) {
                pList->Add(apTarget);
            }
        } else if (index != (uint32_t)-1) {
            pList->RemoveFast(index);
        }
    }

    Unknown140578520Array* pList;
    const TESQuest* pQuest;
    ConditionCheckParams* pParams;
    bool bForce;
};

// An objective of a quest.  src: PC_PDB_2019 (layout)
class BGSQuestObjective {
public:
    // BGSQuestObjective::VisitTargets<TargetListUpdater<TESQuestTarget*, BSTArrayHeapAllocator>>.  src: PC_PDB_2019 0x140578520
    void BGSQuestObjective_VisitTargets(Unknown140578520Updater& arFunc);

    const char* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    uint32_t uiNumTargets;
    uint16_t usIndex;
    bool bInitialized;
    int8_t cState;
    uint32_t uiFlags;
};

// Calls the functor on every target of the objective.
void BGSQuestObjective::BGSQuestObjective_VisitTargets(Unknown140578520Updater& arFunc)
{
    for (uint32_t i = 0; i < uiNumTargets; ++i) {
        arFunc(pTargetsA[i]);
    }
}
}   // namespace f4m_140578520

// @f4 0x140578660
// BSTArray<BSTEventSink<ObjectiveState::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ObjectiveState::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140578670 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140578670

// @f4 0x1405786a0
// BSTEventSource<ObjectiveState::Event>::BSTEventSource<ObjectiveState::Event>   bstevent.h:126
namespace f4m_1405786b0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1405786B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1405786B0();
};

// Starts unlocked with empty lists.
LockedLists1405786B0::LockedLists1405786B0() : flag(false)
{
}
}   // namespace f4m_1405786b0

// @f4 0x140578710
// BSTObjectArena<BGSQuestObjective *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BGSQuestObjective *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140578720 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140578720

// @f4 0x1405787d0
// BSTArray<BSTEventSink<ObjectiveState::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ObjectiveState::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405787e0 {
struct BSTEventSinkObjectiveState_Event;  // BSTEventSink<ObjectiveState::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ObjectiveState::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectiveState_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkObjectiveState_EventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1405787e0

// @f4 0x140578810
// BSTArray<TESQuestTarget *,BSTArrayHeapAllocator>::~BSTArray<TESQuestTarget *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140578820 {
struct TESQuestTarget;  // TESQuestTarget
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>
struct TESQuestTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESQuestTargetPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140578820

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

// @f4 0x140578910
// BSTObjectArena<BGSQuestObjective *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BGSQuestObjective *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_140578920 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_140578920

// @f4 0x140578b30
// `anonymous namespace'::TargetListUpdater<TESQuestTarget *,BSScrapArrayAllocator>::operator()   bgsquestobjective.cpp:212
namespace f4m_140578b40 {
class TESQuest {};
struct ConditionCheckParams {};
struct BGSKeyword {};
struct TESCondition {};
struct REF_DATA {};

namespace BSContainer {
enum ForEachResult {
    kContinue = 1,
    kStop = 0
};
}

class BSScrapArrayAllocator {};

class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& aQuest, ConditionCheckParams* apParams, bool aBool);

    unsigned char cFlags;
    unsigned char pad0[7];
    TESCondition objConditions;
    unsigned int uiTargetAlias;
    unsigned char pad1[4];
    BGSKeyword* pKeyword;
    unsigned char pad2[16];
    unsigned int refDataCount;
};

// A BSTArray with the scrap allocator: the allocator object leads, then the
// element buffer, its capacity, and the shared array base.
struct TargetArray {
    BSScrapArrayAllocator allocator;
    TESQuestTarget** data;
    uint32_t capacity;
    uint32_t reserved;
    BSTArrayBase base;
};

namespace {
template <class T, class Allocator>
struct TargetListUpdater {
    TargetArray* targets;
    const TESQuest& quest;
    ConditionCheckParams* params;
    bool flag;
    BSContainer::ForEachResult operator()(TESQuestTarget* apTarget);
};
BSContainer::ForEachResult TargetListUpdater<TESQuestTarget*, BSScrapArrayAllocator>::operator()(
    TESQuestTarget* apTarget)  // src: PC_PDB_2019 0x140578b40
{

    uint32_t index = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < this->targets->base.size && index == 0xFFFFFFFFu; ++i) {
        if (this->targets->data[i] == apTarget)
            index = i;
    }

    apTarget->UpdateTargetArray(this->quest, this->params, this->flag);

    if (apTarget->refDataCount != 0) {
        if (index != 0xFFFFFFFFu)
            return BSContainer::kContinue;
        TargetArray* arr = this->targets;
        uint32_t newIndex = arr->base.AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arr->allocator), arr->capacity, 8u);
        if (newIndex != 0xFFFFFFFFu) {
            TESQuestTarget** slot = arr->data + newIndex;
            if (slot) {
                *slot = apTarget;
                return BSContainer::kContinue;
            }
            return BSContainer::kContinue;
        }
        return BSContainer::kContinue;
    }
    if (index != 0xFFFFFFFFu) {
        TargetArray* arr = this->targets;
        uint32_t backCount = 1u;
        uint32_t remaining = arr->base.size - index - 1u;
        if (remaining < backCount)
            backCount = remaining;
        arr->base.MoveItems(arr->data, index, arr->base.size - backCount, backCount, 8u);
        --arr->base.size;
    }
    return BSContainer::kContinue;
}
}  // namespace
}   // namespace f4m_140578b40

// @f4 0x140578c50
// `anonymous namespace'::TargetListUpdater<TESQuestTarget *,BSTArrayHeapAllocator>::operator()   bgsquestobjective.cpp:212
namespace f4m_140578c60 {
// An item the visitor sorts: its count at +0x30.
struct C8C60Item {
    char unk00[0x30];   // 00
    uint32_t count;     // 30
};

// The list of items with a count.
struct C8C60List {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase items;                // 10
};

// What the visitor captures.
struct C8C60Capture {
    C8C60List* list;    // 00
    void* unk08;        // 08
    void* unk10;        // 10
    bool unk18;         // 18
};

void TESQuestTarget_UpdateTargetArray(C8C60Item* item, void* unk1, void* unk2, bool unk3);  // updates the item

// src: reasoned name (a visitor keeping a list of counted items; the real name is not known yet).
// Updates the item, then keeps the list in step: an item with a count is added when missing, one without is
// removed (the last item takes its place). Always returns 1.
uint32_t TargetListUpdater_op_call(C8C60Capture* capture, C8C60Item* item)
{
    C8C60List* list = capture->list;
    const uint32_t size = list->items.size;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<C8C60Item**>(list->allocator.data)[i] == item) {
            index = i;
        }
    }
    TESQuestTarget_UpdateTargetArray(item, capture->unk08, capture->unk10, capture->unk18);
    if (item->count) {
        if (index == 0xFFFFFFFF) {
            C8C60List* target = capture->list;
            const uint32_t slot = target->items.AddUninitialized(
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&target->allocator), target->allocator.capacity,
                sizeof(C8C60Item*));
            if (slot != 0xFFFFFFFF) {
                new (&static_cast<C8C60Item**>(target->allocator.data)[slot]) C8C60Item*(item);
            }
        }
    } else if (index != 0xFFFFFFFF) {
        C8C60List* target = capture->list;
        const uint32_t last = target->items.size;
        const uint32_t after = last - index - 1;
        const uint32_t moved = after < 1 ? after : 1;
        target->items.MoveItems(target->allocator.data, index, last - moved, moved, sizeof(C8C60Item*));
        --target->items.size;
    }
    return 1;
}
}   // namespace f4m_140578c60

// @f4 0x140578d70
// TESQuestTarget::`scalar deleting destructor'
namespace f4m_140578d80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESQuestTarget_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESQuestTarget_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESQuestTarget_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140578d80

// @f4 0x140578dd0
// BSTArray<BSTEventSink<ObjectiveState::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140578de0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140578de0

// @f4 0x140578e30
// BSTArray<TESQuestTarget *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140578e40 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_2(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_140578e40

// @f4 0x140578e90
// BSTArray<TESQuestTarget *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140578ea0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140578ea0

// @f4 0x140578ef0
// BSTArray<BSTEventSink<ObjectiveState::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140578f00 {
struct BSTEventSinkObjectiveState_Event;  // BSTEventSink<ObjectiveState::Event>

// BSTArray<BSTEventSink<ObjectiveState::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectiveState_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkObjectiveState_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkObjectiveState_Event*));
}
}   // namespace f4m_140578f00

// @f4 0x140578f30
// BSTArray<TESQuestTarget *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140578f40 {
struct TESQuestTarget;  // TESQuestTarget
class ScrapHeap;

// BSTArray<TESQuestTarget*, BSScrapArrayAllocator>
struct TESQuestTargetPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestTargetPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuestTarget*));
}
}   // namespace f4m_140578f40

// @f4 0x140578f70
// BSTArray<TESQuestTarget *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140578f80 {
struct TESQuestTarget;  // TESQuestTarget

// BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>
struct TESQuestTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestTargetPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuestTarget*));
}
}   // namespace f4m_140578f80

// @f4 0x140578fb0
// BSTObjectArena<BGSQuestObjective *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_140578fc0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140578fc0

// @f4 0x140579020
// BSTArray<BSTEventSink<ObjectiveState::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140579030 {
struct BSTEventSinkObjectiveState_Event;  // BSTEventSink<ObjectiveState::Event>

// BSTArray<BSTEventSink<ObjectiveState::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectiveState_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkObjectiveState_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140579030

// @f4 0x140579050
// BSTArray<TESQuestTarget *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140579060 {
struct TESQuestTarget;  // TESQuestTarget

// BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>
struct TESQuestTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESQuestTargetPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140579060

// @f4 0x140579080
// BSTObjectArena<BGSQuestObjective *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140579090 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140579090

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

// @f4 0x140579260
// BSTArray<BSTEventSink<ObjectiveState::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140579270 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140579270

// @f4 0x140579270
// BSTArray<TESQuestTarget *,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140579280 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140579280

// @f4 0x140579280
// BSTArray<TESQuestTarget *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140579290 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140579290

// @f4 0x140579290
// BSTObjectArena<BGSQuestObjective *,BSTObjectArenaScrapAlloc,32>::End   bstobjectarena.h:535
namespace f4m_1405792a0 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_End() const;
};

Position PagedBuffer::BSTObjectArena_End() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_1405792a0

// @f4 0x1405792d0
// BSTArray<TESQuestTarget *,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1405792e0 {
struct DispatchView1405792e0 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1405792e0* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView1405792e0 view = { DAT_142c4a948, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_1405792e0

// @f4 0x140579320
// BSTArray<BSTEventSink<ObjectiveState::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140579330 {
struct BSTEventSinkObjectiveState_Event;  // BSTEventSink<ObjectiveState::Event>

// BSTArray<BSTEventSink<ObjectiveState::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectiveState_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkObjectiveState_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkObjectiveState_Event*));
}
}   // namespace f4m_140579330

// @f4 0x140579350
// BSTArray<TESQuestTarget *,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140579360 {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void BSTArray_MoveItems(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_140579360

// @f4 0x140579380
// BSTArray<TESQuestTarget *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140579390 {
struct TESQuestTarget;  // TESQuestTarget

// BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>
struct TESQuestTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESQuestTargetPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESQuestTarget*));
}
}   // namespace f4m_140579390

// @f4 0x1405793b0
// BSTEventSource<ObjectiveState::Event>::Notify   bstevent.h:207
namespace f4m_1405793c0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405793c0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1405793c0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent1405793c0;
class Unknown1405793c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1405793c0 {
public:
    virtual ~UnknownSink1405793c0();
    virtual int ProcessEvent(const UnknownEvent1405793c0* event, Unknown1405793c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1405793c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1405793c0*> sinks;
    BSTArray<UnknownSink1405793c0*> pendingRegisters;
    BSTArray<UnknownSink1405793c0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent1405793c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1405793c0::BSTEventSource_Notify(const UnknownEvent1405793c0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_1405793c0

// @f4 0x140579710
// BSTEventSource<ObjectiveState::Event>::RegisterSink   bstevent.h:131
namespace f4m_140579720 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140579720

// @f4 0x1405798c0
// BSTArray<BSTEventSink<ObjectiveState::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1405798d0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1405798d0

// @f4 0x140579920
// BSTArray<TESQuestTarget *,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140579930 {
struct ScrapHeap;
struct ArrayEntry;

struct ScrapPointerArray
{
    ScrapHeap* heap;
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void BSTArray_RemoveFast_2(uint32_t first, uint32_t removed);
};

void BSTArrayBase_MoveItems(uint32_t* size, ArrayEntry** entries, uint32_t destination,
    uint32_t source, uint32_t moveCount, uint32_t elementSize);

void ScrapPointerArray::BSTArray_RemoveFast_2(uint32_t first, uint32_t removed)
{
    const uint32_t trailingCount = count - first - removed;
    const uint32_t moveCount = trailingCount < removed ? trailingCount : removed;
    BSTArrayBase_MoveItems(&count, entries, first, count - moveCount, moveCount, sizeof(ArrayEntry*));
    count -= removed;
}
}   // namespace f4m_140579930

// @f4 0x140579980
// BSTArray<TESQuestTarget *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140579990 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140579990

// @f4 0x1405799e0
// BSTObjectArena<BGSQuestObjective *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1405799f0 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1405799f0

// @f4 0x140579a70
// BSTEventSource<ObjectiveState::Event>::UnregisterSink   bstevent.h:166
namespace f4m_140579a80 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140579a80

// @f4 0x140579c50
// BSTObjectArena<BGSQuestObjective *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140579c60 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140579c60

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

// @f4 0x1429d44d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d44e0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d44e0

// @f4 0x1429d44e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d44f0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d44f0

// @f4 0x1429d44f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d4500 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d4500

// @f4 0x1429d4500
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d4510 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d4510

// @f4 0x1429d4520
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d4530 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d4530

// @f4 0x1429d4540
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d4550 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d4550

// @f4 0x1429d4550
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d4560 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d4560

// @f4 0x1429d4570
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d4580 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d4580

// @f4 0x1429d4590
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d45a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d45a0

// @f4 0x1429d45b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d45c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d45c0

// @f4 0x1429d4630
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d4640 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459da7a4;
extern float DAT_1459da7a8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459da7a4 = fBS2HkScaleSC_f;
	DAT_1459da7a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d4640

// @f4 0x1429d4660
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d4670 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459da794;
extern float DAT_1459da798;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459da794 = fHk2BSScaleSC;
	DAT_1459da798 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d4670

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

// @f4 0x142b6d8f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6d900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b6d900

// @f4 0x142b6d900
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6d910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b6d910

// @f4 0x142b6d910
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6d920 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b6d920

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
