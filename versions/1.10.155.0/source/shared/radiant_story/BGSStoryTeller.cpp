#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "TESForm.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <atomic>
#include <stdint.h>

// @f4 0x1407f88d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407f88e0 {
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
}   // namespace f4m_1407f88e0

// @f4 0x1407f8920
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407f8930 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407f8930 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407f8930 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407f8930* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1407f8930* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1407f8930** item)
{
    EntryManager1407f8930* manager = DAT_1458cd0a0;
    Entry1407f8930* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407f8930

// @f4 0x1407f8970
// BGSStoryTeller::BGSStoryTeller   bgsstoryteller.cpp:76
namespace f4m_1407f8980 {
class BGSStoryTeller;

void BSTArrayHeapAllocator_ctor(void* allocator) throw();   // the heap allocator's constructor
void BSTArrayBase_ctor(uint32_t* size) throw();    // the array base's constructor
void TESObjectREFR_Events_RegisterForQuestStageItemDone(BGSStoryTeller* teller) throw();  // registers the story teller

extern BGSStoryTeller* DAT_1458d0778;  // the story teller singleton
extern void* DAT_1436e8dc0;            // the shared empty-chain sentinel of its map

// An array member as the story teller holds it: the heap block and the count.
struct S8980Array {
    void* data;           // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    S8980Array()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&size);
    }
};

// The story teller's map (0x30 bytes, at +0xD8).
struct S8980Map {
    char unk00[0x0C];      // 00
    uint32_t capacity;     // 0C
    uint32_t freeCount;    // 10
    uint32_t goodCount;    // 14
    void* sentinel;        // 18
    char unk20[0x08];      // 20
    void* entries;         // 28

    S8980Map() : capacity(0), freeCount(0), goodCount(0), sentinel(&DAT_1436e8dc0), entries(NULL) {}
};

// src: RTTI .?AV?$BSTEventSink@UTESQuestStageItemDoneEvent@@@@
struct TESQuestStageItemDoneEvent;
template <class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event* event, void* source) = 0;
};

// src: RTTI .?AU?$BSTSingletonSDM@VBGSStoryTeller@@UBSTSingletonSDMOpStaticBuffer@@@@ (simplified): publishes the
// object as the singleton when it is built.
template <class T>
struct S8980Singleton {
    char unk00;   // 00

    S8980Singleton();
};

// src: RTTI .?AVBGSStoryTeller@@
class BGSStoryTeller : public BSTEventSink<TESQuestStageItemDoneEvent>, public S8980Singleton<BGSStoryTeller> {
public:
    __forceinline BGSStoryTeller() : unkD0(false)
    {
        TESObjectREFR_Events_RegisterForQuestStageItemDone(this);
    }
    virtual ~BGSStoryTeller();
    virtual uint32_t ProcessEvent(const TESQuestStageItemDoneEvent* event, void* source);

    static void* operator new(size_t, void* where)
    {
        return where;
    }

    static void operator delete(void*, void*)
    {
    }

    S8980Array array10;        // 10
    S8980Array array28;        // 28
    S8980Array array40;        // 40
    S8980Array array58;        // 58
    S8980Array array70;        // 70
    S8980Array array88;        // 88
    S8980Array arrayA0;        // A0
    S8980Array arrayB8;        // B8
    bool unkD0;                // D0
    S8980Map map;              // D8
};

template <class T>
__forceinline S8980Singleton<T>::S8980Singleton()
{
    DAT_1458d0778 = static_cast<T*>(this);
}

// src: RTTI .?AVBGSStoryTeller@@; its constructor.
BGSStoryTeller* BGSStoryTeller_ctor(BGSStoryTeller* teller)
{
    __assume(teller != NULL);
    return new (teller) BGSStoryTeller;
}
}   // namespace f4m_1407f8980

// @f4 0x1407f8d00
// BGSStoryTeller::ProcessEvent   bgsstoryteller.cpp:93
namespace f4m_1407f8d10 {
struct Object;

// A packed key.  src: reasoned name
struct Key {
    uint32_t id;
    uint16_t index;
    uint8_t kind;
};

void BGSStoryTeller_RemoveWaitingStageForQuest(Object* object, uint32_t id, uint16_t index, uint8_t kind);

// Unpacks the key for the call; continues with 0.
int BGSStoryTeller_ProcessEvent(Object* object, const Key* key)
{
    BGSStoryTeller_RemoveWaitingStageForQuest(object, key->id, key->index, key->kind);
    return 0;
}
}   // namespace f4m_1407f8d10

// @f4 0x1407f8dd0
// BGSStoryTeller::FindQuestsForEventsAndUpdate   bgsstoryteller.cpp:537
namespace f4m_1407f8de0 {
void BGSStoryTeller_FindQuestsForEvents(void*, void*);
void BGSStoryTeller_UpdateRunningQuests(void*, void*);

void BGSStoryTeller_FindQuestsForEventsAndUpdate(void* apArg1, void* apArg2)
{
    BGSStoryTeller_FindQuestsForEvents(apArg1, apArg2);
    BGSStoryTeller_UpdateRunningQuests(apArg1, apArg2);
}
}   // namespace f4m_1407f8de0

// @f4 0x1407f93b0
// BGSStoryTeller::FindQuestsForAllEventsInQueue   bgsstoryteller.cpp:287
namespace f4m_1407f93c0 {
// The global manager queried before the deferred reset.  src: data reference
extern "C" void* DAT_1458d32f8;
// Toggles around the per-object reset callback.  src: data reference
extern "C" bool DAT_14374b0a0;

extern "C" void BGSStoryManager_Revert(void* manager);
extern "C" void TESQuest_ClearPartialQuestData();
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void BGSStoryEventManager_ProcessEvents(void* value);
extern "C" void BGSStoryTeller_FindQuestsForEvents(void* self);

// Layout stand-in: only the fields the function reads are given real names.
struct ResetOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

// BGSStoryTeller_FindQuestsForAllEventsInQueue: 79 bytes. Runs the deferred reset when the owner is marked.
void BGSStoryTeller_FindQuestsForAllEventsInQueue(ResetOwner* self)
{
    if (self->unk20 != 0 || self->unk38 != 0)
    {
        BGSStoryManager_Revert(DAT_1458d32f8);
        TESQuest_ClearPartialQuestData();
        void* value = BSTSingletonImplicit_QInstance();
        BGSStoryEventManager_ProcessEvents(value);
        DAT_14374b0a0 = false;
        BGSStoryTeller_FindQuestsForEvents(self);
        DAT_14374b0a0 = true;
    }
}
}   // namespace f4m_1407f93c0

// @f4 0x1407f9410
// BGSStoryTeller::CompleteQuestSceneActionsforReference   bgsstoryteller.cpp:514
namespace f4m_1407f9420 {
extern __declspec(thread) uint32_t etMemContextS;
struct ScopedStatePointerArgument {
  void *value;
};
extern void BSTArray_ForEach(void *component,
                          const ScopedStatePointerArgument *argument);
// src: reasoned — forwards a pointer under a temporary thread-local operation
// state.
void ForwardPointerInThreadState(void *owner, void *value) {
  uint32_t previous = etMemContextS;
  etMemContextS = 0x72;
  ScopedStatePointerArgument argument = {value};
  BSTArray_ForEach(static_cast<uint8_t *>(owner) + 0x58, &argument);
  etMemContextS = previous;
}
}   // namespace f4m_1407f9420

// @f4 0x1407f9d30
// BGSStoryTeller::SaveGame   bgsstoryteller.cpp:875
namespace f4m_1407f9d40 {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void BGSSaveGameBuffer_SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      BGSSaveGameBuffer_SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

struct SavedRecord {
  char state[0x38];
};
struct TESForm;
extern void BGSStoryEvent_SaveGame(SavedRecord *, BGSSaveFormBuffer *);
extern void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer *, TESForm *, bool);
extern void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer *, unsigned);
template <class T> struct SaveArray {
  T *data;
  unsigned capacity, allocatorState, count;
};
struct Entry {
  unsigned key;
  void *value;
  Entry *next;
};
struct SaveVisitor {
  BGSSaveFormBuffer **output;
  int lambda_c8d321f0_op_call(const unsigned &, void *const &);
};
struct RecordCollection;
struct Iterator {
  enum Position { First, End };
  Iterator(const RecordCollection &table, Position position);
  Entry *entry;
  Entry *limit;
  ~Iterator() {}
  bool atOccupiedOrEnd() const { return entry >= limit || entry->next != 0; }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  Iterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  Entry *operator->() const { return entry; }
  bool operator!=(const Iterator &other) const { return entry != other.entry; }
};

