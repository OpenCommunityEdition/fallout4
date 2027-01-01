#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include "MemoryManager.h"
#include <windows.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSPathingLocation.h"
#include "Setting.h"
#include <new>
#include "BSScrapArray.h"
#include <string.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <cstdint>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include <stdlib.h>

// @f4 0x140cc0a50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cc0a60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140cc0a60

// @f4 0x140cc0aa0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cc0ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cc0ab0

// @f4 0x140cc0af0
// RadioManager::InitSDM   radiomanager.cpp:1617
namespace f4m_140cc0b00 {
// Thread-local state word used while the object registrations run.
extern __declspec(thread) int etMemContextS;

extern void MainStatus_RegisterForStageEvents(void* object);
extern void TESObjectREFR_Events_RegisterForLoadGame(void* object);

extern char DAT_1437896d8[];
extern char DAT_1437896c8[];

// RadioManager_InitSDM: registers two static objects with thread-local bookkeeping
// while the thread-local state word is marked busy (0x2f).
void RadioManager_InitSDM()
{
    int saved = etMemContextS;
    etMemContextS = 0x2f;
    MainStatus_RegisterForStageEvents(DAT_1437896d8);
    TESObjectREFR_Events_RegisterForLoadGame(DAT_1437896c8);
    etMemContextS = saved;
}
}   // namespace f4m_140cc0b00

// @f4 0x140cc0b50
// RadioManager::KillSDM   radiomanager.cpp:1624
namespace f4m_140cc0b60 {
extern __declspec(thread) int etMemContextS;
extern unsigned char DAT_1437896c8[];
extern unsigned char DAT_1437896d0[];
void Workshop_UnregisterForItemDestroyed(void*);
void TESObjectREFR_Events_UnregisterForLoadGame(void*);
void RadioManager_Reset(unsigned char);

void RadioManager_KillSDM()
{
    int value = etMemContextS;
    etMemContextS = 0x2f;
    Workshop_UnregisterForItemDestroyed(DAT_1437896d0);
    TESObjectREFR_Events_UnregisterForLoadGame(DAT_1437896c8);
    RadioManager_Reset(1);
    etMemContextS = value;
}
}   // namespace f4m_140cc0b60

// @f4 0x140cc0e70
// RadioManager::SaveGame   radiomanager.cpp:1935
namespace f4m_140cc0e80 {
struct Local18;
struct Local10;

struct Local18
{
	void* p0;
};

struct Local10
{
	void* p0;
};

extern unsigned int DAT_14378969c;
extern unsigned int DAT_1437896a0;
extern char DAT_143789698[];
void BGSSaveGameBuffer_SaveVariableSizedValue(unsigned __int64, unsigned int);
void BSTScatterTableBase_ForEachImpl(void*, void*);

void RadioManager_SaveGame(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	Local18 kLocal18;
	BGSSaveGameBuffer_SaveVariableSizedValue(auiArg0, DAT_14378969c - DAT_1437896a0);
	kLocal10.p0 = &auiArg0;
	kLocal18.p0 = &kLocal10;
	BSTScatterTableBase_ForEachImpl(DAT_143789698, &kLocal18);
}
}   // namespace f4m_140cc0e80

// @f4 0x140cc10a0
// RadioManager::Revert   radiomanager.cpp:1945
namespace f4m_140cc10b0 {
void RadioManager_Reset(int value);

void RadioManager_Revert()
{
	RadioManager_Reset(0);
}
}   // namespace f4m_140cc10b0

// @f4 0x140cc10b0
// RadioManager::RegisterRadioTransmitter   radiomanager.cpp:1759
namespace f4m_140cc10c0 {
void RegisterRadioTransmitterImpl(void*, void*, void*, unsigned char);

void RadioManager_RegisterRadioTransmitter(void* apArg1, void* apArg2, void* apArg3)
{
    RegisterRadioTransmitterImpl(apArg1, apArg2, apArg3, 1);
}
}   // namespace f4m_140cc10c0

// @f4 0x140cc1850
// RadioManager::QInvalidStation   radiomanager.cpp:2545
namespace f4m_140cc1860 {
// Returns zero.
float RadioManager_QInvalidStation()
{
    return 0.0f;
}
}   // namespace f4m_140cc1860

// @f4 0x140cc1860
// RadioManager::EnumeratePlayerDiscoveredStations   radiomanager.cpp:1952
namespace f4m_140cc1870 {
extern unsigned char DAT_143789690[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char DAT_145a6d678[];
void BSTScatterTableKernel_NoOpFunctor(__int64, __int64);
void BSTSetBase_CopyTo(__int64, __int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSReadWriteLock_LockForRead(__int64);
__int64 BSReadWriteLock_UnlockRead(__int64);

__int64 RadioManager_EnumeratePlayerDiscoveredStations(__int64 obj)
{
    unsigned int count;
    __int64 value;
    __int64 cursor = *(__int64*)((char*)obj + 0x28);
    if (cursor != 0) {
        count = *(int*)((char*)obj + 0xc);
        if (count != 0) {
            do {
                --count;
                if (*(__int64*)((char*)cursor + 8) != 0) {
                    BSTScatterTableKernel_NoOpFunctor(cursor, cursor);
                    *(__int64*)((char*)cursor + 8) = 0;
                }
                cursor += 16;
            } while (count != 0);
        }
        value = *(__int64*)((char*)obj + 0x28);
        if (*(int*)DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
        }
        MemoryManager_Deallocate((__int64)DAT_1438cc980, value, 0);
        *(int*)((char*)obj + 0xc) = 0;
        *(__int64*)((char*)obj + 0x28) = 0;
    } else {
        *(int*)((char*)obj + 0xc) = 0;
    }
    *(int*)((char*)obj + 0x10) = 0;
    *(int*)((char*)obj + 0x14) = 0;
    BSReadWriteLock_LockForRead((__int64)DAT_145a6d678);
    BSTSetBase_CopyTo((__int64)DAT_143789690, obj);
    return BSReadWriteLock_UnlockRead((__int64)DAT_145a6d678);
}
}   // namespace f4m_140cc1870

// @f4 0x140cc1940
// RadioManager::GetRadioStationName   radiomanager.cpp:2553
namespace f4m_140cc1950 {
extern uint8_t DAT_145a6d678;
extern uint8_t DAT_1437895d8;

extern "C" void BSReadWriteLock_LockForRead(void* allocator);
extern "C" void BSTScatterTableBase_ForEachImpl_2(void* receiver, void** items);
extern "C" void BSReadWriteLock_UnlockRead(void* allocator);

struct FloatBox_140cc1950
{
    float value;
};

void* RadioManager_GetRadioStationName(float arg)
{
    void* result = 0;
    bool flag = false;

    BSReadWriteLock_LockForRead(&DAT_145a6d678);
    void* items[3];
    items[0] = &arg;
    items[1] = &flag;
    items[2] = &result;
    BSTScatterTableBase_ForEachImpl_2(&DAT_1437895d8, items);
    void* captured = result;
    BSReadWriteLock_UnlockRead(&DAT_145a6d678);
    return captured;
}
}   // namespace f4m_140cc1950

// @f4 0x140cc19c0
// RadioManager::TunePlayerRadio   radiomanager.cpp:1964
namespace f4m_140cc19d0 {
struct StackObj60
{
    float m0; // +0x0
    unsigned char m4; // +0x4
};

extern __declspec(thread) int etMemContextS;
extern unsigned char DAT_145a73290[];
extern void* pPlayer;
void* TESObjectREFR_GetHandle(void*, void*);
void* RadioManager_SetReceiverFrequency(void*, float);
void* BSTEventSource_Notify(void*, void*);

void RadioManager_TunePlayerRadio(float apArg1, unsigned char apArg2)
{
    int tmp;
    StackObj60 tmp2;
    int value = etMemContextS;
    etMemContextS = 0x2f;
    void* result = TESObjectREFR_GetHandle(pPlayer, &tmp);
    RadioManager_SetReceiverFrequency(result, apArg1);
    tmp2.m0 = apArg1;
    tmp2.m4 = apArg2;
    BSTEventSource_Notify(DAT_145a73290, &tmp2);
    etMemContextS = value;
}
}   // namespace f4m_140cc19d0

// @f4 0x140cc1a50
// RadioManager::QCurrentPlayerFreq   radiomanager.cpp:2175
namespace f4m_140cc1a60 {
extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);
extern "C" void* DAT_145a6be30;
extern "C" uint8_t DAT_145a6d678;

extern "C" float RadioManager_QCurrentPlayerFreq()
{
    BSReadWriteLock_LockForRead(&DAT_145a6d678);
    void* p = DAT_145a6be30;
    float result;
    if (p != nullptr) {
        result = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0x4C);
    } else {
        result = 0.0f;
    }
    BSReadWriteLock_UnlockRead(&DAT_145a6d678);
    return result;
}
}   // namespace f4m_140cc1a60

// @f4 0x140cc1aa0
// RadioManager::IsPlayerInOuterRange   radiomanager.cpp:2184
namespace f4m_140cc1ab0 {
extern char DAT_145a6d678;
extern void* DAT_145a6be30;
extern char DAT_1437895d8;

struct Query_140cc1ab0 {
    float* value;
    bool* result;
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSTScatterTableBase_ForEachImpl_3(void* table, Query_140cc1ab0* q);

bool RadioManager_IsPlayerInOuterRange(float value)
{
    bool result = false;
    BSReadWriteLock_LockForRead(&DAT_145a6d678);
    if (DAT_145a6be30) {
        Query_140cc1ab0 q;
        q.value = &value;
        q.result = &result;
        BSTScatterTableBase_ForEachImpl_3(&DAT_1437895d8, &q);
    }
    bool r = result;
    BSReadWriteLock_UnlockRead(&DAT_145a6d678);
    return r;
}
}   // namespace f4m_140cc1ab0

// @f4 0x140cc1ce0
// RadioManager::QPlayerRadioEnabled   radiomanager.cpp:2222
namespace f4m_140cc1cf0 {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSReadWriteLock_UnlockRead(void* self);
extern "C" void* DAT_145a6d678;
extern "C" void* DAT_145a6be30;

extern "C" bool RadioManager_QPlayerRadioEnabled()
{
    BSReadWriteLock_LockForRead(&DAT_145a6d678);
    void* p = DAT_145a6be30;
    bool result;
    if (p != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x5c) != 0) {
        result = true;
    } else {
        result = false;
    }
    BSReadWriteLock_UnlockRead(&DAT_145a6d678);
    return result;
}
}   // namespace f4m_140cc1cf0

