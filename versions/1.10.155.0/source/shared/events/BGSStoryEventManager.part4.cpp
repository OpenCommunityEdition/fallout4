#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1407ecf00
// BGSRegisteredStoryEvent::BGSRegisteredStoryEvent   bgsstoryeventmanager.cpp:34
namespace f4m_1407ecf10 {
// Initialises the sub-record.  src: reasoned name
extern "C" void BSStringT_Set(void* aSub, void* a2, void* a3);

// The sub-record.  src: reasoned name
struct Sub
{
    void* m_p0;           // 0x00
    unsigned int m_u8;    // 0x08
};

// The object being constructed.  src: reasoned name
struct Self
{
    unsigned int m_u0;    // 0x00
    char pad004[0x04];
    void* m_p8;           // 0x08
    Sub m_sub;            // 0x10
    unsigned char m_b20;  // 0x20
};

// Initialises the object and its sub-record.
// src: reasoned name
Self* BGSRegisteredStoryEvent_ctor(Self* self, void* a2, unsigned int a3, void* a4, unsigned char a5)
{
    self->m_u0 = a3;
    self->m_p8 = a4;
    Sub* sub = &self->m_sub;
    sub->m_p0 = NULL;
    sub->m_u8 = 0;
    self->m_b20 = a5;
    BSStringT_Set(sub, a2, 0);
    return self;
}
}   // namespace f4m_1407ecf10

// @f4 0x1407ecf40
// BGSRegisteredStoryEvent::QName   bgsstoryeventmanager.cpp:43
namespace f4m_1407ecf50 {
extern const char DAT_142c4bb83[]; // ""

// Reasoned: the name at 0x10, or "".
struct FUN_1407ecf50_Object
{
    const char* BGSRegisteredStoryEvent_QName() const;

    uint8_t     unk00[0x10];
    const char* name; // 0x10
};

const char* FUN_1407ecf50_Object::BGSRegisteredStoryEvent_QName() const
{
    return name ? name : DAT_142c4bb83;
}
}   // namespace f4m_1407ecf50

// @f4 0x1407ecf60
// BGSRegisteredStoryEvent::GetMemberByID   bgsstoryeventmanager.cpp:55
namespace f4m_1407ecf70 {
struct Entry
{
    uint8_t unknown000[0x4];
    uint32_t value;
    uint8_t unknown008[0x10];
};

struct EntryArray
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[0x8];
    EntryArray* array;
};

Entry* BGSRegisteredStoryEvent_GetMemberByID(Object* object, uint32_t value)
{
    EntryArray* array = object->array;
    if (array)
    {
        uint32_t count = array->count;
        uint32_t index = 0;
        if (count != 0)
        {
            Entry* entry = array->entries;
            do
            {
                if (entry->value == value)
                    return entry;
                ++index;
                ++entry;
            } while (index < count);
        }
    }
    return nullptr;
}
}   // namespace f4m_1407ecf70

// @f4 0x1407ecfa0
// BGSStoryEventManager::BGSStoryEventManager   bgsstoryeventmanager.cpp:80
namespace f4m_1407ecfb0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The end mark of the event map.  src: reasoned (.data)
extern uint32_t DAT_1436cdad4;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

class BGSStoryEventManager;
// The one story event manager.  src: reasoned (.data)
extern BGSStoryEventManager* BGSStoryEventManager_pInstance;

// Keeps the story events and who listens to them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSStoryEventManager {
public:
    BGSStoryEventManager();

    BSTArray events;
    BSTHashMap<&DAT_1436cdad4> eventIndex;
    BSTArray registered;
    BSReadWriteLock lock;
};

// src: modding community (Buffout 4 PDB)
BGSStoryEventManager::BGSStoryEventManager()
{
    BGSStoryEventManager_pInstance = this;
}
}   // namespace f4m_1407ecfb0