struct RecordCollection {
  char header[0x10];
  SaveArray<SavedRecord> records, previousRecords;
  SaveArray<TESForm *> forms, added, removed;
  char details[0xd0 - 0x88];
  unsigned char flags;
  char mapState[0xe4 - 0xd1];
  unsigned capacity, freeCount;
  char allocator[0x100 - 0xec];
  Entry *entries;
};
inline Iterator::Iterator(const RecordCollection &t, Position position)
    : entry(0), limit(0) {
  if (position == First) {
    if (t.entries) {
      limit = t.entries + t.capacity;
      entry = t.entries;
      skip();
    }
  } else {
    entry = t.entries ? t.entries + t.capacity : 0;
    limit = entry;
  }
}

void BGSStoryTeller_SaveGame(RecordCollection *records, BGSSaveFormBuffer *output) {
  unsigned count = records->records.count;
  output->SaveData(&count, sizeof(count));
  for (unsigned i = 0; i < count; ++i)
    BGSStoryEvent_SaveGame(&records->records.data[i], output);
  count = records->previousRecords.count;
  output->SaveData(&count, sizeof(count));
  for (unsigned i = 0; i < count; ++i)
    BGSStoryEvent_SaveGame(&records->previousRecords.data[i], output);
  count = records->forms.count;
  output->SaveData(&count, sizeof(count));
  for (unsigned i = 0; i < count; ++i)
    BGSSaveGameBuffer_SaveFormID(output, records->forms.data[i], false);
  count = records->added.count;
  output->SaveData(&count, sizeof(count));
  for (unsigned i = 0; i < count; ++i)
    BGSSaveGameBuffer_SaveFormID(output, records->added.data[i], false);
  count = records->removed.count;
  output->SaveData(&count, sizeof(count));
  for (unsigned i = 0; i < count; ++i)
    BGSSaveGameBuffer_SaveFormID(output, records->removed.data[i], false);
  BGSSaveGameBuffer_SaveVariableSizedValue(output, records->capacity - records->freeCount);
  SaveVisitor visitor = {&output};
  Iterator it(*records, Iterator::First);
  Iterator last(*records, Iterator::End);
  int action = 1;
  while (it != last && action == 1) {
    action = visitor.lambda_c8d321f0_op_call(it->key, it->value);
    ++it;
  }
  output->SaveData(&records->flags, sizeof(records->flags));
}
}   // namespace f4m_1407f9d40

// @f4 0x1407fa590
// BGSStoryTeller::Revert   bgsstoryteller.cpp:1005
namespace f4m_1407fa5a0 {
struct OwnedObject;
struct UnkEventQueue_1407f61e0;

extern __declspec(thread) int32_t etMemContextS;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern UnkEventQueue_1407f61e0* DAT_1458d32f8;
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BGSStoryManager_Revert(void* storyManager);

struct AllocationContextScope_1407fa5a0
{
    int32_t previous;                  

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct Object_1407fa5a0
{
    BSTArrayHeapAllocator allocator;   
    BSTArrayBase base;                 
};

static inline void ClearArray_1407fa5a0(Object_1407fa5a0* array)
{
    if (array->allocator.data != 0)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

struct Object2_1407fa5a0
{
    uint64_t unk00;                    
    Object_1407fa5a0* object;           
    uint64_t unk10;                    
};

struct StoryTeller_1407fa5a0
{
    uint8_t unk00[0x10];               
    Object_1407fa5a0 array1;            
    Object_1407fa5a0 array2;            
    Object_1407fa5a0 array3;            
    Object_1407fa5a0 array4;            
    Object_1407fa5a0 array5;            
    Object_1407fa5a0 array6;            
    Object_1407fa5a0 array7;            
    Object_1407fa5a0 array8;            
    uint8_t changed;                   
    uint8_t unkD1[0x13];               
    uint32_t count;                    
    uint32_t countCopy1;               
    uint32_t countCopy2;               
    uint8_t unkF0[0x10];               
    Object2_1407fa5a0* entries;          
};

void BGSStoryTeller_Revert(StoryTeller_1407fa5a0* storyTeller, void* buffer)
{
    AllocationContextScope_1407fa5a0 scope;
    scope.Enter(0x6c);

    ClearArray_1407fa5a0(&storyTeller->array1);
    ClearArray_1407fa5a0(&storyTeller->array2);
    ClearArray_1407fa5a0(&storyTeller->array3);
    ClearArray_1407fa5a0(&storyTeller->array4);
    ClearArray_1407fa5a0(&storyTeller->array5);
    ClearArray_1407fa5a0(&storyTeller->array6);

    if (storyTeller->entries != 0)
    {
        uint32_t remaining = storyTeller->count;
        if (remaining != 0)
        {
            Object2_1407fa5a0* entry = storyTeller->entries;
            while (remaining--)
            {
                if (entry->unk10 != 0)
                {
                    Object_1407fa5a0* object = entry->object;
                    if (object != 0)
                    {
                        ClearArray_1407fa5a0(object);
                        BSTArrayBase_dtor((void*)&object->base);
                        BSTArrayHeapAllocator_dtor((void*)&object->allocator);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate((uint64_t*)&DAT_1438cc980, (OwnedObject*)object, 0);
                    }
                    entry->unk10 = 0;
                }
                ++entry;
            }
        }
    }
    else
    {
        storyTeller->count = 0;
    }

    uint32_t finalCount = storyTeller->count;
    storyTeller->countCopy1 = finalCount;
    storyTeller->countCopy2 = finalCount;
    storyTeller->changed = 0;

    ClearArray_1407fa5a0(&storyTeller->array7);
    ClearArray_1407fa5a0(&storyTeller->array8);

    BGSStoryManager_Revert((*reinterpret_cast<void**>(&DAT_1458d32f8)));
    scope.Leave();
}
}   // namespace f4m_1407fa5a0

// @f4 0x1407fa800
// BGSStoryTeller::MakeSureStartUpQuestsRunning   bgsstoryteller.cpp:863
namespace f4m_1407fa810 {
struct Object;
struct Local8;

struct Object
{
	char pad00[0xd0];
	unsigned char ud0;
};

struct Local8
{
	char pad00[0x8];
};

extern unsigned __int64 DAT_1458cf080;
void TESDataHandler_ForEachFormOfType(unsigned __int64, unsigned int, void*);

void BGSStoryTeller_MakeSureStartUpQuestsRunning(Object* apThis)
{
	Local8 kLocal8;
	apThis->ud0 = 0;
	TESDataHandler_ForEachFormOfType(DAT_1458cf080, 0x50, &kLocal8);
	apThis->ud0 = 1;
}
}   // namespace f4m_1407fa810

// @f4 0x1407fa840
// BGSStoryTeller::HandleGoDormant   bgsstoryteller.cpp:733
namespace f4m_1407fa850 {
class TESQuest;

bool TESQuest_IsSafeToFreeInfos(TESQuest* arQuest);
void TESQuest_FreeAllChildData(TESQuest* arQuest, bool abFlag);

struct QuestArray : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

class BGSStoryTeller {
public:
    void HandleGoDormant(TESQuest& arQuest);

    uint8_t immediateEventsA[0x88];
    QuestArray infoClearQuestsA;
};

void BGSStoryTeller::HandleGoDormant(TESQuest& arQuest)
{
    if (TESQuest_IsSafeToFreeInfos(&arQuest)) {
        TESQuest_FreeAllChildData(&arQuest, false);
        return;
    }

    QuestArray* arr = &infoClearQuestsA;
    uint64_t index = arr->base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(arr), arr->capacity, 8);
    TESQuest** slot = (TESQuest**)arr->data + index;
    if (slot) {
        *slot = &arQuest;
    }
}
}   // namespace f4m_1407fa850

// @f4 0x1407fad90
// BGSStoryTeller::ShutDownQuestHelper   bgsstoryteller.cpp:366
namespace f4m_1407fada0 {
// src: PC_PDB_2019 0x1407fada0
struct TESQuest
{
    uint8_t pad0[0xf4];
    uint16_t usFlags;
};

struct QuestArray_1407fada0
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    __forceinline void Add(TESQuest* quest)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&heap);
        uint32_t index = base.AddUninitialized(functor, heap.capacity, sizeof(TESQuest*));
        TESQuest** slot = (TESQuest**)heap.data + index;
        if (slot)
            *slot = quest;
    }
};

struct BGSStoryTeller
{
    uint8_t pad0[0x70];
    QuestArray_1407fada0 queuedStopQuests;
    uint8_t pad88[0x18];
    QuestArray_1407fada0 helloTopicQuests;
    QuestArray_1407fada0 greetingTopicQuests;

    void ShutDownQuestHelper(TESQuest& arQuest);
};

void TESQuest_RunShutDownStage(TESQuest* quest);