// @f4 0x140cc2820
// RadioManager::StopSceneSounds   radiomanager.cpp:2157
namespace f4m_140cc2830 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140cc2830
{
    explicit ScopedMemoryContext_140cc2830(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140cc2830() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSReadWriteLock
{
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140cc2830
{
    explicit BSAutoWriteLock_140cc2830(BSReadWriteLock* l) throw() : lock(l) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock_140cc2830() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Capture_140cc2830
{
    int* value;
};

extern BSReadWriteLock DAT_145a6d678;
extern char DAT_1437895d8;
void BSTScatterTableBase_ForEachImpl_4(void* table, Capture_140cc2830* capture) throw();

void RadioManager_StopSceneSounds(int value)
{
    ScopedMemoryContext_140cc2830 memoryContext(0x2f);
    BSAutoWriteLock_140cc2830 guard(&DAT_145a6d678);
    Capture_140cc2830 capture = { &value };
    BSTScatterTableBase_ForEachImpl_4(&DAT_1437895d8, &capture);
}
}   // namespace f4m_140cc2830

// @f4 0x140cc28a0
// RadioManager::GetIsAnyoneListening   radiomanager.cpp:2374
namespace f4m_140cc28b0 {
struct TESObjectREFR; // src: PDB 1.10.155

// The radio manager's shared state lock ('anonymous namespace'::RadioStateLock) // src: PDB 1.10.155
extern unsigned char DAT_145a6d678[];

// BSReadWriteLock::LockForRead // src: PDB 1.10.155
void __fastcall BSReadWriteLock_LockForRead(void *aLock);

// BSReadWriteLock::UnlockRead // src: PDB 1.10.155
void __fastcall BSReadWriteLock_UnlockRead(void *aLock);

// TESObjectREFR::GetHandle: fills the handle slot and returns it // src: PDB 1.10.155
uint32_t *__fastcall TESObjectREFR_GetHandle(TESObjectREFR *arRef, uint32_t *auHandle);

// 'anonymous namespace'::GetFirstActiveReceiver: the first receiver listening to this transmitter handle // src: PDB 1.10.155
void *__fastcall GetFirstActiveReceiver_f(uint32_t *auHandle);

// RadioManager::GetIsAnyoneListening // src: PDB 1.10.155
bool __fastcall RadioManager_GetIsAnyoneListening(TESObjectREFR *arTransmitterRef)
{
    BSReadWriteLock_LockForRead(DAT_145a6d678);

    uint32_t uTransmitterHandle;
    bool bListening = GetFirstActiveReceiver_f(TESObjectREFR_GetHandle(arTransmitterRef, &uTransmitterHandle)) != nullptr;

    BSReadWriteLock_UnlockRead(DAT_145a6d678);
    return bListening;
}
}   // namespace f4m_140cc28b0

// @f4 0x140cc28f0
// RadioManager::GetIsSceneSoundPlayingNow   radiomanager.cpp:2384
namespace f4m_140cc2900 {
class BSReadWriteLock;

extern BSReadWriteLock DAT_145a6d678;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
extern void BSCRC32_GenerateCRC(unsigned *, unsigned, unsigned);
struct TESObjectREFR;
struct Handle {
  unsigned value;
};
extern Handle *TESObjectREFR_GetHandle(TESObjectREFR *, Handle *);
struct BSSoundHandle {
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  BSSoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  BSSoundHandle first, second;
};
extern bool BSSoundHandle_IsPlaying(const BSSoundHandle *);
extern bool BSSoundHandle_IsPaused(const BSSoundHandle *);
template <class T> struct SoundMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool get(const unsigned &key, T &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  struct Iterator {
    Entry *current, *bound;
    bool ready() const { return current >= bound || current->next != 0; }
    void skip() {
      while (!ready())
        ++current;
    }
    Iterator(const SoundMap &map) : current(0), bound(0) {
      if (map.entries) {
        current = map.entries;
        bound = current + map.capacity;
        skip();
      }
    }
    bool get(T &out) const {
      if (current)
        out = current->value;
      return current != 0;
    }
  };
  unsigned size() const { return capacity - freeCount; }
  bool first(T &out) const {
    if (size() == 0)
      return false;
    Iterator it(*this);
    return it.get(out);
  }
};
struct SoundGroup : SoundMap<SoundPair> {
  unsigned current, result;
};
typedef SoundMap<SoundGroup *> SoundGroups;
extern SoundMap<SoundGroups *> DAT_1437895d0;
namespace RadioManager {
// src: PC_PDB_2019 0x140cc2900
bool GetIsSceneSoundPlayingNow(unsigned auiSceneID, TESObjectREFR &arTransmitterRef) {
  bool result = false;
  BSReadWriteLock_LockForRead(&DAT_145a6d678);
  Handle handle;
  SoundGroups *groups;
  SoundGroup *group;
  if (DAT_1437895d0.get(TESObjectREFR_GetHandle(&arTransmitterRef, &handle)->value, groups) &&
      groups->get(auiSceneID, group) && group->size() != 0) {
    SoundPair handles;
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, group->current, 0);
    SoundGroup::Entry *found = 0;
    if (group->entries) {
      SoundGroup::Entry *e = &group->entries[hash & (group->capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(group->current)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != group->sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      handles = found->value;
    if (!valid)
      group->first(handles);
    result = BSSoundHandle_IsPlaying(&handles.second) || BSSoundHandle_IsPaused(&handles.second);
  }
  BSReadWriteLock_UnlockRead(&DAT_145a6d678);
  return result;
}
}
}   // namespace f4m_140cc2900

// @f4 0x140cc2b20
// RadioManager::GetSceneSoundState   radiomanager.cpp:2407
namespace f4m_140cc2b30 {
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

inline unsigned int HashKey(unsigned int key) { return key; }
inline unsigned int HashKey(const BSPointerHandle<TESObjectREFR>& key) { return key.handle; }

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, HashKey(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    uint32_t GetSize() const { return table.size - table.freeCount; }
    bool IsEmpty() const { return table.size == table.freeCount; }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSSoundHandle {
public:
    BSSoundHandle() : uiSoundID(0xffffffff), bAssumeSuccess(false), sState(0) {}
    bool IsPlaying() const;
    bool IsPaused() const;

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t sState;
};

struct SceneHandles {
    BSSoundHandle First;
    BSSoundHandle Second;
};

class SceneChannel {
public:
    bool HasHandles() const { return Map.GetSize() != 0; }
    bool HasSound(bool& abPaused);

    void SceneChannel_GetBestHandles(SceneHandles& handles); // GetBestHandles

    BSTHashMap<uint64_t, uint64_t, BSTDefaultScatterTable> Map;
    uint64_t unk30;
    uint32_t unk38;
    bool bForceSound;
};

inline bool SceneChannel::HasSound(bool& abPaused)
{
    SceneHandles handles;
    SceneChannel_GetBestHandles(handles);
    bool bplaying = handles.Second.IsPlaying();
    bool bpaused = handles.Second.IsPaused();
    abPaused = bpaused;
    return bplaying || bpaused;
}

typedef BSTHashMap<unsigned int, SceneChannel*, BSTDefaultScatterTable> SceneChannelMap;

extern BSReadWriteLock DAT_145a6d678;
extern BSTHashMap<BSPointerHandle<TESObjectREFR>, SceneChannelMap*, BSTDefaultScatterTable> DAT_1437895d0;

namespace RadioManager {
// src: PC_PDB_2019 0x140cc2b30
void GetSceneSoundState(unsigned int auiSceneID, TESObjectREFR& arTransmitterRef, bool& arbHasSoundToPlay, bool& arbPaused)
{
    bool bpaused = false;
    DAT_145a6d678.LockForRead();
    SceneChannelMap* pchannels;
    SceneChannel* pchannel;
    arbHasSoundToPlay = DAT_1437895d0.GetAt(arTransmitterRef.GetHandle(), pchannels) && pchannels->GetAt(auiSceneID, pchannel) && (pchannel->bForceSound || (pchannel->HasHandles() && pchannel->HasSound(bpaused)));
    arbPaused = bpaused;
    DAT_145a6d678.UnlockRead();
}
}
}   // namespace f4m_140cc2b30

// @f4 0x140cc2cd0
// RadioManager::GetSceneSoundID   radiomanager.cpp:2434
namespace f4m_140cc2ce0 {
extern BSSpinLock DAT_145a6d678;
extern void BSReadWriteLock_LockForRead(BSSpinLock *);
extern void BSReadWriteLock_UnlockRead(BSSpinLock *);
extern void BSCRC32_GenerateCRC(unsigned *, unsigned, unsigned);
struct Reference;
struct Handle {
  unsigned value;
};
extern Handle *TESObjectREFR_GetHandle(Reference *, Handle *);
struct SoundHandle {
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  SoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  SoundHandle first, second;
};
extern bool BSSoundHandle_IsValid(const SoundHandle *);
template <class T> struct SoundMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool get(const unsigned &key, T &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  struct Iterator {
    Entry *current, *bound;
    bool ready() const { return current >= bound || current->next != 0; }
    void skip() {
      while (!ready())
        ++current;
    }
    Iterator(const SoundMap &map) : current(0), bound(0) {
      if (map.entries) {
        current = map.entries;
        bound = current + map.capacity;
        skip();
      }
    }
    bool get(T &out) const {
      if (current)
        out = current->value;
      return current != 0;
    }
  };
  unsigned size() const { return capacity - freeCount; }
  bool first(T &out) const {
    if (size() == 0)
      return false;
    Iterator it(*this);
    return it.get(out);
  }
};
struct SoundGroup : SoundMap<SoundPair> {
  unsigned current, result;
};
typedef SoundMap<SoundGroup *> SoundGroups;
extern SoundMap<SoundGroups *> DAT_1437895d0;
unsigned RadioManager_GetSceneSoundID(unsigned id, Reference *ref) {
  unsigned result = ~0u;
  BSReadWriteLock_LockForRead(&DAT_145a6d678);
  Handle handle;
  SoundGroups *groups;
  SoundGroup *group;
  if (DAT_1437895d0.get(TESObjectREFR_GetHandle(ref, &handle)->value, groups) &&
      groups->get(id, group) && group->size() != 0) {
    SoundPair pair;
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, group->current, 0);
    SoundGroup::Entry *found = 0;
    if (group->entries) {
      SoundGroup::Entry *e = &group->entries[hash & (group->capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(group->current)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != group->sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      pair = found->value;
    if (!valid)
      group->first(pair);
    if (BSSoundHandle_IsValid(&pair.second))
      result = group->result;
  }
  BSReadWriteLock_UnlockRead(&DAT_145a6d678);
  return result;
}
}   // namespace f4m_140cc2ce0

// @f4 0x140cc2ef0
// RadioManager::GetSceneSoundDuration   radiomanager.cpp:2457
namespace f4m_140cc2f00 {
extern BSSpinLock DAT_145a6d678;
extern void BSReadWriteLock_LockForRead(BSSpinLock *);
extern void BSReadWriteLock_UnlockRead(BSSpinLock *);
extern void BSCRC32_GenerateCRC(unsigned *, unsigned, unsigned);
struct Reference;
struct Handle {
  unsigned value;
};
extern Handle *TESObjectREFR_GetHandle(Reference *, Handle *);
struct SoundHandle {
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  SoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  SoundHandle first, second;
};
extern void *BSSoundHandle_GetDuration(const SoundHandle *);
template <class T> struct SoundMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool get(const unsigned &key, T &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  struct Iterator {
    Entry *current, *bound;
    bool ready() const { return current >= bound || current->next != 0; }
    void skip() {
      while (!ready())
        ++current;
    }
    Iterator(const SoundMap &map) : current(0), bound(0) {
      if (map.entries) {
        current = map.entries;
        bound = current + map.capacity;
        skip();
      }
    }
    bool get(T &out) const {
      if (current)
        out = current->value;
      return current != 0;
    }
  };
  unsigned size() const { return capacity - freeCount; }
  bool first(T &out) const {
    if (size() == 0)
      return false;
    Iterator it(*this);
    return it.get(out);
  }
};
struct SoundGroup : SoundMap<SoundPair> {
  unsigned current, result;
};
typedef SoundMap<SoundGroup *> SoundGroups;
extern SoundMap<SoundGroups *> DAT_1437895d0;
void *RadioManager_GetSceneSoundDuration(unsigned id, Reference *ref) {
  void *result = 0;
  BSReadWriteLock_LockForRead(&DAT_145a6d678);
  Handle handle;
  SoundGroups *groups;
  SoundGroup *group;
  if (DAT_1437895d0.get(TESObjectREFR_GetHandle(ref, &handle)->value, groups) &&
      groups->get(id, group) && group->size() != 0) {
    SoundPair pair;
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, group->current, 0);
    SoundGroup::Entry *found = 0;
    if (group->entries) {
      SoundGroup::Entry *e = &group->entries[hash & (group->capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(group->current)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != group->sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      pair = found->value;
    if (!valid)
      group->first(pair);
    result = BSSoundHandle_GetDuration(&pair.second);
  }
  BSReadWriteLock_UnlockRead(&DAT_145a6d678);
  return result;
}
}   // namespace f4m_140cc2f00

// @f4 0x140cc3570
// RadioManager::RegisterPipboyFrequencyDetectionSink   radiomanager.cpp:2574
namespace f4m_140cc3580 {
// src: reasoned name

extern unsigned char DAT_145a731d0[];
void* BSTEventSource_RegisterSink(void*, void*);

void* RadioManager_RegisterPipboyFrequencyDetectionSink(char* rcx)
{
    return BSTEventSource_RegisterSink(DAT_145a731d0, rcx);
}
}   // namespace f4m_140cc3580

// @f4 0x140cc3590
// RadioManager::UnregisterPipboyFrequencyDetectionSink   radiomanager.cpp:2581
namespace f4m_140cc35a0 {
// src: reasoned name

extern unsigned char DAT_145a731d0[];
void* BSTEventSource_UnregisterSink(void*, void*);

void* RadioManager_UnregisterPipboyFrequencyDetectionSink(char* rcx)
{
    return BSTEventSource_UnregisterSink(DAT_145a731d0, rcx);
}
}   // namespace f4m_140cc35a0

// @f4 0x140cc35b0
// RadioManager::RegisterPipboyTransmitterDetectionSink   radiomanager.cpp:2588
namespace f4m_140cc35c0 {
// src: reasoned name

extern unsigned char DAT_145a73230[];
void* BSTEventSource_RegisterSink_2(void*, void*);

void* RadioManager_RegisterPipboyTransmitterDetectionSink(char* rcx)
{
    return BSTEventSource_RegisterSink_2(DAT_145a73230, rcx);
}
}   // namespace f4m_140cc35c0

// @f4 0x140cc35d0
// RadioManager::UnregisterPipboyTransmitterDetectionSink   radiomanager.cpp:2595
namespace f4m_140cc35e0 {
extern char DAT_145a73230;
void BSTEventSource_UnregisterSink_2(void *global, void *object);

void RadioManager_UnregisterPipboyTransmitterDetectionSink(void *object) { BSTEventSource_UnregisterSink_2(&DAT_145a73230, object); }
}   // namespace f4m_140cc35e0

// @f4 0x140cc35f0
// RadioManager::RegisterPipboyRadioTuningSink   radiomanager.cpp:2602
namespace f4m_140cc3600 {
// src: reasoned name

extern unsigned char DAT_145a73290[];
void* BSTEventSource_RegisterSink_3(void*, void*);

void* RadioManager_RegisterPipboyRadioTuningSink(char* rcx)
{
    return BSTEventSource_RegisterSink_3(DAT_145a73290, rcx);
}
}   // namespace f4m_140cc3600

// @f4 0x140cc3610
// RadioManager::UnregisterPipboyRadioTuningSink   radiomanager.cpp:2609
namespace f4m_140cc3620 {
// src: reasoned name

extern unsigned char DAT_145a73290[];
void* BSTEventSource_UnregisterSink_3(void*, void*);

void* RadioManager_UnregisterPipboyRadioTuningSink(char* rcx)
{
    return BSTEventSource_UnregisterSink_3(DAT_145a73290, rcx);
}
}   // namespace f4m_140cc3620

// @f4 0x140cc3630
// `anonymous namespace'::SceneChannel::Handles::Stop   radiomanager.cpp:1104
namespace f4m_140cc3640 {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void BSSoundHandle_FadeOutAndRelease(void* self, uint32_t value);
extern "C" void BSSoundHandle_Release(void* self, uint32_t value);

struct Cls_140cc3640 {
    uint8_t unk00[8];
};

extern "C" void SceneChannel_Handles_Stop(Cls_140cc3640* self, uint16_t value)
{
    if (BSSoundHandle_IsValid(&self->unk00[8])) {
        if (value != 0) {
            BSSoundHandle_FadeOutAndRelease(&self->unk00[8], value);
        } else {
            BSSoundHandle_Release(&self->unk00[8], 0);
        }
    }
    if (BSSoundHandle_IsValid(self)) {
        if (value != 0) {
            BSSoundHandle_FadeOutAndRelease(self, value);
            return;
        }
        BSSoundHandle_Release(self, 0);
    }
}
}   // namespace f4m_140cc3640

// @f4 0x140cc36c0
// `anonymous namespace'::SceneChannel::~SceneChannel   radiomanager.cpp:1154
namespace f4m_140cc36d0 {
void BSTScatterTableBase_KillTable(void* list, void* out, bool flag);
void BSTScatterTableBase_dtor(void* list);
void FlushList_140cc36d0(char* self) { char* list = self + 8; { char tmp[8]; BSTScatterTableBase_KillTable(list, tmp, true); } BSTScatterTableBase_dtor(list); }
}   // namespace f4m_140cc36d0

// @f4 0x140cc36f0
// `anonymous namespace'::SceneChannel::UpdateMusicState   radiomanager.cpp:1124
namespace f4m_140cc3700 {
class BSSoundHandle {
public:
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;

    bool IsPlaying() const;
    unsigned __int64 GetDuration() const;
    void Seek(unsigned __int64);
};

namespace BSAudioUtil {
    unsigned int SecondsToMilliseconds(float);
}

class SceneChannel {
public:
    uint8_t pad0[0x38];
    float fTime;
    bool bFlag;

    void UpdateMusicState(BSSoundHandle& arhMusic);
};

void SceneChannel::UpdateMusicState(BSSoundHandle& arhMusic) {
    if (arhMusic.IsPlaying()) {
        bFlag = false;
        if (fTime > 0.0f) {
            unsigned __int64 ms = BSAudioUtil::SecondsToMilliseconds(fTime);
            __int64 pos = arhMusic.GetDuration() - ms;
            if (pos > 0) {
                arhMusic.Seek(pos);
            }
            fTime = 0.0f;
        }
    }
}
}   // namespace f4m_140cc3700

// @f4 0x140cc3770
// `anonymous namespace'::SceneChannel::GetBestHandles   radiomanager.cpp:1145
namespace f4m_140cc3780 {
// addr: 0x140cc3780
// src: reasoned from PC_PDB_2019 0x140cc3780 (SceneChannel::GetBestHandles)

struct SceneHandles_140cc3780 { unsigned int h[4]; };

struct SceneEntry_140cc3780
{   static bool IsSlotUnused(const SceneEntry_140cc3780* cur, const SceneEntry_140cc3780* end) { return cur < end && cur->next == nullptr; }
    unsigned int key;                    // 0x00
    SceneHandles_140cc3780 value;        // 0x04
    char pad14[4];                       // 0x14
    SceneEntry_140cc3780* next;          // 0x18
};  // size 0x20

struct SceneMap_140cc3780
{
    unsigned int pad0;                   // 0x00
    unsigned int capacity;               // 0x04
    unsigned int free;                   // 0x08
    unsigned int pad0c;                  // 0x0c
    char pad10[0x10];                    // 0x10
    SceneEntry_140cc3780* entries;       // 0x20
};

struct SceneChannel_140cc3780
{
    char pad0[8];                        // 0x00
    SceneMap_140cc3780 map;              // 0x08
    char pad30[8];                       // 0x30
};

bool BSTScatterTableBase_GetAtImpl(SceneMap_140cc3780* map, void* key, SceneHandles_140cc3780* out);

void SceneChannel_GetBestHandles(SceneChannel_140cc3780* self, SceneHandles_140cc3780* arOutHandles)
{
    SceneMap_140cc3780* map = &self->map;
    if (BSTScatterTableBase_GetAtImpl(map, self->pad30, arOutHandles)) return;
    if (map->capacity == map->free) return;
    SceneEntry_140cc3780* it = map->entries;
    if (!it) return;
    SceneEntry_140cc3780* end = it + map->capacity;
    while (SceneEntry_140cc3780::IsSlotUnused(it, end))
        ++it;
    if (it) {
        arOutHandles->h[0] = it->value.h[0];
        arOutHandles->h[1] = it->value.h[1];
        arOutHandles->h[2] = it->value.h[2];
        arOutHandles->h[3] = it->value.h[3];
    }
}
}   // namespace f4m_140cc3780

// @f4 0x140cc37f0
// `anonymous namespace'::TransmitterData::~TransmitterData   radiomanager.cpp:1164
namespace f4m_140cc3800 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

namespace
{
    struct SceneChannel;

    template <class T, unsigned Count>
    struct StaticObjectCache {};

    struct TransmitterData;
}

extern StaticObjectCache<SceneChannel, 32> DAT_145a6ce70; // SceneChannelCache
// StaticObjectCache<SceneChannel, 32>::Release
void StaticObjectCache_Release(StaticObjectCache<SceneChannel, 32>* apCache, SceneChannel* apObject);

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Field names are guesses from their use here; offsets are the real ones.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typename Traits::entry_type* pTable;
};

typedef BSTScatterTableEntry<unsigned int, SceneChannel*, BSTScatterTableDefaultKVStorage> SceneChannelEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, SceneChannel*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<SceneChannelEntry>, 8> >
    SceneChannelTable;
void BSTScatterTableBase_dtor_2(SceneChannelTable* apTable);

namespace
{
    struct TransmitterData
    {
        ~TransmitterData();

        void* pUnknown00; // meaning unknown
        SceneChannelTable channels;
    };

    // src: PC_PDB_2019 0x140cc3800
    TransmitterData::~TransmitterData()
    {
        SceneChannelTable& table = channels;
        SceneChannelEntry* pEntry = table.pTable;
        if (pEntry)
        {
            for (unsigned int uiRemaining = table.uiSize; uiRemaining--; ++pEntry)
            {
                if (pEntry->pNext)
                {
                    StaticObjectCache_Release(&DAT_145a6ce70, pEntry->value);
                    pEntry->pNext = 0;
                }
            }
            void* pMemory = table.pTable;
            MemoryManager::GetSingleton().Deallocate(pMemory, false);
            table.uiSize = 0;
            table.pTable = 0;
        }
        else
            table.uiSize = 0;
        table.uiFree = table.uiLastFree = 0;
        BSTScatterTableBase_dtor_2(&table);
    }
}
}   // namespace f4m_140cc3800

// @f4 0x140cc39f0
// `anonymous namespace'::ReceiverData::RecalcTunedFreq   radiomanager.cpp:1576
namespace f4m_140cc3a00 {
struct Object_140cc3a00;

struct Context_140cc3a00
{
    Object_140cc3a00* self;
    float* first;
    float* second;
};

extern float DAT_142c48d68;
extern char DAT_1437895d8;

void BSTScatterTableBase_ForEachImpl_5(void* target, Context_140cc3a00* context);
void ReceiverData_SetTunedFreq(Object_140cc3a00* self, float value);

float ReceiverData_RecalcTunedFreq(Object_140cc3a00* self)
{
    float second = 0.0f;
    float first = DAT_142c48d68;
    Context_140cc3a00 context;
    context.self = self;
    context.first = &first;
    context.second = &second;
    BSTScatterTableBase_ForEachImpl_5(&DAT_1437895d8, &context);
    ReceiverData_SetTunedFreq(self, second);
    return second;
}
}   // namespace f4m_140cc3a00

// @f4 0x140cc3b10
// `anonymous namespace'::ReceiverData::StopStatic   radiomanager.cpp:1208
namespace f4m_140cc3b20 {
uint8_t BSSoundHandle_IsValid(char*);
void BSSoundHandle_Release(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ReceiverData_StopStatic(char* arg0)
{
    uint8_t result1 = BSSoundHandle_IsValid((arg0 + 0x30));
    if (result1 != 0) {
        BSSoundHandle_Release((arg0 + 0x30), 0);
    }
}
}   // namespace f4m_140cc3b20

// @f4 0x140cc43f0
// `anonymous namespace'::ReceiverData::ClearRangeMap   radiomanager.cpp:1605
namespace f4m_140cc4400 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_140cc4400 {
	void* key;                  // 00
	void* value;                // 08
	HashEntry_140cc4400* next;  // 10
};

// The table: bucket array at 0x28.
struct HashTable_140cc4400 {
	uint8_t unk00[0xc];
	uint32_t count;     // 0c
	uint32_t limit;     // 10
	uint32_t unk14;     // 14
	void* end;          // 18
	uint64_t unk20;
	HashEntry_140cc4400* buckets; // 28
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_145a6d680;

void StaticObjectCache_Release_2(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table and frees its bucket array.
void ReceiverData_ClearRangeMap(HashTable_140cc4400* table)
{
	HashEntry_140cc4400* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				StaticObjectCache_Release_2(&DAT_145a6d680, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		entry = table->buckets;
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
		table->count = 0;
		table->limit = 0;
		table->buckets = 0;
		table->unk14 = 0;
	} else {
		table->count = 0;
		table->limit = 0;
		table->unk14 = 0;
	}
}
}   // namespace f4m_140cc4400

// @f4 0x140cc47f0
// `anonymous namespace'::GetTransmitterData   radiomanager.cpp:377
namespace f4m_140cc4800 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" bool TESObjectREFR_GetTransmitterData(void* self, void* arg);

struct RefCounted_140cc4800 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool GetTransmitterData_f(void* self, void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(self, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        bool r = TESObjectREFR_GetTransmitterData(ptr, arg);
        RefCounted_140cc4800* rc = reinterpret_cast<RefCounted_140cc4800*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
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
}   // namespace f4m_140cc4800

// @f4 0x140cc4870
// `anonymous namespace'::SetSoundPositionFromReceiver   radiomanager.cpp:394
namespace f4m_140cc4880 {
// Resolves the source object and writes it to the out pointer.
// src: traced callee
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* arg, void** out);

// Assigns the resolved value to the owner.  src: traced callee
extern "C" void BSSoundHandle_SetObjectToFollow(void* self, void* value);

// Assigns the embedded value at obj+0xd0 to the owner.  src: traced callee
extern "C" void BSSoundHandle_SetPosition(void* self, void* value);

// The reference-counted interface that the payload begins with.  src: reasoned name
struct RefCounted {
    void** vtable;        // 0x00
    volatile long count;  // 0x08
};

// The payload reached through the looked-up object.  src: reasoned name
struct Payload;

// The virtual table of the payload: the slot at 0x460 returns the value.
// src: reasoned name
struct PayloadVtable {
    uint8_t pad00[0x460];
    void* (*getValue)(Payload* self);  // 0x460
};

// The payload reached through the looked-up object.  src: reasoned name
struct Payload {
    PayloadVtable* vtable;  // 0x000
    uint8_t pad08[0x18];    // 0x008
    RefCounted refcount;    // 0x020
    uint8_t pad30[0xa0];    // 0x030
    uint8_t embedded;       // 0x0d0
};

// The resolver's object.  src: reasoned name
struct ResolverObject {
    PayloadVtable* vtable;  // 0x00
};

// Looks up the object, hands its value to the owner and releases the lookup
// reference.  src: reasoned name
void SetSoundPositionFromReceiver_f(void* self, void* arg)
{
    void* resolved = NULL;
    BSPointerHandleManagerInterface_GetSmartPointer(arg, &resolved);
    Payload* object = (Payload*)resolved;
    if (object == NULL)
        return;

    void* value = object->vtable->getValue(object);
    if (value != NULL)
        BSSoundHandle_SetObjectToFollow(self, value);
    else
        BSSoundHandle_SetPosition(self, &object->embedded);

    RefCounted* ref = &object->refcount;
    long old = _InterlockedExchangeAdd(&ref->count, -1);
    if (((old - 1) & 0x3ff) == 0)
        ((void (*)(RefCounted*))ref->vtable[1])(ref);
}
}   // namespace f4m_140cc4880

// @f4 0x140cc4900
// `anonymous namespace'::GetActiveReceivers   radiomanager.cpp:411
namespace f4m_140cc4910 {
void BSTScatterTableBase_ForEachImpl_6(char*, void*);
extern char DAT_143789608[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GetActiveReceivers_f(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    BSTScatterTableBase_ForEachImpl_6(DAT_143789608, &out1);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
    bool value3 = value2 > 0;
    return value3;
}
}   // namespace f4m_140cc4910

// @f4 0x140cc4960
// <lambda_4eb2a0172d438455e3a28b0bdb1ff9e5>::operator()   radiomanager.cpp:413
namespace f4m_140cc4970 {
// The predicate that decides whether a candidate object joins the collection.  src: reasoned name
extern "C" bool ReceiverData_ActivelyReceives(void* object, void* parameter);

// A scrap-array allocator together with the block it lends to a BSTArray: the scrap heap, the block, its
// capacity and the element count held in the trailing BSTArrayBase.  src: reasoned name
class BSScrapArrayAllocator {
public:
    void* heap;            // 0x00
    void* data;            // 0x08
    uint32_t capacity;     // 0x10
    uint32_t pad14;        // 0x14
    BSTArrayBase base;     // 0x18
};

// The context the collector runs against: the predicate's parameter and the collection to fill.  src: reasoned name
struct CollectorContext {
    void* parameter;                     // 0x00
    BSScrapArrayAllocator* collection;   // 0x08
};

// Adds the object to the collection when the predicate selects it, and keeps the visitor running either way.
// src: reasoned name
int CollectMatchingPointer(void* context, void* unused, void* object)
{
    CollectorContext* collector = (CollectorContext*)context;
    if (ReceiverData_ActivelyReceives(object, collector->parameter))
    {
        BSScrapArrayAllocator* collection = collector->collection;
        uint32_t capacity = collection->capacity;
        uint32_t index = collection->base.AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(collection), capacity, 8);
        if (index != (uint32_t)-1)
        {
            size_t offset = (size_t)index * 8;
            void** slot = (void**)((char*)collection->data + offset);
            if (slot)
                *slot = object;
        }
    }
    return 1;
}
}   // namespace f4m_140cc4970

// @f4 0x140cc49f0
// `anonymous namespace'::GetFirstActiveReceiver   radiomanager.cpp:426
namespace f4m_140cc4a00 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiVal, unsigned int auiStart);
}

class TESObjectREFR;

template <uint32_t IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return uiHandle == other.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace {

struct ReceiverData;
struct TransmitterData;

struct TransmitterEntry {
    ObjectRefHandle key;
    uint32_t pad04;
    TransmitterData* value;
    TransmitterEntry* next;
};

struct TransmitterTable {
    uint64_t field00;
    uint32_t field08;
    uint32_t uiSize;
    uint64_t field10;
    TransmitterEntry* pSentinel;
    uint64_t field20;
    TransmitterEntry* pEntries;

    bool GetAt(const ObjectRefHandle& arKey, TransmitterData*& arOut) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.uiHandle, 0);

        TransmitterEntry* pFound = nullptr;
        if (pEntries) {
            TransmitterEntry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->next) {
                do {
                    if (pEntry->key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->next;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = (pFound != nullptr);
        if (bFound)
            arOut = pFound->value;
        return bFound;
    }
};

struct ActiveReceiverFunctor {
    ActiveReceiverFunctor(TransmitterData*& arTransData, ReceiverData*& arRetval)
        : pTransData(&arTransData), pRetval(&arRetval) {}

    TransmitterData** pTransData;
    ReceiverData** pRetval;
};

struct ReceiverTable {
    void BSTScatterTableBase_ForEachImpl_7(const ActiveReceiverFunctor& arFunctor);
    uint64_t field00;
};

}

extern "C" TransmitterTable DAT_1437895d0;
extern "C" ReceiverTable DAT_143789608;

namespace {

// src: PC_PDB_2019 0x140cc4a00
ReceiverData* GetFirstActiveReceiver(ObjectRefHandle ahTransRef)
{
    ReceiverData* pretval = nullptr;
    TransmitterData* ptransData = nullptr;
    if (DAT_1437895d0.GetAt(ahTransRef, ptransData)) {
        DAT_143789608.BSTScatterTableBase_ForEachImpl_7(ActiveReceiverFunctor(ptransData, pretval));
    }
    return pretval;
}

}
}   // namespace f4m_140cc4a00

// @f4 0x140cc4ae0
// <lambda_5d8f05d7fd559f0e5b3037f1fa17016b>::operator()   radiomanager.cpp:432
namespace f4m_140cc4af0 {
uint64_t ReceiverData_ActivelyReceives(uint64_t, uint64_t);

bool lambda_5d8f05d7_op_call(uint64_t *argument1,uint64_t argument2,uint64_t argument3)

{
  char value1;
  
  value1 = (char)(ReceiverData_ActivelyReceives((uint64_t)(argument3),(uint64_t)(*(uint64_t *)*argument1)));
  if (value1 != '\0') {
    *(uint64_t *)argument1[1] = argument3;
  }
  return *(int64_t *)argument1[1] == 0;
}
}   // namespace f4m_140cc4af0

// @f4 0x140cc4b30
// `anonymous namespace'::StopHandlesForReceiver   radiomanager.cpp:469
namespace f4m_140cc4b40 {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class BSSoundHandle
{
public:
    unsigned char BSSoundHandle_IsValid() const;   // GetSoundType (its decorated name is not in the symbol map)
    bool Release(bool abImmediate);

    unsigned int uiSoundID;   // 0x00
    bool bAssumeSuccess;      // 0x04
    unsigned char ucState;    // 0x05
};

namespace
{
struct ReceiverData
{
    unsigned char ucData[0x30];  // 0x00
    BSSoundHandle kStaticSound;  // 0x30
};

struct RadioEntry;

// The radio handle table's key carries no data of its own.
struct RadioKey
{
};

// Radio handle table: scatter-table entries hold the key, the value and the chain link (null when the slot is free).
struct HandleTable
{
    struct Entry
    {
        unsigned __int64 uiKey;  // 0x00
        RadioEntry* pValue;      // 0x08
        Entry* pNext;            // 0x10
    };

    unsigned int uiUnk00;      // 0x00
    unsigned int uiUnk04;      // 0x04
    unsigned int uiUnk08;      // 0x08
    unsigned int uiCapacity;   // 0x0C
    unsigned int uiFree;       // 0x10
    unsigned int uiLastFree;   // 0x14
    Entry* pSentinel;          // 0x18
    unsigned __int64 uiUnk20;  // 0x20
    Entry* pEntries;           // 0x28
};

// The lambda in StopHandlesForReceiver: stops one handle that belongs to the receiver (compiled out of line).
struct StopReceiverHandle
{
    BSContainer::ForEachResult lambda_cfe156ac_op_call(const RadioKey& arKey, RadioEntry* apEntry) const;   // the lambda's operator()

    ReceiverData* pRcvrData;
};
}

extern HandleTable DAT_1437895d0;

namespace
{
// src: PC_PDB_2019 0x140cc4b40
// Q14: the skip over free slots at the start computes its condition into a bool, which keeps the game's unrotated loop.
void StopHandlesForReceiver(ReceiverData& arRcvrData, bool abStaticToo)
{
    HandleTable::Entry* pEntries = DAT_1437895d0.pEntries;
    unsigned int uiCapacity = DAT_1437895d0.uiCapacity;
    StopReceiverHandle kFunctor = { &arRcvrData };

    HandleTable::Entry* pIter = 0;
    HandleTable::Entry* pLast = 0;
    if (pEntries)
    {
        pIter = pEntries;
        pLast = pEntries + uiCapacity;
        while (true)
        {
            bool bSkip = pIter < pLast && !pIter->pNext;
            if (!bSkip)
                break;
            ++pIter;
        }
    }

    HandleTable::Entry* pEnd = 0;
    if (pEntries)
        pEnd = pEntries + uiCapacity;

    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    while (pIter != pEnd && eResult == BSContainer::FER_CONTINUE)
    {
        RadioKey kKey;
        eResult = kFunctor.lambda_cfe156ac_op_call(kKey, pIter->pValue);
        do
            ++pIter;
        while (pIter < pLast && !pIter->pNext);
    }

    if (abStaticToo && arRcvrData.kStaticSound.BSSoundHandle_IsValid())
        arRcvrData.kStaticSound.Release(false);
}
}

// Keeps the unit's copy alive for the check.
void (*const DAT_StopHandlesForReceiver)(ReceiverData&, bool) = StopHandlesForReceiver;
}   // namespace f4m_140cc4b40

// @f4 0x140cc4e30
// <lambda_d6be22a3b775f4dd5537def9b5f44290>::operator()   radiomanager.cpp:473
namespace f4m_140cc4e40 {
struct SoundData_140cc4e40
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint64_t unk30;      
    uint32_t channelID;  
};

struct Closure_140cc4e40
{
    SoundData_140cc4e40* data;  
};

struct SoundChannel_140cc4e40
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    void* source;    
};

struct ChannelObject_140cc4e40
{
    uint64_t unk00;                 
    SoundChannel_140cc4e40 channel; 
};

struct SoundHandle_140cc4e40
{
    uint32_t soundID;  
    uint8_t status;
    uint8_t status_hi;   
    uint16_t unk06;    
};

void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(SoundChannel_140cc4e40* channel, void* source, uint32_t crc, uint32_t* channelID, SoundHandle_140cc4e40** handles);
bool BSSoundHandle_IsValid(SoundHandle_140cc4e40* handle);
bool BSSoundHandle_Release(SoundHandle_140cc4e40* handle, bool flag);

// src: PC_PDB_2019 0x140cc4e40
int lambda_d6be22a3_op_call(Closure_140cc4e40* closure, void*, ChannelObject_140cc4e40* channelObject)
{
    SoundData_140cc4e40* data = closure->data;
    SoundHandle_140cc4e40 handles[2];
    handles[0].soundID = 0xffffffff;
    handles[0].status = 0x0; handles[0].status_hi = 0x0;
    handles[1].soundID = 0xffffffff;
    handles[1].status = 0x0; handles[1].status_hi = 0x0;

    uint32_t crc;
    SoundChannel_140cc4e40* channel = &channelObject->channel;
    BSCRC32_GenerateCRC(crc, data->channelID, 0);

    SoundHandle_140cc4e40* handleList = &handles[0];
    if (BSTScatterTableKernel_ConditionalRemoveAt(channel, channel->source, crc, &data->channelID, &handleList))
    {
        if (BSSoundHandle_IsValid(&handles[1]))
            BSSoundHandle_Release(&handles[1], false);
        if (BSSoundHandle_IsValid(&handles[0]))
            BSSoundHandle_Release(&handles[0], false);
    }
    return 1;
}
}   // namespace f4m_140cc4e40

// @f4 0x140cc4ef0
// `anonymous namespace'::SyncToTransmitter   radiomanager.cpp:500
namespace f4m_140cc4f00 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x0000
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


struct ReceiverSlot {
    uint8_t unk00[0x3d];
    bool synced;
};

namespace A0xa30a2e76 {
struct ReceiverData {
    BSTHashMap<uint32_t, ReceiverSlot*, BSTDefaultScatterTable> map;
};

struct TransmitterData {
    BSTHashMap<uint32_t, ReceiverSlot*, BSTDefaultScatterTable> map;
    uint32_t key;
};
}

extern "C" void BSTScatterTableBase_ForEachImpl_8(void* table, void* functor);

namespace {

// src: PC_PDB_2019 0x140cc4f00
bool SyncToTransmitter(A0xa30a2e76::ReceiverData& arNewRcvrData, A0xa30a2e76::TransmitterData& arTransData)
{
    bool bsynced = false;
    struct Functor {
        A0xa30a2e76::ReceiverData& rcvr;
        bool& synced;
        Functor(A0xa30a2e76::ReceiverData& r, bool& s) : rcvr(r), synced(s) {}
    } functor(arNewRcvrData, bsynced);
    BSTScatterTableBase_ForEachImpl_8(&arTransData.map.table, &functor);

    ReceiverSlot* slot;
    if (arNewRcvrData.map.GetAt(arTransData.key, slot))
        slot->synced = true;
    return bsynced;
}

}
}   // namespace f4m_140cc4f00

// @f4 0x140cc4fc0
// <lambda_27f8f9c3a710b77235e956f8807c3c38>::operator()   radiomanager.cpp:503
namespace f4m_140cc4fd0 {
// Two values carried by the visitor.
struct VisitorPair {
    void* first;
    void* second;
};

struct VisitedEntry {
    void* key;
    char children[8];
};

// The pair plus the entry being visited, handed to the child walk.
struct VisitorFrame {
    VisitorPair pair;
    VisitedEntry** entry;
};

void BSTScatterTableBase_ForEachImpl_9(void* children, VisitorFrame* frame);

// src: reasoned name (forwards the visitor's pair and the current entry to the walk over the entry's children; always continues)
int VisitEntryChildren(const VisitorPair* pair, void* unused, VisitedEntry* entry)
{
    VisitorFrame frame;
    frame.pair.first = pair->first;
    frame.pair.second = pair->second;
    frame.entry = &entry;
    BSTScatterTableBase_ForEachImpl_9(entry->children, &frame);
    return 1;
}
}   // namespace f4m_140cc4fd0

// @f4 0x140cc5420
// <lambda_5e42481aaf88642867894fd08c20d673>::operator()   radiomanager.cpp:516
namespace f4m_140cc5430 {
// addr: 0x140cc5430
// src: PC_PDB_2019 0x140cc5430
// src: public symbols

class BSISoundOutputModel;
class BSISoundCategory;

class BGSSoundOutput_140cc5430
{
public:
    void* vtbl;
    void* field08;
    void* field10;
    void* field18;
    char  outputModel[8];                 // +0x20
};

class BGSSoundCategory_140cc5430
{
public:
    void* vtbl;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    char  category[8];                    // +0x30
};

struct BSPointerHandle_140cc5430
{
    unsigned int value;
};

struct RadioTarget_140cc5430
{
    char pad[0x30];
    int  tunedId;                         // +0x30
};

struct RadioTargetRef_140cc5430
{
    RadioTarget_140cc5430* target;
};

struct RadioReceiver_140cc5430
{
    char pad[0x38];
    BSPointerHandle_140cc5430 object;     // +0x38
    BGSSoundOutput_140cc5430* output;     // +0x40
};

struct RadioCategoryRef_140cc5430
{
    BGSSoundCategory_140cc5430* category;
};

struct SetupSoundClosure_140cc5430
{
    RadioTargetRef_140cc5430*   targetRef;
    int*                        tunedId;
    bool*                       pipboyVoice;
    RadioReceiver_140cc5430*    receiver;
    RadioCategoryRef_140cc5430* categoryRef;
};

struct SoundBase_140cc5430
{
    unsigned int id;
    unsigned char flag;
    unsigned char flag2;
};

struct ManagerBase_140cc5430
{
};

class BSSoundHandle : public SoundBase_140cc5430
{
public:
    void SetOutputModel(const BSISoundOutputModel* apOutputModel);
    void SetSoundCategory(const BSISoundCategory* apCategory, unsigned short ausUnk);
    bool IsPlaying() const;
    bool IsPaused() const;
    bool Play();
};

class BSAudioManager : public ManagerBase_140cc5430
{
public:
    void GetSyncedPlaybackSoundHandle(BSSoundHandle& arhSource, BSSoundHandle& arhDestination, unsigned int auiFlags);
};

BSAudioManager* BSAudioManager_QInstance();
void  SetSoundPositionFromReceiver_f(BSSoundHandle& arhDestination, const BSPointerHandle_140cc5430& ahObject);
BGSSoundOutput_140cc5430* BGSAudio_QPipboyVoiceOutputModel();

void lambda_5e42481a_op_call(SetupSoundClosure_140cc5430* apClosure, BSSoundHandle& arhSource,
                   BSSoundHandle& arhDestination, bool aIsVoice)
{
    unsigned int uiFlags = 0x8000;
    if (aIsVoice)
        uiFlags = 0;
    uiFlags |= 0x90;

    BSAudioManager_QInstance()->GetSyncedPlaybackSoundHandle(arhDestination, arhSource, uiFlags);

    apClosure->targetRef->target->tunedId = *apClosure->tunedId;

    if (!*apClosure->pipboyVoice)
    {
        BSPointerHandle_140cc5430 hObject = apClosure->receiver->object;
        SetSoundPositionFromReceiver_f(arhDestination, hObject);
    }

    BGSSoundOutput_140cc5430* pOutput;
    if (*apClosure->pipboyVoice && aIsVoice)
        pOutput = BGSAudio_QPipboyVoiceOutputModel();
    else
        pOutput = apClosure->receiver->output;

    arhDestination.SetOutputModel(pOutput ? reinterpret_cast<const BSISoundOutputModel*>(pOutput->outputModel) : nullptr);

    BGSSoundCategory_140cc5430* pCategory = apClosure->categoryRef->category;
    arhDestination.SetSoundCategory(pCategory ? reinterpret_cast<const BSISoundCategory*>(pCategory->category) : nullptr, 0);

    if (arhSource.IsPlaying() || arhSource.IsPaused())
        arhDestination.Play();
}
}   // namespace f4m_140cc5430

// @f4 0x140cc5530
// `anonymous namespace'::TrySyncPlayback   radiomanager.cpp:558
namespace f4m_140cc5540 {
void BSTScatterTableBase_ForEachImpl_10(char*, void*);
extern char DAT_1437895d8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t TrySyncPlayback_f(char* arg0)
{
    struct Local20 {
        char* f0;
        void* f8;
    };
    Local20 out1;
    uint8_t out2;
    out1.f0 = arg0;
    out2 = 0x0;
    out1.f8 = &out2;
    BSTScatterTableBase_ForEachImpl_10(DAT_1437895d8, &out1);
    uint8_t value2 = out2;
    return value2;
}
}   // namespace f4m_140cc5540

// @f4 0x140cc5590
// <lambda_8f3db67f0cd3f93abe45f0f90d2ab7e6>::operator()   radiomanager.cpp:562
namespace f4m_140cc55a0 {
extern bool ReceiverData_ActivelyReceives(void* receiver, void* apTransData);
extern bool SyncToTransmitter_f(void* receiver, void* apTransData);

struct RadioSyncCapture {
    void* receiver;
    bool* flag;
};

// src: PC_PDB_2019 0x140cc55a0
int lambda_8f3db67f_op_call(RadioSyncCapture* self, void* __formal, void* apTransData) {
    if (ReceiverData_ActivelyReceives(self->receiver, apTransData)) {
        *self->flag = SyncToTransmitter_f(self->receiver, apTransData) || *self->flag;
    }
    return 1;
}
}   // namespace f4m_140cc55a0

// @f4 0x140cc55f0
// `anonymous namespace'::InitPipboyReceiver   radiomanager.cpp:575
namespace f4m_140cc5600 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    int m38;
    uint8_t pad3c[0x4];
    void* m40;
};

struct Object2
{
    uint8_t pad0[0x38];
    int m38;
    uint8_t pad3c[0x4];
    uint64_t m40;
    int m48;
    uint8_t pad4c[0x4];
    uint64_t m50;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
};

extern Object* DAT_145a6be30;
extern unsigned char DAT_143789608[];
extern unsigned char DAT_145a6d678[];
extern unsigned char DAT_145a716b0[];
extern void* DAT_143789628;
extern void* pPlayer;
void TESObjectREFR_GetHandle(void*, void*);
void* BGSAudio_QPipboyMusicOutputModel(int);
unsigned char BSTScatterTableKernel_SetAt(void*, void*, int, void*, void*, void*);
void* StaticObjectCache_Acquire(void*);
void BSTScatterTableBase_Rehash(void*);
void BSCRC32_GenerateCRC(void*, int, int);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void InitPipboyReceiver_f()
{
    int hplayerRef;
    char tmp3;
    int tmp2;
    BSReadWriteLock_LockForWrite(DAT_145a6d678);
    DAT_145a6be30 = (Object*)StaticObjectCache_Acquire(DAT_145a716b0);
    TESObjectREFR_GetHandle(pPlayer, &hplayerRef);
    Object* receiver = DAT_145a6be30;
    int handleValue = hplayerRef;
    receiver->m38 = handleValue;
    void* result = BGSAudio_QPipboyMusicOutputModel(handleValue);
    DAT_145a6be30->m40 = result;
    BSCRC32_GenerateCRC(&tmp2, hplayerRef, 0);
    int value = tmp2;
    Object** receiverPtr = &DAT_145a6be30;
    if ((BSTScatterTableKernel_SetAt(DAT_143789608, DAT_143789628, tmp2, &hplayerRef, receiverPtr, &tmp3)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash(DAT_143789608);
        } while ((BSTScatterTableKernel_SetAt(DAT_143789608, DAT_143789628, value, &hplayerRef, receiverPtr, &tmp3)) == 0);
    }
    BSReadWriteLock_UnlockWrite(DAT_145a6d678);
}
}   // namespace f4m_140cc5600

// @f4 0x140cc56f0
// `anonymous namespace'::RadioPathSearch   radiomanager.cpp:590
namespace f4m_140cc5700 {
class TESObjectREFR;

class BSPathingLockData;

extern void* DAT_1458cd038;

void Pathing_MakePathingLocation(void* pathing, BSPathingLocation* location, const TESObjectREFR* refr);
float Pathing_ComputeTeleportDoorPathLength(void* pathing, const BSPathingLocation* start, const BSPathingLocation* end, float maxRange, BSPathingLockData* lockData, int disposition);
void BSPathingLocation_dtor(BSPathingLocation* location);

namespace
{

// src: PC_PDB_2019 0x140cc5700
float RadioPathSearch(TESObjectREFR& arTransmitter, TESObjectREFR& arReceiver, float aMaxRange)
{
    BSPathingLocation start;
    BSPathingLocation end;
    Pathing_MakePathingLocation(DAT_1458cd038, &start, &arTransmitter);
    Pathing_MakePathingLocation(DAT_1458cd038, &end, &arReceiver);
    float result = Pathing_ComputeTeleportDoorPathLength(DAT_1458cd038, &start, &end, aMaxRange, nullptr, 3);
    BSPathingLocation_dtor(&end);
    BSPathingLocation_dtor(&start);
    return result;
}

}
}   // namespace f4m_140cc5700

// @f4 0x140cc5d50
// <lambda_a048067fece284b45142c3b22067cf4f>::<helper_func_cdecl>   radiomanager.cpp:677
namespace f4m_140cc5d60 {
void lambda_a048067f_op_call(uint32_t, uint32_t*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void lambda_a048067f(char* arg0, void* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg0);
    out1 = value1;
    lambda_a048067f_op_call(0, &out1, arg1);
}
}   // namespace f4m_140cc5d60

// @f4 0x140cc5e10
// `anonymous namespace'::PlayDetectionMessage   radiomanager.cpp:984
namespace f4m_140cc5e20 {
extern "C" uint8_t DAT_1437894e8;
extern "C" const char* DAT_14372f158;
extern SettingT<GameSettingCollection> sRadioStationDiscovered;
extern SettingT<GameSettingCollection> sRadioSignalLost;

const char* TESObjectREFR_GetDisplayFullName(void* p);
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
void SendHUDMessage_ShowRadioMessage(const char* s);

void PlayDetectionMessage_f(bool discovered, void* obj) {
    if (DAT_1437894e8) {
        return;
    }
    Setting* s = discovered ? (Setting*)&sRadioStationDiscovered : (Setting*)&sRadioSignalLost;
    const char* name = obj ? TESObjectREFR_GetDisplayFullName(obj) : 0;
    if (!name || !*name) {
        name = DAT_14372f158;
    }
    char buf[1024];
    FormatTextBuffer(buf, 1024, s->uValue.str, name);
    SendHUDMessage_ShowRadioMessage(buf);
}
}   // namespace f4m_140cc5e20

// @f4 0x140cc5e90
// `anonymous namespace'::IsAnyOtherDetected   radiomanager.cpp:1002
namespace f4m_140cc5ea0 {
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};


template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.handle, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace A0xa30a2e76 {
struct TransmitterData {
    uint8_t unk00[0x3e];
    bool bDetected;
};
}

struct DetectedVisitor {
    bool& botherDetected;
    const ObjectRefHandle& aQueryRepeater;
    A0xa30a2e76::TransmitterData*& potherTransData;
};

struct ConstShim {
    DetectedVisitor& functor;
};

namespace A0xa30a2e76 {
struct RepeaterData {
    uint64_t unk00;
    struct Set {
        void BSTScatterTableBase_ForEachImpl_11(ConstShim& functor) const; // ForEachImpl<SetForEachConstShimFunctor<lambda>>
    } repeaters;
};
}

typedef BSTHashMap<ObjectRefHandle, A0xa30a2e76::TransmitterData*, BSTDefaultScatterTable> TransmitterMap;
typedef BSTHashMap<ObjectRefHandle, A0xa30a2e76::RepeaterData*, BSTDefaultScatterTable> RepeaterMap;

extern TransmitterMap DAT_1437895d0;
extern RepeaterMap DAT_143789660;

namespace {

// src: PC_PDB_2019 0x140cc5ea0
bool IsAnyOtherDetected(ObjectRefHandle aQueryRepeater, ObjectRefHandle aRepeaterSource)
{
    A0xa30a2e76::TransmitterData* potherTransData = 0;
    if (DAT_1437895d0.GetAt(aRepeaterSource, potherTransData) && potherTransData->bDetected)
        return true;

    bool botherDetected = false;
    A0xa30a2e76::RepeaterData* prepeaters;
    if (DAT_143789660.GetAt(aRepeaterSource, prepeaters)) {
        DetectedVisitor visitor = { botherDetected, aQueryRepeater, potherTransData };
        ConstShim shim = { visitor };
        prepeaters->repeaters.BSTScatterTableBase_ForEachImpl_11(shim);
    }
    return botherDetected;
}

}
}   // namespace f4m_140cc5ea0

// @f4 0x140cc6020
// <lambda_16aee748a71320af63dad97b00ef6203>::operator()   radiomanager.cpp:1009
namespace f4m_140cc6030 {
struct HandleTable;

struct HandleEntry
{
    char pad00[0x3E];
    bool active;  // 3E
};

extern HandleTable DAT_1437895d8;

bool BSTScatterTableBase_GetAtImpl_2(HandleTable* table, const uint32_t& handle, HandleEntry*& entry);

struct FindOtherActiveVisitor
{
    bool* found;                 // 00
    const uint32_t* skipHandle;  // 08
    HandleEntry** entry;         // 10
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

BSContainer::ForEachResult lambda_16aee748_op_call(FindOtherActiveVisitor* visitor, const uint32_t& handle)
{
    *visitor->found = handle != *visitor->skipHandle && BSTScatterTableBase_GetAtImpl_2(&DAT_1437895d8, handle, *visitor->entry) &&
                      (*visitor->entry)->active;
    return *visitor->found ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140cc6030

// @f4 0x140cc63b0
// <lambda_90003d2aa8f316c2ceeb6dbe21bcf4b9>::operator()   radiomanager.cpp:1156
namespace f4m_140cc63c0 {
uint8_t BSSoundHandle_IsValid(char*);
void BSSoundHandle_Release(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_90003d2a_op_call(char* arg0, char* arg1, char* arg2)
{
    uint8_t result1 = BSSoundHandle_IsValid((arg2 + 0x8));
    if (result1 != 0) {
        BSSoundHandle_Release((arg2 + 0x8), 0);
    }
    uint8_t result4 = BSSoundHandle_IsValid(arg2);
    if (result4 != 0) {
        BSSoundHandle_Release(arg2, 0);
    }
    return 1;
}
}   // namespace f4m_140cc63c0

// @f4 0x140cc6410
// <lambda_90003d2aa8f316c2ceeb6dbe21bcf4b9>::<helper_func_cdecl>   radiomanager.cpp:1159
namespace f4m_140cc6420 {
struct Handle_140cc6420
{
    void* object;
};

bool BSSoundHandle_IsValid(Handle_140cc6420* handle);
void BSSoundHandle_Release(Handle_140cc6420* handle, void* arg);

struct HandlePair_140cc6420
{
    Handle_140cc6420 first;
    Handle_140cc6420 second;
};

struct Owner_140cc6420
{
    int lambda_90003d2a(const HandlePair_140cc6420* source);
};

int Owner_140cc6420::lambda_90003d2a(const HandlePair_140cc6420* source)
{
    __declspec(align(16)) HandlePair_140cc6420 pair = *source;
    if (BSSoundHandle_IsValid(&pair.second))
        BSSoundHandle_Release(&pair.second, 0);
    if (BSSoundHandle_IsValid(&pair.first))
        BSSoundHandle_Release(&pair.first, 0);
    return 1;
}
}   // namespace f4m_140cc6420

// @f4 0x140cc6470
// <lambda_11de3acc60db9b6aedb8c26738cadb57>::operator()   radiomanager.cpp:1167
namespace f4m_140cc6480 {
extern unsigned char DAT_145a6ce70[];
void StaticObjectCache_Release(void*, void*, void*);

int lambda_11de3acc_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    StaticObjectCache_Release(DAT_145a6ce70, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_140cc6480

// @f4 0x140cc64a0
// <lambda_11de3acc60db9b6aedb8c26738cadb57>::<helper_func_cdecl>   radiomanager.cpp:1170
namespace f4m_140cc64b0 {
extern unsigned char DAT_145a6ce70[];
void StaticObjectCache_Release(void*);

int lambda_11de3acc()
{
    StaticObjectCache_Release(DAT_145a6ce70);
    return 1;
}
}   // namespace f4m_140cc64b0

// @f4 0x140cc6c70
// <lambda_689284be504bbd642c9dafbdc451cec8>::<lambda_689284be504bbd642c9dafbdc451cec8>   radiomanager.cpp:1507
namespace f4m_140cc6c80 {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* lambda_689284be_ctor(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace f4m_140cc6c80

// @f4 0x140cc6c90
// <lambda_689284be504bbd642c9dafbdc451cec8>::operator()   radiomanager.cpp:1497
namespace f4m_140cc6ca0 {
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

inline unsigned int HashKey(unsigned int key) { return key; }
inline unsigned int HashKey(const BSPointerHandle<TESObjectREFR>& key) { return key.handle; }

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, HashKey(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    static void* operator new(size_t, void* memory) { return memory; }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};


typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace A0xa30a2e76 {
struct TransmitterData {
    uint8_t unk00[0x28];
    float fMinRange;
    float fMaxRange;
    uint8_t unk30[0x0e];
    bool bDetected;
};

struct RepeaterRange {
    uint8_t unk00[0x34];
    float fMinRange;
    float fMaxRange;
    bool bDetected;
};
}

typedef BSTHashMap<ObjectRefHandle, A0xa30a2e76::TransmitterData*, BSTDefaultScatterTable> TransmitterMap;

template <class T>
inline const T& Min(const T& a, const T& b) { return a < b ? a : b; }
template <class T>
inline const T& Max(const T& a, const T& b) { return a > b ? a : b; }

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace {

// the repeater visitor of RadioManager (a lambda capturing by reference)
struct RepeaterVisitor {
    const TransmitterMap& rtransmitters;
    A0xa30a2e76::RepeaterRange*& prange;
    BSScrapArray<A0xa30a2e76::TransmitterData*>& rsources;

    BSContainer::ForEachResult lambda_689284be_op_call(const ObjectRefHandle& aRepeaterRef) const;
};

// src: PC_PDB_2019 0x140cc6ca0
BSContainer::ForEachResult RepeaterVisitor::lambda_689284be_op_call(const ObjectRefHandle& aRepeaterRef) const
{
    A0xa30a2e76::TransmitterData* pdata;
    if (rtransmitters.GetAt(aRepeaterRef, pdata)) {
        prange->fMinRange = !(prange->fMinRange >= pdata->fMinRange) ? prange->fMinRange : pdata->fMinRange;
        prange->fMaxRange = prange->fMaxRange > pdata->fMaxRange ? prange->fMaxRange : pdata->fMaxRange;
        prange->bDetected = prange->bDetected || pdata->bDetected;
        rsources.Add(pdata);
    }
    return BSContainer::kContinue;
}

}
}   // namespace f4m_140cc6ca0

// @f4 0x140cc6fa0
// <lambda_4ff32c8f30a621a2e247c31a19dd0bf2>::operator()   radiomanager.cpp:1607
namespace f4m_140cc6fb0 {
extern unsigned char DAT_145a6d680[];
void StaticObjectCache_Release_2(void*, void*, void*);

int lambda_4ff32c8f_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    StaticObjectCache_Release_2(DAT_145a6d680, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_140cc6fb0

// @f4 0x140cc6fd0
// <lambda_4ff32c8f30a621a2e247c31a19dd0bf2>::<helper_func_cdecl>   radiomanager.cpp:1610
namespace f4m_140cc6fe0 {
extern unsigned char DAT_145a6d680[];
void StaticObjectCache_Release_2(void*);

int lambda_4ff32c8f()
{
    StaticObjectCache_Release_2(DAT_145a6d680);
    return 1;
}
}   // namespace f4m_140cc6fe0

// @f4 0x140cc78f0
// <lambda_5013f851c22de15e530eb79ef5f146e4>::operator()   radiomanager.cpp:1713
namespace f4m_140cc7900 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" void RegisterRadioTransmitterImpl(void* self, uint32_t a, void* b, uint32_t c);

struct RefCounted_140cc7900 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_5013f851_op_call(void* self, void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(arg, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* r8 = *reinterpret_cast<void**>(self);
        RegisterRadioTransmitterImpl(ptr, 0, r8, 0);
        RefCounted_140cc7900* rc = reinterpret_cast<RefCounted_140cc7900*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140cc7900

// @f4 0x140cc7a70
// <lambda_11b8970e0ab5f4dae8c401eabbfe8380>::operator()   radiomanager.cpp:1786
namespace f4m_140cc7a80 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" void RadioManager_UnregisterRadioTransmitter(void* self, uint32_t flags);

struct RefCounted_140cc7a80 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_11b8970e_op_call(void* self, void* a)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(a, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        RadioManager_UnregisterRadioTransmitter(ptr, 0);
        RefCounted_140cc7a80* rc = reinterpret_cast<RefCounted_140cc7a80*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140cc7a80

// @f4 0x140cc7ad0
// <lambda_11b8970e0ab5f4dae8c401eabbfe8380>::<helper_func_cdecl>   radiomanager.cpp:1793
namespace f4m_140cc7ae0 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* a, void* b);
extern "C" void RadioManager_UnregisterRadioTransmitter(void* self, int flag);

struct RefCounted_140cc7ae0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_11b8970e(void* self)
{
    uint32_t value = *static_cast<uint32_t*>(self);
    void* result = nullptr;
    uint32_t key = value;
    BSPointerHandleManagerInterface_GetSmartPointer(&key, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        RadioManager_UnregisterRadioTransmitter(ptr, 0);
        RefCounted_140cc7ae0* rc = reinterpret_cast<RefCounted_140cc7ae0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140cc7ae0

// @f4 0x140cc7ba0
// <lambda_a6ccea1294a4d12139009b66cc34a017>::operator()   radiomanager.cpp:1906
namespace f4m_140cc7bb0 {
extern unsigned char DAT_145a6be60[];
void StaticObjectCache_Release_3(void*, void*, void*);

int lambda_a6ccea12_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    StaticObjectCache_Release_3(DAT_145a6be60, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_140cc7bb0

// @f4 0x140cc7bd0
// <lambda_a6ccea1294a4d12139009b66cc34a017>::<helper_func_cdecl>   radiomanager.cpp:1909
namespace f4m_140cc7be0 {
extern unsigned char DAT_145a6be60[];
void StaticObjectCache_Release_3(void*);

int lambda_a6ccea12()
{
    StaticObjectCache_Release_3(DAT_145a6be60);
    return 1;
}
}   // namespace f4m_140cc7be0

// @f4 0x140cc7c00
// <lambda_7cda01f454a83ee5e9b12313e3b4ba42>::operator()   radiomanager.cpp:1912
namespace f4m_140cc7c10 {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void BSSoundHandle_Release(void* self, uint32_t value);
extern "C" void StaticObjectCache_Release_4(void* self, void* obj);
extern "C" void* DAT_145a716b0;

extern "C" int lambda_7cda01f4_op_call(void* unused, void* unused2, void* obj)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(obj);
    if (BSSoundHandle_IsValid(p + 0x30)) {
        BSSoundHandle_Release(p + 0x30, 0);
    }
    StaticObjectCache_Release_4(&DAT_145a716b0, obj);
    return 1;
}
}   // namespace f4m_140cc7c10

// @f4 0x140cc7c50
// <lambda_7cda01f454a83ee5e9b12313e3b4ba42>::<helper_func_cdecl>   radiomanager.cpp:1916
namespace f4m_140cc7c60 {
uint8_t BSSoundHandle_IsValid(char*);
void BSSoundHandle_Release(char*, uint32_t);
void StaticObjectCache_Release_4(char*, char*);
extern char DAT_145a716b0[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_7cda01f4(char* arg0, char* arg1)
{
    uint8_t result1 = BSSoundHandle_IsValid((arg1 + 0x30));
    if (result1 != 0) {
        BSSoundHandle_Release((arg1 + 0x30), 0);
    }
    StaticObjectCache_Release_4(DAT_145a716b0, arg1);
    return 1;
}
}   // namespace f4m_140cc7c60

// @f4 0x140cc7cb0
// <lambda_6e35c7d134826279184d4b2753857ae1>::operator()   radiomanager.cpp:1922
namespace f4m_140cc7cc0 {
extern unsigned char DAT_145a72ec0[];
void StaticObjectCache_Release_5(void*, void*, void*);

int lambda_6e35c7d1_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    StaticObjectCache_Release_5(DAT_145a72ec0, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_140cc7cc0

// @f4 0x140cc7ce0
// <lambda_6e35c7d134826279184d4b2753857ae1>::<helper_func_cdecl>   radiomanager.cpp:1925
namespace f4m_140cc7cf0 {
extern unsigned char DAT_145a72ec0[];
void StaticObjectCache_Release_5(void*);

int lambda_6e35c7d1()
{
    StaticObjectCache_Release_5(DAT_145a72ec0);
    return 1;
}
}   // namespace f4m_140cc7cf0

// @f4 0x140cc7d20
// <lambda_fccf3dca079d214e3726af985054d5cc>::operator()   radiomanager.cpp:1936
namespace f4m_140cc7d30 {
// The growing byte buffer a save writes into: the block, its capacity and the
// number of bytes already used.  src: reasoned name
typedef struct
{
    uint8_t pad00[8];   // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
    uint32_t size;      // 0x14
} Writer;

// Makes room for the given total byte count in the buffer.
// src: reasoned name
extern "C" void BGSSaveGameBuffer_ExpandBuffer(Writer* writer, uint32_t size);

// The stream that owns the buffer.  src: reasoned name
typedef struct
{
    Writer* writer;     // 0x00
} Stream;

// The handle the writer is reached through.  src: reasoned name
typedef struct
{
    Stream* stream;     // 0x00
} Context;

// Appends one float to the buffer and reports success.
// src: reasoned name
int32_t WriteFloat(Context* self, float value)
{
    Writer* w = self->stream->writer;
    uint32_t newSize = w->size + 4;
    if (newSize > w->capacity)
        BGSSaveGameBuffer_ExpandBuffer(w, newSize);
    *(float*)((char*)w->data + w->size) = value;
    w->size = newSize;
    return 1;
}
}   // namespace f4m_140cc7d30

// @f4 0x140cc7d90
// <lambda_593b10fd2f2f59c909dfa824be9e8427>::operator()   radiomanager.cpp:2163
namespace f4m_140cc7da0 {
extern "C" void BSCRC32_GenerateCRC(void* self, uint32_t a, uint32_t b);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* d);
extern "C" void StaticObjectCache_Release(void* a, void* b);
extern "C" void* DAT_145a6ce70;

extern "C" uint32_t lambda_593b10fd_op_call(void** self, uint32_t a, uint8_t* r8)
{
    void* rbx = *self;
    void* local50 = nullptr;
    uint8_t* rdi = r8 + 8;
    uint32_t edx = *reinterpret_cast<uint32_t*>(rbx);
    uint32_t local40;
    BSCRC32_GenerateCRC(&local40, edx, 0);
    uint32_t r8d = local40;
    void* rdx = *reinterpret_cast<void**>(rdi + 0x20);
    void* rax = &local50;
    void* r9 = rbx;
    void* rcx = rdi;
    void* local58 = rax;
    void* local20 = &local58;
    bool al = BSTScatterTableKernel_ConditionalRemoveAt_2(rcx, rdx, reinterpret_cast<void*>(static_cast<uintptr_t>(r8d)), r9, local20);
    if (al) {
        void* rdx2 = local50;
        StaticObjectCache_Release(&DAT_145a6ce70, rdx2);
    }
    return 1;
}
}   // namespace f4m_140cc7da0

// @f4 0x140cc81d0
// <lambda_298336ac02bbcee4c6be3e113868cced>::<helper_func_cdecl>   radiomanager.cpp:2365
namespace f4m_140cc81e0 {
void lambda_298336ac_op_call(uint32_t, uint32_t*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void lambda_298336ac(char* arg0, void* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg0);
    out1 = value1;
    lambda_298336ac_op_call(0, &out1, arg1);
}
}   // namespace f4m_140cc81e0

// @f4 0x140cc8260
// <lambda_0eebc84f352b72872c79d82fd690bcef>::operator()   radiomanager.cpp:2252
namespace f4m_140cc8270 {
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

inline unsigned int HashKey(unsigned int key) { return key; }
inline unsigned int HashKey(const BSPointerHandle<TESObjectREFR>& key) { return key.handle; }

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, HashKey(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || !entry->IsEmpty(); }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }

    E* entry;
    E* last;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

    typedef BSTScatterTableIterator<typename Kernel::Entry> iterator;

    iterator begin() const { return iterator(this->entries, this->size); }
    iterator end() const { return iterator(this->entries ? this->entries + this->size : 0); }

    template <class F>
    __forceinline void ForEach(F& functor) const
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != itEnd && result == BSContainer::kContinue) {
            result = functor(it->first, it->second);
            ++it;
        }
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    template <class F>
    __forceinline void ForEach(F& functor) const { table.ForEach(functor); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

struct RADIO_DATA {
    float fFrequency;
    float fUnk04;
    uint32_t unk08;
    bool unk0C;
};

namespace A0xa30a2e76 {
struct ReceiverSlot {
    uint8_t unk00[0x3d];
    bool synced;
};

struct RangeInfo {
    uint8_t unk00[0x38];
    float fStrength;
    bool bDetected;
};

struct ReceiverData {
    RangeInfo* ReceiverData_UpdateRangeInfo(ObjectRefHandle ahTransRef, const RADIO_DATA& arRadioData, ObjectRefHandle ahSource, ReceiverSlot* apSlot); // UpdateRangeInfo

    BSTHashMap<ObjectRefHandle, ReceiverSlot*, BSTDefaultScatterTable> map;
};

struct TransmitterData {
    BSTHashMap<uint32_t, ReceiverSlot*, BSTDefaultScatterTable> map;
    uint32_t key;
    ObjectRefHandle hSource;
};
}

namespace {
bool SyncToTransmitter(A0xa30a2e76::ReceiverData& arNewRcvrData, A0xa30a2e76::TransmitterData& arTransData);

// the slot visitor of RadioManager (a lambda capturing by reference)
struct SlotVisitor {
    A0xa30a2e76::ReceiverData*& rpreceiver;

    BSContainer::ForEachResult lambda_626279af_op_call(uint32_t auiKey, A0xa30a2e76::ReceiverSlot* apSlot) const;
    BSContainer::ForEachResult operator()(uint32_t auiKey, A0xa30a2e76::ReceiverSlot* apSlot) const { return lambda_626279af_op_call(auiKey, apSlot); }
};

// the transmitter visitor of RadioManager (a lambda capturing by reference)
struct TransmitterVisitor {
    A0xa30a2e76::ReceiverData*& rpreceiver;
    float& rfMinStrength;

    BSContainer::ForEachResult lambda_0eebc84f_op_call(ObjectRefHandle ahTransRef, A0xa30a2e76::TransmitterData* apTransData, const RADIO_DATA& arRadioData) const;
};

// src: PC_PDB_2019 0x140cc8270
BSContainer::ForEachResult TransmitterVisitor::lambda_0eebc84f_op_call(ObjectRefHandle ahTransRef, A0xa30a2e76::TransmitterData* apTransData, const RADIO_DATA& arRadioData) const
{
    A0xa30a2e76::ReceiverSlot* pslot = 0;
    bool bsynced = rpreceiver->map.GetAt(ahTransRef, pslot) && pslot && pslot->synced;
    A0xa30a2e76::ReceiverData*& self = rpreceiver;
    A0xa30a2e76::RangeInfo* prange = self->ReceiverData_UpdateRangeInfo(ObjectRefHandle(ahTransRef), arRadioData, apTransData->hSource, pslot);
    if (bsynced != prange->bDetected) {
        if (!bsynced) {
            SyncToTransmitter(*rpreceiver, *apTransData);
        } else {
            SlotVisitor visitor = { rpreceiver };
            apTransData->map.ForEach(visitor);
            pslot->synced = false;
        }
    }
    float fstrength = 1.0f - prange->fStrength;
    rfMinStrength = !(rfMinStrength >= fstrength) ? rfMinStrength : fstrength;
    return BSContainer::kContinue;
}

}
}   // namespace f4m_140cc8270

// @f4 0x140cc8430
// <lambda_140beac6092bbb2e565d6ffc2b8ddb4a>::operator()   radiomanager.cpp:2322
namespace f4m_140cc8440 {
// src: PC_PDB_2019 0x140cc8440 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_145a6ce70[];
void BSTScatterTableBase_ConditionalRemoveImpl(uint8_t*, uint8_t*);
void StaticObjectCache_Release(uint8_t*, uint8_t*);

uint32_t lambda_140beac6_op_call(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3)
{
    uint8_t* a2_in = (uint8_t*)a2;
    uint64_t l28[4];
    uint8_t h8;
    uint64_t t0;
    a2 = (uint64_t)a2_in;
    *(uint64_t*)((uint8_t*)l28) = *(uint64_t*)(a0);
    *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
    h8 = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)(uint8_t*)&a2;
    BSTScatterTableBase_ConditionalRemoveImpl((a2_in + 0x8), ((uint8_t*)l28));
    t0 = a2;
    if (*(uint32_t*)((uint8_t*)t0 + 0xc) - *(uint32_t*)((uint8_t*)t0 + 0x10) == 0) {
        *(uint8_t*)((uint8_t*)(uint8_t*)a3) = (uint8_t)0x1;
        StaticObjectCache_Release(DAT_145a6ce70, (uint8_t*)t0);
    }
    return 1;
}
}   // namespace f4m_140cc8440

// @f4 0x140cc84b0
// <lambda_626279afbe0693a8faae3ea1f6c09df8>::operator()   radiomanager.cpp:2272
namespace f4m_140cc84c0 {
// A script handle: an id and two small tag bytes.  src: reasoned name
struct Handle
{
    int32_t m_iId;      // +0x00
    uint8_t m_ucKind;   // +0x04
    uint8_t m_ucFlags;  // +0x05
};

// The two handles a lookup can fill.  src: reasoned name
struct HandlePair
{
    Handle m_auHandles[2];
};

// The header of the table the lookup reads.  src: reasoned name
struct LookupMap
{
    uint32_t m_uiPad00;
    uint32_t m_uiCount;   // +0x04
    uint64_t m_uiPad08;
    void*    m_pEnd;      // +0x10
    uint64_t m_uiPad18;
    void*    m_pBuckets;  // +0x20
};

// The lookup context, whose map starts at +0x08.  src: reasoned name
struct LookupSource
{
    uint8_t   m_auGap00[0x08];
    LookupMap m_map;         // +0x08
};

// An object that carries the lookup key at +0x38.  src: reasoned name
struct KeyedObject
{
    uint8_t  m_auGap00[0x38];
    uint32_t m_uiKey;        // +0x38
};

extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt(LookupMap* pMap, void* pBuckets, uint32_t uiHash,
                              const uint32_t* pKey, HandlePair** ppHandles);
extern "C" uint16_t BGSAudio_QRadioStaticAttackTimeMS();
extern "C" bool BSSoundHandle_IsValid(Handle* pHandle);
extern "C" bool BSSoundHandle_FadeOutAndRelease(Handle* pHandle, uint16_t usKind);
extern "C" bool BSSoundHandle_Release(Handle* pHandle, uint8_t ucFlags);
extern "C" void BSCRC32_GenerateCRC(uint32_t* pOut, uint32_t uiKey, uint32_t uiSeed);

// Resolves the object's key and releases whatever handles the lookup returned.
// src: reasoned name
int lambda_626279af_op_call(void** ppOuter, uint32_t uiUnused, LookupSource* pSource)
{
    void* pInner = *(void**)ppOuter;

    HandlePair handles = { { { -1, 0, 0 }, { -1, 0, 0 } } };

    KeyedObject* pObject = *(KeyedObject**)pInner;
    uint32_t uiKey = pObject->m_uiKey;

    LookupMap* pMap = &pSource->m_map;
    uint32_t uiHash;
    BSCRC32_GenerateCRC(&uiHash, uiKey, 0);

    const uint32_t* pKey = &pObject->m_uiKey;
    HandlePair* pHandles = &handles;
    if (!BSTScatterTableKernel_ConditionalRemoveAt(pMap, pMap->m_pBuckets, uiHash, pKey, &pHandles))
        return 1;

    uint16_t usKind = BGSAudio_QRadioStaticAttackTimeMS();

    if (BSSoundHandle_IsValid(&handles.m_auHandles[1]))
    {
        if (usKind != 0)
            BSSoundHandle_FadeOutAndRelease(&handles.m_auHandles[1], usKind);
        else
            BSSoundHandle_Release(&handles.m_auHandles[1], 0);
    }

    if (BSSoundHandle_IsValid(&handles.m_auHandles[0]))
    {
        if (usKind != 0)
            BSSoundHandle_FadeOutAndRelease(&handles.m_auHandles[0], usKind);
        else
            BSSoundHandle_Release(&handles.m_auHandles[0], 0);
    }

    return 1;
}
}   // namespace f4m_140cc84c0

// @f4 0x140cc8860
// <lambda_cc24b6d2c44afbb6f4cb6815f433c21c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cc8870 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_cc24b6d2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cc8870

// @f4 0x140cc88e0
// <lambda_5b38cf025d9d3ac5e5b1f14421474fc3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cc88f0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5b38cf02_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cc88f0

// @f4 0x140cc8960
// <lambda_7b7881b3539dbc879b6f0650018ffc40>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cc8970 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7b7881b3_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cc8970

// @f4 0x140cc89f0
// <lambda_6c1e2d61d772d96f4e27833700d68282>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cc8a00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_6c1e2d61_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cc8a00

// @f4 0x140cc8a10
// <lambda_6c1e2d61d772d96f4e27833700d68282>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cc8a20 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_6c1e2d61(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cc8a20

// @f4 0x140cc8a60
// <lambda_9b75bac580ed3b7d2debbaf0e88e498c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cc8a70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9b75bac5_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140cc8a70

// @f4 0x140cc8ab0
// <lambda_9b75bac580ed3b7d2debbaf0e88e498c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cc8ac0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9b75bac5(ManagedObject* const& object)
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
}   // namespace f4m_140cc8ac0

// @f4 0x140cc8b30
// <lambda_c50c0f65f270128ab4e091f783bf088b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cc8b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c50c0f65_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cc8b40

// @f4 0x140cc8b80
// <lambda_c50c0f65f270128ab4e091f783bf088b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cc8b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c50c0f65(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cc8b90

// @f4 0x140cc8d30
// BSCRC32::CRC<float>   bscrc32.h:107
namespace f4m_140cc8d40 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC(const uint32_t* id, int flags)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_140cc8d40

// @f4 0x140cc8d50
// BSCRC32::CRC<float>   bscrc32.h:88
namespace f4m_140cc8d60 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_2(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_140cc8d60

// @f4 0x140cc8e50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:606
namespace f4m_140cc8e60 {
struct ScatterTableEntry140cc8e60
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140cc8e60* next;
};

struct ScatterTable140cc8e60
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140cc8e60* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140cc8e60(ScatterTable140cc8e60* table, ScatterTableEntry140cc8e60* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140cc8e60* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140cc8e60* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140cc8e60* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140cc8e60

// @f4 0x140cc8f20
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:606
namespace f4m_140cc8f30 {
struct ScatterTableEntry140cc8f30
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140cc8f30* next;
};

struct ScatterTable140cc8f30
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140cc8f30* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140cc8f30(ScatterTable140cc8f30* table, ScatterTableEntry140cc8f30* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140cc8f30* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140cc8f30* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140cc8f30* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140cc8f30

// @f4 0x140cc8ff0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:606
namespace f4m_140cc9000 {
// One slot of the table's entry array; free slots have a null next.
struct Entry_140cc9000 {
    uint32_t key;
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t unk14;
    Entry_140cc9000* next;
};

// The four-word value stored in a slot.
struct Value_140cc9000 {
    uint32_t word0;
    uint32_t word1;
    uint32_t word2;
    uint32_t word3;
};

// A hash table over an array of entries.
struct Table_140cc9000 {
    uint32_t unk00;
    uint32_t slotCount;
    uint32_t count;
    uint32_t unk0c;
    Entry_140cc9000* end;
};

// Removes the entry for the key from the slot array and reports its value.
bool BSTScatterTableKernel_ConditionalRemoveAt(Table_140cc9000* table, Entry_140cc9000* slots, uint32_t hash, const uint32_t* key, Value_140cc9000** value)
{
    bool found = false;
    if (slots)
    {
        uint64_t index = (table->slotCount - 1) & hash;
        Entry_140cc9000* entry = &slots[index];
        if (entry->next)
        {
            uint32_t wanted = *key;
            Entry_140cc9000* prev = 0;
            do
            {
                if (entry->key == wanted)
                {
                    found = true;
                    Value_140cc9000* target = *value;
                    target->word0 = entry->value0;
                    target->word1 = entry->value1;
                    target->word2 = entry->value2;
                    target->word3 = entry->value3;
                    Entry_140cc9000* moved = entry->next;
                    if (moved == table->end)
                    {
                        if (prev)
                            prev->next = table->end;
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry_140cc9000), moved, sizeof(Entry_140cc9000));
                        moved->next = 0;
                    }
                    ++table->count;
                }
                else
                {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!found && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_140cc9000

// @f4 0x140cc91a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:606
namespace f4m_140cc91b0 {
struct HashBucketEntry {
    uint32_t key;
    uint32_t unk04;
    uint64_t unk08;
    HashBucketEntry* next;
};
struct HashBucketTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t itemCount;
    uint32_t unk0c;
    HashBucketEntry* end;
};
bool BSTScatterTableKernel_ConditionalRemoveAt_3(HashBucketTable* table, HashBucketEntry* buckets,
                   uint32_t hash, const uint32_t* key)
{

    bool removed = false;
    if (buckets) {
        HashBucketEntry* entry = &buckets[hash & (table->bucketCount - 1)];
        if (entry->next) {
            uint32_t wanted = *key;
            HashBucketEntry* prev = nullptr;
            do {
                if (entry->key == wanted) goto found;
                prev = entry;
                entry = entry->next;
            } while (entry != table->end);
            goto notfound;
found:
            removed = true;

            if (entry->next == table->end) {
                if (prev) prev->next = table->end;
                entry->next = nullptr;
            } else {
                HashBucketEntry* next = entry->next;
                entry->next = nullptr;
                memcpy_s(entry, sizeof(HashBucketEntry), next, sizeof(HashBucketEntry));
                next->next = nullptr;
            }
            ++table->itemCount;
            goto done;
notfound:
done: ;

        }
    }
    return removed;

}
}   // namespace f4m_140cc91b0

// @f4 0x140cc96a0
// BSTSetBase<BSTSetTraits<float,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::CopyTo<BSTSetTraits<float,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >   bstset.h:107
namespace f4m_140cc96b0 {
// 0x140742ec0: releases an array of small entries on "other" and then hands the
// repacked holder to a helper that works on the block at holder + 8.

struct Entry {
    void* first;
    void* second;
};

struct Holder {
    uint8_t pad00[0x08];
    uint32_t field08;
    uint32_t count;
    uint32_t field10;
    uint32_t field14;
    uint8_t pad18[0x10];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(void* left, void* right);
void BSTScatterTableBase_ForEachImpl_12(void* target, void* context);

void BSTSetBase_CopyTo(Holder* holder, Holder* other)
{
    if (holder == other)
        return;

    Entry* entry = other->entries;
    if (entry != 0) {
        uint32_t remaining = other->count;
        while (remaining != 0) {
            --remaining;
            if (entry->second != 0) {
                BSTScatterTableKernel_NoOpFunctor(entry, entry);
                entry->second = 0;
            }
            ++entry;
        }
    } else {
        other->count = 0;
    }

    uint32_t total = other->count;
    other->field10 = total;
    other->field14 = total;

    Holder* source = other;
    Holder** slot = &source;
    BSTScatterTableBase_ForEachImpl_12(&holder->field08, &slot);
}
}   // namespace f4m_140cc96b0

// @f4 0x140cc9740
// Find<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>   bstarrayalg.h:197
namespace f4m_140cc9750 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cc9750

// @f4 0x140cc9790
// Find<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,BSTArrayHeapAllocator,BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *>   bstarrayalg.h:220
namespace f4m_140cc97a0 {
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
}   // namespace f4m_140cc97a0

// @f4 0x140cc97e0
// Find<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>,BSTArrayHeapAlloc   bstarrayalg.h:197
namespace f4m_140cc97f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cc97f0

// @f4 0x140cc9830
// Find<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,BSTArrayHeapAllocator,BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>   bstarrayalg.h:220
namespace f4m_140cc9840 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cc9840

// @f4 0x140cc9880
// Find<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,BSTEventSink<RadioManager::PipboyTransmitterDetection   bstarrayalg.h:197
namespace f4m_140cc9890 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cc9890

// @f4 0x140cc98d0
// Find<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,BSTArrayHeapAllocator,BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *>   bstarrayalg.h:220
namespace f4m_140cc98e0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cc98e0

// @f4 0x140cc9920
// BSTSetBase<BSTSetTraits<float,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<BSTSetBase<BSTSetTraits<float,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::   bstset.h:102
namespace f4m_140cc9930 {
void BSTScatterTableBase_ForEachImpl_12(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_12((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140cc9930

// @f4 0x140cc9940
// BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_11b8970e0ab5f4dae8c401eabbfe8380>   bstset.h:102
namespace f4m_140cc9950 {
void BSTScatterTableBase_ForEachImpl_13(void* self, void** value);

void BSTSetBase_ForEach_2(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_13((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140cc9950

// @f4 0x140ccabf0
// BSTScatterTableBase<BSTScatterTableTraits<float,float,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,float,BSTSetKeyValuePolicy> >   bstscattertable.h:1505
namespace f4m_140ccac00 {
struct Entry {
    uint32_t key;
    uint32_t field_4;
    void* value;
};

struct Table {
    uint32_t field_0;
    uint32_t bucket_count;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

static bool IsEmpty(const Entry* entry, const Entry* scan_end) { return entry < scan_end && entry->value == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void BSCRC32_GenerateCRC(int* result, uint32_t key, int flag);
bool BSTScatterTableKernel_SetAt_2(Sub* sub, uint64_t field, int index, Entry* entry, Entry* entry_copy, uint8_t* out);
void BSTScatterTableBase_Rehash_2(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void BSTScatterTableBase_ForEachImpl_12(Table* table, Holder* const& holder) {
    Entry* entry = nullptr;
    Entry* scan_end = nullptr;
    if (table->entries != nullptr) {
        entry = table->entries;
        scan_end = table->entries + table->bucket_count;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    Entry* end = nullptr;
    if (table->entries != nullptr) {
        end = table->entries + table->bucket_count;
    }
    while (entry != end) {
        Sub* sub = &holder->node->sub;
        int slot;
        BSCRC32_GenerateCRC(&slot, entry->key, 0);
        int index = slot;
        uint8_t out;
        while (!BSTScatterTableKernel_SetAt_2(sub, sub->field_20, index, entry, entry, &out)) {
            BSTScatterTableBase_Rehash_2(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->value == nullptr);
    }
}
}   // namespace f4m_140ccac00

// @f4 0x140ccad00
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTable   bstscattertable.h:1505
namespace f4m_140ccad10 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: RTTI
class TESObjectREFR;

// A handle to a game object: an index and a use count in 32 bits.  src: modding community (CommonLibF4); layout src:
// reasoned
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of one type.  src: modding community (CommonLibF4)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    bool operator==(const BSPointerHandle& other) const { return untyped.handle == other.untyped.handle; }

    Handle untyped;
};


// A hash table: a set of reference handles.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ReferenceSet {
public:
    struct Entry {
        BSPointerHandle<TESObjectREFR> key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<2  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_13(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_11b8970e0ab5f4dae8c401eabbfe8380_: the work done on each reference (its type has no name in C++).
struct Work11b8970e {
    // _lambda_11b8970e0ab5f4dae8c401eabbfe8380_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_11b8970e_op_call(BSPointerHandle<TESObjectREFR> handle) const;

    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> handle) const { return lambda_11b8970e_op_call(handle); }
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ReferenceSet::BSTScatterTableBase_ForEachImpl_13<SetForEachConstShimFunctor<Work11b8970e>>(SetForEachConstShimFunctor<Work11b8970e>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140ccad10

// @f4 0x140ccadb0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTable   bstscattertable.h:1505
namespace f4m_140ccaeb0 {
// addr: 0x140ccaeb0
// src: reasoned from PC_PDB_2019 0x140ccaeb0 (BSTScatterTableBase ForEachImpl, RadioManager)
// Visits the used slots of a set of reference handles and applies a
// const shim functor that stops once a transmitter detects the player.


struct Handle_140ccaeb0
{
    unsigned int uiBits;
    bool operator==(const Handle_140ccaeb0& aRhs) const { return uiBits == aRhs.uiBits; }
};

struct HandleEntry_140ccaeb0
{
    static bool IsSlotUnused(const HandleEntry_140ccaeb0* apEntry, const HandleEntry_140ccaeb0* apEnd) { return apEntry < apEnd && apEntry->pNext == nullptr; }
    Handle_140ccaeb0 hHandle;         // +0x00
    unsigned int uiPad04;             // +0x04
    HandleEntry_140ccaeb0* pNext;     // +0x08
};

struct TransmitterData_140ccaeb0
{
    unsigned char pad[0x3e];
    bool bPlayerDetected;             // +0x3E
};

struct TransmitterMap_140ccaeb0
{
    bool BSTScatterTableBase_GetAtImpl_2(const Handle_140ccaeb0& aKey, TransmitterData_140ccaeb0*& arData) const;
};

extern TransmitterMap_140ccaeb0 DAT_1437895d8;

struct Lambda_140ccaeb0
{
    bool& rDetected;
    const Handle_140ccaeb0& rQueryHandle;
    TransmitterData_140ccaeb0*& rpData;

    int operator()(const Handle_140ccaeb0& aHandle) const
    {
        Handle_140ccaeb0 hKey = aHandle;
        rDetected = !(hKey == rQueryHandle)
            && DAT_1437895d8.BSTScatterTableBase_GetAtImpl_2(hKey, rpData)
            && rpData->bPlayerDetected;
        return !rDetected;
    }
};

struct ShimFunctor_140ccaeb0
{
    Lambda_140ccaeb0* pLambda;

    int operator()(const HandleEntry_140ccaeb0& aEntry) const
    {
        return (*pLambda)(aEntry.hHandle);
    }
};

struct HandleTable_140ccaeb0
{
    unsigned int uiPad00;             // +0x00
    unsigned int uiSize;              // +0x04
    unsigned int uiFree;              // +0x08
    unsigned int uiGood;              // +0x0C
    void* pEOL;                       // +0x10
    void* pAllocPad;                  // +0x18
    const HandleEntry_140ccaeb0* pTable; // +0x20

    void BSTScatterTableBase_ForEachImpl_11(ShimFunctor_140ccaeb0& aFunctor) const;
};

void HandleTable_140ccaeb0::BSTScatterTableBase_ForEachImpl_11(ShimFunctor_140ccaeb0& aFunctor) const
{
    const HandleEntry_140ccaeb0* pEntry = nullptr;
    const HandleEntry_140ccaeb0* pEnd = nullptr;
    if (pTable)
    {
        pEntry = pTable;
        pEnd = pTable + uiSize;
        while (HandleEntry_140ccaeb0::IsSlotUnused(pEntry, pEnd))
            ++pEntry;
    }
    const HandleEntry_140ccaeb0* pLast = pTable ? pTable + uiSize : nullptr;
    int eResult = 1;
    while (pEntry != pLast && eResult == 1)
    {
        eResult = aFunctor(*pEntry);
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
    }
}
}   // namespace f4m_140ccaeb0

// @f4 0x140ccaf90
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTable   bstscattertable.h:1505
namespace f4m_140ccafa0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: RTTI
class TESObjectREFR;

// A handle to a game object: an index and a use count in 32 bits.  src: modding community (CommonLibF4); layout src:
// reasoned
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of one type.  src: modding community (CommonLibF4)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    bool operator==(const BSPointerHandle& other) const { return untyped.handle == other.untyped.handle; }

    Handle untyped;
};


// A hash table: a set of reference handles.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ReferenceSet {
public:
    struct Entry {
        BSPointerHandle<TESObjectREFR> key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<2  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_14(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_689284be504bbd642c9dafbdc451cec8_: the work done on each reference (its type has no name in C++).
struct Work689284be {
    // _lambda_689284be504bbd642c9dafbdc451cec8_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_689284be_op_call(BSPointerHandle<TESObjectREFR> handle) const;

    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> handle) const { return lambda_689284be_op_call(handle); }
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ReferenceSet::BSTScatterTableBase_ForEachImpl_14<SetForEachConstShimFunctor<Work689284be>>(SetForEachConstShimFunctor<Work689284be>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140ccafa0

// @f4 0x140ccb040
// BSTScatterTableBase<BSTScatterTableTraits<float,float,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,float,BSTSetKeyValuePolicy> >   bstscattertable.h:1505
namespace f4m_140ccb050 {
struct BGSSaveGameBuffer
{
    char reserved0[8];
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiBufferPosition;
};

struct ScatterEntry
{
    float Item;
    float Value;
    ScatterEntry* pNext;
};

struct ScatterTable
{
    char reserved0[4];
    unsigned int uiSize;
    char reserved1[0x18];
    ScatterEntry* pTable;
};

struct SaveFunctor
{
    BGSSaveGameBuffer** ppSaveGameBuffer;
};

struct ForEachFunctor
{
    SaveFunctor* pFunctor;
};

extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int newSize);

static bool IsEmpty(const ScatterEntry* cur, const ScatterEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

void BSTScatterTableBase_ForEachImpl(ScatterTable* self, const ForEachFunctor* aFunctor)
{
    ScatterEntry* pTable = self->pTable;
    ScatterEntry* end = nullptr;
    ScatterEntry* entry = nullptr;
    ScatterEntry* last = nullptr;

    if (pTable != nullptr)
    {
        entry = pTable;
        last = pTable + self->uiSize;
        while (IsEmpty(entry, last))
            ++entry;
    }

    if (self->pTable != nullptr)
        end = pTable + self->uiSize;

    while (entry != end)
    {
        __m128 vItem = _mm_load_ss(&entry->Item);
        float item;
        _mm_store_ss(&item, vItem);
        BGSSaveGameBuffer* buffer = *aFunctor->pFunctor->ppSaveGameBuffer;
        unsigned int newPosition = buffer->uiBufferPosition + 4;
        if (newPosition > buffer->uiBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
        float finalItem = _mm_cvtss_f32(vItem);
        *reinterpret_cast<float*>(buffer->pBuffer + buffer->uiBufferPosition) = finalItem;
        buffer->uiBufferPosition = newPosition;

        do
            ++entry;
        while (entry < last && entry->pNext == nullptr);
    }
}
}   // namespace f4m_140ccb050

// @f4 0x140ccb120
// `anonymous namespace'::ForEachTransmitterOnFreq<<lambda_0eebc84f352b72872c79d82fd690bcef> >   radiomanager.cpp:448
namespace f4m_140ccb130 {
// The registry.  src: reasoned name
extern "C" void* DAT_1437895d8;

// The registry iteration.  src: traced callee
extern "C" void BSTScatterTableBase_ForEachImpl_15(void* a1, void* a2);

// The callback arguments.  src: reasoned name
struct CallbackArgs {
    void* m_pValue;    // +0x00
    void* m_pResult;   // +0x08
    void* m_pContext;  // +0x10
};

// Runs the registry once and returns the callback's result.  src: reasoned name
int ForEachTransmitterOnFreq_f(float value, void* context, void* unused)
{
    int result = 1;
    CallbackArgs args;
    args.m_pValue = &value;
    args.m_pResult = &result;
    args.m_pContext = context;

    BSTScatterTableBase_ForEachImpl_15(&DAT_1437895d8, &args);
    return result;
}
}   // namespace f4m_140ccb130

// @f4 0x140ccb1e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:342
namespace f4m_140ccb1f0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140ccb1f0

// @f4 0x140ccb250
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:342
namespace f4m_140ccb260 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140ccb260

// @f4 0x140ccb2c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:342
namespace f4m_140ccb2d0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_3(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140ccb2d0

// @f4 0x140ccb330
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:342
namespace f4m_140ccb340 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_4(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140ccb340

// @f4 0x140ccb3a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:342
namespace f4m_140ccb3b0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_5(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140ccb3b0

// @f4 0x140ccb480
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:342
namespace f4m_140ccb490 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_6(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140ccb490

// @f4 0x140ccb4e0
// IsInArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,BSTEventSink<RadioManager::PipboyFrequencyDetectionE   bstarrayalg.h:305
namespace f4m_140ccb4f0 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ccb4f0

// @f4 0x140ccb540
// IsInArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,BSTArrayHeapAllocator,BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *>   bstarrayalg.h:310
namespace f4m_140ccb550 {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray& array, BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ccb550

// @f4 0x140ccb5a0
// IsInArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>,BSTArrayHeap   bstarrayalg.h:305
namespace f4m_140ccb5b0 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTEventSink<RadioManager::PipboyRadioTuningEvent>*>: tells whether two items are the same.
struct BSTEventSinkRadioManager_PipboyRadioTuningEventEqualFunctor {
    bool operator()(const BSTEventSinkRadioManager_PipboyRadioTuningEvent* a, const BSTEventSinkRadioManager_PipboyRadioTuningEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray& array, BSTEventSinkRadioManager_PipboyRadioTuningEvent*& key, BSTEventSinkRadioManager_PipboyRadioTuningEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkRadioManager_PipboyRadioTuningEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ccb5b0

// @f4 0x140ccb600
// IsInArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,BSTArrayHeapAllocator,BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>   bstarrayalg.h:310
namespace f4m_140ccb610 {
// Private type for IsInArray_2 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_2(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140ccb610

// @f4 0x140ccb660
// IsInArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,BSTEventSink<RadioManager::PipboyTransmitterDete   bstarrayalg.h:305
namespace f4m_140ccb670 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*>: tells whether two items are the same.
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventEqualFunctor {
    bool operator()(const BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent* a, const BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray& array, BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*& key, BSTEventSinkRadioManager_PipboyTransmitterDetectionEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ccb670

// @f4 0x140ccb6c0
// IsInArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,BSTArrayHeapAllocator,BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *>   bstarrayalg.h:310
namespace f4m_140ccb6d0 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray& array, BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ccb6d0

// @f4 0x140ccb720
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:962
namespace f4m_140ccb730 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140ccb730

// @f4 0x140ccb7e0
// BSTScatterTableBase<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTableD   bstscattertable.h:962
namespace f4m_140ccb7f0 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable_3(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable_3(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_140ccb7f0

// @f4 0x140ccb8a0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPoli   bstscattertable.h:962
namespace f4m_140ccb8b0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_4(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140ccb8b0

// @f4 0x140ccb960
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:962
namespace f4m_140ccb970 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_5(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140ccb970

// @f4 0x140ccba20
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:962
namespace f4m_140ccba30 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_6(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140ccba30

// @f4 0x140ccbae0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:962
namespace f4m_140ccbaf0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_7(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140ccbaf0

// @f4 0x140ccbba0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:962
namespace f4m_140ccbbb0 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_140ccbbb0 {
	uint32_t key;               // 00
	uint32_t value[5];          // 04
	HashEntry_140ccbbb0* next;  // 18
};

// The table: bucket array at 0x20.
struct HashTable_140ccbbb0 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_140ccbbb0* buckets; // 20
};

typedef void (*ReleaseCallback_140ccbbb0)(uint32_t* key, uint32_t* value);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Hands every node to the callback, optionally frees the bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_8(HashTable_140ccbbb0* table, ReleaseCallback_140ccbbb0 release, bool freeBuckets)
{
	HashEntry_140ccbbb0* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t key = entry->key;
				release(&key, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_140ccbbb0

// @f4 0x140ccbc60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:962
namespace f4m_140ccbfe0 {
extern "C" {
extern uint8_t DAT_145a6be60[];
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void StaticObjectCache_Release_3(void* manager, void* owner);
void MemoryManager_UpdateInitState(void* queue, void* state);
void MemoryManager_Deallocate(void* queue, void* items, void* reserved);
}

struct ClearableElement {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct ClearableArray {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    ClearableElement* elements;
};

void BSTScatterTableBase_KillTable_9(ClearableArray* self, void* context, bool freeStorage)
{
    (void)context;
    ClearableElement* element = self->elements;
    if (element) {
        uint32_t remaining = self->count;
        while (remaining--) {
            if (element->unk10) {
                StaticObjectCache_Release_3(DAT_145a6be60, element->unk08);
                element->unk10 = nullptr;
            }
            ++element;
        }
        if (freeStorage) {
            void* storage = self->elements;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, 0);
            self->count = 0;
            self->elements = nullptr;
        }
    } else {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0C = self->count;
}
}   // namespace f4m_140ccbfe0

// @f4 0x140ccbd20
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPoli   bstscattertable.h:962
namespace f4m_140ccbd70 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_140ccbd70 {
	void* key;                  // 00
	void* value;                // 08
	HashEntry_140ccbd70* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable_140ccbd70 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_140ccbd70* buckets; // 20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_145a6d680;

void StaticObjectCache_Release_2(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_10(HashTable_140ccbd70* table, void* unused, bool freeBuckets)
{
	HashEntry_140ccbd70* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				StaticObjectCache_Release_2(&DAT_145a6d680, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_140ccbd70

// @f4 0x140ccbde0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:962
namespace f4m_140ccbe30 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_140ccbe30 {
	void* key;                  // 00
	void* value;                // 08
	HashEntry_140ccbe30* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable_140ccbe30 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_140ccbe30* buckets; // 20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_145a72ec0;

void StaticObjectCache_Release_5(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_11(HashTable_140ccbe30* table, void* unused, bool freeBuckets)
{
	HashEntry_140ccbe30* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				StaticObjectCache_Release_5(&DAT_145a72ec0, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_140ccbe30

// @f4 0x140ccbea0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:962
namespace f4m_140ccbef0 {
struct OwnedObject;

struct PoolObject_140ccbef0
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
};

struct PoolEntry_140ccbef0
{
    uint64_t unk00;              
    PoolObject_140ccbef0* object; 
    uint64_t unk10;              
};

struct PoolTable_140ccbef0
{
    uint32_t unk00;              
    uint32_t count;              
    uint32_t unk08;              
    uint32_t unk0c;              
    uint64_t unk10;              
    uint64_t unk18;              
    PoolEntry_140ccbef0* entries; 
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_145a716b0;

bool BSSoundHandle_IsValid(uint64_t* item);
void BSSoundHandle_Release(uint64_t* item, int arg);
void StaticObjectCache_Release_4(void* global, PoolObject_140ccbef0* object);
void MemoryManager_UpdateInitState(uint64_t* allocator, int* lockState);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

int BSTScatterTableBase_KillTable_12(PoolTable_140ccbef0* self, void* unused, bool freeAll)
{
    PoolEntry_140ccbef0* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                PoolObject_140ccbef0* object = entry->object;
                if (BSSoundHandle_IsValid(&object->unk30))
                    BSSoundHandle_Release(&object->unk30, 0);
                StaticObjectCache_Release_4(&DAT_145a716b0, object);
                entry->unk10 = 0;
            }
            ++entry;
        }
        if (freeAll)
        {
            PoolEntry_140ccbef0* released = self->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_140ccbef0

// @f4 0x140ccbf90
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:962
namespace f4m_140ccbc70 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern "C" unsigned char BSSoundHandle_IsValid(void*);
extern "C" void BSSoundHandle_Release(void*, unsigned char);
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);

int BSTScatterTableBase_KillTable(__int64 a0, __int64 a1, unsigned char a2)
{
    __m128 lframe;
    __int64 v1007;
    __int64 v1008;
    unsigned char v1009;
    __int64 v1010;
    unsigned int v1011;
    __int64 v1012;
    __m128 v1013;
    __int64 v1014;
    unsigned char v1019;
    __int64 v1028;
    unsigned int v1029;
    __int64 v1043;
    unsigned char v1048;
    __int64 v1057;
    unsigned int v1058;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1089;
    unsigned int v1090;
    __int64 v1091;
    unsigned int v1105;
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
    v1008 = (unsigned int)((unsigned int)0);
    v1009 = (unsigned int)((unsigned char)(a2));
    (&v1010)[0] = (__int64)((__int64)(a0));
    if (v1007 != (__int64)0) {
        v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 4));
        if (v1011 != (unsigned int)0) {
            v1012 = (__int64)(v1007 + (__int64)24);
            do {
                v1011 = (unsigned int)(v1011 - (unsigned int)1);
                if ((__int64)*(__int64*)((char*)(v1012)) != v1008) {
                    v1013 = _mm_loadu_ps((float*)((__int64)&*(float*)((char*)(v1012) - 20)));
                    v1014 = (__int64)((char*)&lframe + 8);
                    *(__m128*)(&lframe) = (__m128)(v1013);
                    v1019 = (unsigned char)BSSoundHandle_IsValid((void*)(v1014));
                    if (v1019 != (unsigned char)0) {
                        v1028 = (__int64)((char*)&lframe + 8);
                        v1029 = (unsigned int)((unsigned int)0);
                        BSSoundHandle_Release((void*)(v1028), (unsigned char)(v1029));
                    }
                    v1043 = (__int64)&lframe;
                    v1048 = (unsigned char)BSSoundHandle_IsValid((void*)(v1043));
                    if (v1048 != (unsigned char)0) {
                        v1057 = (__int64)&lframe;
                        v1058 = (unsigned int)((unsigned int)0);
                        BSSoundHandle_Release((void*)(v1057), (unsigned char)(v1058));
                    }
                    *(__int64*)((char*)(v1012)) = (__int64)(v1008);
                }
                v1012 = (__int64)(v1012 + (__int64)32);
            } while (v1011 != (unsigned int)0);
        }
        if ((unsigned char)(v1009) == (unsigned char)0) goto L140ccbd47;
        v1073 = (__int64)(*(__int64*)((char*)(v1010) + 32));
        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
            v1074 = (__int64)((__int64)DAT_1438cce00);
            v1075 = (__int64)((__int64)DAT_1438cc980);
            MemoryManager_UpdateInitState((void*)(v1075), (void*)(v1074));
        }
        v1089 = (__int64)((__int64)DAT_1438cc980);
        v1090 = (unsigned int)((unsigned int)0);
        v1091 = (__int64)(v1073);
        MemoryManager_Deallocate((void*)(v1089), (void*)(v1091), (int)(v1090));
        *(int*)((char*)(v1010) + 4) = (int)((unsigned int)(v1008));
        *(__int64*)((char*)(v1010) + 32) = (__int64)(v1008);
        goto L140ccbd47;
    }
    *(int*)((char*)((__int64)(a0)) + 4) = (int)((unsigned int)(v1008));
    L140ccbd47:;
    v1105 = (unsigned int)(*(int*)((char*)(v1010) + 4));
    *(int*)((char*)(v1010) + 8) = (int)(v1105);
    *(int*)((char*)(v1010) + 12) = (int)(v1105);
    return (int)((int)(v1105));
}
}   // namespace f4m_140ccbc70

// @f4 0x140ccc090
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:962
namespace f4m_140ccc0a0 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_140ccc0a0 {
	void* key;                  // 00
	void* value;                // 08
	HashEntry_140ccc0a0* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable_140ccc0a0 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_140ccc0a0* buckets; // 20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_145a6ce70;

void StaticObjectCache_Release(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_13(HashTable_140ccc0a0* table, void* unused, bool freeBuckets)
{
	HashEntry_140ccc0a0* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				StaticObjectCache_Release(&DAT_145a6ce70, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_140ccc0a0

// @f4 0x140ccc150
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:438
namespace f4m_140ccc160 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140ccc160

// @f4 0x140ccc560
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:438
namespace f4m_140ccc570 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry(const uint32_t& newKey, const uint64_t& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries);

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ccc570

// @f4 0x140ccc6d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:438
namespace f4m_140ccc6e0 {
struct TableSlot {
    uint32_t key;
    uint64_t value;
    TableSlot* next;

    TableSlot(const uint32_t& newKey, const uint64_t& newValue, TableSlot* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct TableFreeList;
extern TableSlot* TakeFreeTableSlot(TableFreeList* table, TableSlot* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct TableFreeList {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    TableSlot* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(TableSlot* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool TableFreeList::InsertEntry(TableSlot* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        TableSlot* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) TableSlot(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            TableSlot* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                TableSlot* freeEntry = TakeFreeTableSlot(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    TableSlot* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) TableSlot(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(TableSlot), entry, sizeof(TableSlot));
                        home->next = freeEntry;
                        new (entry) TableSlot(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ccc6e0

// @f4 0x140ccc840
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:438
namespace f4m_140ccc850 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry(const uint32_t& newKey, const uint64_t& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries);

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ccc850

// @f4 0x140ccc9b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:438
namespace f4m_140ccc9c0 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry(const uint32_t& newKey, const uint64_t& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries);

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ccc9c0

// @f4 0x140cccb20
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:438
namespace f4m_140cccb30 {
struct ValT_140cccb30 { uint32_t a, b, c, d;  };

struct ScatterEntry_140cccb30 {
    uint32_t key;
    ValT_140cccb30 value;
    ScatterEntry_140cccb30* next;
    ScatterEntry_140cccb30(const uint32_t& newKey, const ValT_140cccb30& newValue, ScatterEntry_140cccb30* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140cccb30;
extern ScatterEntry_140cccb30* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_140cccb30* table, ScatterEntry_140cccb30* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140cccb30 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cccb30* sentinel;
    bool SetAt(ScatterEntry_140cccb30* entries, uint32_t hash, const uint32_t* key, const ValT_140cccb30* value);
};

// src: PC_PDB_2019 0x140cccb30
bool ScatterTable_140cccb30::SetAt(ScatterEntry_140cccb30* entries, uint32_t hash, const uint32_t* key, const ValT_140cccb30* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140cccb30* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140cccb30(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140cccb30* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140cccb30* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140cccb30* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140cccb30(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140cccb30), entry, sizeof(ScatterEntry_140cccb30));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140cccb30(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140cccb30

// @f4 0x140ccce30
// BSTScatterTableBase<BSTScatterTableTraits<float,float,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,float,BSTSetKeyValuePolicy> >   bstscattertable.h:1098
namespace f4m_140ccce40 {
// BSTScatterTableBase_SetAtIfNotPresentImpl: inserts a_value under the 32-bit key *a_key, growing the table while the insert
// reports no room. Returns whether a new entry was created.

struct HashCode
{
    uint32_t value;
};

void BSCRC32_GenerateCRC(HashCode* a_out, uint32_t a_key, int a_unk);

struct UIntKeyMap
{
    bool BSTScatterTableBase_SetAtIfNotPresentImpl(uint32_t* a_key, void* a_value, void* a_extra);
    int BSTScatterTableKernel_SetAtIfNotPresent(void* a_entries, uint32_t a_hash, uint32_t* a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_2();

    unsigned char pad00[0x20];
    void* entries;
};

bool UIntKeyMap::BSTScatterTableBase_SetAtIfNotPresentImpl(uint32_t* a_key, void* a_value, void* a_extra)
{
    HashCode hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    uint32_t hashValue = hash.value;
    int result;
    while ((result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hashValue, a_key, a_value, a_extra)) == 0) {
        BSTScatterTableBase_Rehash_2();
    }
    return result == 1;
}
}   // namespace f4m_140ccce40

// @f4 0x140ccced0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:1058
namespace f4m_140cccee0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_140cccee0

// @f4 0x140cccf60
// BSTScatterTableBase<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTableD   bstscattertable.h:1058
namespace f4m_140cccf70 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_4(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_4(object);
}
}   // namespace f4m_140cccf70

// @f4 0x140cccff0
// BSTScatterTableBase<BSTScatterTableTraits<float,float,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,float,BSTSetKeyValuePolicy> >   bstscattertable.h:1058
namespace f4m_140ccd000 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_140ccd000

// @f4 0x140ccd080
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPoli   bstscattertable.h:1058
namespace f4m_140ccd090 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_5(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_5(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_4(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_5(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_5(object);
}
}   // namespace f4m_140ccd090

// @f4 0x140ccd110
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1058
namespace f4m_140ccd120 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_5(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140ccd120

// @f4 0x140ccd1a0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1058
namespace f4m_140ccd1b0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_6(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_6(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_6(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_6(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_6(object);
}
}   // namespace f4m_140ccd1b0

// @f4 0x140ccd230
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1058
namespace f4m_140ccd240 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_7(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_7(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_7(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_7(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_7(object);
}
}   // namespace f4m_140ccd240

// @f4 0x140ccd2c0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1058
namespace f4m_140ccd2d0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_8(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_8(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_8(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_8(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_8(object);
}
}   // namespace f4m_140ccd2d0

// @f4 0x140ccd3c0
// BSScrapArray<`anonymous namespace'::RangeInfo *>::BSScrapArray<`anonymous namespace'::RangeInfo *>   bsscraparray.inl:35
namespace f4m_140ccd3d0 {
class Anonymous_namespace_RangeInfo;  // `anonymous_namespace'::RangeInfo
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<`anonymous_namespace'::RangeInfo*>: a BSTArray<`anonymous_namespace'::RangeInfo*, BSScrapArrayAllocator>.
class Anonymous_namespace_RangeInfoPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_RangeInfoPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_RangeInfoPtrScrapArray* Anonymous_namespace_RangeInfoPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(Anonymous_namespace_RangeInfo*));
    return this;
}
}   // namespace f4m_140ccd3d0

// @f4 0x140ccd430
// BSScrapArray<`anonymous namespace'::ReceiverData *>::BSScrapArray<`anonymous namespace'::ReceiverData *>   bsscraparray.inl:35
namespace f4m_140ccd440 {
class Anonymous_namespace_ReceiverData;  // `anonymous_namespace'::ReceiverData
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<`anonymous_namespace'::ReceiverData*>: a BSTArray<`anonymous_namespace'::ReceiverData*, BSScrapArrayAllocator>.
class Anonymous_namespace_ReceiverDataPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_ReceiverDataPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_ReceiverDataPtrScrapArray* Anonymous_namespace_ReceiverDataPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(Anonymous_namespace_ReceiverData*));
    return this;
}
}   // namespace f4m_140ccd440

// @f4 0x140ccd4a0
// BSTArray<`anonymous namespace'::RangeInfo *,BSScrapArrayAllocator>::BSTArray<`anonymous namespace'::RangeInfo *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140ccd4b0 {
class Anonymous_namespace_RangeInfo;  // `anonymous_namespace'::RangeInfo
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::RangeInfo*, BSScrapArrayAllocator>
class Anonymous_namespace_RangeInfoPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_RangeInfoPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_RangeInfoPtrScrapBSTArray* Anonymous_namespace_RangeInfoPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(Anonymous_namespace_RangeInfo*));
    return this;
}
}   // namespace f4m_140ccd4b0

// @f4 0x140ccd510
// BSTArray<`anonymous namespace'::ReceiverData *,BSScrapArrayAllocator>::BSTArray<`anonymous namespace'::ReceiverData *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140ccd520 {
class Anonymous_namespace_ReceiverData;  // `anonymous_namespace'::ReceiverData
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::ReceiverData*, BSScrapArrayAllocator>
class Anonymous_namespace_ReceiverDataPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_ReceiverDataPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_ReceiverDataPtrScrapBSTArray* Anonymous_namespace_ReceiverDataPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(Anonymous_namespace_ReceiverData*));
    return this;
}
}   // namespace f4m_140ccd520

// @f4 0x140ccd580
// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ccd590 {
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
}   // namespace f4m_140ccd590

// @f4 0x140ccd5a0
// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ccd5b0 {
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
}   // namespace f4m_140ccd5b0

// @f4 0x140ccd5c0
// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ccd5d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ccd5d0

// @f4 0x140ccd770
// BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>::BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>   bstevent.h:126
namespace f4m_140ccd780 {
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
struct LockedLists140CCD780 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140CCD780();
};

// Starts unlocked with empty lists.
LockedLists140CCD780::LockedLists140CCD780() : flag(false)
{
}
}   // namespace f4m_140ccd780

// @f4 0x140ccd7e0
// BSTEventSource<RadioManager::PipboyRadioTuningEvent>::BSTEventSource<RadioManager::PipboyRadioTuningEvent>   bstevent.h:126
namespace f4m_140ccd7f0 {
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
struct LockedLists140CCD7F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140CCD7F0();
};

// Starts unlocked with empty lists.
LockedLists140CCD7F0::LockedLists140CCD7F0() : flag(false)
{
}
}   // namespace f4m_140ccd7f0

// @f4 0x140ccd850
// BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent>::BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent>   bstevent.h:126
namespace f4m_140ccd860 {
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
struct LockedLists140CCD860 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140CCD860();
};

// Starts unlocked with empty lists.
LockedLists140CCD860::LockedLists140CCD860() : flag(false)
{
}
}   // namespace f4m_140ccd860

// @f4 0x140cce050
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::ReceiverData,64>::StaticObjectCache<`anonymous namespace'::ReceiverData,64>   radiomanager.cpp:110
namespace f4m_140cce060 {
extern unsigned char DAT_1437896e8[];
extern unsigned BSUntypedPointerHandle_hNull;

namespace
{
struct ReceiverMap
{
    unsigned char pad00[0x0C];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const void* pTerminator;
    unsigned char pad20[8];
    void* pTable;
    unsigned int lastFreeEntry;
    unsigned short reserved34;
};

// src: PDB 1.10.155
struct ReceiverData
{
    ReceiverMap RangeMap;
    unsigned int handleBits;
    unsigned int reserved3C;
    uint64_t reserved40;
    float fTunedFreq;
    float fCurrFreq;
    float initialValueX;
    float initialValueY;
    float initialValueZ;
    bool bEnabled;
};

template <class T, unsigned int N>
struct StaticObjectCache;

template <>
struct StaticObjectCache<ReceiverData, 64>
{
    ReceiverData ObjectCache[64];
    unsigned char ObjectStatus[8];
    int iOverflowCount;

    StaticObjectCache();
};

// src: PC_PDB_2019 0x140cce060
StaticObjectCache<ReceiverData, 64>::StaticObjectCache()
{
    int i = 63;
    ReceiverData* receiver = ObjectCache;
    do
    {
        --i;
        receiver->RangeMap.uiSize = 0;
        receiver->RangeMap.uiFree = 0;
        receiver->RangeMap.uiLastFree = 0;
        receiver->RangeMap.pTerminator = DAT_1437896e8;
        receiver->RangeMap.pTable = nullptr;
        receiver->RangeMap.lastFreeEntry = 0xFFFFFFFF;
        receiver->RangeMap.reserved34 = 0;
        ++receiver;
        receiver[-1].handleBits = BSUntypedPointerHandle_hNull;
        receiver[-1].reserved40 = 0;
        receiver[-1].fTunedFreq = 0.0f;
        receiver[-1].fCurrFreq = 0.0f;
        receiver[-1].initialValueX = 1.0f;
        receiver[-1].initialValueY = 1.0f;
        receiver[-1].initialValueZ = 1.0f;
        receiver[-1].bEnabled = false;
    } while (i >= 0);

    iOverflowCount = 0;
    memset(ObjectStatus, 0, sizeof(ObjectStatus));
}
}
}   // namespace f4m_140cce060

// @f4 0x140cce0e0
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::RepeaterData,16>::StaticObjectCache<`anonymous namespace'::RepeaterData,16>   radiomanager.cpp:110
namespace f4m_140cce0f0 {
extern uint8_t DAT_143784f0c[];

struct RepeaterData {
    uint32_t unk00[3];
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    void* dataPtr;
    uint64_t unk20;
    uint64_t unk28;
};

struct StaticObjectCache {
    RepeaterData entries[16];
    uint8_t unk300[2];
    uint32_t count;
};

StaticObjectCache* StaticObjectCache_ctor(StaticObjectCache* cache)
{
    RepeaterData* entry = cache->entries;
    for (int i = 15; i >= 0; --i) {
        entry->unk0C = 0;
        entry->unk10 = 0;
        entry->unk14 = 0;
        entry->dataPtr = DAT_143784f0c;
        entry->unk28 = 0;
        ++entry;
    }
    cache->count = 0;
    memset(cache->unk300, 0, sizeof(cache->unk300));
    return cache;
}
}   // namespace f4m_140cce0f0

// @f4 0x140cce130
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::SceneChannel,32>::StaticObjectCache<`anonymous namespace'::SceneChannel,32>   radiomanager.cpp:110
namespace f4m_140cce140 {
// src: PDB 1.10.155
// DAT_1437896e0: BSTScatterTable sentinel terminator
extern const void* DAT_1437896e0[];
// BSUntypedPointerHandle_hNull: BSUntypedPointerHandle<21,5>::hNull
extern unsigned int BSUntypedPointerHandle_hNull;

// src: PDB 1.10.155
struct ReceiverMap_t
{
    char pad0[0x0C];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const void* pTerminator;
    char pad20[8];
    void* pTable;
};

// src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int iBits;

    BSPointerHandle& operator=(unsigned int rhs)
    {
        iBits = rhs;
        return *this;
    }
};

// src: PDB 1.10.155
struct SceneChannel
{
    ReceiverMap_t ReceiverMap;
    BSPointerHandle PrimaryReceiver;
    unsigned int uiSoundID;
    float fDesiredDuration;
    bool bSoundQueued;
    char pad3D[3];
};

// src: PDB 1.10.155
struct StaticObjectCache_SceneChannel_32
{
    SceneChannel ObjectCache[32];
    unsigned char ObjectStatus[4];
    int iOverflowCount;
};

// src: PDB 1.10.155
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::SceneChannel,32>::StaticObjectCache<`anonymous namespace'::SceneChannel,32>
StaticObjectCache_SceneChannel_32* StaticObjectCache_ctor_2(StaticObjectCache_SceneChannel_32* self)
{
    int i = 31;
    SceneChannel* channel = self->ObjectCache;
    do {
        --i;
        channel->ReceiverMap.uiSize = 0;
        channel->ReceiverMap.uiFree = 0;
        channel->ReceiverMap.uiLastFree = 0;
        channel->ReceiverMap.pTerminator = (const void*)DAT_1437896e0;
        channel->ReceiverMap.pTable = nullptr;
        channel->PrimaryReceiver = BSUntypedPointerHandle_hNull;
        channel->uiSoundID = 0xFFFFFFFF;
        channel->fDesiredDuration = 0.0f;
        channel->bSoundQueued = false;
        ++channel;
    } while (i >= 0);
    *(uint64_t*)self->ObjectStatus = 0;
    return self;
}
}   // namespace f4m_140cce140

// @f4 0x140cce190
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::TransmitterData,64>::StaticObjectCache<`anonymous namespace'::TransmitterData,64>   radiomanager.cpp:110
namespace f4m_140cce1a0 {
// addr: 0x140cce1a0
// src: public symbol name, PC_PDB_2019 0x140cce1a0

extern unsigned char DAT_1437896e4;   // shared empty-string storage
extern unsigned int BSUntypedPointerHandle_hNull;    // null handle value

// Object handle that starts out as the null handle.
struct Handle_140cce1a0
{
    unsigned int uiHandle;            // 0000

    Handle_140cce1a0() : uiHandle(BSUntypedPointerHandle_hNull) {}
};

// String reference that starts out pointing at the empty string.
struct StringRef_140cce1a0
{
    const unsigned char* pData;       // 0000

    StringRef_140cce1a0() : pData(&DAT_1437896e4) {}
};

// Head of the free list.
struct ListHead_140cce1a0
{
    void* pFirst;                     // 0000
};

// One slot of the cache; only the members the constructor writes are named.
struct TransmitterData_140cce1a0
{
    unsigned int unk00;               // 0000
    unsigned int unk04;               // 0004
    unsigned int unk08;               // 0008
    float fX;                         // 000c
    float fY;                         // 0010
    float fZ;                         // 0014
    StringRef_140cce1a0 name;         // 0018
    unsigned int unk20;               // 0020
    unsigned int unk24;               // 0024
    void* pNext;                      // 0028
    Handle_140cce1a0 hFirst;          // 0030
    Handle_140cce1a0 hSecond;         // 0034
    unsigned int unk38;               // 0038
    unsigned short unk3c;             // 003c
    unsigned char unk3e;              // 003e
    unsigned char unk3f;              // 003f

    TransmitterData_140cce1a0() : fX(0.0f), fY(0.0f), fZ(0.0f), pNext(0), unk38(0), unk3c(0), unk3e(0)
    {
    }
};

// Fixed-size cache of 64 transmitter records.
class StaticObjectCache_140cce1a0
{
public:
    TransmitterData_140cce1a0 m_entries[64];   // 0000
    ListHead_140cce1a0 m_head;                 // 1000
    unsigned int m_uiCount;                    // 1008

    StaticObjectCache_140cce1a0();
};

// StaticObjectCache_ctor_3: builds every slot, then empties the free list.

StaticObjectCache_140cce1a0::StaticObjectCache_140cce1a0()
{
    m_uiCount = 0;
    m_head = ListHead_140cce1a0();
}
}   // namespace f4m_140cce1a0

// @f4 0x140cce200
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:135
namespace f4m_140cce210 {
void* BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140cce210

// @f4 0x140cce210
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:135
namespace f4m_140cce220 {
void* BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_2(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140cce220

// @f4 0x140cce220
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:135
namespace f4m_140cce230 {
void* BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_3(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140cce230

// @f4 0x140cce230
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:851
namespace f4m_140cce240 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140cce240

// @f4 0x140cce240
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:805
namespace f4m_140cce250 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTScatterTableBase_ConstIterator_ctor_2(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_140cce250

// @f4 0x140cce260
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPoli   bstscattertable.h:851
namespace f4m_140cce270 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_3(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140cce270

// @f4 0x140cce270
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:851
namespace f4m_140cce280 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_4(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140cce280

// @f4 0x140cce280
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:851
namespace f4m_140cce290 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_5(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140cce290

// @f4 0x140cce290
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:851
namespace f4m_140cce2a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_6(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140cce2a0

// @f4 0x140cce2a0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:805
namespace f4m_140cce2b0 {
// A pair of 8-byte values.
struct Pair140cce2b0 {
    uint64_t first;
    uint64_t second;

    Pair140cce2b0* BSTScatterTableBase_ConstIterator_ctor_7(const Pair140cce2b0& other);
};

// Copy assignment.
Pair140cce2b0* Pair140cce2b0::BSTScatterTableBase_ConstIterator_ctor_7(const Pair140cce2b0& other)
{
    first = other.first;
    second = other.second;
    return this;
}
}   // namespace f4m_140cce2b0

// @f4 0x140cce2c0
// `anonymous namespace'::SceneChannel::Handles::Handles
namespace f4m_140cce2d0 {
// Reasoned: a reference that starts unset.
struct FUN_140cce2d0_Ref
{
    FUN_140cce2d0_Ref() : id(0xffffffff), indexLow(0), indexHigh(0) {}
    uint32_t id;    // 0x00
    uint8_t  indexLow;  // 0x04
    uint8_t  indexHigh; // 0x05
};

// Reasoned: constructor; both references start unset.
struct FUN_140cce2d0_Pair
{
    FUN_140cce2d0_Pair();

    FUN_140cce2d0_Ref first;  // 0x00
    FUN_140cce2d0_Ref second; // 0x08
};

FUN_140cce2d0_Pair::FUN_140cce2d0_Pair()
{
}
}   // namespace f4m_140cce2d0

// @f4 0x140cce2e0
// `anonymous namespace'::InitialLoadListener::InitialLoadListener
namespace f4m_140cce2f0 {
struct DispatchObject140cce2f0 { const void* dispatch; };
extern const char DAT_142d358e0[];

DispatchObject140cce2f0* InitialLoadListener_ctor(DispatchObject140cce2f0* self)
{
    self->dispatch = DAT_142d358e0;
    return self;
}
}   // namespace f4m_140cce2f0

// @f4 0x140cce2f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:906
namespace f4m_140cce300 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* BSTScatterTableBase_Iterator_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140cce300

// @f4 0x140cce300
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:906
namespace f4m_140cce310 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* BSTScatterTableBase_Iterator_ctor_2(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140cce310

// @f4 0x140cce310
// `anonymous namespace'::LoadGameListener::LoadGameListener
namespace f4m_140cce320 {
struct DispatchObject140cce320 { const void* dispatch; };
extern const char DAT_142d35898[];

DispatchObject140cce320* LoadGameListener_ctor(DispatchObject140cce320* self)
{
    self->dispatch = DAT_142d35898;
    return self;
}
}   // namespace f4m_140cce320

// @f4 0x140cce320
// RadioManager::PipboyFrequencyDetectionEvent::PipboyFrequencyDetectionEvent   radiomanager.h:32
namespace f4m_140cce330 {
// A small record holding a scalar value at offset 0 and a byte flag at offset 4.
struct ValueRecord {
    float value;        // offset 0x0
    uint8_t flag;       // offset 0x4
};

// Stores the supplied scalar and flag into the record and returns the record.
// src: reasoned from the instruction sequence (12-byte leaf setter).
ValueRecord* RadioManager_PipboyFrequencyDetectionEvent_ctor(ValueRecord* record, float value, uint8_t flag)
{
    record->value = value;
    record->flag = flag;
    return record;
}
}   // namespace f4m_140cce330

// @f4 0x140cce330
// RadioManager::PipboyRadioTuningEvent::PipboyRadioTuningEvent   radiomanager.h:59
namespace f4m_140cce340 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* RadioManager_PipboyRadioTuningEvent_ctor(char* arg0, float arg1, uint8_t arg2)
{
    *reinterpret_cast<float*>(arg0) = arg1;
    *reinterpret_cast<uint8_t*>((arg0 + 0x4)) = arg2;
    return arg0;
}
}   // namespace f4m_140cce340

// @f4 0x140cce340
// RadioManager::PipboyTransmitterDetectionEvent::PipboyTransmitterDetectionEvent   radiomanager.h:44
namespace f4m_140cce350 {
// A pointer paired with a one-byte flag.
struct FlaggedPointer
{
	void* m_pointer;       // 00
	bool m_flag;           // 08

	FlaggedPointer* RadioManager_PipboyTransmitterDetectionEvent_ctor(void* a_pointer, bool a_flag);
};

// Sets both members and returns the object, as an initialiser does.
FlaggedPointer* FlaggedPointer::RadioManager_PipboyTransmitterDetectionEvent_ctor(void* a_pointer, bool a_flag)
{
	m_pointer = a_pointer;
	m_flag = a_flag;
	return this;
}
}   // namespace f4m_140cce350

// @f4 0x140cce350
// `anonymous namespace'::PlayerCellListener::PlayerCellListener
namespace f4m_140cce360 {
struct DispatchObject140cce360 { const void* dispatch; };
extern const char DAT_142d35880[];

DispatchObject140cce360* PlayerCellListener_ctor(DispatchObject140cce360* self)
{
    self->dispatch = DAT_142d35880;
    return self;
}
}   // namespace f4m_140cce360

// @f4 0x140cce360
// `anonymous namespace'::RangeInfo::RangeInfo   radiomanager.cpp:253
namespace f4m_140cce370 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// src: reasoned name -- initializes a six-component vector record with extent bounds
struct BoundsRecord {
    float    v0;      // 0x00
    float    v1;      // 0x04
    float    v2;      // 0x08
    float    v3;      // 0x0c
    float    v4;      // 0x10
    float    v5;      // 0x14
    uint64_t z18;     // 0x18
    uint64_t z20;     // 0x20
    float    extent0; // 0x28
    uint32_t z2c;     // 0x2c
    uint32_t z30;     // 0x30
    float    extent1; // 0x34
    uint32_t z38;     // 0x38
    uint32_t z3c;     // 0x3c
};

BoundsRecord* RangeInfo_ctor(BoundsRecord* self)
{
    self->v0 = NiPoint3_ZERO;
    self->v1 = DAT_145c08da4;
    self->v2 = DAT_145c08da8;
    self->v3 = NiPoint3_ZERO;
    self->v4 = DAT_145c08da4;
    float& rf = self->v5;
    float t = DAT_145c08da8;
    self->z18 = 0;
    rf = t;
    self->z20 = 0;
    self->extent0 = 3.4028234663852886e+38f;
    self->z2c = 0;
    self->z30 = 0;
    self->extent1 = 3.4028234663852886e+38f;
    self->z38 = 0;
    self->z3c = 0;
    return self;
}
}   // namespace f4m_140cce370

// @f4 0x140cce3e0
// `anonymous namespace'::ReceiverData::ReceiverData   radiomanager.cpp:300
namespace f4m_140cce3f0 {
extern uint8_t DAT_1437896e8;
extern uint32_t BSUntypedPointerHandle_hNull;

// An object of at least 0x5d bytes; only the fields its constructor sets are named.
struct Record {
    // A link to another object with its index and flags.
    struct Link {
        Link() : target(0), index(-1), flags(0) {}

        uint64_t target;
        int32_t index;
        uint16_t flags;
    };

    // The two ends of a list.
    struct List {
        List() : head(0), tail(0) {}

        uint64_t head;
        uint64_t tail;
    };

    Record();

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t first;
    uint32_t second;
    uint32_t third;
    void* table;
    uint64_t unknown20;
    Link link;
    uint32_t stamp;
    List list;
    float scaleX;
    float scaleY;
    float scaleZ;
    bool dirty;
};

// Sets every field to its default: no link, an empty list and a scale of one.
Record::Record() :
    first(0),
    second(0),
    third(0),
    table(&DAT_1437896e8),
    stamp(BSUntypedPointerHandle_hNull),
    scaleX(1.0f),
    scaleY(1.0f),
    scaleZ(1.0f),
    dirty(false)
{
}
}   // namespace f4m_140cce3f0

// @f4 0x140cce430
// `anonymous namespace'::RepeaterData::RepeaterData   radiomanager.cpp:331
namespace f4m_140cce440 {
extern char DAT_143784f0c;

void* RepeaterData_ctor(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&DAT_143784f0c;
    *(uint64_t*)((uint8_t*)rcx + 0x28) = 0;
    return rcx;
}
}   // namespace f4m_140cce440

// @f4 0x140cce450
// `anonymous namespace'::SceneChannel::SceneChannel   radiomanager.cpp:190
namespace f4m_140cce460 {
extern "C" uint8_t DAT_1437896e0[];
extern "C" int BSUntypedPointerHandle_hNull;

#pragma pack(push, 1)
struct Self
{
    uint8_t  m_auGap00[0x0c];
    uint64_t m_uField0c;   // 0x0c
    uint32_t m_uField14;   // 0x14
    void*    m_pField18;   // 0x18
    uint8_t  m_auGap20[8];
    uint64_t m_uField28;   // 0x28
    uint32_t m_uField30;   // 0x30
    uint32_t m_uField34;   // 0x34
    uint32_t m_uField38;   // 0x38
    uint8_t  m_uField3c;   // 0x3c
};
#pragma pack(pop)

Self* SceneChannel_ctor(Self* self)
{
    self->m_pField18 = DAT_1437896e0;
    self->m_uField0c = 0;
    self->m_uField14 = 0;
    self->m_uField28 = 0;
    self->m_uField30 = BSUntypedPointerHandle_hNull;
    uint32_t* slot = &self->m_uField34;
    *slot = 0xffffffff;
    self->m_uField38 = 0;
    self->m_uField3c = 0;
    return self;
}
}   // namespace f4m_140cce460

// @f4 0x140cce490
// `anonymous namespace'::TransmitterData::TransmitterData   radiomanager.cpp:214
namespace f4m_140cce4a0 {
extern uint8_t  DAT_1437896e4[];
extern uint32_t BSUntypedPointerHandle_hNull;

#pragma pack(push, 4)
struct Object_140cce4a0
{
    Object_140cce4a0* TransmitterData_ctor(); // constructor

    uint8_t  unk00[0xc];
    uint64_t unk0C; // 0x0c
    uint32_t unk14; // 0x14
    void*    unk18; // 0x18
    uint8_t  unk20[8];
    uint64_t unk28; // 0x28
    uint32_t unk30; // 0x30
    uint32_t unk34; // 0x34
    struct
    {
        void Clear() { a = 0; b = 0; c = 0; }
        uint32_t a; // 0x38
        uint16_t b; // 0x3c
        uint8_t  c; // 0x3e
    } unk38;
};
#pragma pack(pop)

Object_140cce4a0* Object_140cce4a0::TransmitterData_ctor()
{
    unk18 = DAT_1437896e4;
    unk0C = 0;
    unk14 = 0;
    unk28 = 0;
    unk30 = BSUntypedPointerHandle_hNull;
    unk34 = BSUntypedPointerHandle_hNull;
    unk38.Clear();
    return this;
}
}   // namespace f4m_140cce4a0

// @f4 0x140cce4d0
// `anonymous namespace'::WorkshopListener::WorkshopListener
namespace f4m_140cce4e0 {
struct DispatchObject140cce4e0 { const void* dispatch; };
extern const char DAT_142d358c8[];

DispatchObject140cce4e0* WorkshopListener_ctor(DispatchObject140cce4e0* self)
{
    self->dispatch = DAT_142d358c8;
    return self;
}
}   // namespace f4m_140cce4e0

// @f4 0x140cce4e0
// HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *>::~AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,   handletypes.h:126
namespace f4m_140cce4f0 {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor()
{
}
}   // namespace f4m_140cce4f0

// @f4 0x140cce4f0
// HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *>::~AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>   handletypes.h:126
namespace f4m_140cce500 {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_2()
{
}
}   // namespace f4m_140cce500

// @f4 0x140cce500
// HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *>::~AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>   handletypes.h:126
namespace f4m_140cce510 {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_3()
{
}
}   // namespace f4m_140cce510

// @f4 0x140cce510
// HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *>::~AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21   handletypes.h:126
namespace f4m_140cce520 {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_4()
{
}
}   // namespace f4m_140cce520

// @f4 0x140cce520
// HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles>::~AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandl   handletypes.h:126
namespace f4m_140cce530 {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_5()
{
}
}   // namespace f4m_140cce530

// @f4 0x140cce530
// BSScrapArray<`anonymous namespace'::RangeInfo *>::~BSScrapArray<`anonymous namespace'::RangeInfo *>
namespace f4m_140cce540 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140cce540

// @f4 0x140cce560
// BSScrapArray<`anonymous namespace'::ReceiverData *>::~BSScrapArray<`anonymous namespace'::ReceiverData *>
namespace f4m_140cce570 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140cce570

// @f4 0x140cce590
// BSTArray<`anonymous namespace'::RangeInfo *,BSScrapArrayAllocator>::~BSTArray<`anonymous namespace'::RangeInfo *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140cce5a0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140cce5a0

// @f4 0x140cce5c0
// BSTArray<`anonymous namespace'::ReceiverData *,BSScrapArrayAllocator>::~BSTArray<`anonymous namespace'::ReceiverData *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140cce5d0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140cce5d0

// @f4 0x140cce5f0
// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140cce600 {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140cce600

// @f4 0x140cce630
// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140cce640 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140cce640

// @f4 0x140cce670
// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140cce680 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140cce680

// @f4 0x140cce7d0
// BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>::~BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>
namespace f4m_140cce7e0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140cce7e0

// @f4 0x140cce870
// BSTEventSource<RadioManager::PipboyRadioTuningEvent>::~BSTEventSource<RadioManager::PipboyRadioTuningEvent>
namespace f4m_140cce880 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140cce880

// @f4 0x140cce910
// BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent>::~BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent>
namespace f4m_140cce920 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_3(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140cce920

// @f4 0x140cceb00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:1024
namespace f4m_140cceb10 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140cceb10

// @f4 0x140ccebc0
// BSTScatterTableBase<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTableD   bstscattertable.h:1024
namespace f4m_140ccebd0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSTScatterTableKernel_NoOpFunctor_3(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_dtor_3(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_3(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_140ccebd0

// @f4 0x140ccec80
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPoli   bstscattertable.h:1024
namespace f4m_140ccec90 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor_4(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_4(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_4(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140ccec90

// @f4 0x140cced50
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1024
namespace f4m_140cced60 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor_5(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_5(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_5(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140cced60

// @f4 0x140ccee20
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1024
namespace f4m_140ccee30 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor_6(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_6(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_6(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140ccee30

// @f4 0x140cceef0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1024
namespace f4m_140ccef00 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
}

struct EntryValue
{
    void* resource;
};

struct Entry
{
    uint32_t key;
    EntryValue value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_7(const uint32_t* key, EntryValue* value);

void BSTScatterTableBase_dtor_7(ScatterTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                const uint32_t key = entry->key;
                BSTScatterTableKernel_NoOpFunctor_7(&key, &entry->value);
                entry->next = 0;
            }
        }
        FreeAllocation(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->freeSlotHint = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->freeSlotHint = 0;
    }
}
}   // namespace f4m_140ccef00

// @f4 0x140ccefc0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1024
namespace f4m_140ccefd0 {
// One chained hash-table slot.
struct HashEntry_140ccefd0 {
	uint32_t key;               // 00
	uint32_t value[5];          // 04
	HashEntry_140ccefd0* next;  // 18
};

// The table: bucket array at 0x20.
struct HashTable_140ccefd0 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_140ccefd0* buckets; // 20
};

struct OwnedObject;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor_8(uint32_t* key, uint32_t* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor(HashTable_140ccefd0* table)
{
	HashEntry_140ccefd0* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t key = entry->key;
				BSTScatterTableKernel_NoOpFunctor_8(&key, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		entry = table->buckets;
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
		table->count = 0;
		table->limit = 0;
		table->buckets = 0;
		table->unk0C = 0;
	} else {
		table->count = 0;
		table->limit = 0;
		table->unk0C = 0;
	}
}
}   // namespace f4m_140ccefd0

// @f4 0x140ccf230
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::RangeInfo,256>::~StaticObjectCache<`anonymous namespace'::RangeInfo,256>   radiomanager.cpp:118
namespace f4m_140ccf240 {
// src: PC_PDB_2019 0x140ccf240
// `anonymous namespace'::StaticObjectCache<RangeInfo,256>::~StaticObjectCache()

extern unsigned char DAT_1438cc980[];  // src: PDB 1.10.155 (the memory manager's block buffer)
extern int DAT_1438cce00;              // src: PDB 1.10.155 (uiinitFence)

extern "C" void BSTArray_DestructItems(void* items, uint32_t first, uint32_t count);
extern "C" void MemoryManager_Deallocate(void* heap, void* block, bool align);
extern "C" void MemoryManager_UpdateInitState(void* buffer, int* fence);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);

// src: PDB 1.10.155
struct RangeInfo;

// src: PDB 1.10.155: storage of a small array, a heap block or the buffer below
template <unsigned int InlineSize>
struct BSTSmallArrayHeapAllocator
{
    int32_t status;  // 0x00: negative while the items live in the buffer below
    union
    {
        void* data;  // 0x08: heap block, when status is not negative
        char buffer[InlineSize];
    };
};

// src: PDB 1.10.155: BSTArray<RangeInfo, BSTSmallArrayHeapAllocator<24>>
struct RangeInfoArray
{
    BSTSmallArrayHeapAllocator<24> allocator;  // 0x00
    BSTArrayBase base;                         // 0x20: element count
};

// The cached object: its reference count followed by its list of ranges.
struct CachedRangeInfo
{
    volatile long refCount;  // 0x00
    RangeInfoArray ranges;   // 0x08
};

// One slot of the cache's fixed table.
struct ObjectStatus
{
    CachedRangeInfo* object;  // 0x00
    uint8_t reserved[0x38];
};

template <class T, unsigned int N>
struct StaticObjectCache
{
    uint8_t reserved[0x18];
    ObjectStatus status[N];
};

void StaticObjectCache_dtor(StaticObjectCache<RangeInfo, 256>* cache)
{
    int i = 255;
    ObjectStatus* slot = cache->status + 256;
    do
    {
        CachedRangeInfo* object = (--slot)->object;
        if (object != nullptr && _InterlockedDecrement(&object->refCount) == 0)
        {
            RangeInfoArray* ranges = &object->ranges;
            void* items = (ranges->allocator.status & 0x80000000) != 0
                              ? (void*)ranges->allocator.buffer
                              : ranges->allocator.data;
            if (items != nullptr)
            {
                BSTArray_DestructItems(ranges, 0, ranges->base.size);
                BSTSmallArrayHeapAllocatorCore_Deallocate(ranges);
                ranges->base.size = 0;
            }
            BSTArrayBase_dtor(&ranges->base);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, object, false);
        }
    } while (--i >= 0);
}
}   // namespace f4m_140ccf240

// @f4 0x140ccf300
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::ReceiverData,64>::~StaticObjectCache<`anonymous namespace'::ReceiverData,64>   radiomanager.cpp:118
namespace f4m_140ccf310 {
extern "C" void ReceiverData_ClearRangeMap(void* self);
extern "C" void BSTScatterTableBase_dtor_4(void* self);

extern "C" void StaticObjectCache_dtor_2(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x1800;
    for (int i = 0x3F; i >= 0; --i) {
        p -= 0x60;
        ReceiverData_ClearRangeMap(p);
        BSTScatterTableBase_dtor_4(p + 8);
    }
}
}   // namespace f4m_140ccf310

// @f4 0x140ccf350
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::RepeaterData,16>::~StaticObjectCache<`anonymous namespace'::RepeaterData,16>   radiomanager.cpp:118
namespace f4m_140ccf360 {
extern "C" void BSTScatterTableBase_dtor_8(void* self);

extern "C" void StaticObjectCache_dtor_3(void* self)
{
    int32_t count = 0xF;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x308;
    do {
        p -= 0x30;
        BSTScatterTableBase_dtor_8(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_140ccf360

// @f4 0x140ccf390
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::SceneChannel,32>::~StaticObjectCache<`anonymous namespace'::SceneChannel,32>   radiomanager.cpp:118
namespace f4m_140ccf3a0 {
// Stand-ins for the game types used by this destructor.
struct BSSoundHandle {
    uint32_t soundId;
    uint32_t reserved;
};

struct SoundPair {
    BSSoundHandle first;
    BSSoundHandle second;
};

struct SceneChannelEntry {
    uint32_t key;
    SoundPair handles;
    uint32_t reserved;
    void* channel;
};

struct SceneChannelTable {
    uint32_t count;
    uint32_t dataLo;
    uint32_t dataHi;
    uint8_t reserved1[0x10];
    uint8_t entryBytes[8];
    uint8_t reserved2[0x1c];
};

bool BSSoundHandle_IsValid(BSSoundHandle* handle);
bool BSSoundHandle_Release(BSSoundHandle* handle, bool b);
void MemoryManager_Deallocate(void* manager, void* p, bool b);
void MemoryManager_UpdateInitState(char* p, unsigned int* fence);
void BSTScatterTableBase_dtor(SceneChannelTable* table);

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

struct StaticObjectCache {
    uint8_t reserved[0xc];
    SceneChannelTable tables[32];

    ~StaticObjectCache();
};

// src: PC_PDB_2019 0x140ccf3a0
StaticObjectCache::~StaticObjectCache() {
        int i = 31;
        SceneChannelTable* p = tables + 32;
        for (; i >= 0; --i) {
            --p;
            SceneChannelEntry* e = *reinterpret_cast<SceneChannelEntry**>(p->entryBytes);
            if (e) {
                uint32_t n = p->count;
                while (n--) {
                    if (e->channel) {
                        __declspec(align(16)) BSSoundHandle sounds[2];
                        memcpy(sounds, &e->handles, sizeof(sounds));
                        if (BSSoundHandle_IsValid(&sounds[1]))
                            BSSoundHandle_Release(&sounds[1], false);
                        if (BSSoundHandle_IsValid(&sounds[0]))
                            BSSoundHandle_Release(&sounds[0], false);
                        e->channel = 0;
                    }
                    ++e;
                }
                void* storedEntries = *reinterpret_cast<void**>(p->entryBytes);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, storedEntries, false);
                *reinterpret_cast<void**>(p->entryBytes) = 0;
            }
            p->count = 0;
            *reinterpret_cast<uint64_t*>(&p->dataLo) = 0;
            BSTScatterTableBase_dtor(reinterpret_cast<SceneChannelTable*>(reinterpret_cast<uint8_t*>(p) - 4));
        }
}
}   // namespace f4m_140ccf3a0

// @f4 0x140ccf4a0
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::TransmitterData,64>::~StaticObjectCache<`anonymous namespace'::TransmitterData,64>   radiomanager.cpp:118
namespace f4m_140ccf4b0 {
typedef uint8_t SlotStorage40[0x40];
extern void TransmitterData_dtor(SlotStorage40*);

// src: REASONED invokes the per-slot cleanup in reverse order over the fixed-stride storage.
void Destroy64SlotsInReverse(SlotStorage40* slots) {
    SlotStorage40* end = slots + 64;
    for (int remaining = 63; remaining >= 0; --remaining) {
        TransmitterData_dtor(--end);
    }
}
}   // namespace f4m_140ccf4b0

// @f4 0x140ccf5a0
// `anonymous namespace'::ReceiverData::~ReceiverData   radiomanager.cpp:304
namespace f4m_140ccf5b0 {
extern "C" {
    void ReceiverData_ClearRangeMap(void* param);
    void BSTScatterTableBase_dtor_4(void* param2);
}

void ReceiverData_dtor(void* param) {
    ReceiverData_ClearRangeMap(param);
    BSTScatterTableBase_dtor_4((uint8_t*)param + 8);
}
}   // namespace f4m_140ccf5b0

// @f4 0x140ccf9a0
// BSTSetBase<BSTSetTraits<float,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::CopyValues<BSTSetTraits<float,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::operator   bstset.h:171
namespace f4m_140ccf9b0 {
void BSTScatterTableBase_SetAtImpl_9(void* apThis, void* apA, void* apB);

int BSTSetBase_CopyValues_op_call(char** apThis, void* apA)
{
	BSTScatterTableBase_SetAtImpl_9(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace f4m_140ccf9b0

// @f4 0x140ccf9c0
// BSTSetBase<BSTSetTraits<float,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<float,BSTScatterTableDefaultHashPolicy,BSTScatterTabl   bstset.h:155
namespace f4m_140ccf9d0 {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void BSTScatterTableBase_SetAtImpl_9(uint8_t* field, void* source, void* other);

int BSTSetBase_SetForEachConstShimFunctor_op_call(Outer* object, void* source)
{
    Inner* inner = object->unknown000;
    BSTScatterTableBase_SetAtImpl_9(&inner->unknown000->unknown008, source, source);
    return 1;
}
}   // namespace f4m_140ccf9d0

// @f4 0x140ccf9e0
// BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_11b8970e0ab5f4   bstset.h:155
namespace f4m_140ccf9f0 {
void lambda_11b8970e_op_call(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTSetBase_SetForEachConstShimFunctor_op_call_2(char* arg0, char* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    out1 = value1;
    lambda_11b8970e_op_call(value2, &out1);
}
}   // namespace f4m_140ccf9f0

// @f4 0x140ccfa00
// BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_16aee748a71320   bstset.h:155
namespace f4m_140ccfa80 {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1
    };
}

struct BSPointerHandle
{
    unsigned int handle;
};

struct TransmitterData
{
    char pad00[0x3e];
    char isActive;
};

struct ShimContext
{
    unsigned char* found;
    unsigned int* currentKey;
    TransmitterData** data;
};

extern unsigned char DAT_1437895d8;

bool BSTScatterTableBase_GetAtImpl_2(void* table, unsigned int* key, TransmitterData** data);

// src: PC_PDB_2019 0x140ccfa80
BSContainer::ForEachResult BSTSetBase_SetForEachConstShimFunctor_op_call_3(ShimContext* const* pContext, const BSPointerHandle& akKey, const BSPointerHandle&)
{
    BSPointerHandle key = akKey;
    ShimContext* context = *pContext;
    unsigned int* currentKey = context->currentKey;
    BSPointerHandle lookupKey = key;
    *context->found = key.handle != *currentKey &&
        BSTScatterTableBase_GetAtImpl_2(&DAT_1437895d8, &lookupKey.handle, context->data) &&
        (*context->data)->isActive ? 1 : 0;

    return static_cast<BSContainer::ForEachResult>(*context->found == false);
}
}   // namespace f4m_140ccfa80

// @f4 0x140ccfa70
// BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_5013f851c22de1   bstset.h:155
namespace f4m_140ccfa10 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* a, void* b);
extern "C" void RegisterRadioTransmitterImpl(void* self, uint32_t a, void* b, uint32_t c);

struct Cls_140ccfa10 {
    void* unk00;
};

struct RefCounted_140ccfa10 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int BSTSetBase_SetForEachConstShimFunctor_op_call_4(Cls_140ccfa10* self, uint32_t* key)
{
    void* rdi = self->unk00;
    uint32_t eax = *key;
    uint32_t local30 = eax;
    void* local38 = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&local30, &local38);
    void* rbx = local38;
    if (rbx != nullptr) {
        void* r8 = *reinterpret_cast<void**>(rdi);
        RegisterRadioTransmitterImpl(rbx, 0, r8, 0);
        RefCounted_140ccfa10* rc = reinterpret_cast<RefCounted_140ccfa10*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140ccfa10

// @f4 0x140ccfae0
// BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_689284be504bbd   bstset.h:155
namespace f4m_140ccfaf0 {
void lambda_689284be_op_call(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTSetBase_SetForEachConstShimFunctor_op_call_5(char* arg0, char* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    out1 = value1;
    lambda_689284be_op_call(value2, &out1);
}
}   // namespace f4m_140ccfaf0

// @f4 0x140ccfb00
// BSTSetBase<BSTSetTraits<float,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_fccf3dca079d214e3726af985054d5cc> >::operator()   bstset.h:155
namespace f4m_140ccfb10 {
// src: PC_PDB_2019 0x140ccfb10 (callee: BGSSaveGameBuffer::ExpandBuffer(unsigned int); the buffer keeps its data
//      pointer at +08, capacity at +10 and write position at +14)

// src: RTTI
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t version);

    void SaveData(const float* data, uint32_t size, uint32_t version)
    {
        if (size == sizeof(float)) {
            float value = *data;
            uint32_t newSize = m_size + size;
            if (newSize > m_capacity) {
                ExpandBuffer(newSize);
            }
            *(float*)(m_data + m_size) = value;
            m_size = newSize;
        } else {
            SaveDataEndian(data, size, sizeof(float), version);
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

    uint8_t* m_data;      // 08
    uint32_t m_capacity;  // 10
    uint32_t m_size;      // 14
};

struct SaveStorage140ccfb10
{
    BGSSaveGameBuffer* buffer;
};

struct SaveContext140ccfb10
{
    SaveStorage140ccfb10* storage;
};

struct SaveWriter140ccfb10
{
    SaveContext140ccfb10* context;
};

uint32_t BSTSetBase_SetForEachConstShimFunctor_op_call_6(SaveWriter140ccfb10* writer, const float* value)
{
    float data = *value;
    writer->context->storage->buffer->SaveData(&data, sizeof(data), 0);
    return 1;
}
}   // namespace f4m_140ccfb10

// @f4 0x140ccfbc0
// BSTEventSink<Workshop::ItemDestroyedEvent>::`scalar deleting destructor'
namespace f4m_140ccfbd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemDestroyedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemDestroyedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemDestroyedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::ItemDestroyedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::ItemDestroyedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::ItemDestroyedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ccfbd0

// @f4 0x140ccfc10
// BSTScatterTableEntry<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140ccfc20 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140ccfc20

// @f4 0x140ccfc60
// BSTScatterTableEntry<float,int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140ccfc70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ccfc70

// @f4 0x140ccfcb0
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140ccfcc0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object140ccfcc0 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object140ccfcc0* BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object140ccfcc0* Object140ccfcc0::BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140ccfcc0

// @f4 0x140ccfd00
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140ccfd10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ccfd10

// @f4 0x140ccfd50
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140ccfd60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ccfd60

// @f4 0x140ccfda0
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140ccfdb0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object140ccfdb0 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object140ccfdb0* BSTScatterTableEntry_scalar_deleting_destructor_6(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object140ccfdb0* Object140ccfdb0::BSTScatterTableEntry_scalar_deleting_destructor_6(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140ccfdb0

// @f4 0x140ccfdf0
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140ccfe00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_destructor_7(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_140ccfe00

// @f4 0x140ccfe40
// `anonymous namespace'::InitialLoadListener::`scalar deleting destructor'
namespace f4m_140ccfe50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace MainStatus {
    struct StageEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UStageEvent@MainStatus@@@@)
template <>
class BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVInitialLoadListener@?A0x1850241f@@; in an anonymous namespace in the original)
class InitialLoadListener : public BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~InitialLoadListener() {}
};

// src: RTTI (slot 0 of InitialLoadListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InitialLoadListener* object, unsigned int flags)
{
    object->InitialLoadListener::~InitialLoadListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ccfe50

// @f4 0x140ccfe90
// `anonymous namespace'::LoadGameListener::`scalar deleting destructor'
namespace f4m_140ccfea0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESLoadGameEvent;

// src: RTTI (BSTEventSink<TESLoadGameEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* LoadGameListener_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<TESLoadGameEvent>::LoadGameListener_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ccfea0

// @f4 0x140ccfee0
// `anonymous namespace'::PlayerCellListener::`scalar deleting destructor'
namespace f4m_140ccfef0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSActorCellEvent;

// src: RTTI (BSTEventSink<BGSActorCellEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* PlayerCellListener_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSActorCellEvent>::PlayerCellListener_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ccfef0

// @f4 0x140ccff30
// `anonymous namespace'::RangeInfo::`scalar deleting destructor'
namespace f4m_140ccff40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSActorPathingMessageQueue_scalar_deleting_destructor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* RangeInfo_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        void* value = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m0) == 0)
        {
            BSActorPathingMessageQueue_scalar_deleting_destructor(value, 1);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140ccff40

// @f4 0x140ccffa0
// `anonymous namespace'::ReceiverData::`scalar deleting destructor'
namespace f4m_140ccffb0 {
// Deletes an object that holds two small containers, the first at offset 0 and
// the second at 8; the deleting destructor destroys both and returns the block
// to the engine heap when the low flag bit is set.  src: reasoned name
struct Container { void* pad; };

struct Composite
{
    Container first;   // 0x00
    Container second;  // 0x08
};

extern "C" void ReceiverData_ClearRangeMap(Container* container);
extern "C" void BSTScatterTableBase_dtor_4(Container* container);
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern "C" MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

extern "C" void* ReceiverData_scalar_deleting_destructor(Composite* self, unsigned int flags)
{
    ReceiverData_ClearRangeMap(&self->first);
    BSTScatterTableBase_dtor_4(&self->second);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }
    return self;
}
}   // namespace f4m_140ccffb0

// @f4 0x140cd0000
// `anonymous namespace'::RepeaterData::`scalar deleting destructor'
namespace f4m_140cd0010 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_8(void*, int);

void* RepeaterData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_8((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140cd0010

// @f4 0x140cd0060
// `anonymous namespace'::SceneChannel::`scalar deleting destructor'
namespace f4m_140cd0070 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTScatterTableBase_KillTable(void*, void*, unsigned char);
void* BSTScatterTableBase_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* SceneChannel_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    int tmp;
    BSTScatterTableBase_KillTable(&apArg1->m8, &tmp, 1);
    BSTScatterTableBase_dtor(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140cd0070

// @f4 0x140cd00e0
// `anonymous namespace'::TransmitterData::`scalar deleting destructor'
namespace f4m_140cd00f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void TransmitterData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TransmitterData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    TransmitterData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140cd00f0

// @f4 0x140cd0140
// `anonymous namespace'::WorkshopListener::`scalar deleting destructor'
namespace f4m_140cd0150 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemDestroyedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemDestroyedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemDestroyedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVWorkshopListener@?A0x1850241f@@; in an anonymous namespace in the original)
class WorkshopListener : public BSTEventSink<Workshop::ItemDestroyedEvent> {
public:
    virtual ~WorkshopListener() {}
};

// src: RTTI (slot 0 of WorkshopListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WorkshopListener* object, unsigned int flags)
{
    object->WorkshopListener::~WorkshopListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140cd0150

// @f4 0x140cd0190
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::RangeInfo,256>::Acquire   radiomanager.cpp:129
namespace f4m_140cd01a0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct RangeInfo
{
    RangeInfo()
    {
        LastTransLoc.x = NiPoint3_ZERO;
        LastTransLoc.y = DAT_145c08da4;
        LastTransLoc.z = DAT_145c08da8;
        LastRcvrLoc.x = NiPoint3_ZERO;
        LastRcvrLoc.y = DAT_145c08da4;
        (&LastRcvrLoc.z)[0] = DAT_145c08da8;
        (&spPathMessageQueue)[0] = 0;
        LastTransParent = 0;
        LastRcvrParent = 0;
        LastRange = 3.402823466e+38f;
        fSignalLevel = 0.0f;
        fNextCheckCountdown = 0.0f;
        BestRange = 3.402823466e+38f;
        BestSignalLevel = 0.0f;
        BestInOuterRadius = false;
        IsSynced = false;
        bInOuterRadius = false;
        CurrentInteriorCanReceive = false;
    }

    NiPoint3 LastTransLoc;
    NiPoint3 LastRcvrLoc;
    void* spPathMessageQueue;
    unsigned int LastTransParent;
    unsigned int LastRcvrParent;
    float LastRange;
    float fSignalLevel;
    float fNextCheckCountdown;
    float BestRange;
    float BestSignalLevel;
    bool BestInOuterRadius;
    bool IsSynced;
    bool bInOuterRadius;
    bool CurrentInteriorCanReceive;
};

class StaticObjectCache
{
public:
    unsigned int StaticObjectCache_FindFirstFree() const;
    RangeInfo* StaticObjectCache_Acquire_2() const;

    mutable RangeInfo ObjectCache[256];
    mutable unsigned char ObjectStatus[32];
    mutable int iOverflowCount;
};

RangeInfo* StaticObjectCache::StaticObjectCache_Acquire_2() const
{
    int index = StaticObjectCache_FindFirstFree();
    if (index != -1)
    {
        RangeInfo* p = new (&ObjectCache[(unsigned int)index]) RangeInfo();
        unsigned char bit = index & 7;
        index = (unsigned int)index >> 3;
        ObjectStatus[index] |= (unsigned char)(1 << (7 - bit));
        return p;
    }
    RangeInfo* p = new (MemoryManager::Instance().Allocate(sizeof(RangeInfo), 0, false)) RangeInfo();
    iOverflowCount++;
    return p;
}
}   // namespace f4m_140cd01a0

// @f4 0x140cd0310
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::ReceiverData,64>::Acquire   radiomanager.cpp:129
namespace f4m_140cd0320 {
extern unsigned int DAT_1437896e0;      // scatter table end markers
extern unsigned int DAT_1437896e4;
extern unsigned int DAT_143784f0c;
extern unsigned int DAT_1437896e8;

template <class Key, class Value> struct ScatterTableEndMarker { static void* Get() { return &DAT_1437896e4; } };

class TESObjectREFR;

extern const unsigned int BSUntypedPointerHandle_hNull; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(ScatterTableEndMarker<typename Traits::key_type, typename Traits::mapped_type>::Get())) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;
    struct TransmitterData;
    struct RepeaterData;
    struct ReceiverData;
}
template <> struct ScatterTableEndMarker<unsigned, ReceiverData*> { static void* Get() { return &DAT_1437896e8; } };
template <> struct ScatterTableEndMarker<unsigned, RepeaterData*> { static void* Get() { return &DAT_143784f0c; } };
template <> struct ScatterTableEndMarker<unsigned, TransmitterData*> { static void* Get() { return &DAT_1437896e0; } };
namespace
{
    struct TransmitterData;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    struct SceneChannel
    {
        SceneChannel() : uiChannelID(0xffffffff), fVolume(0.0f), bActive(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, TransmitterData*> transmitters;
        BSPointerHandle<TESObjectREFR> scene;
        unsigned int uiChannelID;
        float fVolume;
        bool bActive;
    };

    struct RepeaterData
    {
        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        BSTHashMap<unsigned, RepeaterData*> repeaters;
    };

    struct ReceiverData
    {
        ReceiverData() : uiChannelID(0xffffffff), usRegistrationCount(0), pChannel(0), pSound(0),
            fVolumeX(1.0f), fVolumeY(1.0f), fVolumeZ(1.0f), bDetected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, ReceiverData*> sources;
        unsigned int uiChannelID;
        uint16_t usRegistrationCount;
        BSPointerHandle<TESObjectREFR> receiver;
        void* pChannel;
        void* pSound;
        float fVolumeX;
        float fVolumeY;
        float fVolumeZ;
        bool bDetected;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<ReceiverData, 64>::FindFirstFree
extern "C" unsigned int StaticObjectCache_FindFirstFree_2(const StaticObjectCache<ReceiverData, 64>*);

// src: PC_PDB_2019 0x140cd0320
template <>
ReceiverData* StaticObjectCache<ReceiverData, 64>::Acquire()
{
    unsigned int index = StaticObjectCache_FindFirstFree_2(this);
    if (index != ~0u) {
        ReceiverData* result = ::new (&entries[index]) ReceiverData();
        SetUsed(index);
        return result;
    }

    ReceiverData* result = new ReceiverData();
    ++overflowCount;
    return result;
}
}   // namespace f4m_140cd0320

// @f4 0x140cd0470
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::RepeaterData,16>::Acquire   radiomanager.cpp:129
namespace f4m_140cd0480 {
extern unsigned int DAT_1437896e0;      // scatter table end markers
extern unsigned int DAT_1437896e4;
extern unsigned int DAT_143784f0c;

template <class Key, class Value> struct ScatterTableEndMarker { static void* Get() { return &DAT_1437896e4; } };

class TESObjectREFR;

extern const unsigned int BSUntypedPointerHandle_hNull; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(ScatterTableEndMarker<typename Traits::key_type, typename Traits::mapped_type>::Get())) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;
    struct TransmitterData;
    struct RepeaterData;
}
template <> struct ScatterTableEndMarker<unsigned, RepeaterData*> { static void* Get() { return &DAT_143784f0c; } };
template <> struct ScatterTableEndMarker<unsigned, TransmitterData*> { static void* Get() { return &DAT_1437896e0; } };
namespace
{
    struct TransmitterData;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    struct SceneChannel
    {
        SceneChannel() : uiChannelID(0xffffffff), fVolume(0.0f), bActive(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, TransmitterData*> transmitters;
        BSPointerHandle<TESObjectREFR> scene;
        unsigned int uiChannelID;
        float fVolume;
        bool bActive;
    };

    struct RepeaterData
    {
        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        BSTHashMap<unsigned, RepeaterData*> repeaters;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<RepeaterData, 16>::FindFirstFree
extern "C" unsigned int StaticObjectCache_FindFirstFree_3(const StaticObjectCache<RepeaterData, 16>*);

// src: PC_PDB_2019 0x140cd0480
template <>
RepeaterData* StaticObjectCache<RepeaterData, 16>::Acquire()
{
    unsigned int index = StaticObjectCache_FindFirstFree_3(this);
    if (index != ~0u) {
        RepeaterData* result = ::new (&entries[index]) RepeaterData();
        SetUsed(index);
        return result;
    }

    RepeaterData* result = new RepeaterData();
    ++overflowCount;
    return result;
}
}   // namespace f4m_140cd0480

// @f4 0x140cd0550
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::SceneChannel,32>::Acquire   radiomanager.cpp:129
namespace f4m_140cd0560 {
extern unsigned int DAT_1437896e0;      // scatter table end markers
extern unsigned int DAT_1437896e4;

template <class Key, class Value> struct ScatterTableEndMarker { static void* Get() { return &DAT_1437896e4; } };

class TESObjectREFR;

extern const unsigned int BSUntypedPointerHandle_hNull; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(ScatterTableEndMarker<typename Traits::key_type, typename Traits::mapped_type>::Get())) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;
    struct TransmitterData;
}
template <> struct ScatterTableEndMarker<unsigned, TransmitterData*> { static void* Get() { return &DAT_1437896e0; } };
namespace
{
    struct TransmitterData;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    struct SceneChannel
    {
        SceneChannel() : uiChannelID(0xffffffff), fVolume(0.0f), bActive(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, TransmitterData*> transmitters;
        BSPointerHandle<TESObjectREFR> scene;
        unsigned int uiChannelID;
        float fVolume;
        bool bActive;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<SceneChannel, 32>::FindFirstFree
extern "C" unsigned int StaticObjectCache_FindFirstFree_4(const StaticObjectCache<SceneChannel, 32>*);

// src: PC_PDB_2019 0x140cd0560
template <>
SceneChannel* StaticObjectCache<SceneChannel, 32>::Acquire()
{
    unsigned int index = StaticObjectCache_FindFirstFree_4(this);
    if (index != ~0u) {
        SceneChannel* result = ::new (&entries[index]) SceneChannel();
        SetUsed(index);
        return result;
    }

    SceneChannel* result = new SceneChannel();
    ++overflowCount;
    return result;
}
}   // namespace f4m_140cd0560

// @f4 0x140cd0660
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::TransmitterData,64>::Acquire   radiomanager.cpp:129
namespace f4m_140cd0670 {
extern unsigned int DAT_1437896e4;      // deadbeef: scatter table end marker

class TESObjectREFR;

extern const unsigned int BSUntypedPointerHandle_hNull; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(&DAT_1437896e4)) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<TransmitterData, 64>::FindFirstFree
extern "C" unsigned int StaticObjectCache_FindFirstFree_5(const StaticObjectCache<TransmitterData, 64>*);

// src: PC_PDB_2019 0x140cd0670
template <>
TransmitterData* StaticObjectCache<TransmitterData, 64>::Acquire()
{
    unsigned int index = StaticObjectCache_FindFirstFree_5(this);
    if (index != ~0u) {
        TransmitterData* result = ::new (&entries[index]) TransmitterData();
        SetUsed(index);
        return result;
    }

    TransmitterData* result = new TransmitterData();
    ++overflowCount;
    return result;
}
}   // namespace f4m_140cd0670

// @f4 0x140cd0780
// BSTArray<`anonymous namespace'::RangeInfo *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140cd0790 {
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
uint32_t BSTArray_Add(ScrapPointerArray* array, void* const& value)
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
}   // namespace f4m_140cd0790

// @f4 0x140cd07e0
// BSTArray<`anonymous namespace'::ReceiverData *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140cd07f0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_2(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_140cd07f0

// @f4 0x140cd0840
// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140cd0850 {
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
}   // namespace f4m_140cd0850

// @f4 0x140cd08a0
// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140cd08b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140cd08b0

// @f4 0x140cd0900
// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140cd0910 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_5(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140cd0910

// @f4 0x140cd0980
// BSTArray<`anonymous namespace'::RangeInfo *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140cd0990 {
struct Anonymous_namespace_RangeInfo;  // `anonymous_namespace'::RangeInfo
class ScrapHeap;

// BSTArray<`anonymous_namespace'::RangeInfo*, BSScrapArrayAllocator>
struct Anonymous_namespace_RangeInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_RangeInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_RangeInfo*));
}
}   // namespace f4m_140cd0990

// @f4 0x140cd09c0
// BSTArray<`anonymous namespace'::ReceiverData *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140cd09d0 {
struct Anonymous_namespace_ReceiverData;  // `anonymous_namespace'::ReceiverData
class ScrapHeap;

// BSTArray<`anonymous_namespace'::ReceiverData*, BSScrapArrayAllocator>
struct Anonymous_namespace_ReceiverDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ReceiverDataPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_ReceiverData*));
}
}   // namespace f4m_140cd09d0

// @f4 0x140cd0a00
// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140cd0a10 {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent*));
}
}   // namespace f4m_140cd0a10

// @f4 0x140cd0a40
// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140cd0a50 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRadioManager_PipboyRadioTuningEvent*));
}
}   // namespace f4m_140cd0a50

// @f4 0x140cd0a80
// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140cd0a90 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*));
}
}   // namespace f4m_140cd0a90

// @f4 0x140cd0ac0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cd0ad0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0ad0

// @f4 0x140cd0b10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cd0b20 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0b20

// @f4 0x140cd0b60
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,float,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_140cd0b70 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0b70

// @f4 0x140cd0bb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cd0bc0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0bc0

// @f4 0x140cd0c00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cd0c10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_5(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0c10

// @f4 0x140cd0c50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cd0c60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_6(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0c60

// @f4 0x140cd0ca0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cd0cb0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_7(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0cb0

// @f4 0x140cd0cf0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cd0d00 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_8(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0d00

// @f4 0x140cd0f40
// BSTArray<`anonymous namespace'::RangeInfo *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cd0f50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140cd0f50

// @f4 0x140cd0f70
// BSTArray<`anonymous namespace'::ReceiverData *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cd0f80 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140cd0f80

// @f4 0x140cd0fa0
// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cd0fb0 {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cd0fb0

// @f4 0x140cd0fd0
// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cd0fe0 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cd0fe0

// @f4 0x140cd1000
// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cd1010 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cd1010

// @f4 0x140cd1190
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cd11a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd11a0

// @f4 0x140cd11d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cd11e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd11e0

// @f4 0x140cd1210
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cd1220 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd1220

// @f4 0x140cd1250
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cd1260 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd1260

// @f4 0x140cd1290
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cd12a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd12a0

// @f4 0x140cd12d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cd12e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd12e0

// @f4 0x140cd1310
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage> >::Dealloca   bstscattertable.h:1666
namespace f4m_140cd1320 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_7(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd1320

// @f4 0x140cd1560
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::RangeInfo,256>::FindFirstFree   radiomanager.cpp:74
namespace f4m_140cd1570 {
int StaticObjectCache_FindFirstFree(uint8_t* object)
{
    int index = -1;
    uint64_t offset = 0;
    uint32_t bit = 0;
    while (bit < 0x100)
    {
        uint8_t value = object[0x4000 + offset];
        if (value != 0xff)
        {
            int count = 0;
            if ((value & 0xf0) == 0xf0)
            {
                count = 4;
                value <<= 4;
            }
            if ((value & 0xc0) == 0xc0)
            {
                count += 2;
                value <<= 2;
            }
            if ((int8_t)value < 0)
                ++count;
            index = count + bit;
        }
        bit += 8;
        ++offset;
        if (index == -1)
            continue;
        break;
    }
    return index;
}
}   // namespace f4m_140cd1570

// @f4 0x140cd15d0
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::ReceiverData,64>::FindFirstFree   radiomanager.cpp:74
namespace f4m_140cd15e0 {
struct SlotBitmap
{
    uint8_t unk0000[0x1800];
    uint8_t usedBits[8];  // 1800, most significant bit first

    int StaticObjectCache_FindFirstFree_2() const;
};

// Returns the index of the first clear bit in the 64-bit usage map, or -1 when all are set.
int SlotBitmap::StaticObjectCache_FindFirstFree_2() const
{
    int result = -1;
    size_t index = 0;
    for (uint32_t bit = 0; result == -1 && bit < 64; bit += 8, ++index)
    {
        uint8_t bits = usedBits[index];
        if (bits != 0xFF)
        {
            int count = 0;
            if ((bits & 0xF0) == 0xF0)
            {
                count = 4;
                bits <<= 4;
            }
            if ((bits & 0xC0) == 0xC0)
            {
                count += 2;
                bits <<= 2;
            }
            if (bits & 0x80)
                ++count;
            result = count + bit;
        }
    }
    return result;
}
}   // namespace f4m_140cd15e0

// @f4 0x140cd1640
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::RepeaterData,16>::FindFirstFree   radiomanager.cpp:74
namespace f4m_140cd1650 {
struct BitMapObj {
    uint8_t unk00[0x300];
    uint8_t bits[2];
};

// src: reasoned from disassembly
int StaticObjectCache_FindFirstFree_3(BitMapObj* obj) {
    int res = -1;
    uint64_t i = 0;
    uint32_t base = 0;
    do {
        if (base >= 16) {
            break;
        }
        uint8_t b = obj->bits[i];
        if (b != 0xff) {
            int pos = 0;
            if ((b & 0xf0) == 0xf0) {
                pos = 4;
                b <<= 4;
            }
            if ((b & 0xc0) == 0xc0) {
                pos += 2;
                b <<= 2;
            }
            if ((int8_t)b < 0) {
                pos += 1;
            }
            res = pos + base;
        }
        base += 8;
        ++i;
    } while (res == -1);
    return res;
}
}   // namespace f4m_140cd1650

// @f4 0x140cd16b0
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::SceneChannel,32>::FindFirstFree   radiomanager.cpp:74
namespace f4m_140cd16c0 {
struct BitMapObj {
    uint8_t unk00[0x800];
    uint8_t bits[4];
};

// src: reasoned from disassembly
int StaticObjectCache_FindFirstFree_4(BitMapObj* obj) {
    int res = -1;
    uint64_t i = 0;
    uint32_t base = 0;
    do {
        if (base >= 32) {
            break;
        }
        uint8_t b = obj->bits[i];
        if (b != 0xff) {
            int pos = 0;
            if ((b & 0xf0) == 0xf0) {
                pos = 4;
                b <<= 4;
            }
            if ((b & 0xc0) == 0xc0) {
                pos += 2;
                b <<= 2;
            }
            if ((int8_t)b < 0) {
                pos += 1;
            }
            res = pos + base;
        }
        base += 8;
        ++i;
    } while (res == -1);
    return res;
}
}   // namespace f4m_140cd16c0

// @f4 0x140cd1720
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::TransmitterData,64>::FindFirstFree   radiomanager.cpp:74
namespace f4m_140cd1730 {
struct BitMapObj {
    uint8_t unk00[0x1000];
    uint8_t bits[8];
};

// src: reasoned from disassembly
int StaticObjectCache_FindFirstFree_5(BitMapObj* obj) {
    int res = -1;
    uint64_t i = 0;
    uint32_t base = 0;
    do {
        if (base >= 64) {
            break;
        }
        uint8_t b = obj->bits[i];
        if (b != 0xff) {
            int pos = 0;
            if ((b & 0xf0) == 0xf0) {
                pos = 4;
                b <<= 4;
            }
            if ((b & 0xc0) == 0xc0) {
                pos += 2;
                b <<= 2;
            }
            if ((int8_t)b < 0) {
                pos += 1;
            }
            res = pos + base;
        }
        base += 8;
        ++i;
    } while (res == -1);
    return res;
}
}   // namespace f4m_140cd1730

// @f4 0x140cd1790
// `anonymous namespace'::RangeInfo::ForceRangeUpdateNextCycle   radiomanager.cpp:269
namespace f4m_140cd17a0 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields30And20(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 48) = 0;
    *reinterpret_cast<uint32_t*>(fields + 32) = 0;
}
}   // namespace f4m_140cd17a0

// @f4 0x140cd17a0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTDefaultScatterTable<unsigned int,`anonymous namespace'::SceneChannel *> > >::GetAt   bsthashmap.h:211
namespace f4m_140cd17b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_3(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_3(&apArg1->m8);
}
}   // namespace f4m_140cd17b0

// @f4 0x140cd17b0
// BSTHashMapBase<BSTHashMapTraits<float,int,BSTDefaultScatterTable<float,int> > >::GetAt   bsthashmap.h:211
namespace f4m_140cd17c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_4(void*);

void BSTHashMapBase_GetAt_2(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_4(&apArg1->m8);
}
}   // namespace f4m_140cd17c0

// @f4 0x140cd17c0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHan   bsthashmap.h:211
namespace f4m_140cd17d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_5(void*);

void BSTHashMapBase_GetAt_3(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_5(&apArg1->m8);
}
}   // namespace f4m_140cd17d0

// @f4 0x140cd17d0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointer   bsthashmap.h:211
namespace f4m_140cd17e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_6(void*);

void BSTHashMapBase_GetAt_4(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_6(&apArg1->m8);
}
}   // namespace f4m_140cd17e0

// @f4 0x140cd17e0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointer   bsthashmap.h:211
namespace f4m_140cd17f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_7(void*);

void BSTHashMapBase_GetAt_5(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_7(&apArg1->m8);
}
}   // namespace f4m_140cd17f0

// @f4 0x140cd17f0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPoin   bsthashmap.h:211
namespace f4m_140cd1800 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_2(void*);

void BSTHashMapBase_GetAt_6(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_140cd1800

// @f4 0x140cd1800
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntyped   bsthashmap.h:211
namespace f4m_140cd1810 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt_7(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_140cd1810

// @f4 0x140cd1810
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:301
namespace f4m_140cd1820 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_7(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_7(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cd1820

// @f4 0x140cd18c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:301
namespace f4m_140cd18d0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_8(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_8(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cd18d0

// @f4 0x140cd1920
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:301
namespace f4m_140cd1930 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_9(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_9(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cd1930

// @f4 0x140cd1980
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:301
namespace f4m_140cd1990 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_10(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_10(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cd1990

// @f4 0x140cd19e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:301
namespace f4m_140cd19f0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_11(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_11(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cd19f0

// @f4 0x140cd1a90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:1133
namespace f4m_140cd1aa0 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cd1aa0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cd1aa0* next;
};

struct HashMap_140cd1aa0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cd1aa0* sentinel;
    uint64_t unk18;
    HashMapEntry_140cd1aa0* entries;
};

bool BSTScatterTableBase_GetAtImpl_3(const HashMap_140cd1aa0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140cd1aa0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cd1aa0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140cd1aa0

// @f4 0x140cd1bb0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPoli   bstscattertable.h:1133
namespace f4m_140cd1bc0 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_5(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140cd1bc0

// @f4 0x140cd1c40
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1133
namespace f4m_140cd1c50 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cd1c50
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cd1c50* next;
};

struct HashMap_140cd1c50
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cd1c50* sentinel;
    uint64_t unk18;
    HashMapEntry_140cd1c50* entries;
};

bool BSTScatterTableBase_GetAtImpl_6(const HashMap_140cd1c50* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140cd1c50* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cd1c50* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140cd1c50

// @f4 0x140cd1cd0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1133
namespace f4m_140cd1ce0 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cd1ce0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cd1ce0* next;
};

struct HashMap_140cd1ce0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cd1ce0* sentinel;
    uint64_t unk18;
    HashMapEntry_140cd1ce0* entries;
};

bool BSTScatterTableBase_GetAtImpl_7(const HashMap_140cd1ce0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140cd1ce0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cd1ce0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140cd1ce0

// @f4 0x140cd1d60
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1133
namespace f4m_140cd1d70 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cd1d70
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cd1d70* next;
};

struct HashMap_140cd1d70
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cd1d70* sentinel;
    uint64_t unk18;
    HashMapEntry_140cd1d70* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(const HashMap_140cd1d70* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140cd1d70* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cd1d70* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140cd1d70

// @f4 0x140cd1df0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1133
namespace f4m_140cd1e00 {
struct Value_140cd1e00
{
    uint32_t v[4];
};

struct HashEntry_140cd1e00
{
    uint32_t key;                     // 0x00
    Value_140cd1e00 value;            // 0x04
    char pad14[4];
    HashEntry_140cd1e00* next;        // 0x18: null when the slot is empty
};

struct HashTable_140cd1e00
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    HashEntry_140cd1e00* sentinel;    // 0x10
    char pad18[0x8];
    HashEntry_140cd1e00* entries;     // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry_140cd1e00* Find_140cd1e00(HashTable_140cd1e00* table, HashEntry_140cd1e00* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_140cd1e00* result = 0;
    if (entries)
    {
        HashEntry_140cd1e00* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool BSTScatterTableBase_GetAtImpl(HashTable_140cd1e00* table, const uint32_t* key, Value_140cd1e00* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_140cd1e00* entry = Find_140cd1e00(table, table->entries, hash, key);
    bool found = entry ? true : false;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace f4m_140cd1e00

// @f4 0x140cd1e90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:236
namespace f4m_140cd1ea0 {
// BSTScatterTableEntry<uint, `anonymous_namespace'::SceneChannel*>: one slot of the hash table.
struct UintAnonymous_namespace_SceneChannelEntry {
    uint32_t key;
    void* value;
    UintAnonymous_namespace_SceneChannelEntry* next;
};

// BSTScatterTableKernel for keys uint and values `anonymous_namespace'::SceneChannel*: the counts of a hash table.
struct UintAnonymous_namespace_SceneChannelEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintAnonymous_namespace_SceneChannelEntry* GetNewEntry(UintAnonymous_namespace_SceneChannelEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintAnonymous_namespace_SceneChannelEntry* UintAnonymous_namespace_SceneChannelEntryKernel::GetNewEntry(UintAnonymous_namespace_SceneChannelEntry* entries)
{
    UintAnonymous_namespace_SceneChannelEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cd1ea0

// @f4 0x140cd1ef0
// BSTScatterTableKernel<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTabl   bstscattertable.h:236
namespace f4m_140cd1f00 {
struct HashEntry_140cd1f00
{
    uint64_t value;     // 00
    HashEntry_140cd1f00* next;    // 08
};

struct HashTable_140cd1f00
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140cd1f00* BSTScatterTableKernel_GetNewEntry_3(HashTable_140cd1f00* table, HashEntry_140cd1f00* entries)
{
    HashEntry_140cd1f00* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140cd1f00* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140cd1f00

// @f4 0x140cd1f40
// BSTScatterTableKernel<BSTScatterTableTraits<float,float,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,float,BSTSetKeyValuePolicy>   bstscattertable.h:236
namespace f4m_140cd1f50 {
struct HashEntry_140cd1f50
{
    uint64_t value;     // 00
    HashEntry_140cd1f50* next;    // 08
};

struct HashTable_140cd1f50
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140cd1f50* BSTScatterTableKernel_GetNewEntry_4(HashTable_140cd1f50* table, HashEntry_140cd1f50* entries)
{
    HashEntry_140cd1f50* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140cd1f50* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140cd1f50

// @f4 0x140cd1f90
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:236
namespace f4m_140cd1fa0 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, `anonymous_namespace'::RangeInfo*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values `anonymous_namespace'::RangeInfo*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cd1fa0

// @f4 0x140cd1ff0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:236
namespace f4m_140cd2000 {
// An entry of the fixed-size table.  The pointer at +0x10 is null while the
// entry is unused.  src: reasoned name from the 0x18-byte stride and the test.
struct TableSlot {
    uint64_t data[2];
    void*    owner;
};

// The table descriptor: capacity is a power of two, freeCount counts the
// unused entries, and nextSlot is where the previous probe stopped.
// src: reasoned name from the field accesses in the probing loop.
struct TableFreeList {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextSlot;
};

// Take the first free table entry by walking backwards with a mask, or return
// null when the table is empty.  src: reasoned name from the probing loop.
TableSlot* TakeFreeTableSlot(TableFreeList* list, TableSlot* table)
{
    TableSlot* result = nullptr;
    if (list->freeCount != 0) {
        const uint32_t mask = list->capacity - 1;
        uint64_t index = list->nextSlot;
        for (;;) {
            uint32_t slot = uint32_t(index - 1) & mask;
            index = slot;
            list->nextSlot = uint32_t(index);
            TableSlot* candidate = &table[slot];
            if (candidate->owner == nullptr)
                result = candidate;
            if (result != nullptr)
                break;
        }
        list->freeCount = list->freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140cd2000

// @f4 0x140cd2050
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:236
namespace f4m_140cd2060 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, `anonymous_namespace'::RepeaterData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values `anonymous_namespace'::RepeaterData*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cd2060

// @f4 0x140cd20b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:236
namespace f4m_140cd20c0 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, `anonymous_namespace'::TransmitterData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values `anonymous_namespace'::TransmitterData*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cd20c0

// @f4 0x140cd2110
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:236
namespace f4m_140cd2120 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_2(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_140cd2120

// @f4 0x140cd2160
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:171
namespace f4m_140cd2170 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140cd2170

// @f4 0x140cd2180
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:171
namespace f4m_140cd2190 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_2(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140cd2190

// @f4 0x140cd21a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:171
namespace f4m_140cd21b0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_3(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140cd21b0

// @f4 0x140cd21c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:171
namespace f4m_140cd21d0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_4(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140cd21d0

// @f4 0x140cd21e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:171
namespace f4m_140cd21f0 {
// BSTScatterTableKernel_GetOccupied_5: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140cd21f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140cd21f0(const Entry_140cd21f0* a_it, const Entry_140cd21f0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140cd21f0* BSTScatterTableKernel_GetOccupied_5(Entry_140cd21f0* a_begin, Entry_140cd21f0* a_end)
{
    while (IsEmpty_140cd21f0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140cd21f0

// @f4 0x140cd2230
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntyped   bsthashmap.h:394
namespace f4m_140cd2240 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTHashMapBase_GetValue(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
        *reinterpret_cast<uint32_t*>(arg2) = value2;
        uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x8));
        *reinterpret_cast<uint32_t*>((arg2 + 0x4)) = value3;
        uint32_t value4 = *reinterpret_cast<uint32_t*>((value1 + 0xC));
        *reinterpret_cast<uint32_t*>((arg2 + 0x8)) = value4;
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value1 + 0x10));
        *reinterpret_cast<uint32_t*>((arg2 + 0xC)) = value5;
    }
}
}   // namespace f4m_140cd2240

// @f4 0x140cd2260
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1369
namespace f4m_140cd2270 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableBase_GetValueImpl(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
        *reinterpret_cast<uint32_t*>(arg2) = value2;
        uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x8));
        *reinterpret_cast<uint32_t*>((arg2 + 0x4)) = value3;
        uint32_t value4 = *reinterpret_cast<uint32_t*>((value1 + 0xC));
        *reinterpret_cast<uint32_t*>((arg2 + 0x8)) = value4;
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value1 + 0x10));
        *reinterpret_cast<uint32_t*>((arg2 + 0xC)) = value5;
    }
}
}   // namespace f4m_140cd2270

// @f4 0x140cd2290
// BSTScatterTableDefaultHashPolicy<float>::Hash   bstscattertable.h:1634
namespace f4m_140cd22a0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_Hash(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_140cd22a0

// @f4 0x140cd2510
// BSTArray<`anonymous namespace'::RangeInfo *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140cd2520 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140cd2520 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140cd2520::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140cd2520

// @f4 0x140cd2550
// BSTArray<`anonymous namespace'::ReceiverData *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140cd2560 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140cd2560 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_2(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140cd2560::BSTArray_InitialReserve_2(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140cd2560

// @f4 0x140cd2690
// `anonymous namespace'::IsPlayingOrPaused   radiomanager.cpp:386
namespace f4m_140cd26a0 {
bool BSSoundHandle_IsPlaying(void* value);
bool BSSoundHandle_IsPaused(void* value);

// src: reasoned; true when either test (BSSoundHandle_IsPlaying, then BSSoundHandle_IsPaused) holds. Name unknown.
bool IsPlayingOrPaused_f(void* value)
{
    return BSSoundHandle_IsPlaying(value) || BSSoundHandle_IsPaused(value);
}
}   // namespace f4m_140cd26a0

// @f4 0x140cd2720
// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140cd2730 {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent*));
}
}   // namespace f4m_140cd2730

// @f4 0x140cd2750
// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140cd2760 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRadioManager_PipboyRadioTuningEvent*));
}
}   // namespace f4m_140cd2760

// @f4 0x140cd2780
// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140cd2790 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*));
}
}   // namespace f4m_140cd2790

// @f4 0x140cd27b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:148
namespace f4m_140cd27c0 {
void BSTScatterTableKernel_NoOpFunctor_2(void* self)
{
}
}   // namespace f4m_140cd27c0

// @f4 0x140cd27c0
// BSTScatterTableKernel<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTabl   bstscattertable.h:148
namespace f4m_140cd27d0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140cd27d0

// @f4 0x140cd27d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:148
namespace f4m_140cd27e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_140cd27e0

// @f4 0x140cd27e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:148
namespace f4m_140cd27f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_140cd27f0

// @f4 0x140cd27f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:148
namespace f4m_140cd2800 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_140cd2800

// @f4 0x140cd2800
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:148
namespace f4m_140cd2810 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_7()
{
}
}   // namespace f4m_140cd2810

// @f4 0x140cd2810
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:148
namespace f4m_140cd2820 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_8()
{
}
}   // namespace f4m_140cd2820

// @f4 0x140cd2820
// BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>::Notify   bstevent.h:207
namespace f4m_140cd2830 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140cd2830Functor {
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
        Unknown140cd2830Functor functor;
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

class UnknownEvent140cd2830;
class Unknown140cd2830;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140cd2830 {
public:
    virtual ~UnknownSink140cd2830();
    virtual int ProcessEvent(const UnknownEvent140cd2830* event, Unknown140cd2830* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140cd2830 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140cd2830*> sinks;
    BSTArray<UnknownSink140cd2830*> pendingRegisters;
    BSTArray<UnknownSink140cd2830*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140cd2830* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140cd2830::BSTEventSource_Notify_2(const UnknownEvent140cd2830* event)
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
}   // namespace f4m_140cd2830

// @f4 0x140cd2b20
// BSTEventSource<RadioManager::PipboyRadioTuningEvent>::Notify   bstevent.h:207
namespace f4m_140cd2b30 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140cd2b30Functor {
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
        Unknown140cd2b30Functor functor;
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

class UnknownEvent140cd2b30;
class Unknown140cd2b30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140cd2b30 {
public:
    virtual ~UnknownSink140cd2b30();
    virtual int ProcessEvent(const UnknownEvent140cd2b30* event, Unknown140cd2b30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140cd2b30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140cd2b30*> sinks;
    BSTArray<UnknownSink140cd2b30*> pendingRegisters;
    BSTArray<UnknownSink140cd2b30*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140cd2b30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140cd2b30::BSTEventSource_Notify(const UnknownEvent140cd2b30* event)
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
}   // namespace f4m_140cd2b30

// @f4 0x140cd2e20
// BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent>::Notify   bstevent.h:207
namespace f4m_140cd2e30 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140cd2e30Functor {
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
        Unknown140cd2e30Functor functor;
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

class UnknownEvent140cd2e30;
class Unknown140cd2e30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140cd2e30 {
public:
    virtual ~UnknownSink140cd2e30();
    virtual int ProcessEvent(const UnknownEvent140cd2e30* event, Unknown140cd2e30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140cd2e30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140cd2e30*> sinks;
    BSTArray<UnknownSink140cd2e30*> pendingRegisters;
    BSTArray<UnknownSink140cd2e30*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140cd2e30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140cd2e30::BSTEventSource_Notify_3(const UnknownEvent140cd2e30* event)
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
}   // namespace f4m_140cd2e30

// @f4 0x140cd3190
// `anonymous namespace'::LoadGameListener::ProcessEvent   radiomanager.cpp:666
namespace f4m_140cd31a0 {
enum BSEventNotifyControl : int
{
    BSEventNotifyControl_Continue = 0
};

struct TESLoadGameEvent
{
};

// The cell a reference is in; this accessor is inlined at its call.
inline TESObjectCELL* GetParentCell(const TESObjectREFR* a_ref)
{
    return a_ref->pParentCell;
}

// The player.
class PlayerCharacter : public Actor
{
};

template <class T, template <class> class P> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <> class BSTSmartPointer<PlayerCharacter, BSTSmartPointerIntrusiveRefCount>
{
public:
    operator bool() const { return pPtr != nullptr; }
    PlayerCharacter* GetPtr() const { return pPtr; }

    PlayerCharacter* pPtr;          // 0x00
};

extern BSTSmartPointer<PlayerCharacter, BSTSmartPointerIntrusiveRefCount> pPlayer;   // the player

extern BSReadWriteLock DAT_145a6d678;      // RadioStateLock

// The radio transmitters, keyed by their reference.
struct TransmitterTable
{
};

extern TransmitterTable DAT_1437895d8;

// One transmitter of the player's new cell.
struct LoadGameFunctor
{
    void operator()() const;
};

// src: PC_PDB_2019 0x141b109b0
void BSReadWriteLock_LockForWrite(BSReadWriteLock* a_lock);            // BSReadWriteLock::LockForWrite

// src: PC_PDB_2019 0x141b10c00
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* a_lock);            // BSReadWriteLock::UnlockWrite

// src: PC_PDB_2019 0x140cc57a0
void UpdateInteriorReception_f(TESObjectCELL* a_cell);              // UpdateInteriorReception

// src: PC_PDB_2019 0x140cca880
void BSTScatterTableBase_ForEachImpl_16(const TransmitterTable& a_table, const LoadGameFunctor& a_functor);   // ForEachImpl

// A sink that reacts to a loaded game.
class LoadGameListener : public BSTEventSink<TESLoadGameEvent>
{
public:
    // src: PC_PDB_2019 0x140cd31a0
    virtual BSEventNotifyControl ProcessEvent(const TESLoadGameEvent& a_event, BSTEventSource<TESLoadGameEvent>* a_source);
};

// src: PC_PDB_2019 0x140cd31a0
BSEventNotifyControl LoadGameListener::ProcessEvent(const TESLoadGameEvent& a_event, BSTEventSource<TESLoadGameEvent>* a_source)
{
    BSReadWriteLock_LockForWrite(&DAT_145a6d678);
    TESObjectCELL* cell = pPlayer ? GetParentCell(pPlayer.GetPtr()) : nullptr;
    if (cell)
    {
        UpdateInteriorReception_f(cell);
    }
    LoadGameFunctor functor;
    BSTScatterTableBase_ForEachImpl_16(DAT_1437895d8, functor);
    BSReadWriteLock_UnlockWrite(&DAT_145a6d678);
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140cd31a0

// @f4 0x140cd31f0
// `anonymous namespace'::PlayerCellListener::ProcessEvent   radiomanager.cpp:645
namespace f4m_140cd3200 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

// src: PC_PDB_2019 (TESForm; only the form type is used here)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID) throw();

    uint8_t GetFormType() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1a); }
};

class TESObjectCELL;

// src: PC_PDB_2019 (BGSActorCellEvent)
struct BGSActorCellEvent
{
    enum CELL_EVENT_TYPE
    {
        kEnter = 0,
        kLeave = 1
    };

    unsigned int uiActorID;    // 00 (BGSActorEvent)
    unsigned int uiCellID;     // 04
    CELL_EVENT_TYPE eType;     // 08
};

template <class Event>
class BSTEventSource;

// src: PC_PDB_2019 (BSTEventSink<T>)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& akEvent, BSTEventSource<Event>* apSource) = 0;
};

namespace
{
    // The cell form type.
    const uint8_t kFormType_CELL = 0x3f;

    // Recomputes the radio reception for an interior cell.  src: PC_PDB_2019
    void UpdateInteriorReception_f(TESObjectCELL* apCell) throw();

    // src: PC_PDB_2019 (`anonymous namespace'::PlayerCellListener in RadioManager.cpp)
    class PlayerCellListener : public BSTEventSink<BGSActorCellEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& akEvent, BSTEventSource<BGSActorCellEvent>* apSource);
    };

    // src: PC_PDB_2019 0x140cd3200
    BSEventNotifyControl PlayerCellListener::ProcessEvent(const BGSActorCellEvent& akEvent, BSTEventSource<BGSActorCellEvent>*)
    {
        MemoryContextScope scope(0x2f);
        if (akEvent.eType == BGSActorCellEvent::kEnter)
        {
            TESForm* pForm = TESForm::GetFormByNumericID(akEvent.uiCellID);
            if (pForm && pForm->GetFormType() == kFormType_CELL)
                UpdateInteriorReception_f(reinterpret_cast<TESObjectCELL*>(pForm));
        }
        return BSEventNotifyControl_Continue;
    }
}
}   // namespace f4m_140cd3200

// @f4 0x140cd3250
// `anonymous namespace'::WorkshopListener::ProcessEvent   radiomanager.cpp:707
namespace f4m_140cd3260 {
void TESObjectREFR_MakeTransmitterRepeater(char*, uint32_t, float, float, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t WorkshopListener_ProcessEvent(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x8));
    TESObjectREFR_MakeTransmitterRepeater(value1, 0, 0.0f, 0.0f, 0x0);
    return 0;
}
}   // namespace f4m_140cd3260

// @f4 0x140cd3290
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:360
namespace f4m_140cd32a0 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140cd32a0

// @f4 0x140cd32f0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1138
namespace f4m_140cd3300 {
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140cd3300

// @f4 0x140cd3610
// BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>::RegisterSink   bstevent.h:131
namespace f4m_140cd3620 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140cd3620

// @f4 0x140cd37c0
// BSTEventSource<RadioManager::PipboyRadioTuningEvent>::RegisterSink   bstevent.h:131
namespace f4m_140cd37d0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_3(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140cd37d0

// @f4 0x140cd3970
// BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent>::RegisterSink   bstevent.h:131
namespace f4m_140cd3980 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140cd3980

// @f4 0x140cd3b20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:916
namespace f4m_140cd3b30 {
class HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void* MemoryManager_Allocate(HeapManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);

struct ScatterEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterEntry* sentinel;
    void* allocatorPad;
    ScatterEntry* entries;

    bool BSTScatterTableKernel_SetAt_9(ScatterEntry* table, uint32_t hash, ScatterEntry* entry);
    void BSTScatterTableBase_Rehash_3();
};

// Doubles the table (eight slots when empty) and re-inserts every used entry.
void ScatterTable::BSTScatterTableBase_Rehash_3()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));

    capacity = newCapacity;
    free = newCapacity;
    entries = newEntries;
    good = newCapacity;

    if (newEntries && newCapacity) {
        ScatterEntry* entry = newEntries;
        uint32_t remaining = newCapacity;
        do {
            entry->next = 0;
            ++entry;
        } while (--remaining);
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_9(entries, hash, entry);
            }
            ++entry;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140cd3b30

// @f4 0x140cd3c30
// BSTScatterTableBase<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTableD   bstscattertable.h:916
namespace f4m_140cd3c40 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140cd3c40
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140cd3c40* next;
};

struct Table_FUN_140cd3c40
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140cd3c40* entries;
};

void BSTScatterTableKernel_SetAt_10(Table_FUN_140cd3c40* table, Entry_FUN_140cd3c40* entries, unsigned int hash, Entry_FUN_140cd3c40* source);

void BSTScatterTableBase_Rehash_4(Table_FUN_140cd3c40* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140cd3c40* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140cd3c40* entries = (Entry_FUN_140cd3c40*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140cd3c40), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140cd3c40* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_10(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140cd3c40

// @f4 0x140cd3d40
// BSTScatterTableBase<BSTScatterTableTraits<float,float,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,float,BSTSetKeyValuePolicy> >   bstscattertable.h:916
namespace f4m_140cd3d50 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140cd3d50
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140cd3d50* next;
};

struct Table_FUN_140cd3d50
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140cd3d50* entries;
};

void BSTScatterTableKernel_SetAt_11(Table_FUN_140cd3d50* table, Entry_FUN_140cd3d50* entries, unsigned int hash, Entry_FUN_140cd3d50* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_140cd3d50* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140cd3d50* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140cd3d50* entries = (Entry_FUN_140cd3d50*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140cd3d50), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140cd3d50* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_11(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140cd3d50

// @f4 0x140cd3e50
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPoli   bstscattertable.h:916
namespace f4m_140cd3e60 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_12(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_5();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_5() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_12(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cd3e60

// @f4 0x140cd3f60
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:916
namespace f4m_140cd3f70 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_13(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_13(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cd3f70

// @f4 0x140cd4070
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:916
namespace f4m_140cd4080 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_14(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_6();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_6() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_14(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cd4080

// @f4 0x140cd4180
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:916
namespace f4m_140cd4190 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_15(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_7();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_7() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_15(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cd4190

// @f4 0x140cd4290
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:916
namespace f4m_140cd42a0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140cd42a0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    void* value2;
    Entry_FUN_140cd42a0* next;
};

struct Table_FUN_140cd42a0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140cd42a0* entries;
};

void BSTScatterTableKernel_SetAt_16(Table_FUN_140cd42a0* table, Entry_FUN_140cd42a0* entries, unsigned int hash, Entry_FUN_140cd42a0* source);

void BSTScatterTableBase_Rehash_8(Table_FUN_140cd42a0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140cd42a0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140cd42a0* entries = (Entry_FUN_140cd42a0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140cd42a0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140cd42a0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_16(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140cd42a0

// @f4 0x140cd43a0
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::RangeInfo,256>::Release   radiomanager.cpp:148
namespace f4m_140cd43b0 {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// A reference-counted object hanging off each pool slot.  src: reasoned name
struct RefCounted {
    long refs;  // +0x00
};

// Destroys a reference-counted object.  src: reasoned name
extern "C" void BSActorPathingMessageQueue_scalar_deleting_destructor(RefCounted* object, int flags);

// The arena pool: inline slots, the slot bitmap and the live count.
// src: reasoned name
struct Pool {
    char slots[0x3FC0];      // +0x0000
    char tail[0x40];         // +0x3FC0 (last slot / sentinel)
    uint8_t bitmap[0x20];    // +0x4000
    uint32_t used;           // +0x4020
};

// Frees one 64-byte slot of the arena pool.  src: reasoned name
void StaticObjectCache_Release_2(Pool* pool, char* object)
{
    char* first = reinterpret_cast<char*>(pool);

    if (object >= first && object <= first + 0x3FC0)
    {
        RefCounted* ref = *reinterpret_cast<RefCounted**>(object + 0x18);
        if (ref != NULL && _InterlockedDecrement(&ref->refs) == 0)
            BSActorPathingMessageQueue_scalar_deleting_destructor(ref, 1);

        uint32_t index = static_cast<uint32_t>((object - first) >> 6);
        uint8_t bit = static_cast<uint8_t>(index & 7);
        index >>= 3;
        uint8_t mask = static_cast<uint8_t>(1u << (7 - static_cast<unsigned>(bit)));
        pool->bitmap[index] &= static_cast<uint8_t>(~mask);
    }
    else
    {
        if (object != NULL)
        {
            RefCounted* ref = *reinterpret_cast<RefCounted**>(object + 0x18);
            if (ref != NULL && _InterlockedDecrement(&ref->refs) == 0)
                BSActorPathingMessageQueue_scalar_deleting_destructor(ref, 1);

            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)DAT_1438cc980)->Deallocate(object, false);
        }

        --pool->used;
    }
}
}   // namespace f4m_140cd43b0

// @f4 0x140cd4480
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::ReceiverData,64>::Release   radiomanager.cpp:148
namespace f4m_140cd4490 {
struct Item96 {
    uint64_t pad00;
    uint8_t sub08[0x58];
};

extern "C" void ReceiverData_ClearRangeMap(Item96* item);
extern "C" void BSTScatterTableBase_dtor_4(void* sub);

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, uint32_t* state);
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* ptr, bool aligned);
};

struct Pool96 {
    Item96 items[64];
    uint8_t bitmap[8];
    int32_t overflowCount;
};

void StaticObjectCache_Release_4(Pool96* self, Item96* item) {
    if (item >= &self->items[0] && item <= &self->items[63]) {
        ReceiverData_ClearRangeMap(item);
        BSTScatterTableBase_dtor_4(item->sub08);
        uint32_t idx = static_cast<uint32_t>(item - &self->items[0]);
        uint8_t bit = static_cast<uint8_t>(idx) & 7;
        idx >>= 3;
        uint8_t mask = static_cast<uint8_t>(1 << (7 - bit));
        self->bitmap[idx] &= static_cast<uint8_t>(~mask);
        return;
    }
    if (item) {
        ReceiverData_ClearRangeMap(item);
        BSTScatterTableBase_dtor_4(item->sub08);
        MemoryManager::GetSingleton()->Deallocate(item, false);
    }
    --self->overflowCount;
}
}   // namespace f4m_140cd4490

// @f4 0x140cd4560
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::RepeaterData,16>::Release   radiomanager.cpp:148
namespace f4m_140cd4570 {
// A destruction helper for the small table embedded in each pool block.
extern "C" void BSTScatterTableBase_dtor_8(void* table);
extern "C" void MemoryManager_UpdateInitState(void* once, void* state);

extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;

// Small table embedded in every pool block, starting at offset 8.
struct BlockTable
{
    unsigned char m_bytes[0x28];
};

// One block of the pool.
struct PoolBlock
{
    unsigned char m_header[8];  // 0x00
    BlockTable m_table;         // 0x08
};

// A pool of fixed blocks: sixteen inline blocks plus a bitmap that records
// which inline slots are in use.
struct BlockPool
{
    PoolBlock m_blocks[16];    // 0x000
    unsigned char m_used[2];   // 0x300
    unsigned int m_heapCount;  // 0x304
};

// Releases a block back to the pool: inline blocks only clear their bit, heap
// blocks go back to the memory manager first.
void StaticObjectCache_Release_5(BlockPool* self, PoolBlock* block)
{
    if (block >= self->m_blocks && block <= &self->m_blocks[15])
    {
        BSTScatterTableBase_dtor_8(&block->m_table);
        unsigned int index = (unsigned int)(((char*)block - (char*)self) / 0x30);
        unsigned char bit = (unsigned char)index;
        bit &= 7;
        index >>= 3;
        self->m_used[index] &= (unsigned char)~(1 << (7 - bit));
    }
    else
    {
        if (block)
        {
            BSTScatterTableBase_dtor_8(&block->m_table);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(block, false);
        }
        --self->m_heapCount;
    }
}
}   // namespace f4m_140cd4570

// @f4 0x140cd4630
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::SceneChannel,32>::Release   radiomanager.cpp:148
namespace f4m_140cd4640 {
class MemoryManager {
    friend void FreeObject(void* p);
protected:
    static void UpdateInitState(char* manager, unsigned int* state);
public:
    void Deallocate(void* block, bool aligned);
};
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

void BSTScatterTableBase_KillTable(void* member, void* result, bool flag);
void BSTScatterTableBase_dtor(void* member);

// The anonymous-namespace scene channel (0x40 bytes); its destructor tears down the member at +8.
struct SceneChannel {
    uint64_t unk00;
    struct Member {
        ~Member() { uint64_t result; BSTScatterTableBase_KillTable(this, &result, true); BSTScatterTableBase_dtor(this); }
        uint8_t data[0x38];
    } member;
};

__forceinline void FreeObject(void* p)
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(p, false);
}

struct StaticObjectCache_SceneChannel_32 {
    struct BitPos { uint32_t byteIndex; uint8_t bit; };
    void ClearBit(uint32_t index) {
        BitPos p; p.bit = (uint8_t)index & 7; p.byteIndex = index >> 3;
        used[p.byteIndex] &= ~(uint8_t)(1 << (7 - p.bit));
    }
    void Release(SceneChannel* apObject);

    SceneChannel objects[32];
    uint8_t used[4];
    int32_t count;
};

// src: PC_PDB_2019 0x140cd4640 (`anonymous namespace'::StaticObjectCache<SceneChannel,32>::Release; the namespace hash cannot be reproduced)
void StaticObjectCache_SceneChannel_32::Release(SceneChannel* apObject)
{
    if (apObject >= objects && apObject <= &objects[31]) {
        apObject->~SceneChannel();
        ClearBit((uint32_t)(apObject - objects));
    } else {
        if (apObject) {
            apObject->~SceneChannel();
            FreeObject(apObject);
        }
        --count;
    }
}
}   // namespace f4m_140cd4640

// @f4 0x140cd4710
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::TransmitterData,64>::Release   radiomanager.cpp:148
namespace f4m_140cd4720 {
struct Item64 {
    uint8_t data[0x40];
};

extern "C" void TransmitterData_dtor(Item64* item);

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, uint32_t* state);
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* ptr, bool aligned);
};

struct Pool64 {
    Item64 items[64];
    uint8_t bitmap[8];
    int32_t overflowCount;
};

void StaticObjectCache_Release_3(Pool64* self, Item64* item) {
    if (item >= &self->items[0] && item <= &self->items[63]) {
        TransmitterData_dtor(item);
        uint32_t idx = static_cast<uint32_t>(item - &self->items[0]);
        uint8_t bit = static_cast<uint8_t>(idx) & 7;
        idx >>= 3;
        uint8_t mask = static_cast<uint8_t>(1 << (7 - bit));
        self->bitmap[idx] &= static_cast<uint8_t>(~mask);
        return;
    }
    if (item) {
        TransmitterData_dtor(item);
        MemoryManager::GetSingleton()->Deallocate(item, false);
    }
    --self->overflowCount;
}
}   // namespace f4m_140cd4720

// @f4 0x140cd47c0
// BSTHashMapBase<BSTHashMapTraits<float,int,BSTDefaultScatterTable<float,int> > >::Remove   bsthashmap.h:238
namespace f4m_140cd47d0 {
struct UnkMap_140cd47d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140cd47d0
{
    uint64_t unk00;
    UnkMap_140cd47d0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_4(UnkMap_140cd47d0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_140cd47d0* a_this, const uint32_t* a_key)
{
    UnkMap_140cd47d0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_4(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140cd47d0

// @f4 0x140cd4810
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPoin   bsthashmap.h:238
namespace f4m_140cd4820 {
struct UnkMap_140cd4820
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140cd4820
{
    uint64_t unk00;
    UnkMap_140cd4820 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_140cd4820* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_2(UnkOwner_140cd4820* a_this, const uint32_t* a_key)
{
    UnkMap_140cd4820* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140cd4820

// @f4 0x140cd4860
// BSTScatterTableKernel<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTabl   bstscattertable.h:691
namespace f4m_140cd4870 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_4(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_4(table, entries, count, key, &removed);
}
}   // namespace f4m_140cd4870

// @f4 0x140cd4880
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:691
namespace f4m_140cd4890 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_3(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(table, entries, count, key, &removed);
}
}   // namespace f4m_140cd4890

// @f4 0x140cd48a0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTDefaultScatterTable<unsigned int,`anonymous namespace'::SceneChannel *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140cd48b0 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140cd48b0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140cd48b0
{
	void*           vtbl;   // 00
	Table_140cd48b0 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_140cd48b0::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_140cd48b0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd48b0

// @f4 0x140cd4900
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointer   bsthashmap.h:228
namespace f4m_140cd4910 {
// BSTHashMapBase_RemoveAt_2: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140cd4910
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_5(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140cd4910
{
	void*           vtbl;   // 00
	Table_140cd4910 table;  // 08

	void BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value);
};
void Owner_140cd4910::BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value)
{
	Table_140cd4910* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_5(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd4910

// @f4 0x140cd4960
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntyped   bsthashmap.h:228
namespace f4m_140cd4970 {
// BSTHashMapBase_RemoveAt_3: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140cd4970
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140cd4970
{
	void*           vtbl;   // 00
	Table_140cd4970 table;  // 08

	void BSTHashMapBase_RemoveAt_3(const uint32_t& a_key, void* a_value);
};
void Owner_140cd4970::BSTHashMapBase_RemoveAt_3(const uint32_t& a_key, void* a_value)
{
	Table_140cd4970* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd4970

// @f4 0x140cd49c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:681
namespace f4m_140cd49d0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_2(a, b, c, d, &value);
}
}   // namespace f4m_140cd49d0

// @f4 0x140cd49f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:681
namespace f4m_140cd4a00 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_5(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_5(a, b, c, d, &value);
}
}   // namespace f4m_140cd4a00

// @f4 0x140cd4a20
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:681
namespace f4m_140cd4a30 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_3(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140cd4a30

// @f4 0x140cd4a50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:1442
namespace f4m_140cd4a60 {
struct HashEntry {
    uint32_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t field_0c;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator {
    HashEntry* current;
    HashEntry* end;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, int flags);

static bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry at a position of a chained hash table and returns the next occupied position.
HashIterator* BSTScatterTableBase_RemoveAtImpl(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* link = entry->next;
        if (link) {
            if (link == table->sentinel) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                HashEntry* slot = &table->entries[(table->capacity - 1) & hash];
                if (slot != entry) {
                    while (slot->next != entry)
                        slot = slot->next;
                    slot->next = table->sentinel;
                }
                link = entry;
                ++entry;
            } else {
                entry->key = link->key;
                entry->value = link->value;
                entry->next = link->next;
                if (link < entry)
                    ++entry;
            }
            link->next = 0;
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* end = position->end;
    result->current = entry;
    result->end = end;
    return result;
}
}   // namespace f4m_140cd4a60

// @f4 0x140cd4b50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:1150
namespace f4m_140cd4b60 {
// BSTScatterTableBase_RemoveAtImpl_2: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cd4b60
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_2(const uint32_t& a_key, void* a_value);
};

void Table_140cd4b60::BSTScatterTableBase_RemoveAtImpl_2(const uint32_t& a_key, void* a_value)
{
	Table_140cd4b60* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd4b60

// @f4 0x140cd4bb0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1150
namespace f4m_140cd4bc0 {
// BSTScatterTableBase_RemoveAtImpl_3: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cd4bc0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_5(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_3(const uint32_t& a_key, void* a_value);
};

void Table_140cd4bc0::BSTScatterTableBase_RemoveAtImpl_3(const uint32_t& a_key, void* a_value)
{
	Table_140cd4bc0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_5(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd4bc0

// @f4 0x140cd4c10
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1442
namespace f4m_140cd4c20 {
extern "C" {
    void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct Entry_140cd4c20 {
    uint32_t key;
    uint32_t v0;
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t pad14;
    Entry_140cd4c20* next;
};

struct Iter_140cd4c20 {
    Entry_140cd4c20* cur;
    Entry_140cd4c20* end;
    __forceinline Iter_140cd4c20(Entry_140cd4c20* c, Entry_140cd4c20* e) : cur(c), end(e) {}
};

struct Table_140cd4c20 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_140cd4c20* sentinel;
    uint64_t pad18;
    Entry_140cd4c20* entries;

    // Removes the scatter-table entry at the given iterator and returns the next valid iterator.
    // src: PC_PDB_2019 0x140cd4c20
    Iter_140cd4c20 RemoveAtImpl(const Iter_140cd4c20& it);
};

Iter_140cd4c20 Table_140cd4c20::RemoveAtImpl(const Iter_140cd4c20& it) {
    Entry_140cd4c20* cur = it.cur;
    if (cur) {
        Entry_140cd4c20* next = cur->next;
        if (next) {
            Entry_140cd4c20* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, cur->key, 0);
                Entry_140cd4c20* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    while (bucket->next != cur) {
                        bucket = bucket->next;
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                cur->key = next->key;
                cur->v0 = next->v0;
                cur->v1 = next->v1;
                cur->v2 = next->v2;
                cur->v3 = next->v3;
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            ++freeCount;
        }
        Entry_140cd4c20* end = it.end;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    return Iter_140cd4c20(cur, it.end);
}
}   // namespace f4m_140cd4c20

// @f4 0x140cd4d20
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1150
namespace f4m_140cd4d30 {
// BSTScatterTableBase_RemoveAtImpl_4: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cd4d30
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_4(const uint32_t& a_key, void* a_value);
};

void Table_140cd4d30::BSTScatterTableBase_RemoveAtImpl_4(const uint32_t& a_key, void* a_value)
{
	Table_140cd4d30* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd4d30

// @f4 0x140cd4d80
// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140cd4d90 {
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
}   // namespace f4m_140cd4d90

// @f4 0x140cd4de0
// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140cd4df0 {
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
}   // namespace f4m_140cd4df0

// @f4 0x140cd4e40
// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140cd4e50 {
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
}   // namespace f4m_140cd4e50

// @f4 0x140cd4ea0
// BSTScatterTableBase<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTableD   bstscattertable.h:1159
namespace f4m_140cd4eb0 {
struct UnkMap_140cd4eb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_4(UnkMap_140cd4eb0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_140cd4eb0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_4(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140cd4eb0

// @f4 0x140cd4ef0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1159
namespace f4m_140cd4f00 {
struct UnkMap_140cd4f00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_140cd4f00* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_2(UnkMap_140cd4f00* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140cd4f00

// @f4 0x140cd4ff0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:370
namespace f4m_140cd5000 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140cd5000

// @f4 0x140cd5140
// BSTScatterTableKernel<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTabl   bstscattertable.h:370
namespace f4m_140cd5150 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_10(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140cd5150

// @f4 0x140cd52d0
// BSTScatterTableKernel<BSTScatterTableTraits<float,float,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,float,BSTSetKeyValuePolicy>   bstscattertable.h:370
namespace f4m_140cd52e0 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_11(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140cd52e0

// @f4 0x140cd5460
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:370
namespace f4m_140cd5470 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_12(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140cd5470

// @f4 0x140cd55b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:370
namespace f4m_140cd55c0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_13(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_6(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140cd55c0

// @f4 0x140cd5700
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:370
namespace f4m_140cd5710 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_7(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_14(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_7(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140cd5710

// @f4 0x140cd5850
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:370
namespace f4m_140cd5860 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_8(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_15(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_8(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140cd5860

// @f4 0x140cd59a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:370
namespace f4m_140cd59b0 {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_16(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140cd59b0

// @f4 0x140cd5b30
// BSTScatterTableBase<BSTScatterTableTraits<float,float,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,float,BSTSetKeyValuePolicy> >   bstscattertable.h:1120
namespace f4m_140cd5b40 {
// src: PC_PDB_2019 0x140cd5b40

extern "C" void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);
extern "C" int BSTScatterTableKernel_SetAtIfNotPresent(void* self, void* table, uint32_t crc, const float& key, const float& value, void* functor);
extern "C" void BSTScatterTableBase_Rehash_2(void* self);

struct NoOpFunctor { };
struct Table { uint8_t pad[0x20]; void* entries; };

bool SetAtIfNotPresent(Table* self, const float& key, const float& value)
{
    uint32_t crcRaw;
    BSCRC32_GenerateCRC(crcRaw, *(const uint32_t*)&key, 0);
    uint32_t crc = crcRaw;
    NoOpFunctor functor;
    int result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->entries, crc, key, value, &functor);
    while (result == 0) {
        BSTScatterTableBase_Rehash_2(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->entries, crc, key, value, &functor);
    }
    return result == 1;
}
}   // namespace f4m_140cd5b40

// @f4 0x140cd5bd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SceneChannel *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:1077
namespace f4m_140cd5be0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cd5be0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_140cd5be0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_140cd5be0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_10(HashMap_140cd5be0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_140cd5be0

// @f4 0x140cd5c60
// BSTScatterTableBase<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTableD   bstscattertable.h:1077
namespace f4m_140cd5c70 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cd5c70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_140cd5c70* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_4(HashMap_140cd5c70* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_11(HashMap_140cd5c70* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_4(map);
    }
}
}   // namespace f4m_140cd5c70

// @f4 0x140cd5cf0
// BSTScatterTableBase<BSTScatterTableTraits<float,float,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,float,BSTSetKeyValuePolicy> >   bstscattertable.h:1077
namespace f4m_140cd5d00 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cd5d00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140cd5d00* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_140cd5d00* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_9(HashMap_140cd5d00* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_140cd5d00

// @f4 0x140cd5d80
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RangeInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPoli   bstscattertable.h:1077
namespace f4m_140cd5d90 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cd5d90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(HashMap_140cd5d90* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_5(HashMap_140cd5d90* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_12(HashMap_140cd5d90* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_5(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_5(map);
    }
}
}   // namespace f4m_140cd5d90

// @f4 0x140cd5e10
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::ReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1077
namespace f4m_140cd5e20 {
// Callee declarations
unsigned int __fastcall BSCRC32_GenerateCRC(unsigned int* crcOut, unsigned int data, unsigned int seed);
bool __fastcall BSTScatterTableKernel_SetAt(void* thisPtr, void* pTable, unsigned int crc, const void* aKey, void* aValue, void* pFunctor);
void __fastcall BSTScatterTableBase_Rehash(void* thisPtr);

// Minimal struct for the scatter table base (pTable at offset 0x20)
struct ScatterTableBase {
    char pad[0x20];
    void* pTable;
};

// Empty functor for SetAt
struct NoOpFunctor {};

bool __fastcall BSTScatterTableBase_SetAtImpl_13(ScatterTableBase* thisPtr, const void* aKey, void* aValue)
{
    NoOpFunctor functor;
    unsigned int aiCRC;
    BSCRC32_GenerateCRC(&aiCRC, *(unsigned int*)aKey, 0);
    unsigned int v6 = aiCRC;
    bool result = BSTScatterTableKernel_SetAt(thisPtr, thisPtr->pTable, aiCRC, aKey, aValue, &functor);
    for (; !result; result = BSTScatterTableKernel_SetAt(thisPtr, thisPtr->pTable, v6, aKey, aValue, &functor)) {
        BSTScatterTableBase_Rehash(thisPtr);
    }
    return result;
}
}   // namespace f4m_140cd5e20

// @f4 0x140cd5ea0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::RepeaterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1077
namespace f4m_140cd5eb0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cd5eb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_140cd5eb0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_6(HashMap_140cd5eb0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_14(HashMap_140cd5eb0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_6(map);
    }
}
}   // namespace f4m_140cd5eb0

// @f4 0x140cd5f30
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::TransmitterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1077
namespace f4m_140cd5f40 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cd5f40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_7(HashMap_140cd5f40* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_7(HashMap_140cd5f40* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_15(HashMap_140cd5f40* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_7(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_7(map);
    }
}
}   // namespace f4m_140cd5f40

// @f4 0x140cd5fc0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,`anonymous namespace'::SceneChannel::Handles,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1077
namespace f4m_140cd5fd0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cd5fd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_8(HashMap_140cd5fd0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_8(HashMap_140cd5fd0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_16(HashMap_140cd5fd0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_8(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_8(map);
    }
}
}   // namespace f4m_140cd5fd0

// @f4 0x140cd6330
// BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140cd6340 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140cd6340

// @f4 0x140cd64d0
// BSTEventSource<RadioManager::PipboyRadioTuningEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140cd64e0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_3(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_3(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140cd64e0

// @f4 0x140cd6670
// BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140cd6680 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_3(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140cd6680

// @f4 0x142a9b8b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9b8c0 {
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
}   // namespace f4m_142a9b8c0

// @f4 0x142a9b8e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9b8f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9b8f0

// @f4 0x142a9b8f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9b900 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9b900

// @f4 0x142a9b900
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a9b910 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9b910

// @f4 0x142a9b910
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9b920 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9b920

// @f4 0x142a9b920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9b930 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9b930

// @f4 0x142a9b930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a9b940 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a9b940

// @f4 0x142a9b940
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9b950 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a9b950

// @f4 0x142a9b950
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9b960 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9b960

// @f4 0x142a9b970
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9b980 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9b980

// @f4 0x142a9b990
// `anonymous namespace'::`dynamic initializer for 'DiscoveredFreqs''   radiomanager.cpp:358
namespace f4m_142a9b9a0 {
void destroy_DiscoveredFreqs();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_DiscoveredFreqs()
{
    atexit_f(destroy_DiscoveredFreqs);
}
}   // namespace f4m_142a9b9a0

// @f4 0x142a9b9a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9b9b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9b9b0

// @f4 0x142a9b9b0
// `anonymous namespace'::`dynamic initializer for 'PipboyFrequencyDetectionEventSource''   radiomanager.cpp:364
namespace f4m_142a9b9c0 {
extern void *volatile DAT_145a731d0;
extern volatile uint32_t DAT_145a731d4;
extern char DAT_145a731d8;
extern char DAT_145a731e8;
extern char DAT_145a731f0;
extern char DAT_145a73200;
extern char DAT_145a73208;
extern char DAT_145a73218;
extern bool DAT_145a73220;
extern char destroy_PipboyFrequencyDetectionEventSource;

void BSTArrayHeapAllocator_ctor(void *object);
void BSTArrayBase_ctor(void *object);
void atexit_f(void *object);

// src: reasoned name: initializes a group of global engine objects.
void InitializeGlobalObjects() {
  DAT_145a731d4 = 0;
  (void)DAT_145a731d0;
  BSTArrayHeapAllocator_ctor(&DAT_145a731d8);
  BSTArrayBase_ctor(&DAT_145a731e8);
  BSTArrayHeapAllocator_ctor(&DAT_145a731f0);
  BSTArrayBase_ctor(&DAT_145a73200);
  BSTArrayHeapAllocator_ctor(&DAT_145a73208);
  BSTArrayBase_ctor(&DAT_145a73218);
  DAT_145a73220 = false;
  atexit_f(&destroy_PipboyFrequencyDetectionEventSource);
}
}   // namespace f4m_142a9b9c0

// @f4 0x142a9ba30
// `anonymous namespace'::`dynamic initializer for 'PipboyRadioTuningEventSource''   radiomanager.cpp:366
namespace f4m_142a9ba40 {
extern void *volatile DAT_145a73290;
extern volatile uint32_t DAT_145a73294;
extern char DAT_145a73298;
extern char DAT_145a732a8;
extern char DAT_145a732b0;
extern char DAT_145a732c0;
extern char DAT_145a732c8;
extern char DAT_145a732d8;
extern bool DAT_145a732e0;
extern char destroy_PipboyRadioTuningEventSource;

void BSTArrayHeapAllocator_ctor(void *object);
void BSTArrayBase_ctor(void *object);
void atexit_f(void *object);

// src: reasoned name: initializes a group of global engine objects.
void init_PipboyRadioTuningEventSource() {
  DAT_145a73294 = 0;
  (void)DAT_145a73290;
  BSTArrayHeapAllocator_ctor(&DAT_145a73298);
  BSTArrayBase_ctor(&DAT_145a732a8);
  BSTArrayHeapAllocator_ctor(&DAT_145a732b0);
  BSTArrayBase_ctor(&DAT_145a732c0);
  BSTArrayHeapAllocator_ctor(&DAT_145a732c8);
  BSTArrayBase_ctor(&DAT_145a732d8);
  DAT_145a732e0 = false;
  atexit_f(&destroy_PipboyRadioTuningEventSource);
}
}   // namespace f4m_142a9ba40

// @f4 0x142a9bab0
// `anonymous namespace'::`dynamic initializer for 'PipboyTransmitterDetectionEventSource''   radiomanager.cpp:365
namespace f4m_142a9bac0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

struct ArrayPair_142a9bac0
{
    BSTArrayHeapAllocator_FUN_141b10fd0 allocator;
    BSTArrayBase_FUN_141b10d00 base;
};

struct Container_142a9bac0
{
    union {
        volatile uint64_t word;
        BSSpinLock lock;        // 0x00
    };
    ArrayPair_142a9bac0 a;      // 0x08
    ArrayPair_142a9bac0 b;      // 0x20
    ArrayPair_142a9bac0 c;      // 0x38
    bool flag;                  // 0x50
};

extern Container_142a9bac0 DAT_145a73230;
void destroy_PipboyTransmitterDetectionEventSource();
int atexit_f(void (*function)());

void init_PipboyTransmitterDetectionEventSource()
{
    Container_142a9bac0* p = &DAT_145a73230;
    p->lock.lockCount = 0;
    (void)p->word;
    new (&p->a) ArrayPair_142a9bac0();
    new (&p->b) ArrayPair_142a9bac0();
    new (&p->c) ArrayPair_142a9bac0();
    p->flag = false;
    atexit_f(destroy_PipboyTransmitterDetectionEventSource);
}
}   // namespace f4m_142a9bac0

// @f4 0x142a9bb30
// `anonymous namespace'::`dynamic initializer for 'PlayerFreqsMap''   radiomanager.cpp:356
namespace f4m_142a9bb40 {
void destroy_PlayerFreqsMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_PlayerFreqsMap()
{
    atexit_f(destroy_PlayerFreqsMap);
}
}   // namespace f4m_142a9bb40

// @f4 0x142a9bb40
// `anonymous namespace'::`dynamic initializer for 'RadioStateLock''   radiomanager.cpp:353
namespace f4m_142a9bb50 {
extern unsigned char DAT_145a6d678[];
void BSReadWriteLock_ctor(void*);

void init_RadioStateLock()
{
    BSReadWriteLock_ctor(DAT_145a6d678);
}
}   // namespace f4m_142a9bb50

// @f4 0x142a9bb50
// `anonymous namespace'::`dynamic initializer for 'RangeInfoCache''   radiomanager.cpp:349
namespace f4m_142a9bb60 {
extern unsigned char DAT_145a6d680[];
void StaticObjectCache_ctor_4(void*);
void atexit_f(void (*)());
void destroy_RangeInfoCache();

void init_RangeInfoCache()
{
    StaticObjectCache_ctor_4(DAT_145a6d680);
    atexit_f(destroy_RangeInfoCache);
}
}   // namespace f4m_142a9bb60

// @f4 0x142a9bb70
// `anonymous namespace'::`dynamic initializer for 'ReceiverDataCache''   radiomanager.cpp:350
namespace f4m_142a9bb80 {
// src: PC_PDB_2019 0x142a9bb80
// `anonymous namespace'::`dynamic initializer for 'ReceiverDataCache'' (RadioManager.cpp)

extern const unsigned int DAT_1437896e8;   // deadbeef
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_hNull;   // the player's reference handle
extern "C" int atexit(void (*)(void));
extern void destroy_ReceiverDataCache();   // `dynamic atexit destructor for 'ReceiverDataCache''

namespace
{
    // A handle that is copy-constructed from another handle
    struct RefHandle
    {
        unsigned int iBits;

        RefHandle(unsigned int a_bits) : iBits(a_bits) {}
        RefHandle(const RefHandle& a_other) : iBits(a_other.iBits) {}
        RefHandle& operator=(const RefHandle& a_other)
        {
            iBits = a_other.iBits;
            return *this;
        }
    };

    // The table of sound handles that belong to an object (layout only)
    struct HandleTable
    {
        unsigned int field000;               // 0x08
        unsigned int uiSize;                 // 0x0c
        unsigned int uiPadPow2;              // 0x10
        unsigned int uiGarbageLength;        // 0x14
        const unsigned int* pDeadBeef;       // 0x18 (points at DAT_1437896e8, "deadbeef")
        unsigned char unused020[0x8];
        void** ppEntries;                    // 0x28
    };

    // A radio receiver of the radio system
    struct ReceiverData
    {
        RefHandle handle;                    // 0x00
        unsigned int unused004;
        HandleTable table;                   // 0x08
        int unk030;                          // 0x30 (-1)
        unsigned short unk034;               // 0x34
        RefHandle playerHandle;              // 0x38
        void* unk040;                        // 0x40
        void* unk048;                        // 0x48
        float unk050;                        // 0x50 (1.0)
        float unk054;                        // 0x54 (1.0)
        float unk058;                        // 0x58 (1.0)
        bool unk05c;                         // 0x5c
        unsigned char unused05d[0x3];
    };

    // Fixed pool of radio objects
    template <class T, unsigned int N>
    class StaticObjectCache
    {
    public:
        ~StaticObjectCache()
        {
        }

        T m_entries[N];
        unsigned char m_byInUse[N / 8];      // one bit per entry
        unsigned int m_uiOverflowCount;      // entries allocated beyond the pool
    };
}

extern StaticObjectCache<ReceiverData, 64> DAT_145a716b0;

// Q14: compiler-generated initialization written by hand
void init_ReceiverDataCache()
{
    ReceiverData* pData = DAT_145a716b0.m_entries;
    for (int iIndex = 0x3f; iIndex-- >= 0; )
    {
        pData->table.uiSize = 0;
        pData->table.uiPadPow2 = 0;
        pData->table.uiGarbageLength = 0;
        pData->table.pDeadBeef = &DAT_1437896e8;
        pData->table.ppEntries = nullptr;
        pData->unk030 = -1;
        pData->unk034 = 0;
        pData->playerHandle = RefHandle(BSUntypedPointerHandle_hNull.iBits);
        pData->unk040 = nullptr;
        pData->unk048 = nullptr;
        pData->unk050 = 1.0f;
        pData->unk054 = 1.0f;
        pData->unk058 = 1.0f;
        pData->unk05c = false;
        ++pData;
    }
    memset(DAT_145a716b0.m_byInUse, 0, sizeof(DAT_145a716b0.m_byInUse));
    DAT_145a716b0.m_uiOverflowCount = 0;
    atexit(&destroy_ReceiverDataCache);
}
}   // namespace f4m_142a9bb80

// @f4 0x142a9bc00
// `anonymous namespace'::`dynamic initializer for 'ReceiverMap''   radiomanager.cpp:355
namespace f4m_142a9bc10 {
void destroy_ReceiverMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ReceiverMap()
{
    atexit_f(destroy_ReceiverMap);
}
}   // namespace f4m_142a9bc10

// @f4 0x142a9bc10
// `anonymous namespace'::`dynamic initializer for 'RepeaterDataCache''   radiomanager.cpp:351
namespace f4m_142a9bc20 {
struct RepeaterDataCacheEntry {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    const char* field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

extern RepeaterDataCacheEntry DAT_145a72ec8[16];
extern const char DAT_143784f0c[];
struct RepeaterFlags {
    uint8_t first;
    uint8_t second;
};
extern RepeaterFlags DAT_145a731c0;
extern uint32_t DAT_145a731c4;
extern void destroy_RepeaterDataCache();

// src: PC_PDB_2019 0x142a9bc20
int InitializeRepeaterDataCache()
{
    RepeaterDataCacheEntry* entry = DAT_145a72ec8;
    int count = 15;
    do {
        --count;
        entry->field04 = 0;
        entry->field08 = 0;
        entry->field0c = 0;
        entry->field10 = DAT_143784f0c;
        entry->field20 = 0;
        ++entry;
    } while (count >= 0);
    DAT_145a731c4 = 0;
    DAT_145a731c0 = RepeaterFlags();
    return atexit(destroy_RepeaterDataCache);
}
}   // namespace f4m_142a9bc20

// @f4 0x142a9bc70
// `anonymous namespace'::`dynamic initializer for 'RepeaterMap''   radiomanager.cpp:357
namespace f4m_142a9bc80 {
void destroy_RepeaterMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_RepeaterMap()
{
    atexit_f(destroy_RepeaterMap);
}
}   // namespace f4m_142a9bc80

// @f4 0x142a9bc80
// `anonymous namespace'::`dynamic initializer for 'SceneChannelCache''   radiomanager.cpp:348
namespace f4m_142a9bc90 {
// src: PC_PDB_2019 0x142a9bc90
// `anonymous namespace'::`dynamic initializer for 'SceneChannelCache'' (RadioManager.cpp)

extern const unsigned int DAT_1437896e0;   // deadbeef
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_hNull;   // the player's reference handle
extern "C" int atexit(void (*)(void));
extern void destroy_SceneChannelCache();   // `dynamic atexit destructor for 'SceneChannelCache''

namespace
{
    // A handle that is copy-constructed from another handle
    struct RefHandle
    {
        unsigned int iBits;

        RefHandle(unsigned int a_bits) : iBits(a_bits) {}
        RefHandle(const RefHandle& a_other) : iBits(a_other.iBits) {}
        RefHandle& operator=(const RefHandle& a_other)
        {
            iBits = a_other.iBits;
            return *this;
        }
    };

    // The table of sound handles that belong to a channel (layout only)
    struct HandleTable
    {
        unsigned int field000;               // 0x08
        unsigned int uiSize;                 // 0x0c
        unsigned int uiPadPow2;              // 0x10
        unsigned int uiGarbageLength;        // 0x14
        const unsigned int* pDeadBeef;       // 0x18 (points at DAT_1437896e0, "deadbeef")
        unsigned char unused020[0x8];
        void** ppEntries;                    // 0x28
    };

    // A scene channel of the radio system
    struct SceneChannel
    {
        RefHandle handle;                    // 0x00
        unsigned int unused004;
        HandleTable table;                   // 0x08
        RefHandle playerHandle;              // 0x30
        int iLastIndex;                      // 0x34
        unsigned int uiState;                // 0x38
        bool bActive;                        // 0x3c
        unsigned char unused03d[0x3];
    };

    // Fixed pool of radio objects
    template <class T, unsigned int N>
    class StaticObjectCache
    {
    public:
        ~StaticObjectCache()
        {
        }

        T m_entries[N];
        unsigned __int64 m_uiInUseMask;
    };
}

extern StaticObjectCache<SceneChannel, 32> DAT_145a6ce70;

// Q14: compiler-generated initialization written by hand
void init_SceneChannelCache()
{
    SceneChannel* pChannel = DAT_145a6ce70.m_entries;
    for (int iIndex = 0x1f; iIndex-- >= 0; )
    {
        pChannel->table.uiSize = 0;
        pChannel->table.uiPadPow2 = 0;
        pChannel->table.uiGarbageLength = 0;
        pChannel->table.pDeadBeef = &DAT_1437896e0;
        pChannel->table.ppEntries = nullptr;
        pChannel->playerHandle = RefHandle(BSUntypedPointerHandle_hNull.iBits);
        pChannel->iLastIndex = -1;
        pChannel->uiState = 0;
        pChannel->bActive = false;
        ++pChannel;
    }
    DAT_145a6ce70.m_uiInUseMask = 0;
    atexit(&destroy_SceneChannelCache);
}
}   // namespace f4m_142a9bc90

// @f4 0x142a9bce0
// `anonymous namespace'::`dynamic initializer for 'TheInitialLoadListener''   radiomanager.cpp:736
namespace f4m_142a9bcf0 {
void destroy_TheInitialLoadListener();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437896d8 is statically initialised with the `anonymous namespace'::InitialLoadListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::InitialLoadListener object.
int RegisterExitDestructor_InitialLoadListener()
{
    return atexit_f(destroy_TheInitialLoadListener);
}
}   // namespace f4m_142a9bcf0

// @f4 0x142a9bcf0
// `anonymous namespace'::`dynamic initializer for 'TheLoadGameListener''   radiomanager.cpp:699
namespace f4m_142a9bd00 {
void destroy_TheLoadGameListener();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437896c8 is statically initialised with the `anonymous namespace'::LoadGameListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::LoadGameListener object.
int RegisterExitDestructor_LoadGameListener()
{
    return atexit_f(destroy_TheLoadGameListener);
}
}   // namespace f4m_142a9bd00

// @f4 0x142a9bd00
// `anonymous namespace'::`dynamic initializer for 'ThePlayerCellListener''   radiomanager.cpp:659
namespace f4m_142a9bd10 {
void destroy_ThePlayerCellListener();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437896c0 is statically initialised with the `anonymous namespace'::PlayerCellListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::PlayerCellListener object.
int RegisterExitDestructor_PlayerCellListener()
{
    return atexit_f(destroy_ThePlayerCellListener);
}
}   // namespace f4m_142a9bd10

// @f4 0x142a9bd10
// `anonymous namespace'::`dynamic initializer for 'TheWorkshopListener''   radiomanager.cpp:712
namespace f4m_142a9bd20 {
void destroy_TheWorkshopListener();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437896d0 is statically initialised with the `anonymous namespace'::WorkshopListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::WorkshopListener object.
int RegisterExitDestructor_WorkshopListener()
{
    return atexit_f(destroy_TheWorkshopListener);
}
}   // namespace f4m_142a9bd20

// @f4 0x142a9bd20
// `anonymous namespace'::`dynamic initializer for 'TransmitterDataCache''   radiomanager.cpp:347
namespace f4m_142a9bd30 {
// src: PC_PDB_2019 0x142a9bd30
// `anonymous namespace'::`dynamic initializer for 'TransmitterDataCache'' (RadioManager.cpp)

extern const unsigned int DAT_1437896e4;   // deadbeef
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_hNull;   // the player's reference handle
extern "C" int atexit(void (*)(void));
extern void destroy_TransmitterDataCache();   // `dynamic atexit destructor for 'TransmitterDataCache''

namespace
{
    // A handle that is copy-constructed from another handle
    struct RefHandle
    {
        unsigned int iBits;

        RefHandle(unsigned int a_bits) : iBits(a_bits) {}
        RefHandle(const RefHandle& a_other) : iBits(a_other.iBits) {}
        RefHandle& operator=(const RefHandle& a_other)
        {
            iBits = a_other.iBits;
            return *this;
        }
    };

    // The table of sound handles that belong to an object (layout only)
    struct HandleTable
    {
        unsigned int field000;               // 0x08
        unsigned int uiSize;                 // 0x0c
        unsigned int uiPadPow2;              // 0x10
        unsigned int uiGarbageLength;        // 0x14
        const unsigned int* pDeadBeef;       // 0x18 (points at DAT_1437896e4, "deadbeef")
        unsigned char unused020[0x8];
        void** ppEntries;                    // 0x28
    };

    // A radio transmitter of the radio system
    struct TransmitterData
    {
        RefHandle handle;                    // 0x00
        unsigned int unused004;
        HandleTable table;                   // 0x08
        RefHandle transmitterHandle;         // 0x30
        RefHandle listenerHandle;            // 0x34
        unsigned int uiFlags;                // 0x38
        unsigned short usFlags;              // 0x3c
        bool bActive;                        // 0x3e
        unsigned char unused03f;
    };

    // Fixed pool of radio objects
    template <class T, unsigned int N>
    class StaticObjectCache
    {
    public:
        ~StaticObjectCache()
        {
        }

        T m_entries[N];
        unsigned char m_byInUse[N / 8];      // one bit per entry
        unsigned int m_uiOverflowCount;      // entries allocated beyond the pool
    };
}

extern StaticObjectCache<TransmitterData, 64> DAT_145a6be60;

// Q14: compiler-generated initialization written by hand
void init_TransmitterDataCache()
{
    TransmitterData* pData = DAT_145a6be60.m_entries;
    for (int iIndex = 0x3f; iIndex-- >= 0; )
    {
        pData->table.uiSize = 0;
        pData->table.uiPadPow2 = 0;
        pData->table.uiGarbageLength = 0;
        pData->table.pDeadBeef = &DAT_1437896e4;
        pData->table.ppEntries = nullptr;
        pData->transmitterHandle = RefHandle(BSUntypedPointerHandle_hNull.iBits);
        pData->listenerHandle = RefHandle(BSUntypedPointerHandle_hNull.iBits);
        pData->uiFlags = 0;
        pData->usFlags = 0;
        pData->bActive = false;
        ++pData;
    }
    memset(DAT_145a6be60.m_byInUse, 0, sizeof(DAT_145a6be60.m_byInUse));
    DAT_145a6be60.m_uiOverflowCount = 0;
    atexit(&destroy_TransmitterDataCache);
}
}   // namespace f4m_142a9bd30

// @f4 0x142a9bd90
// `anonymous namespace'::`dynamic initializer for 'TransmitterMap''   radiomanager.cpp:354
namespace f4m_142a9bda0 {
void destroy_TransmitterMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TransmitterMap()
{
    atexit_f(destroy_TransmitterMap);
}
}   // namespace f4m_142a9bda0

// @f4 0x142a9bda0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9bdb0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9bdb0

// @f4 0x142a9bdc0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9bdd0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9bdd0

// @f4 0x142a9c010
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9c020 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9c020

// @f4 0x142a9c030
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9c040 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9c040

// @f4 0x142a9c050
// `anonymous namespace'::`dynamic initializer for 'uMaxRadioPathSearchesPerFrame''   radiomanager.cpp:343
namespace f4m_142a9c060 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1437895a0;   // INISetting "uMaxRadioPathSearchesPerFrame:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_uMaxRadioPathSearchesPerFrame();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxRadioPathSearchesPerFrame:General": registers it with the INISettingCollection.
// src: STRING "uMaxRadioPathSearchesPerFrame:General" (the key of the setting at DAT_1437895a0)
void InitINISetting_uMaxRadioPathSearchesPerFrame_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1437895a0);
    etMemContextS = uiSaved;
    atexit_f(destroy_uMaxRadioPathSearchesPerFrame);
}
}   // namespace f4m_142a9c060

// @f4 0x142a9c0b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9c0c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a73304;
extern float DAT_145a73308;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a73304 = fBS2HkScaleSC_f;
	DAT_145a73308 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9c0c0

// @f4 0x142a9c0e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9c0f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a732f4;
extern float DAT_145a732f8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a732f4 = fHk2BSScaleSC;
	DAT_145a732f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9c0f0

// @f4 0x142bd79f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd7a00 {
// dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'  // src: PDB 1.10.155

// One past the end of the 2^21-entry handle table cleared here.  // src: PDB 1.10.155
extern unsigned char DAT_1458cd038[];

// Handle table object with the reference count and the release slot.  // src: PDB 1.10.155
struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: F4SE
    volatile long m_uiRefCount;  // src: PDB 1.10.155
};

struct HandleEntry  // src: PDB 1.10.155
{
    BSHandleRefObject* pObject;  // src: PDB 1.10.155
    unsigned __int64 uiUnused;
};

// Drops the table's reference to every live handle, newest entry first.
void destroy_HandleEntries()
{
    int index = 0x1FFFFF;
    HandleEntry* pEntry = reinterpret_cast<HandleEntry*>(DAT_1458cd038);
    do
    {
        --pEntry;
        BSHandleRefObject* pObject = pEntry->pObject;
        if (pObject != nullptr && (_InterlockedDecrement(&pObject->m_uiRefCount) & 0x3FF) == 0)
            pObject->DeleteThis();
    } while (--index >= 0);
}
}   // namespace f4m_142bd7a00

// @f4 0x142bd7a50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd7a60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd7a60

// @f4 0x142bd7a60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd7a70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd7a70

// @f4 0x142bd7a70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd7a80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd7a80

// @f4 0x142bd7a80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd7a90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd7a90

// @f4 0x142bd7a90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd7aa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd7aa0

// @f4 0x142bd7aa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd7ab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bd7ab0

// @f4 0x142bd7ab0
// `anonymous namespace'::`dynamic atexit destructor for 'DiscoveredFreqs''
namespace f4m_142bd7ac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143789698;
void BSTScatterTableBase_dtor_9(void *object);

void destroy_DiscoveredFreqs() { BSTScatterTableBase_dtor_9(&DAT_143789698); }
}   // namespace f4m_142bd7ac0

// @f4 0x142bd7ac0
// `anonymous namespace'::`dynamic atexit destructor for 'PipboyFrequencyDetectionEventSource''
namespace f4m_142bd7ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a731d0;
void BSTEventSource_dtor(void *object);

void destroy_PipboyFrequencyDetectionEventSource_2() { BSTEventSource_dtor(&DAT_145a731d0); }
}   // namespace f4m_142bd7ad0

// @f4 0x142bd7ad0
// `anonymous namespace'::`dynamic atexit destructor for 'PipboyRadioTuningEventSource''
namespace f4m_142bd7ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73290;
void BSTEventSource_dtor_2(void *object);

void destroy_PipboyRadioTuningEventSource_2() { BSTEventSource_dtor_2(&DAT_145a73290); }
}   // namespace f4m_142bd7ae0

// @f4 0x142bd7ae0
// `anonymous namespace'::`dynamic atexit destructor for 'PipboyTransmitterDetectionEventSource''
namespace f4m_142bd7af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73230;
void BSTEventSource_dtor_3(void *object);

void destroy_PipboyTransmitterDetectionEventSource() { BSTEventSource_dtor_3(&DAT_145a73230); }
}   // namespace f4m_142bd7af0

// @f4 0x142bd7af0
// `anonymous namespace'::`dynamic atexit destructor for 'PlayerFreqsMap''
namespace f4m_142bd7b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143789638;
void BSTScatterTableBase_dtor_3(void *object);

void destroy_PlayerFreqsMap() { BSTScatterTableBase_dtor_3(&DAT_143789638); }
}   // namespace f4m_142bd7b00

// @f4 0x142bd7b00
// `anonymous namespace'::`dynamic atexit destructor for 'RangeInfoCache''
namespace f4m_142bd7b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a6d680;
void StaticObjectCache_dtor(void *object);

void destroy_RangeInfoCache() { StaticObjectCache_dtor(&DAT_145a6d680); }
}   // namespace f4m_142bd7b10

// @f4 0x142bd7b10
// `anonymous namespace'::`dynamic atexit destructor for 'ReceiverDataCache''
namespace f4m_142bd7b20 {
extern unsigned char DAT_145a72eb0[];

void ReceiverData_ClearRangeMap(__int64);  // ReceiverData::ClearRangeMap
void BSTScatterTableBase_dtor_4(__int64);  // ~BSTScatterTableBase

// One receiver record in the cache; the records are laid out back-to-back.
struct ReceiverData  // src: PDB 1.10.155
{
    __int64 field_0;
    __int64 rangeMap;  // RangeMap  // src: PDB 1.10.155
    char reserved[0x50];
};

void destroy_ReceiverDataCache()  // `dynamic atexit destructor for 'ReceiverDataCache'`  // src: PDB 1.10.155
{
    ReceiverData* status = (ReceiverData*)DAT_145a72eb0;
    for (int i = 63; i >= 0; --i)
    {
        ReceiverData_ClearRangeMap((__int64)--status);
        BSTScatterTableBase_dtor_4((__int64)&status->rangeMap);
    }
}
}   // namespace f4m_142bd7b20

// @f4 0x142bd7b60
// `anonymous namespace'::`dynamic atexit destructor for 'ReceiverMap''
namespace f4m_142bd7b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143789608;
void BSTScatterTableBase_dtor_5(void *object);

void destroy_ReceiverMap() { BSTScatterTableBase_dtor_5(&DAT_143789608); }
}   // namespace f4m_142bd7b70

// @f4 0x142bd7b70
// `anonymous namespace'::`dynamic atexit destructor for 'RepeaterDataCache''
namespace f4m_142bd7b80 {
struct Entry_142bd7b80 {
    char data[0x30];
};
extern Entry_142bd7b80 DAT_145a731c8[];
void BSTScatterTableBase_dtor_8(Entry_142bd7b80* entry);

// Destroys the 16 entries of the table ending at 0x145a731c8, last first.
void destroy_RepeaterDataCache()
{
    int count = 15;
    Entry_142bd7b80* entry = DAT_145a731c8;
    do {
        --entry;
        BSTScatterTableBase_dtor_8(entry);
    } while (--count >= 0);
}
}   // namespace f4m_142bd7b80

// @f4 0x142bd7bb0
// `anonymous namespace'::`dynamic atexit destructor for 'RepeaterMap''
namespace f4m_142bd7bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143789668;
void BSTScatterTableBase_dtor_6(void *object);

void destroy_RepeaterMap() { BSTScatterTableBase_dtor_6(&DAT_143789668); }
}   // namespace f4m_142bd7bc0

// @f4 0x142bd7bc0
// `anonymous namespace'::`dynamic atexit destructor for 'SceneChannelCache''
namespace f4m_142bd7bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a6ce70;
void StaticObjectCache_dtor_4(void *object);

void destroy_SceneChannelCache() { StaticObjectCache_dtor_4(&DAT_145a6ce70); }
}   // namespace f4m_142bd7bd0

// @f4 0x142bd7bd0
// `anonymous namespace'::`dynamic atexit destructor for 'TheInitialLoadListener''
namespace f4m_142bd7be0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4df38;
extern void* DAT_1437896d8;

void destroy_TheInitialLoadListener_2()
{
    DAT_1437896d8 = &DAT_142c4df38;
}
}   // namespace f4m_142bd7be0

// @f4 0x142bd7be0
// `anonymous namespace'::`dynamic atexit destructor for 'TheLoadGameListener''
namespace f4m_142bd7bf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d33ea0;
extern void* DAT_1437896c8;

void destroy_TheLoadGameListener_2()
{
    DAT_1437896c8 = &DAT_142d33ea0;
}
}   // namespace f4m_142bd7bf0

// @f4 0x142bd7bf0
// `anonymous namespace'::`dynamic atexit destructor for 'ThePlayerCellListener''
namespace f4m_142bd7c00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d2a2a8;
extern void* DAT_1437896c0;

void destroy_ThePlayerCellListener_2()
{
    DAT_1437896c0 = &DAT_142d2a2a8;
}
}   // namespace f4m_142bd7c00

// @f4 0x142bd7c00
// `anonymous namespace'::`dynamic atexit destructor for 'TheWorkshopListener''
namespace f4m_142bd7c10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d358b0;
extern void* DAT_1437896d0;

void destroy_TheWorkshopListener_2()
{
    DAT_1437896d0 = &DAT_142d358b0;
}
}   // namespace f4m_142bd7c10

// @f4 0x142bd7c10
// `anonymous namespace'::`dynamic atexit destructor for 'TransmitterDataCache''
namespace f4m_142bd7c20 {
struct Element_142bd7c20 {
    char data[0x40];
};
extern Element_142bd7c20 DAT_145a6be60[64];
void TransmitterData_dtor(Element_142bd7c20* element);  // destroys one element

// Destroys the 64 elements of the global array at 0x145a6be60 at exit, last first.
void destroy_TransmitterDataCache()
{
    Element_142bd7c20* element = DAT_145a6be60 + 64;
    int count = 63;
    do {
        --element;
        TransmitterData_dtor(element);
    } while (--count >= 0);
}
}   // namespace f4m_142bd7c20

// @f4 0x142bd7c50
// `anonymous namespace'::`dynamic atexit destructor for 'TransmitterMap''
namespace f4m_142bd7c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437895d8;
void BSTScatterTableBase_dtor_7(void *object);

void destroy_TransmitterMap() { BSTScatterTableBase_dtor_7(&DAT_1437895d8); }
}   // namespace f4m_142bd7c60

// @f4 0x142bd7c60
// `anonymous namespace'::`dynamic atexit destructor for 'fRadioMinSignalLevel''
namespace f4m_142bd7c70 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fRadioMinSignalLevel:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143789588;

void SettingDestructor_fRadioMinSignalLevel_General()
{
    DAT_143789588 = &DAT_142c4a930;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143789588);

    Setting_dtor(&DAT_143789588);
}
}   // namespace f4m_142bd7c70

// @f4 0x142bd7ca0
// `anonymous namespace'::`dynamic atexit destructor for 'fRadioPathSearchFailTimeMult''
namespace f4m_142bd7cb0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fRadioPathSearchFailTimeMult:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437895b8;

void SettingDestructor_fRadioPathSearchFailTimeMult_General()
{
    DAT_1437895b8 = &DAT_142c4a930;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1437895b8);

    Setting_dtor(&DAT_1437895b8);
}
}   // namespace f4m_142bd7cb0

// @f4 0x142bd7ce0
// `anonymous namespace'::`dynamic atexit destructor for 'fRadioPathSearchInterval''
namespace f4m_142bd7cf0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fRadioPathSearchInterval:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143789540;

void SettingDestructor_fRadioPathSearchInterval_General()
{
    DAT_143789540 = &DAT_142c4a930;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143789540);

    Setting_dtor(&DAT_143789540);
}
}   // namespace f4m_142bd7cf0

// @f4 0x142bd7d20
// `anonymous namespace'::`dynamic atexit destructor for 'fRadioRadiusCheckInterval''
namespace f4m_142bd7d30 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fRadioRadiusCheckInterval:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143789558;

void SettingDestructor_fRadioRadiusCheckInterval_General()
{
    DAT_143789558 = &DAT_142c4a930;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143789558);

    Setting_dtor(&DAT_143789558);
}
}   // namespace f4m_142bd7d30

// @f4 0x142bd7d60
// `anonymous namespace'::`dynamic atexit destructor for 'fRadioStaleLocInterval''
namespace f4m_142bd7d70 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fRadioStaleLocInterval:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143789570;

void SettingDestructor_fRadioStaleLocInterval_General()
{
    DAT_143789570 = &DAT_142c4a930;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143789570);

    Setting_dtor(&DAT_143789570);
}
}   // namespace f4m_142bd7d70

// @f4 0x142bd7da0
// `anonymous namespace'::`dynamic atexit destructor for 'uMaxRadioPathSearchesPerFrame''
namespace f4m_142bd7db0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "uMaxRadioPathSearchesPerFrame:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437895a0;

void SettingDestructor_uMaxRadioPathSearchesPerFrame_General()
{
    DAT_1437895a0 = &DAT_142c4a930;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1437895a0);

    Setting_dtor(&DAT_1437895a0);
}
}   // namespace f4m_142bd7db0