// @f4 0x1407ed240
// BGSStoryEventManager::GetEventData   bgsstoryeventmanager.cpp:120
namespace f4m_1407ed250 {
// A 40-byte record.
struct Record {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct RecordArray {
    Record* records;
};

// BGSStoryEventManager_GetEventData: returns the address of the record at an index.  src: reasoned name (placeholder kept)
Record* BGSStoryEventManager_GetEventData(RecordArray* array, uint32_t index)
{
    return &array->records[index];
}
}   // namespace f4m_1407ed250

// @f4 0x1407ed260
// BGSStoryEventManager::GetEventIndex   bgsstoryeventmanager.cpp:130
namespace f4m_1407ed270 {
// src: PC_PDB_2019 0x1407ed270
// Shared/Events/BGSStoryEventManager.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

protected:
    entry_type* FindImpl(const key_type& kKey) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T>
struct BSTSingletonImplicit
{
};

struct BGSRegisteredStoryEvent;
class BGSStoryEvent;

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    unsigned int GetEventIndex(unsigned int auiUniqueID) const;

    BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator> RegisteredEventArray;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RegisteredEventIDMap;
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> EventArray;
    BSSpinLock EventArrayLock;
};

unsigned int BGSStoryEventManager::GetEventIndex(unsigned int auiUniqueID) const
{
    unsigned int uiIndex;
    if (RegisteredEventIDMap.GetValue(auiUniqueID, uiIndex))
        return uiIndex;
    return 0xFFFFFFFF;
}
}   // namespace f4m_1407ed270

// @f4 0x1407ed2f0
// BGSStoryEventManager::GetEventMemberIndex   bgsstoryeventmanager.cpp:143
namespace f4m_1407ed300 {
struct Elem {
    uint32_t pad;
    uint32_t key;
    uint32_t rest[4];
};
struct ElemArray {
    Elem *data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};
struct Slot {
    uint64_t pad;
    ElemArray *array;
    uint64_t rest[3];
};
struct Table {
    Slot *slots;
    int BGSStoryEventManager_GetEventMemberIndex(uint32_t index, uint32_t key);
};
int Table::BGSStoryEventManager_GetEventMemberIndex(uint32_t index, uint32_t key) {
    int result = -1;
    ElemArray *arr = slots[index].array;
    for (uint32_t i = 0; i < arr->size; ++i) {
        if (result != -1)
            break;
        if (arr->data[i].key == key)
            result = i;
    }
    return result;
}
}   // namespace f4m_1407ed300

// @f4 0x1407ed340
// BGSStoryEventManager::GetEventMemberArray   bgsstoryeventmanager.cpp:162
namespace f4m_1407ed350 {
struct FUN_1407ed350_Entry
{
    uint64_t unk00;
    void*    object; // 0x08
    uint8_t  unk10[0x18];
};

// Reasoned: the object of entry i (40-byte entries at 0x00).
struct FUN_1407ed350_Array
{
    void* BGSStoryEventManager_GetEventMemberArray(uint32_t index) const;
    FUN_1407ed350_Entry* data;
};

void* FUN_1407ed350_Array::BGSStoryEventManager_GetEventMemberArray(uint32_t index) const
{
    return data[index].object;
}
}   // namespace f4m_1407ed350

// @f4 0x1407ed560
// BGSStoryEventManager::BuildDisplayStringForEvent   bgsstoryeventmanager.cpp:296
namespace f4m_1407ed570 {
extern const char DAT_142c5aa80[];

struct Parts_1407ed370
{
    char text[6][260];
};

void BGSStoryEventManager_BuildDisplayStringsForEvent(void* arg0, Parts_1407ed370* parts, void* arg2);

void BGSStoryEventManager_BuildDisplayStringForEvent(void* arg0, char* buffer, uint32_t size, void* arg3)
{
    Parts_1407ed370 parts;
    buffer[0] = 0;
    BGSStoryEventManager_BuildDisplayStringsForEvent(arg0, &parts, arg3);
    for (uint32_t i = 0; i < 6; ++i)
    {
        if (parts.text[i][0])
        {
            if (i)
                strcat_s(buffer, size, DAT_142c5aa80);
            strcat_s(buffer, size, parts.text[i]);
        }
    }
}
}   // namespace f4m_1407ed570