void BGSStoryTeller::ShutDownQuestHelper(TESQuest& arQuest)
{
    arQuest.usFlags |= 0x80u;
    TESQuest_RunShutDownStage(&arQuest);

    queuedStopQuests.Add(&arQuest);

    uint32_t index = 0;
    uint32_t auiCount;
    {
        QuestArray_1407fada0& list = greetingTopicQuests;
        uint32_t count = list.base.size;
        uint32_t found = 0xFFFFFFFFu;
        uint32_t i = index;
        auiCount = index + 1;
        for (; i < count && found == 0xFFFFFFFFu; ++i)
        {
            if (static_cast<TESQuest**>(list.heap.data)[i] == &arQuest)
                found = i;
        }
        if (found != 0xFFFFFFFFu)
        {
            uint32_t moveCount = auiCount;
            uint32_t tail = count - found - 1;
            if (tail < moveCount)
                moveCount = tail;
            list.base.MoveItems(list.heap.data, found, count - moveCount, moveCount, sizeof(TESQuest*));
            --list.base.size;
        }
    }
    {
        QuestArray_1407fada0& list = helloTopicQuests;
        uint32_t count = list.base.size;
        uint32_t found = 0xFFFFFFFFu;
        for (; index < count && found == 0xFFFFFFFFu; ++index)
        {
            if (static_cast<TESQuest**>(list.heap.data)[index] == &arQuest)
                found = index;
        }
        if (found != 0xFFFFFFFFu)
        {
            uint32_t tail = count - found - 1;
            if (tail < auiCount)
                auiCount = tail;
            list.base.MoveItems(list.heap.data, found, count - auiCount, auiCount, sizeof(TESQuest*));
            --list.base.size;
        }
    }
}
}   // namespace f4m_1407fada0

