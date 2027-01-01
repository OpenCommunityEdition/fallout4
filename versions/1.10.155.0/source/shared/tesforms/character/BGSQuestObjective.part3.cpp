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