// @f4 0x1407ed600
// BGSStoryEventManager::ProcessEvents   bgsstoryeventmanager.cpp:191
namespace f4m_1407ed610 {
// src: PC_PDB_2019 0x1407ed610

class BGSStoryEvent {
public:
    uint8_t pad[0x38];
};

class BGSStoryTeller {
public:
    void AddStoryEvent(const BGSStoryEvent& aEvent);
};

extern BGSStoryTeller* DAT_1458d0778;

template <class T>
class BSTSingletonImplicit {
};

class BGSRegisteredStoryEvent;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t idx) {
        return static_cast<T*>(data)[idx];
    }
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

typedef struct MemCtxGuard {
    uint32_t prev;
    MemCtxGuard(uint32_t ctx) throw() : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemCtxGuard() throw() {
        etMemContextS = prev;
    }
} MemCtxGuard;

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
public:
    void ProcessEvents() throw();

    BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator> RegisteredEventArray;
    uint8_t RegisteredEventIDMap[0x30];
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> EventArray;
    BSSpinLock EventArrayLock;
};

void BGSStoryEventManager::ProcessEvents() throw() {
    MemCtxGuard guard(108);
    if (EventArray.size != 0) {
        EventArrayLock.Lock();
        for (uint32_t i = 0; i < EventArray.size; ++i) {
            DAT_1458d0778->AddStoryEvent(EventArray[i]);
        }
        EventArray.Clear();
        EventArrayLock.Unlock();
    }
}
}   // namespace f4m_1407ed610

// @f4 0x1407ed6d0
// BGSStoryEventManager::SaveGame   bgsstoryeventmanager.cpp:317
namespace f4m_1407ed6e0 {
struct Stream_1407ed6e0
{
    char pad00[8];
    char* data;                 // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14

    void BGSSaveGameBuffer_ExpandBuffer(uint32_t newSize) throw();   // grow

    void Write32(const uint32_t& v)
    {
        uint32_t newSize = size + 4;
        if (newSize > capacity)
            BGSSaveGameBuffer_ExpandBuffer(newSize);
        *(uint32_t*)(data + size) = v;
        size = newSize;
    }
};

extern uint32_t BGSStoryEvent_uiNextID;

void BGSSaveGameBuffer_SaveVariableSizedValue(Stream_1407ed6e0* stream, uint32_t count) throw();

struct Elem_1407ed6e0
{
    char pad[0x38];
};

void BGSStoryEvent_SaveGame(Elem_1407ed6e0* elem, Stream_1407ed6e0* stream) throw();

struct Array_1407ed6e0
{
    Elem_1407ed6e0* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10
};

class Owner_1407ed6e0
{
public:
    void BGSStoryEventManager_SaveGame(Stream_1407ed6e0* stream);

    char pad00[0x48];
    Array_1407ed6e0 items;      // 0x48
};

void Owner_1407ed6e0::BGSStoryEventManager_SaveGame(Stream_1407ed6e0* stream)
{
    uint32_t tag = BGSStoryEvent_uiNextID;
    stream->Write32(tag);
    Array_1407ed6e0* arr = &items;
    uint32_t n = arr ? items.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, n);
    size_t offset = 0;
    for (uint32_t i = 0; i < n; ++i, offset += sizeof(Elem_1407ed6e0))
        BGSStoryEvent_SaveGame((Elem_1407ed6e0*)((char*)arr->data + offset), stream);
}
}   // namespace f4m_1407ed6e0

// @f4 0x1407ed780
// BGSStoryEventManager::LoadGame   bgsstoryeventmanager.cpp:326
namespace f4m_1407ed790 {
extern char BGSStoryEvent_uiNextID[];

struct StoryEventEntry {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
};

class BGSStoryEventArray {
public:
    bool SetSize(uint32_t size);

    StoryEventEntry* data;
    uint32_t capacity;
    uint32_t size;
};

struct StoryEventOwner {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    BGSStoryEventArray events;
};

void BGSLoadGameBuffer_LoadDataEndian(void* stream, const char* tag, uint32_t a, uint32_t b);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* stream);
void BGSStoryEvent_LoadGame(StoryEventEntry* entry, void* stream);