// @f4 0x1407faf10
// BGSStoryTeller::IsQuestWaitingOnStage   bgsstoryteller.cpp:1024
namespace f4m_1407faf20 {
struct Arg1;
struct Object;
struct Value2;

void BSCRC32_GenerateCRC(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value2* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, Value2*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Arg1
{
	char pad00[0x14];
	unsigned int u14;
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0xd8];
	HashTable0 kd8;
};
#pragma pack(pop)

struct Value2
{
	char pad00[0x10];
	unsigned int u10;
};



unsigned char BGSStoryTeller_IsQuestWaitingOnStage(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->u14;
	Value2* hv0;
	bool r0 = Get(apThis->kd8, v0, hv0);
	if (r0)
	{
	if (hv0)
	{
	if (hv0->u10)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1407faf20

// @f4 0x1407fafc0
// BGSStoryTeller::RemoveWaitingStageForQuest   bgsstoryteller.cpp:1054
namespace f4m_1407fafd0 {
extern void BSCRC32_GenerateCRC(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};

template <class T> class BSTArray {
public:
  BSTArrayHeapAllocator alloc;
  BSTArrayBase base;
  unsigned size() const { return base.size; }
  T &operator[](unsigned i) { return static_cast<T *>(alloc.data)[i]; }
};
typedef BSTArray<BSTTuple<unsigned, unsigned> > WaitArray;
extern void BSTArray_Remove(WaitArray *self, unsigned aiIndex,
                          unsigned aiHowMany);
extern void *BSTArray_scalar_deleting_destructor(WaitArray *self, unsigned arg0);

template <class Key, class Value> struct BSTHashMap {
  struct Entry {
    Key key;
    Value value;
    Entry *next;
  };
  void *allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
class BGSStoryTeller {
  void *vtable;
  void *singleton;
  char questArrays[0xd8 - 0x10];
  BSTHashMap<unsigned, WaitArray *> QuestStageWaitMap;

protected:
  void RemoveWaitingStageForQuest(unsigned auiQuestID, unsigned auiStageID, unsigned auiStageItemID);
};

// src: PC_PDB_2019 0x1407fafd0
void BGSStoryTeller::RemoveWaitingStageForQuest(unsigned auiQuestID, unsigned auiStageID, unsigned auiStageItemID) {
  typedef BSTHashMap<unsigned, WaitArray *>::Entry Entry;
  unsigned hash;
  BSCRC32_GenerateCRC(hash, auiQuestID, 0);
  Entry *found = 0;
  if (QuestStageWaitMap.entries) {
    Entry *cursor = QuestStageWaitMap.entries + ((QuestStageWaitMap.capacity - 1) & size_t(hash));
    if (cursor && cursor->next) {
      do {
        if (cursor->key == auiQuestID) {
          found = cursor;
          break;
        }
        cursor = cursor->next;
      } while (cursor && cursor != QuestStageWaitMap.sentinel);
    }
  }
  bool hit = found != 0;
  WaitArray *pArray;
  if (hit)
    pArray = found->value;
  if (hit && pArray) {
    unsigned uiIndex = (unsigned)-1;
    for (unsigned i = 0; i < pArray->size() && uiIndex == (unsigned)-1; ++i) {
      if ((*pArray)[i].first == auiStageID && (*pArray)[i].second == auiStageItemID)
        uiIndex = i;
    }
    if (uiIndex != (unsigned)-1) {
      BSTArray_Remove(pArray, uiIndex, 1);
      if (pArray->size() == 0) {
        unsigned eraseHash;
        BSCRC32_GenerateCRC(eraseHash, auiQuestID, 0);
        if (QuestStageWaitMap.entries) {
          Entry *entry = QuestStageWaitMap.entries + ((QuestStageWaitMap.capacity - 1) & size_t(eraseHash));
          if (entry->next) {
            Entry *previous = 0;
            do {
              if (entry->key == auiQuestID) {
                Entry *next = entry->next;
                if (next == QuestStageWaitMap.sentinel) {
                  if (previous)
                    previous->next = QuestStageWaitMap.sentinel;
                  entry->next = 0;
                } else {
                  entry->next = 0;
                  memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                  next->next = 0;
                }
                ++QuestStageWaitMap.freeCount;
                break;
              }
              previous = entry;
              entry = entry->next;
            } while (entry != QuestStageWaitMap.sentinel);
          }
        }
        BSTArray_scalar_deleting_destructor(pArray, 1);
      }
    }
  }
}
}   // namespace f4m_1407fafd0

// @f4 0x1407fb180
// BGSStoryTeller::CompleteQuestSceneActionsforReferenceFunctor::operator()   bgsstoryteller.cpp:526
namespace f4m_1407fb190 {
extern __declspec(thread) uint32_t etMemContextS;

struct SavedContext
{
    uint32_t value;
};

struct VisitedObject
{
    uint8_t unk000[0xf4];
    uint16_t flags;

    bool IsFlagged() const { return (flags >> 15) & 1; }
    void TESQuest_CompleteREFSceneAction(void* target);
};

struct ObjectVisitor
{
    void* target;

    int BGSStoryTeller_CompleteQuestSceneActionsforReferenceFunctor_op_call(VisitedObject* object);
};

int ObjectVisitor::BGSStoryTeller_CompleteQuestSceneActionsforReferenceFunctor_op_call(VisitedObject* object)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x72;
    if (object && object->IsFlagged())
        object->TESQuest_CompleteREFSceneAction(target);
    etMemContextS = saved.value;
    return 1;
}
}   // namespace f4m_1407fb190

// @f4 0x1407fb1f0
// <lambda_fbd884433f464bce7a3fd18f993bebed>::operator()   bgsbasealias.h:166
namespace f4m_1407fb200 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_fbd88443_op_call: notify the optional object, then report success.
int lambda_fbd88443_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_1407fb200

// @f4 0x1407fb220
// <lambda_fbd884433f464bce7a3fd18f993bebed>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1407fb230 {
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
int lambda_fbd88443(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1407fb230

// @f4 0x1407fb270
// <lambda_76fa7e9d89abab6aa2786d9e6ebce79e>::operator()   bgsstoryteller.cpp:567
namespace f4m_1407fb280 {
extern "C" void BGSStoryTeller_ShutDownQuestHelper(void* a, void* b);

extern "C" int lambda_76fa7e9d_op_call(void** self, void** a2, uint8_t* out)
{
    uint8_t* obj = static_cast<uint8_t*>(*a2);
    uint8_t flag = static_cast<uint8_t>((~obj[0xF4]) & 1);
    *out = flag;
    if (flag != 0) {
        BGSStoryTeller_ShutDownQuestHelper(*self, *a2);
        uint8_t* p = static_cast<uint8_t*>(self[1]);
        *p = 1;
    }
    return 1;
}
}   // namespace f4m_1407fb280

// @f4 0x1407fb2c0
// <lambda_a33c8ffa58ff54e33633b4a41d50f124>::operator()   bgsstoryteller.cpp:603
namespace f4m_1407fb2d0 {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class TESQuest
{
public:
    bool IsSafeToFreeInfos();
    void FreeAllChildData(bool abForce);
    void ClearAliases();

    uint64_t unk00[0x1e];
    uint32_t unkF0;
    uint16_t usFlags;

    bool IsRunning() const { return (usFlags & 1) != 0; }
    bool IsStopping() const { return ((static_cast<uint16_t>(usFlags >> 14)) & 1) != 0; }
};

struct FreeQuestInfosFunctor
{
    BSContainer::ForEachResult operator()(TESQuest* const& apQuest, bool& abRemove) const;
};

// src: PC_PDB_2019 0x1407fb2d0
BSContainer::ForEachResult FreeQuestInfosFunctor::operator()(TESQuest* const& apQuest, bool& abRemove) const
{
    abRemove = apQuest->IsSafeToFreeInfos();
    if (abRemove)
    {
        apQuest->FreeAllChildData(false);
        if (!apQuest->IsRunning())
        {
            apQuest->ClearAliases();
        }
    }
    else
    {
        abRemove = apQuest->IsRunning() && !apQuest->IsStopping();
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_1407fb2d0

// @f4 0x1407fb390
// <lambda_b6de64c6f5277cb7c9ce8fbacc372342>::operator()   bgsstoryteller.cpp:624
namespace f4m_1407fb3a0 {
struct Actor {
    uint8_t unk00[0xf4];
    uint16_t actorFlags;
};

void TESQuest_ShutDown(Actor* actor);
bool TESQuest_IsSafeToFreeInfos(Actor* actor);
void TESQuest_FreeAllChildData(Actor* actor, bool flag);
void TESQuest_ClearAliases(Actor* actor);

struct ActorQueue;
void BSTArray_Add(ActorQueue* queue, Actor** actor);

struct ActorManager {
    bool BGSStoryTeller_IsQuestWaitingOnStage(Actor* actor);

    uint8_t unk00[0x88];
    ActorQueue* queue;
};

struct ActorReleaseVisitor {
    uint32_t lambda_b6de64c6_op_call(Actor** actor, bool* released);

    ActorManager* manager;
};

// Releases an actor the manager no longer tracks.
uint32_t ActorReleaseVisitor::lambda_b6de64c6_op_call(Actor** actor, bool* released) {
    *released = !manager->BGSStoryTeller_IsQuestWaitingOnStage(*actor);
    if (*released) {
        (*actor)->actorFlags &= 0xff7f;
        TESQuest_ShutDown(*actor);
        if (TESQuest_IsSafeToFreeInfos(*actor)) {
            TESQuest_FreeAllChildData(*actor, false);
            TESQuest_ClearAliases(*actor);
        } else {
            BSTArray_Add(reinterpret_cast<ActorQueue*>(reinterpret_cast<uint8_t*>(manager) + 0x88), actor);
        }
    }
    return 1;
}
}   // namespace f4m_1407fb3a0

// @f4 0x1407fb450
// <lambda_a8a72435dee92868712dd62a2b0925ec>::operator()   bgsstoryteller.cpp:651
namespace f4m_1407fb460 {
struct TESQuest_1407fb460
{
    uint8_t pad00[0x14];
    uint32_t formID;
    uint8_t pad18[0xDC];
    uint16_t flags;
    uint8_t padF6[0x1DA];
    void* ptr2d0;
};

struct BGSStoryTeller_1407fb460
{
    uint8_t pad00[0x58];
    uint64_t questArray;
};

struct Lambda_1407fb460
{
    BGSStoryTeller_1407fb460* storyTeller;
    uint8_t* flag;
};

void BGSStoryTeller_ShutDownQuestHelper(BGSStoryTeller_1407fb460* storyTeller, TESQuest_1407fb460* quest);
void TESObjectREFR_Events_SendQuestInit(uint32_t id);
void TESQuest_RunStartUpStage(TESQuest_1407fb460* quest);
bool BGSStoryTeller_IsQuestWaitingOnStage(BGSStoryTeller_1407fb460* storyTeller, const TESQuest_1407fb460& quest);
void TESQuest_StartEnabledScenes(TESQuest_1407fb460* quest);
void BSTArray_Add(uint64_t* array, TESQuest_1407fb460** quest);
void TESObjectREFR_Events_SendQuestStartStop(uint32_t id, bool start, bool value);

// src: PC_PDB_2019 0x1407fb460
int32_t lambda_a8a72435_op_call(Lambda_1407fb460* lambda, TESQuest_1407fb460** questSlot, uint8_t* result)
{
    TESQuest_1407fb460* quest = *questSlot;
    uint8_t remove = (uint8_t)~quest->flags & 1;
    *result = remove;
    if (remove != 0)
    {
        BGSStoryTeller_ShutDownQuestHelper(lambda->storyTeller, *questSlot);
    }
    else
    {
        TESQuest_1407fb460* current = *questSlot;
        uint8_t started = (uint8_t)(current->flags >> 7) & 1;
        if (started == 0 && current->ptr2d0 == 0)
        {
            TESObjectREFR_Events_SendQuestInit(current->formID);
            (*questSlot)->flags |= 0x80;
            TESQuest_RunStartUpStage(*questSlot);
        }
        TESQuest_1407fb460* check = *questSlot;
        uint8_t started2 = (uint8_t)(check->flags >> 7) & 1;
        uint32_t waiting;
        if (started2 != 0 && !BGSStoryTeller_IsQuestWaitingOnStage(lambda->storyTeller, **questSlot))
        {
            waiting = 1;
        }
        else
        {
            waiting = 0;
        }
        uint8_t waitingByte = (uint8_t)waiting;
        *result = waitingByte;
        if (waitingByte != 0)
        {
            (*questSlot)->flags &= 0xff7f;
            *lambda->flag = 1;
            TESQuest_StartEnabledScenes(*questSlot);
            BSTArray_Add(&lambda->storyTeller->questArray, questSlot);
            TESObjectREFR_Events_SendQuestStartStop((*questSlot)->formID, true, false);
        }
    }
    return 1;
}
}   // namespace f4m_1407fb460

// @f4 0x1407fb560
// <lambda_c8d321f0cfed0294841a7a3846371502>::operator()   bgsstoryteller.cpp:912
namespace f4m_1407fb570 {
struct SaveBuffer
{
    uint8_t pad0[0x8];
    uint8_t* data;
    uint32_t capacity;
    volatile uint32_t position;
};

struct BufferHolder
{
    SaveBuffer* buffer;
};

struct FormId
{
    uint32_t formId;
};

struct ItemData
{
    uint8_t* values;
    uint8_t pad8[0x8];
    uint32_t count;
};

struct ItemList
{
    ItemData* items;
};

struct Lambda
{
    BufferHolder* holder;
    int lambda_c8d321f0_op_call(FormId* formId, ItemList* itemList);
};

void BGSSaveGameBuffer_SaveFormID_2(void*, uint32_t, uint32_t);
extern "C" void BGSSaveGameBuffer_SaveVariableSizedValue(void*, uint32_t);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void*, uint32_t);

int Lambda::lambda_c8d321f0_op_call(FormId* formId, ItemList* itemList)
{
    BGSSaveGameBuffer_SaveFormID_2(this->holder->buffer, formId->formId, 0);
    ItemData* itemData = itemList->items;
    uint32_t count = itemData ? itemData->count : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(this->holder->buffer, count);
    if (count != 0)
    {
        uint64_t remaining = count;
        uint64_t offset = 0;
        do
        {
            SaveBuffer* secondBuffer;
            ItemData* source = itemList->items;
            uint8_t* values = source->values;
            SaveBuffer* buffer = this->holder->buffer;
            uint32_t first = *(uint32_t*)((uint8_t*)values + offset);
            uint32_t newPosition = buffer->position + 4;
            if (newPosition > buffer->capacity)
                BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
            *(uint32_t*)((uint8_t*)buffer->data + buffer->position) = first;
            buffer->position = newPosition;
            secondBuffer = this->holder->buffer;
            uint32_t second = *(uint32_t*)((uint8_t*)values + offset + 4);
            uint32_t newPosition2 = secondBuffer->position + 4;
            if (newPosition2 > secondBuffer->capacity)
                BGSSaveGameBuffer_ExpandBuffer(secondBuffer, newPosition2);
            offset += 8;
            *(uint32_t*)((uint8_t*)secondBuffer->data + secondBuffer->position) = second;
            secondBuffer->position = newPosition2;
            --remaining;
        } while (remaining != 0);
    }
    return 1;
}
}   // namespace f4m_1407fb570

// @f4 0x1407fb660
// `anonymous namespace'::LoadQuestArrayHelper   bgsstoryteller.cpp:922
namespace f4m_1407fb670 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer, f4decomp_symbols.json (BGSLoadGameBuffer methods)
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();

    bool LoadFormID(uint32_t& auiFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// The base of every form.  src: RTTI, f4decomp_symbols.json (TESForm::GetFormByNumericID)
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

// A quest.  src: RTTI
class TESQuest : public TESForm {
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407fb670Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown1407fb670Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<TESQuest*> on the heap allocator.
struct Unknown1407fb670Array {
    void Add(TESQuest* apQuest)
    {
        Unknown1407fb670Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<TESQuest**>(allocator.data) + index) TESQuest*(apQuest);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Reads a count and that many quest ids, and adds the quests that exist to arTarget.  src: PC_PDB_2019 0x1407fb670
void LoadQuestArrayHelper_f(BGSLoadGameBuffer* apLoadGameBuffer, Unknown1407fb670Array& arTarget)
{
    uint32_t uicount = 0;
    apLoadGameBuffer->LoadDataEndian(&uicount, 4, 4);
    if (uicount) {
        if (arTarget.base.size + uicount > arTarget.allocator.capacity) {
            Unknown1407fb670Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arTarget.allocator;
            BSTArrayBase_SetAllocSize(&arTarget.base, functor, arTarget.allocator.capacity, arTarget.base.size + uicount, 8);
        }
        for (uint32_t i = 0; i < uicount; ++i) {
            uint32_t uiformID = 0;
            apLoadGameBuffer->LoadFormID(uiformID);
            TESQuest* quest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(uiformID));
            if (quest) {
                arTarget.Add(quest);
            }
        }
    }
}
}   // namespace f4m_1407fb670

// @f4 0x1407fb7e0
// <lambda_dd829772ac3c31c57a9807765fca5915>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407fb7f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_dd829772_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407fb7f0

// @f4 0x1407fb860
// <lambda_e99c2b6355c8d5ecfb016cb644697b50>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407fb870 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e99c2b63_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407fb870

// @f4 0x1407fb8f0
// <lambda_5c0267dd82e29bed248ed2f02b66ce37>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407fb900 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407fb900 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407fb900 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407fb900* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1407fb900* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_5c0267dd_op_call(void* context, Entry1407fb900** item)
{
    EntryManager1407fb900* manager = DAT_1438ccfd0;
    Entry1407fb900* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407fb900

// @f4 0x1407fb940
// <lambda_5c0267dd82e29bed248ed2f02b66ce37>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407fb950 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5c0267dd(ManagedObject* const& object)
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
}   // namespace f4m_1407fb950

// @f4 0x1407fb9c0
// <lambda_e09f45ef85d8e140073f3e7ae9802427>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407fb9d0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_e09f45ef_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1407fb9d0

// @f4 0x1407fb9e0
// <lambda_e09f45ef85d8e140073f3e7ae9802427>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407fb9f0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_e09f45ef(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407fb9f0

// @f4 0x1407fba30
// AddUnique<TESQuest *,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1407fba40 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_f(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_1407fba40

// @f4 0x1407fbae0
// AllocateSufficient<TESQuest *,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_1407fbaf0 {
struct TESQuest;  // TESQuest
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(TESQuestPtrArray& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array);
        BSTArrayBase_SetAllocSize(array, allocator, array.capacity, needed, sizeof(TESQuest*));
    }
}
}   // namespace f4m_1407fbaf0

// @f4 0x1407fbb20
// ArrayBuildHeap<TESQuest *,int __cdecl(TESQuest * const &,TESQuest * const &),BSTArrayHeapAllocator>   bstarrayalg.inl:118
namespace f4m_1407fbb30 {
struct HeapItem_1407fbb30;
typedef int (*Compare_1407fbb30)(HeapItem_1407fbb30** left, HeapItem_1407fbb30** right);

struct HeapArray_1407fbb30
{
    HeapItem_1407fbb30** data;      // 0x00
};

void ArrayBuildHeap_f(HeapArray_1407fbb30* self, uint32_t hole, uint32_t count, Compare_1407fbb30 compare)
{
    HeapItem_1407fbb30* value = self->data[hole];
    uint32_t child = hole * 2 + 1;
    while (child < count)
    {
        uint32_t right = child + 1;
        if (right < count && compare(&self->data[child], &self->data[right]) < 0)
            child = right;
        if (compare(&self->data[child], &value) < 0)
            break;
        self->data[hole] = self->data[child];
        hole = child;
        child = hole * 2 + 1;
    }
    self->data[hole] = value;
}
}   // namespace f4m_1407fbb30

// @f4 0x1407fbbe0
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_76fa7e9d89abab6aa2786d9e6ebce79e> >   bstarray.h:614
namespace f4m_1407fbbf0 {
extern "C" {
void __fastcall BGSStoryTeller_ShutDownQuestHelper(void* teller, void* quest);
}

struct CtxPair {
    void* p00;
    void* p08;
};
struct RemovableArr : public BSTArrayHeapAllocator, public BSTArrayBase {
    __forceinline uint64_t* Data() const { return static_cast<uint64_t*>(data); }
    __forceinline uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) { count = remain; }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) { return 0; }
        return Data() + idx;
    }
    __forceinline uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) { size = 0; return 0; }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) { return 0; }
        return Data() + idx;
    }
    // src: PC_PDB_2019 0x1407fbbf0
    void ForEachRemovable(CtxPair* ctx, bool fastRemove);
};

