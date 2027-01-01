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

// @f4 0x140cc10b0
// RadioManager::RegisterRadioTransmitter   radiomanager.cpp:1759
namespace f4m_140cc10c0 {
void RegisterRadioTransmitterImpl(void*, void*, void*, unsigned char);

void RadioManager_RegisterRadioTransmitter(void* apArg1, void* apArg2, void* apArg3)
{
    RegisterRadioTransmitterImpl(apArg1, apArg2, apArg3, 1);
}
}   // namespace f4m_140cc10c0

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

// @f4 0x140cc36c0
// `anonymous namespace'::SceneChannel::~SceneChannel   radiomanager.cpp:1154
namespace f4m_140cc36d0 {
void BSTScatterTableBase_KillTable(void* list, void* out, bool flag);
void BSTScatterTableBase_dtor(void* list);
void FlushList_140cc36d0(char* self) { char* list = self + 8; { char tmp[8]; BSTScatterTableBase_KillTable(list, tmp, true); } BSTScatterTableBase_dtor(list); }
}   // namespace f4m_140cc36d0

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