// BGSStoryEventManager_LoadGame: reads the event count and then each event entry from the stream.
void BGSStoryEventManager_LoadGame(StoryEventOwner* self, void* stream)
{
    BGSLoadGameBuffer_LoadDataEndian(stream, BGSStoryEvent_uiNextID, 4, 4);
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(stream);
    self->events.SetSize(count);
    if (count) {
        size_t n = count;
        size_t offset = 0;
        do {
            BGSStoryEvent_LoadGame((StoryEventEntry*)((uint8_t*)self->events.data + offset), stream);
            offset += sizeof(StoryEventEntry);
            --n;
        } while (n);
    }
}
}   // namespace f4m_1407ed790

// @f4 0x1407ed810
// BGSStoryEventManager::Revert   bgsstoryeventmanager.cpp:335
namespace f4m_1407ed820 {
extern uint32_t BGSStoryEvent_uiNextID;

// Reasoned: clears the global count, and this object's count (0x58) when it has a target (0x48).
struct FUN_1407ed820_Object
{
    void BGSStoryEventManager_Revert();

    uint8_t  unk00[0x48];
    void*    target; // 0x48
    uint8_t  unk50[8];
    uint32_t count;  // 0x58
};

void FUN_1407ed820_Object::BGSStoryEventManager_Revert()
{
    BGSStoryEvent_uiNextID = 0;
    if (target)
        count = 0;
}
}   // namespace f4m_1407ed820

// @f4 0x1407ed830
// BGSStoryEventManager::AddEvent   bgsstoryeventmanager.cpp:174
namespace f4m_1407ed840 {
extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

struct Record
{
    uint8_t data[0x38];
};

struct RecordArray
{
    Record* records;
    uint32_t count;
    uint32_t capacity;
};

struct RecordTable
{
    uint8_t unk00[0x48];
    RecordArray array;
    uint8_t unk58[8];
    BSSpinLock lock;

    uint32_t BGSStoryEventManager_AddEvent(uint32_t key, void* extra);
};

void BSSpinLock_Lock(BSSpinLock* lock, int32_t spinCount);
uint32_t BSTArray_Add(RecordArray* array, uint32_t key, void* extra);
uint32_t BGSStoryEvent_AssignNextID(Record* record);

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

inline void ReleaseLock(BSSpinLock* lock)
{
    uint32_t count = lock->lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        lock->owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Finds or creates the record for the key under the table lock and returns its value.
uint32_t RecordTable::BGSStoryEventManager_AddEvent(uint32_t key, void* extra)
{
    AllocationContextScope scope;
    scope.Enter(0x6c);
    BSSpinLock_Lock(&lock, 0);
    uint32_t index = BSTArray_Add(&array, key, extra);
    uint32_t result = BGSStoryEvent_AssignNextID(&array.records[index]);
    ReleaseLock(&lock);
    scope.Leave();
    return result;
}
}   // namespace f4m_1407ed840

// @f4 0x1407ed8f0
// <lambda_03687292c9ecc3d388fd99f5676d2f0d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407ed900 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_03687292_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ed900

// @f4 0x1407ed970
// <lambda_53d88bbdbf6c3d40e336c59455cbf400>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407ed980 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_53d88bbd_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ed980

// @f4 0x1407eda00
// <lambda_bb91009502e6e1fa26d1f3b9e6222716>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407eda10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bb910095_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407eda10

// @f4 0x1407eda50
// <lambda_bb91009502e6e1fa26d1f3b9e6222716>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407eda60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bb910095(ManagedObject* const& object)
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
}   // namespace f4m_1407eda60

// @f4 0x1407edad0
// <lambda_a786b224b643462dcb061efd3c287234>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407edae0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a786b224_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407edae0

// @f4 0x1407edaf0
// <lambda_a786b224b643462dcb061efd3c287234>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407edb00 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_a786b224(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407edb00

// @f4 0x142a6af20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6af30 {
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
}   // namespace f4m_142a6af30

// @f4 0x142a6af50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6af60 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a6af60

// @f4 0x142a6af60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6af70 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6af70

// @f4 0x142a6af70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6af80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6af80

// @f4 0x142bc1eb0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc1ec0 {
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
void DestroyNiPtrArray_142bc1ec0() {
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
}   // namespace f4m_142bc1ec0

// @f4 0x142bc1f10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc1f20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc1f20

// @f4 0x142bc1f20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc1f30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc1f30