struct LocalEndIter {
    uint64_t* ptr;
    __forceinline LocalEndIter(const RemovableArr* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    __forceinline ~LocalEndIter() {}
};

void RemovableArr::ForEachRemovable(CtxPair* ctx, bool fastRemove) {
    uint64_t* it;
    if (size == 0) { it = 0; } else { it = Data(); }
    int result = 1;
    while (it != LocalEndIter(this).ptr && result == 1) {
        uint8_t* q = reinterpret_cast<uint8_t*>(*it);
        bool removeItem = ((q[0xf4] & 1) == 0);
        if (removeItem) {
            BGSStoryTeller_ShutDownQuestHelper(ctx->p00, q);
            *static_cast<uint8_t*>(ctx->p08) = 1;
        }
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
}   // namespace f4m_1407fbbf0

// @f4 0x1407fbd40
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_a33c8ffa58ff54e33633b4a41d50f124> >   bstarray.h:614
namespace f4m_1407fbd50 {
struct TESQuestData
{
    char pad[0xF4];
    union
    {
        unsigned char bFlags;
        unsigned short usFlags;  // src: PDB 1.10.155
    };
};

struct TESQuest
{
    TESQuestData data;

    bool IsSafeToFreeInfos();              // src: PDB 1.10.155
    void FreeAllChildData(bool aUnused);   // src: PDB 1.10.155
    void ClearAliases();                   // src: PDB 1.10.155
};

struct QuestArray
{
    BSTArrayHeapAllocator allocator;
    bool empty() const { return base.size == 0; }
    TESQuest** data() const { return (TESQuest**)allocator.data; }
    BSTArrayBase base;
};

struct IterState
{
    volatile unsigned int marker;
};

// BSTArray<TESQuest*,BSTArrayHeapAllocator>::ConditionalRemove<lambda_a33c8ffa58ff54e33633b4a41d50f124>  // src: PC_PDB_2019 0x1407fbd50
void BSTArray_ConditionalRemove(QuestArray* apArray, const void* apFunctor, bool abRemoveFast)
{
    unsigned int iterFlags = 0;
    IterState state;
    state.marker = 0;
    TESQuest** pCursor;
    if (apArray->base.size == 0)
        pCursor = nullptr;
    else
        pCursor = (TESQuest**)apArray->allocator.data;

    for (;;)
    {
        iterFlags |= 1u;
        unsigned int n = apArray->base.size;
        TESQuest** pEnd = n == 0 ? nullptr : (TESQuest**)apArray->allocator.data + n;
        bool bNotAtEnd = pCursor != pEnd;
        if ((iterFlags & 1u) != 0)
            iterFlags &= ~1u;
        if (!bNotAtEnd)
            break;

        if (pCursor[0]->IsSafeToFreeInfos())
        {
            pCursor[0]->FreeAllChildData(false);
            if ((pCursor[0]->data.bFlags & 1) != 0)
                goto erase;
            pCursor[0]->ClearAliases();
        }
        else
        {
            if ((pCursor[0]->data.bFlags & 1) == 0)
                goto next;
            if (((unsigned char)(pCursor[0]->data.usFlags >> 14) & 1) != 0)
                goto next;
        }

    erase:
        {
            unsigned int index = (unsigned int)(pCursor - (TESQuest**)apArray->allocator.data);
            bool bSetCursor;
            if (abRemoveFast)
            {
                unsigned int size = apArray->base.size;
                unsigned int toRemove = 1;
                unsigned int remaining = size - index - 1;
                if (remaining < toRemove)
                    toRemove = remaining;
                apArray->base.MoveItems(apArray->allocator.data, index, size - toRemove, toRemove, 8);
                bSetCursor = (--apArray->base.size != 0);
                if (!bSetCursor)
                {
                    pCursor = nullptr;
                    continue;
                }
            }
            else
            {
                unsigned int size = apArray->base.size;
                if (size == 1)
                {
                    if (apArray->allocator.data != nullptr)
                    {
                        apArray->base.size = 0;
                        pCursor = nullptr;
                        continue;
                    }
                }
                else
                {
                    apArray->base.MoveItems(apArray->allocator.data, index, index + 1, size - index - 1, 8);
                    --apArray->base.size;
                }
                bSetCursor = (apArray->base.size != 0);
                if (!bSetCursor)
                {
                    pCursor = nullptr;
                    continue;
                }
            }
            pCursor = (TESQuest**)apArray->allocator.data + index;
            continue;
        }

    next:
        ++pCursor;
    }
}
}   // namespace f4m_1407fbd50

// @f4 0x1407fbed0
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_a8a72435dee92868712dd62a2b0925ec> >   bstarray.h:614
namespace f4m_1407fbee0 {
extern "C" int lambda_a8a72435_op_call(void* ctx, uint64_t* item, bool* removeFlag);

struct UInt64Array_1407fbee0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint64_t* Data() const { return static_cast<uint64_t*>(data); }

    uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt64EndIter_1407fbee0 {
    uint64_t* ptr;
    UInt64EndIter_1407fbee0(const UInt64Array_1407fbee0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt64EndIter_1407fbee0() {}
};

// Iterates 64-bit array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt64Array_1407fbee0::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint64_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt64EndIter_1407fbee0(this).ptr && result == 1) {
        removeItem = false;
        result = lambda_a8a72435_op_call(ctx, it, &removeItem);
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
}   // namespace f4m_1407fbee0

// @f4 0x1407fc280
// Find<BSTTuple<unsigned int,unsigned int>,ArrayEqualFunctor<BSTTuple<unsigned int,unsigned int>,BSTTuple<unsigned int,unsigned int> >,BSTArrayHeapAllocator,BSTTuple<unsigned int,unsigned int> >   bstarrayalg.h:197
namespace f4m_1407fc290 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int Find_f(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = &object->entries[index];
        if (entry->first == target->first && entry->second == target->second)
            found = (int)startIndex;
    }
    return found;
}
}   // namespace f4m_1407fc290

// @f4 0x1407fc2e0
// Find<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator,BSTTuple<unsigned int,unsigned int> >   bstarrayalg.h:220
namespace f4m_1407fc2f0 {
struct PairKey_1407fc2f0 {
    uint32_t first;   
    uint32_t second;  
};

struct PairArray_1407fc2f0 {
    PairKey_1407fc2f0* items;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t size;       
};

int Find_2(PairArray_1407fc2f0* array, const PairKey_1407fc2f0* key)
{
    int found = -1;
    for (uint32_t index = 0; index < array->size && found == -1; ++index)
    {
        if (array->items[index].first == key->first && array->items[index].second == key->second)
            found = (int)index;
    }
    return found;
}
}   // namespace f4m_1407fc2f0

// @f4 0x1407fc400
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::GetRunningQuestTopicInfoFunctor>   bstarray.h:676
namespace f4m_1407fc410 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct TESQuest {
    class GetAllMatchingInfosFunctor {};  // src: PDB 1.10.155
    uint8_t pad00[0xf4];
    uint16_t flags;  // src: PDB 1.10.155 (data.usFlags)
    bool GetAllMatchingInfos(GetAllMatchingInfosFunctor& matcher);  // src: PC_PDB_2019
};

struct GetRunningQuestTopicInfoFunctor {  // src: PDB 1.10.155
    uint8_t pad00[0x20];
    TESQuest::GetAllMatchingInfosFunctor Matcher;
};

struct QuestArray1407fc410 : BSTArrayHeapAllocator, BSTArrayBase {
    TESQuest** begin() const
    {
        return size == 0 ? nullptr : static_cast<TESQuest**>(data);
    }
    TESQuest** end() const
    {
        return size == 0 ? nullptr : static_cast<TESQuest**>(data) + size;
    }

    BSContainer::ForEachResult BSTArray_ForEach_2(GetRunningQuestTopicInfoFunctor& functor) const;
};

// src: PC_PDB_2019 0x1407fc410
BSContainer::ForEachResult QuestArray1407fc410::BSTArray_ForEach_2(GetRunningQuestTopicInfoFunctor& functor) const
{
    TESQuest** pBuffer = begin();
    TESQuest** last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pBuffer != last) {
        do {
            uint16_t flags = (*pBuffer)->flags;
            bool matched;
            if (((unsigned char)(flags >> 15) & 1) != 0 && ((unsigned char)(flags >> 14) & 1) == 0)
                matched = (*pBuffer)->GetAllMatchingInfos(functor.Matcher);
            else
                matched = false;
            result = static_cast<BSContainer::ForEachResult>(!matched);
            if (result != BSContainer::kContinue)
                break;
            ++pBuffer;
        } while (pBuffer != last);
    }
    return result;
}
}   // namespace f4m_1407fc410

// @f4 0x1407fc4b0
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::RunQuestsFunctor>   tesdatahandler.h:384
namespace f4m_1407fc4c0 {
enum ENUM_FORM_ID : int;

class BGSStoryEvent;
class PeriodicUpdateTimer;
class BGSStoryTeller;
class TESForm;
class TESObjectList;

struct QUEST_DATA
{
    float fQuestDelay;
    unsigned short sFlags;
    bool IsFlagSet(unsigned short ausFlag) const { return (sFlags & ausFlag) != 0; }
};

class TESQuest
{
public:
    bool FillAliases(const BGSStoryEvent* apEvent, PeriodicUpdateTimer* apTimer, bool* apbNeedsWait);
    void SetEnabled(bool abEnabled);

    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
    uint64_t uiUnknown68; // meaning unknown
    uint64_t uiUnknown70; // meaning unknown
    uint64_t uiUnknown78; // meaning unknown
    uint64_t uiUnknown80; // meaning unknown
    uint64_t uiUnknown88; // meaning unknown
    uint64_t uiUnknown90; // meaning unknown
    uint64_t uiUnknown98; // meaning unknown
    uint64_t uiUnknownA0; // meaning unknown
    uint64_t uiUnknownA8; // meaning unknown
    uint64_t uiUnknownB0; // meaning unknown
    uint64_t uiUnknownB8; // meaning unknown
    uint64_t uiUnknownC0; // meaning unknown
    uint64_t uiUnknownC8; // meaning unknown
    uint64_t uiUnknownD0; // meaning unknown
    uint64_t uiUnknownD8; // meaning unknown
    uint64_t uiUnknownE0; // meaning unknown
    uint64_t uiUnknownE8; // meaning unknown
    QUEST_DATA data;
};

class BGSStoryTeller
{
public:
    void BeginStartUpQuest(TESQuest* apQuest);
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

namespace
{
    struct RunQuestsFunctor
    {
        BGSStoryTeller* pStoryTeller;

        void operator()(TESForm* apForm)
        {
            TESQuest* pQuest = reinterpret_cast<TESQuest*>(apForm);
            if (!pQuest || !pQuest->data.IsFlagSet(0x10))   // 0x10: meaning guessed (start-up quest)
                return;
            BGSStoryTeller* pTeller = pStoryTeller;
            if (!pQuest->FillAliases(0, 0, 0))
                pQuest->SetEnabled(false);
            else
                pTeller->BeginStartUpQuest(pQuest);
        }
    };
}

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc);

    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    TESObjectList* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x1407fc4c0
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it)
        arFunc(*it);
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, RunQuestsFunctor&);
}   // namespace f4m_1407fc4c0

// @f4 0x1407fc560
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::StartUpStartUpQuestsFunctor>   tesdatahandler.h:384
namespace f4m_1407fc570 {
class BGSStoryEvent;
class PeriodicUpdateTimer;

struct BGSChangeFlags
{
    uint32_t uiFlags;
};

struct TESQuestData
{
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
    uint32_t unkF0;
    uint16_t usFlags;
};

class TESQuest : public TESForm
{
public:
    TESQuestData kQuestData;

    bool IsStartGameEnabled() const { return (static_cast<uint8_t>(kQuestData.usFlags >> 4) & 1) != 0; }
    bool FillAliases(const BGSStoryEvent* apEvent, PeriodicUpdateTimer* apTimer, bool* apbAliasesFilled);
    void SetEnabled(bool abEnabled);
};

class BGSSaveLoadGame
{
public:
    bool GetChange(TESForm* apForm, BGSChangeFlags akFlags);
};

class BGSStoryTeller
{
public:
    bool GetIsQuestStarted(TESQuest* apQuest) const;
    void BeginStartUpQuest(TESQuest* apQuest);
};

extern BGSSaveLoadGame* pSaveLoadGame;
extern BGSStoryTeller* DAT_1458d0778;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(T* apCur) : pCur(apCur) {}
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        iterator& operator++() { ++pCur; return *this; }
        T& operator*() const { return *pCur; }

        T* pCur;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

struct TESDataHandlerHeader
{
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
    void* pObjectList;
};

struct StartUpStartUpQuestsFunctor;

class TESDataHandler
{
public:
    void ForEachFormOfType(ENUM_FORM_ID aeType, StartUpStartUpQuestsFunctor& arFunc);

    TESDataHandlerHeader kHeader;
    BSTArray<TESForm*> pFormArrayA[159];
};

struct StartUpStartUpQuestsFunctor
{
    bool operator()(TESForm* apForm)
    {
        TESQuest* pQuest = static_cast<TESQuest*>(apForm);
        if (pQuest && pQuest->IsStartGameEnabled())
        {
            BGSChangeFlags kFlags = { 2 };
            if (!pSaveLoadGame->GetChange(pQuest, kFlags))
            {
                BGSStoryTeller* pStoryTeller = DAT_1458d0778;
                if (!pStoryTeller->GetIsQuestStarted(pQuest))
                {
                    if (!pQuest->FillAliases(0, 0, 0))
                    {
                        pQuest->SetEnabled(false);
                    }
                    else
                    {
                        pStoryTeller->BeginStartUpQuest(pQuest);
                    }
                }
            }
        }
        return true;
    }
};

// src: PC_PDB_2019 0x1407fc570
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, StartUpStartUpQuestsFunctor& arFunc)
{
    BSTArray<TESForm*>& rArray = pFormArrayA[static_cast<int32_t>(aeType)];
    BSTArray<TESForm*>::iterator it = rArray.begin();
    BSTArray<TESForm*>::iterator itEnd = rArray.end();
    for (; it != itEnd; ++it)
    {
        if (!arFunc(*it))
            break;
    }
}
}   // namespace f4m_1407fc570

// @f4 0x1407fc630
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:1505
namespace f4m_1407fc640 {
int lambda_c8d321f0_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_c8d321f0_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_1407fc640

// @f4 0x1407fc6d0
// HeapSort<TESQuest *,int __cdecl(TESQuest * const &,TESQuest * const &),BSTArrayHeapAllocator>   bstarrayalg.inl:148
namespace f4m_1407fc6e0 {
template <class T>
inline void Exchange(T& first, T& second)
{
    T temp = first;
    first = second;
    second = temp;
}

struct FUN_1407fc6e0_Heap {
    void** items;
    char unknown8[8];
    uint32_t count;

    void HeapSort_f(void* compare);
};

void ArrayBuildHeap_f(FUN_1407fc6e0_Heap* heap, uint32_t index, uint32_t size, void* compare);

// Sorts the array in place: builds a heap, then repeatedly moves the root to the end and sifts down.
void FUN_1407fc6e0_Heap::HeapSort_f(void* compare)
{
    if (count > 1) {
        for (int index = (int)(count >> 1) - 1; index >= 0; index--) {
            ArrayBuildHeap_f(this, index, count, compare);
        }
        for (int last = (int)count - 1; last > 0; last--) {
            Exchange(items[0], items[last]);
            ArrayBuildHeap_f(this, 0, last, compare);
        }
    }
}
}   // namespace f4m_1407fc6e0

// @f4 0x1407fc770
// IsInArray<TESQuest *,ArrayEqualFunctor<TESQuest *,TESQuest *>,BSTArrayHeapAllocator,TESQuest *>   bstarrayalg.h:305
namespace f4m_1407fc780 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_f(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1407fc780

// @f4 0x1407fc7d0
// IsInArray<TESQuest *,BSTArrayHeapAllocator,TESQuest *>   bstarrayalg.h:310
namespace f4m_1407fc7e0 {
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
}   // namespace f4m_1407fc7e0

// @f4 0x1407fc830
// BSScrapArray<TESQuest *>::BSScrapArray<TESQuest *>   bsscraparray.inl:35
namespace f4m_1407fc840 {
class TESQuest;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<TESQuest*>: a BSTArray<TESQuest*, BSScrapArrayAllocator>.
class TESQuestPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    TESQuestPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESQuestPtrScrapArray* TESQuestPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(TESQuest*));
    return this;
}
}   // namespace f4m_1407fc840

// @f4 0x1407fc8a0
// BSTArray<TESQuest *,BSScrapArrayAllocator>::BSTArray<TESQuest *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1407fc8b0 {
class TESQuest;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<TESQuest*, BSScrapArrayAllocator>
class TESQuestPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    TESQuestPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESQuestPtrScrapBSTArray* TESQuestPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(TESQuest*));
    return this;
}
}   // namespace f4m_1407fc8b0

// @f4 0x1407fc910
// BSTArray<TESTopicInfo *,BSTArrayHeapAllocator>::BSTArray<TESTopicInfo *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1407fc920 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1407fc920

// @f4 0x1407fc930
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1407fc940 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_2(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1407fc940

// @f4 0x1407fca40
// `anonymous namespace'::GetRunningQuestTopicInfoFunctor::GetRunningQuestTopicInfoFunctor   bgsstoryteller.cpp:397
namespace f4m_1407fca50 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    void* m38; // +0x38
    void* m40; // +0x40
    unsigned char m48; // +0x48
    uint8_t pad49[0x3];
    int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    void* m60; // +0x60
    unsigned char m68; // +0x68
};

extern int BSUntypedPointerHandle_hNull;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* GetRunningQuestTopicInfoFunctor_ctor(Object* apArg1)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor(&apArg1->m10);
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m28 = BSUntypedPointerHandle_hNull;
    apArg1->m2c = BSUntypedPointerHandle_hNull;
    (&apArg1->m30)[0] = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m4c = 8;
    apArg1->m50 = 0x7d;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m20)[0] = apArg1;
    return apArg1;
}
}   // namespace f4m_1407fca50

// @f4 0x1407fcae0
// BSTArray<TESTopicInfo *,BSTArrayHeapAllocator>::~BSTArray<TESTopicInfo *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407fcaf0 {
struct TESTopicInfo;  // TESTopicInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>
struct TESTopicInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESTopicInfoPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1407fcaf0

// @f4 0x1407fcb60
// `anonymous namespace'::GetRunningQuestTopicInfoFunctor::~GetRunningQuestTopicInfoFunctor
namespace f4m_1407fcb70 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void GetRunningQuestTopicInfoFunctor_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1407fcb70

// @f4 0x1407fcbd0
// `anonymous namespace'::GetRunningQuestTopicInfoFunctor::operator()   bgsstoryteller.cpp:403
namespace f4m_1407fcbe0 {
extern bool TESQuest_GetAllMatchingInfos(void *object, void *context);
inline bool HasObjectWordFlag(uint16_t flags, uint32_t bit) {
  return (flags >> bit) & 1;
}
inline bool ObjectMatchesEmbeddedContext(void *owner, void *object) {
  uint16_t flags = *reinterpret_cast<const uint16_t *>(
      static_cast<const uint8_t *>(object) + 0xF4);
  if (HasObjectWordFlag(flags, 15) && !HasObjectWordFlag(flags, 14))
    return TESQuest_GetAllMatchingInfos(object, static_cast<uint8_t *>(owner) + 0x20);
  return false;
}
// src: reasoned — inverts the guarded object/context matching query.
uint32_t IsObjectOutsideEmbeddedContext(void *owner, void *object) {
  return !ObjectMatchesEmbeddedContext(owner, object);
}
}   // namespace f4m_1407fcbe0

// @f4 0x1407fcc20
// `anonymous namespace'::RunQuestsFunctor::operator()   bgsstoryteller.cpp:792
namespace f4m_1407fcc30 {
// src: PC_PDB_2019 0x1407fcc30 (declaration types; members are read and written at byte offsets)

struct TESQuest1407fcc30
{
    uint8_t pad0[0xf4];
    uint16_t flags;

    bool StartsEnabled() const { return ((flags >> 4) & 1) != 0; }
};

bool TESQuest_FillAliases(TESQuest1407fcc30*, void*, void*, bool*);
void TESQuest_SetEnabled(TESQuest1407fcc30*, bool);
void BGSStoryTeller_BeginStartUpQuest(void*, TESQuest1407fcc30*);

struct Functor1407fcc30
{
    void* storyTeller;

    uint32_t RunQuestsFunctor_op_call(TESQuest1407fcc30* quest);
};

uint32_t Functor1407fcc30::RunQuestsFunctor_op_call(TESQuest1407fcc30* quest)
{
    if (quest && quest->StartsEnabled()) {
        void* teller = storyTeller;
        if (!TESQuest_FillAliases(quest, 0, 0, 0)) {
            TESQuest_SetEnabled(quest, false);
        } else {
            BGSStoryTeller_BeginStartUpQuest(teller, quest);
        }
    }
    return 1;
}
}   // namespace f4m_1407fcc30

// @f4 0x1407fcc90
// `anonymous namespace'::StartUpStartUpQuestsFunctor::operator()   bgsstoryteller.cpp:850
namespace f4m_1407fcca0 {
struct QUEST_DATA {
 float fQuestDelayTime;unsigned short usFlags;unsigned char ucPriority,ucQuestType;
 bool TestFlag(unsigned int bit)const {unsigned char shifted=static_cast<unsigned char>(usFlags>>bit);return (shifted&1)!=0;}
};
class TESQuest:public TESForm {public:const QUEST_DATA& Data()const{return *reinterpret_cast<const QUEST_DATA*>(reinterpret_cast<const char*>(this)+240);}};
struct BGSChangeFlags {unsigned int flags;BGSChangeFlags(unsigned int value):flags(value){}};
class BGSSaveLoadGame {public:bool GetChange(TESForm*,BGSChangeFlags);};
class BGSStoryTeller {public:bool GetIsQuestStarted(TESQuest*)const;};
extern BGSSaveLoadGame* pSaveLoadGame;
extern BGSStoryTeller* DAT_1458d0778;
extern void BeginStartUpQuest_f(bool,BGSStoryTeller*,TESQuest*);
namespace BSContainer {enum ForEachResult {STOP,CONTINUE};}
namespace {
struct StartUpStartUpQuestsFunctor {BSContainer::ForEachResult operator()(TESForm*);};
// src: PC_PDB_2019 0x1407fcca0
BSContainer::ForEachResult StartUpStartUpQuestsFunctor::operator()(TESForm* apForm) {
 TESQuest* quest=static_cast<TESQuest*>(apForm);
 if(quest && quest->Data().TestFlag(4) && !pSaveLoadGame->GetChange(apForm,BGSChangeFlags(2)) && !DAT_1458d0778->GetIsQuestStarted(quest))BeginStartUpQuest_f(false,DAT_1458d0778,quest);
 return BSContainer::CONTINUE;
}
}
}   // namespace f4m_1407fcca0

// @f4 0x1407fcd00
// BSTEventSink<TESQuestStageItemDoneEvent>::`scalar deleting destructor'
namespace f4m_1407fcd10 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d04548;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d04548;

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
}   // namespace f4m_1407fcd10

// @f4 0x1407fcd50
// BGSStoryTeller::`scalar deleting destructor'
namespace f4m_1407fcd60 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSStoryTeller_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSStoryTeller_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSStoryTeller_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407fcd60

// @f4 0x1407fce70
// `anonymous namespace'::BeginStartUpQuest   bgsstoryteller.cpp:745
namespace f4m_1407fce80 {
void TESQuest_SetEnabled(void*, int);
uint8_t TESQuest_FillAliases(void*, int, int, int);
void BGSStoryTeller_BeginStartUpQuest(void*, void*);

void BeginStartUpQuest_f(void*, void* object, void* object2)
{
    if (TESQuest_FillAliases(object2, 0, 0, 0) == 0) {
        TESQuest_SetEnabled(object2, 0);
        return;
    }
    BGSStoryTeller_BeginStartUpQuest(object, object2);
}
}   // namespace f4m_1407fce80

// @f4 0x1407fcec0
// BSTArray<TESTopicInfo *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407fced0 {
struct TESTopicInfo;  // TESTopicInfo

// BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>
struct TESTopicInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESTopicInfoPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407fced0

// @f4 0x1407fcf50
// BSTArray<TESQuest *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1407fcf60 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1407fcf60 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1407fcf60::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1407fcf60

// @f4 0x1407fcf90
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1407fcfa0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_1407fcfa0

// @f4 0x1407fcfd0
// BSTArray<TESTopicInfo *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407fcfe0 {
struct TESTopicInfo;  // TESTopicInfo

// BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>
struct TESTopicInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESTopicInfoPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESTopicInfo*));
}
}   // namespace f4m_1407fcfe0

// @f4 0x1407fd000
// BSTArray<BGSStoryEvent,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407fd010 {
struct BGSStoryEvent;  // BGSStoryEvent

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSStoryEventArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 56  /* sizeof(BGSStoryEvent) */);
}
}   // namespace f4m_1407fd010

// @f4 0x1407fd200
// BSTArray<TESTopicInfo *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1407fd210 {
void BSTArray_Remove_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1407fd210

// @f4 0x1407fd260
// BSTArray<BGSStoryEvent,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1407fd270 {
void BSTArray_Remove_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 56);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1407fd270

// @f4 0x1407fd2c0
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1407fd2d0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1407fd2d0

// @f4 0x1407fd360
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1407fd370 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1407fd370

// @f4 0x1407fd3f0
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1407fd400 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1407fd400

// @f4 0x1407fd450
// PeriodicUpdateTimer::Reset   bsprecisiontimer.h:89
namespace f4m_1407fd460 {
// src: reasoned name - builds a sized handle from a scale factor.
extern float BSPrecisionTimer_fFrequencyMS;
extern void* BSPrecisionTimer_GetTimer(void*, float);

struct SizedHandle
{
    void*   handle;  // 0x00
    int64_t size;    // 0x08
    int32_t field10; // 0x10
    bool    field14; // 0x14
};

void BuildSizedHandle(SizedHandle* self, float b)
{
    self->field10 = 0;
    self->field14 = false;
    self->handle = BSPrecisionTimer_GetTimer(self, b);
    self->size = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * b);
}
}   // namespace f4m_1407fd460

// @f4 0x1407fd4a0
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1407fd4b0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1407fd4b0

// @f4 0x142a6b490
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a6b4a0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a6b4a0

// @f4 0x142a6b4b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a6b4c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a6b4c0

// @f4 0x142a6b4d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6b4e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6b4e0

// @f4 0x142a6b4e0
// `anonymous namespace'::`dynamic initializer for 'FindQuestLock''   bgsstoryteller.cpp:62
namespace f4m_142a6b4f0 {
extern uint32_t DAT_145a57ffc;

void init_FindQuestLock()
{
    DAT_145a57ffc = 0;
}
}   // namespace f4m_142a6b4f0

// @f4 0x142a6b4f0
// `anonymous namespace'::`dynamic initializer for 'QuestArrayLock''   bgsstoryteller.cpp:60
namespace f4m_142a6b500 {
extern uint32_t DAT_145a57ff4;

void init_QuestArrayLock()
{
    DAT_145a57ff4 = 0;
}
}   // namespace f4m_142a6b500

// @f4 0x142a6b500
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a6b510 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a6b510

// @f4 0x142a6b520
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a6b530 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a6b530

// @f4 0x142a6b540
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a6b550 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a6b550

// @f4 0x142a6b560
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a6b570 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a6b570

// @f4 0x142a6b5f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a6b600 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a58014;
extern float DAT_145a58018;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a58014 = fBS2HkScaleSC_f;
    DAT_145a58018 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a6b600

// @f4 0x142a6b620
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a6b630 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a58004;
extern float DAT_145a58008;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a58004 = fHk2BSScaleSC;
    DAT_145a58008 = fHk2BSScaleSC;
}
}   // namespace f4m_142a6b630

// @f4 0x142bc2170
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc2180 {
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
void DestroyNiPtrArray_142bc2180() {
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
}   // namespace f4m_142bc2180

// @f4 0x142bc2200
// `anonymous namespace'::`dynamic atexit destructor for 'fStoryTellerQuestFindTime''
namespace f4m_142bc2210 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fStoryTellerQuestFindTime:General".
extern SettingT<INISettingCollection> DAT_14374b0e0;

// Exit-time destructor of the INI setting "fStoryTellerQuestFindTime:General".  src: STRING "fStoryTellerQuestFindTime:General" (the setting's key)
void DestroyINISetting_fStoryTellerQuestFindTime_General()
{
    DAT_14374b0e0.~SettingT();
}
}   // namespace f4m_142bc2210
