#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x140cc0bb0
// RadioManager::Reset   radiomanager.cpp:1895
namespace f4m_140cc0bc0 {
extern __declspec(thread) unsigned etMemContextS;
class BSReadWriteLock {
public:
  void LockForWrite();
  void UnlockWrite();
};
extern BSReadWriteLock DAT_145a6d678;
class BSIMusicType {
public:
  virtual ~BSIMusicType();
};

class BGSMusicType : public TESForm, public BSIMusicType {};

namespace BGSAudio {
BGSMusicType *QRadioMusicTypeOverride();
}

extern const char DAT_142c4bb83[];

struct BSMusicEvent {
  BSMusicEvent(BSIMusicType *apMusicType, unsigned int auiEventType)
      : pMusicType(apMusicType), uiEventType(auiEventType),
        pName(DAT_142c4bb83) {}
  BSIMusicType *pMusicType;
  unsigned int uiEventType;
  const char *pName;
  static void ProcessEvent(const BSMusicEvent &arEvt);
};

struct BSSoundHandle {
  unsigned id;
  unsigned char success, state;
  bool Release(bool);
};
unsigned BSSoundHandle_IsValid(const BSSoundHandle *);
struct TransmitterData;
struct RepeaterData;
struct ReceiverData {
  char receiverState[0x30];
  BSSoundHandle sound;
};
struct TransmitterCache;
struct ReceiverCache;
struct RepeaterCache;
extern TransmitterCache DAT_145a6be60;
extern ReceiverCache DAT_145a716b0;
extern RepeaterCache DAT_145a72ec0;
void StaticObjectCache_Release(TransmitterCache *, TransmitterData *);
void StaticObjectCache_Release_2(ReceiverCache *, ReceiverData *);
void StaticObjectCache_Release_3(RepeaterCache *, RepeaterData *);
void BSTScatterTableKernel_NoOpFunctor(const float &, const int &);
void BSTScatterTableKernel_NoOpFunctor_2(const float &, const float &);
void InitPipboyReceiver();
extern bool DAT_1437894e8;

template <class T> struct ObjectEntry {
  unsigned handle;
  T *value;
  ObjectEntry *next;
};
struct CountEntry {
  float frequency;
  int count;
  CountEntry *next;
};
struct FrequencyEntry {
  float frequency;
  FrequencyEntry *next;
};
inline void ReleaseEntry(ObjectEntry<TransmitterData> &e) {
  StaticObjectCache_Release(&DAT_145a6be60, e.value);
}
inline void ReleaseEntry(ObjectEntry<ReceiverData> &e) {
  ReceiverData *receiver = e.value;
  if (static_cast<unsigned char>(BSSoundHandle_IsValid(&receiver->sound)))
    receiver->sound.Release(false);
  StaticObjectCache_Release_2(&DAT_145a716b0, receiver);
}
inline void ReleaseEntry(ObjectEntry<RepeaterData> &e) {
  StaticObjectCache_Release_3(&DAT_145a72ec0, e.value);
}
inline void ReleaseEntry(CountEntry &e) { BSTScatterTableKernel_NoOpFunctor(e.frequency, e.count); }
inline void ReleaseEntry(FrequencyEntry &e) {
  BSTScatterTableKernel_NoOpFunctor_2(e.frequency, e.frequency);
}
template <class Entry> struct RadioTable {
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  void Clear() {
    if (Entry *entry = entries) {
      for (unsigned remaining = capacity; remaining; ++entry) {
        --remaining;
        if (entry->next) {
          ReleaseEntry(*entry);
          entry->next = 0;
        }
      }
    } else
      capacity = 0;
    freeCount = capacity;
    lastFree = capacity;
  }
};
extern RadioTable<ObjectEntry<TransmitterData>> DAT_1437895d0;
extern RadioTable<ObjectEntry<ReceiverData>> DAT_143789600;
extern RadioTable<CountEntry> DAT_143789630;
extern RadioTable<FrequencyEntry> DAT_143789690;
extern RadioTable<ObjectEntry<RepeaterData>> DAT_143789660;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned n) : previous(etMemContextS) {
    etMemContextS = n;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
namespace RadioManager {
// src: PC_PDB_2019 0x140cc0bc0
void Reset(bool aShuttingDown) {
  MemoryContext context(47);
  DAT_145a6d678.LockForWrite();
  BGSMusicType *type = BGSAudio::QRadioMusicTypeOverride();
  BSMusicEvent event(type, 1);
  BSMusicEvent::ProcessEvent(event);
  DAT_1437895d0.Clear();
  {
    RadioTable<ObjectEntry<ReceiverData>> &table = DAT_143789600;
    if (ObjectEntry<ReceiverData> *entry = table.entries) {
      for (unsigned remaining = table.capacity; remaining; ++entry) {
        --remaining;
        if (entry->next) {
          ReleaseEntry(*entry);
          entry->next = 0;
        }
      }
    } else
      table.capacity = 0;
    table.freeCount = table.capacity;
    table.lastFree = table.capacity;
  }
  DAT_143789630.Clear();
  DAT_143789690.Clear();
  DAT_143789660.Clear();
  if (!aShuttingDown) {
    InitPipboyReceiver();
    DAT_1437894e8 = true;
  }
  DAT_145a6d678.UnlockWrite();
}
} // namespace RadioManager
}   // namespace f4m_140cc0bc0

// @f4 0x140cc10c0
// RadioManager::UnregisterRadioTransmitter   radiomanager.cpp:1767
namespace f4m_140cc10d0 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned current) : previous(etMemContextS) {
    etMemContextS = current;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
class BSReadWriteLock {
public:
  void UnlockWrite();
};
extern BSReadWriteLock DAT_145a6d678;
void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
void BSCRC32_GenerateCRC(unsigned *, unsigned, unsigned);
class WriteGuard {
  BSReadWriteLock *lock;

public:
  explicit WriteGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForWrite(lock); }
  ~WriteGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};
class TESObjectREFR;
struct ReferenceHandle {
  unsigned value;
};
ReferenceHandle *TESObjectREFR_GetHandle(TESObjectREFR *, ReferenceHandle *);
template <class T> struct RadioMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  struct Storage {
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
  } storage;
  static unsigned Hash(unsigned key) {
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
  }
  bool get(const unsigned &key, unsigned hash, T &out) const {
    Entry *found = 0;
    if (storage.entries) {
      Entry *e = &storage.entries[hash & (storage.capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != storage.sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  void erase(const unsigned &key, unsigned hash) {
    if (storage.entries) {
      Entry *cursor = storage.entries + (hash & (storage.capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == key) {

            Entry *next = cursor->next;
            if (next == storage.sentinel) {
              if (previous)
                previous->next = storage.sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }

            ++storage.freeCount;
            return;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != storage.sentinel);
      }
    }
  }
};

struct TransmitterData {
  char stationData[0x34];
  unsigned parentHandle;
  float frequency;
  unsigned short users;
  bool detected;
};
struct RadioState {
  char stationData[0x20];
  unsigned current;
  char playbackData[12];
  unsigned queued;
};
struct Station {
  RadioMap<unsigned> transmitters;
};
struct UnregisterChild {
  int operator()(const ReferenceHandle &) const;
};
template <class F> struct RemoveVisitor {
  const F &callback;
};
struct FrequencyVisitor {
  const float &frequency;
  FrequencyVisitor(const float &f) : frequency(f) {}
};
struct TransmitterCache;
struct FrequencyMap;
extern RadioMap<TransmitterData *> DAT_1437895d0;
extern RadioMap<Station *> DAT_143789660;
extern RadioMap<RadioState *> *DAT_145a6be30;
extern TransmitterCache DAT_145a6be60;
extern FrequencyMap DAT_143789608;
void BSTScatterTableBase_ForEachImpl(RadioMap<unsigned>::Storage *,
                   const RemoveVisitor<UnregisterChild> &);
template <class F> void ForEachChild(Station &station, const F &f) {
  RemoveVisitor<F> visit = {f};
  BSTScatterTableBase_ForEachImpl(&station.transmitters.storage, visit);
}
void RemoveDetectedTransmitter(const TransmitterData &);
void StaticObjectCache_Release(TransmitterCache *, TransmitterData *);
void BSTScatterTableBase_ForEachImpl_2(FrequencyMap *, const FrequencyVisitor &);
namespace RadioManager {
// src: PC_PDB_2019 0x140cc10d0
void UnregisterRadioTransmitter(TESObjectREFR &arTransmitterRef,
                                unsigned auiQuestID) {
  MemoryContext context(47);
  ReferenceHandle htransRef;
  TESObjectREFR_GetHandle(&arTransmitterRef, &htransRef);
  {
    WriteGuard guard(DAT_145a6d678);
    TransmitterData *data;
    if (DAT_1437895d0.get(htransRef.value,
                          RadioMap<unsigned>::Hash(htransRef.value), data) &&
        --data->users == 0) {
      float foldTransFreq = data->frequency;
      Station *station;
      if (DAT_143789660.get(htransRef.value,
                            RadioMap<unsigned>::Hash(htransRef.value),
                            station)) {
        ForEachChild(*station, UnregisterChild());
      } else if (data->parentHandle &&
                 DAT_143789660.get(data->parentHandle,
                                   RadioMap<unsigned>::Hash(data->parentHandle),
                                   station)) {
        RadioMap<unsigned> &table = station->transmitters;

        unsigned hash = RadioMap<unsigned>::Hash(htransRef.value);
        if (table.storage.entries) {
          RadioMap<unsigned>::Entry *cursor =
              table.storage.entries + (hash & (table.storage.capacity - 1));
          if (cursor->next) {
            RadioMap<unsigned>::Entry *previous = 0;
            do {
              if (cursor->key == htransRef.value) {

                RadioMap<unsigned>::Entry *next = cursor->next;
                if (next == table.storage.sentinel) {
                  if (previous)
                    previous->next = table.storage.sentinel;
                  cursor->next = 0;
                } else {
                  cursor->next = 0;
                  memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
                  next->next = 0;
                }

                ++table.storage.freeCount;
                break;
              }
              previous = cursor;
              cursor = cursor->next;
            } while (cursor != table.storage.sentinel);
          }
        }
        RadioState *state;
        RadioMap<RadioState *> *radio = DAT_145a6be30;
        if (radio &&
            radio->get(data->parentHandle,
                       RadioMap<unsigned>::Hash(data->parentHandle), state)) {
          state->queued = 0;
          state->current = 0;
        }
      }
      if (data->detected)
        RemoveDetectedTransmitter(*data);
      DAT_1437895d0.erase(htransRef.value,
                          RadioMap<unsigned>::Hash(htransRef.value));
      StaticObjectCache_Release(&DAT_145a6be60, data);
      BSTScatterTableBase_ForEachImpl_2(&DAT_143789608, FrequencyVisitor(foldTransFreq));
    }
  }
}
} // namespace RadioManager
}   // namespace f4m_140cc10d0

// @f4 0x140cc14b0
// RadioManager::RegisterRadioReceiver   radiomanager.cpp:1832
namespace f4m_140cc14c0 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

class TESObjectREFR;

// src: PC_PDB_2019 (class BSSoundHandle, 8 bytes)
class BSSoundHandle
{
public:
    bool Release(bool abUnknown);

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// BSSoundHandle::GetSoundType (pdb name; the bool result is tested here).
bool BSSoundHandle_IsValid(BSSoundHandle* apHandle);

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

// Field names are guesses from their use; offsets are the real ones.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey) const
    {
        entry_type* pFound = 0;
        if (apTable)
        {
            entry_type* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    // BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor> (pdb name; the symbol map binds only its address).
    bool BSTScatterTableKernel_SetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey, const value_type& aValue,
                       NoOpPreviousValueFunctor& arFunctor);
    bool SetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey, const value_type& aValue,
               NoOpPreviousValueFunctor& arFunctor)
    {
        return BSTScatterTableKernel_SetAt(apTable, auiHash, aKey, aValue, arFunctor);
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef BSTScatterTableKernel<Traits> kernel_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAt(const key_type& aKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.uiHandle, 0);
        entry_type* pEntry = kernel_type::GetAt(pTable, uiHash, aKey);
        if (pEntry)
        {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    entry_type* Find(const key_type& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.uiHandle, 0);
        return kernel_type::GetAt(pTable, uiHash, aKey);
    }

    void SetAt(const key_type& aKey, value_type aValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey.uiHandle, 0);
        const unsigned int uiHash = uiCRC;
        typename kernel_type::NoOpPreviousValueFunctor kFunctor;

        while (!kernel_type::SetAt(pTable, uiHash, aKey, aValue, kFunctor))
            Rehash();
    }

    // BSTScatterTableBase<...>::Rehash (pdb name; the symbol map binds only its address).
    void BSTScatterTableBase_Rehash();
    void Rehash() { BSTScatterTableBase_Rehash(); }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

class BGSSoundOutput;

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class BGSOpenCloseForm
{
public:
    static bool SetOpenState(TESObjectREFR* apRef, bool abOpen, bool abUnknown);
};

namespace TESObjectACTIDefs
{
    // src: PC_PDB_2019 (struct TESObjectACTIDefs::RadioReceiverData, 24 bytes)
    struct RadioReceiverData
    {
        BGSSoundOutput* pOutputOverride;
        float fFrequency;
        float fVolume;
        bool bActive;
        bool NoStatic;
    };
}

namespace
{
    // Fields named uiUnknown are not used here; the other names are guesses from their use.
    struct ReceiverData
    {
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        BSSoundHandle staticSound;
        BSPointerHandle<TESObjectREFR> hReceiver;
        BGSSoundOutput* pOutput;
        uint64_t uiUnknown48;  // meaning unknown
        float fVolume;
        uint32_t uiUnknown54;  // meaning unknown
        uint32_t uiUnknown58;  // meaning unknown
        bool bActive;
        bool bNoStatic;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* StaticObjectCache_Acquire();
        T* Acquire() { return StaticObjectCache_Acquire(); }
    };
}

// `anonymous namespace'::ReceiverData::SetTunedFreq
void ReceiverData_SetTunedFreq(ReceiverData* apReceiver, float afFreq);
// `anonymous namespace'::ReceiverData::SetCurrFreq
void ReceiverData_SetCurrFreq(ReceiverData* apReceiver, float afFreq);
// `anonymous namespace'::ReceiverData::RecalcTunedFreq
void ReceiverData_RecalcTunedFreq(ReceiverData* apReceiver);
// BGSAudio::QWorldRadioOutputModel
BGSSoundOutput* BGSAudio_QWorldRadioOutputModel();

typedef BSPointerHandle<TESObjectREFR> ReceiverHandle;

extern BSReadWriteLock DAT_145a6d678;   // RadioStateLock
// The receiver table of RadioManager.cpp (its real symbol name is unknown).
extern BSTDefaultScatterTable<ReceiverHandle, ReceiverData*> DAT_143789608;
extern StaticObjectCache<ReceiverData, 64> DAT_145a716b0;   // ReceiverDataCache

namespace RadioManager
{
    void RegisterRadioReceiver(TESObjectREFR& arReceiver, TESObjectACTIDefs::RadioReceiverData const& arReceiverData);
}

// src: PC_PDB_2019 0x140cc14c0
void RadioManager::RegisterRadioReceiver(TESObjectREFR& arReceiver, TESObjectACTIDefs::RadioReceiverData const& arReceiverData)
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(47), false, 0, 0);
    ReceiverHandle hreceiver = arReceiver.GetHandle();
    bool bWasActive = false;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(DAT_145a6d678);

    ReceiverData* preceiverData = 0;
    BSTDefaultScatterTable<ReceiverHandle, ReceiverData*>::entry_type* pEntry = DAT_143789608.Find(hreceiver);
    if (pEntry)
        preceiverData = pEntry->value;
    if (pEntry && preceiverData)
    {

        bWasActive = preceiverData->bActive;
    }
    else
    {
        preceiverData = DAT_145a716b0.Acquire();
        preceiverData->hReceiver = hreceiver;
        DAT_143789608.SetAt(hreceiver, preceiverData);
    }

    ReceiverData_SetCurrFreq(preceiverData, arReceiverData.fFrequency);
    preceiverData->fVolume = arReceiverData.fVolume;
    preceiverData->bActive = arReceiverData.bActive;
    preceiverData->bNoStatic = arReceiverData.NoStatic;
    preceiverData->pOutput = arReceiverData.pOutputOverride ? arReceiverData.pOutputOverride : BGSAudio_QWorldRadioOutputModel();
    BGSOpenCloseForm::SetOpenState(&arReceiver, arReceiverData.bActive, true);

    if (arReceiverData.bActive)
    {
        ReceiverData_RecalcTunedFreq(preceiverData);
    }
    else if (bWasActive)
    {
        if (BSSoundHandle_IsValid(&preceiverData->staticSound))
            preceiverData->staticSound.Release(false);
        ReceiverData_SetTunedFreq(preceiverData, 0.0f);
    }
}
}   // namespace f4m_140cc14c0

// @f4 0x140cc1710
// RadioManager::UnregisterRadioReceiver   radiomanager.cpp:1879
namespace f4m_140cc1720 {
enum MEM_CONTEXT { kRadioContext = 47 };
extern "C" __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned QHandle() const { return value; }

private:
    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};
extern "C" BSReadWriteLock DAT_145a6d678;

struct ReceiverData;
class ReceiverPool;
extern "C" ReceiverPool DAT_145a716b0;
extern "C" void StopHandlesForReceiver(ReceiverData* receiver, bool releaseSound);
extern "C" void StaticObjectCache_Release_2(ReceiverPool* pool, ReceiverData* receiver);

namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}

struct ReceiverEntry {
    ObjectRefHandle key;
    ReceiverData* value;
    ReceiverEntry* next;
};

struct ReceiverTable {
    unsigned allocatorPadding;
    unsigned size;
    unsigned freeCount;
    unsigned lastFree;
    ReceiverEntry* terminator;
    void* allocator;
    ReceiverEntry* entries;

    bool Remove(const ObjectRefHandle& handle, ReceiverData*& value) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, handle.QHandle(), 0);
        if (!entries)
            return false;

        ReceiverEntry* entry = &entries[crc & (size - 1)];
        if (!entry->next)
            return false;

        ReceiverEntry* previous = nullptr;
        do {
            if (entry->key.QHandle() == handle.QHandle()) {
                value = entry->value;
                ReceiverEntry* next = entry->next;
                if (next == terminator) {
                    if (previous)
                        previous->next = terminator;
                    entry->next = nullptr;
                } else {
                    entry->next = nullptr;
                    memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                    next->next = nullptr;
                }
                ++freeCount;
                return true;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != terminator);
        return false;
    }
};
extern "C" ReceiverTable DAT_143789608;

namespace RadioManager {
// src: PC_PDB_2019 0x140cc1720
void UnregisterRadioReceiver(TESObjectREFR& receiverRef) {
    AutoMemContext memoryContext(kRadioContext);
    const ObjectRefHandle handle = receiverRef.GetHandle();
    DAT_145a6d678.LockForWrite();
    ReceiverData* receiver;
    if (DAT_143789608.Remove(handle, receiver)) {
        StopHandlesForReceiver(receiver, true);
        StaticObjectCache_Release_2(&DAT_145a716b0, receiver);
    }
    DAT_145a6d678.UnlockWrite();
}
}
}   // namespace f4m_140cc1720

// @f4 0x140cc1b80
// RadioManager::EnablePlayerRadio   radiomanager.cpp:1976
namespace f4m_140cc1b90 {
enum MEM_CONTEXT { kRadioContext = 47 };
extern "C" __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}

private:
    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class BSIMusicType {
public:
    virtual ~BSIMusicType();
};

class TESForm {
public:
    virtual ~TESForm();

private:
    char formData[0x18];
};

class BGSMusicType : public TESForm, public BSIMusicType {};

struct BSMusicEvent {
    enum Action { Add, Remove };

    BSMusicEvent(const BSIMusicType* type, const char* eventName) : musicType(type), name(eventName) {}
    void Send() const { ProcessEvent(*this); }

    const BSIMusicType* musicType;
    Action action;
    const char* name;

    static void ProcessEvent(const BSMusicEvent& event);
};

struct ReceiverData {
    char tuningState[0x5c];
    bool active;
};

namespace BGSAudio {
BGSMusicType* QRadioMusicTypeOverride();
}

namespace UIUtils {
void PlayMenuSound(const char* name);
}

template <class Event> class BSTEventSource {
public:
    void Notify(const Event& event);
};

namespace RadioManager {
struct PipboyRadioTuningEvent {
    float frequency;
    bool scanning;
};

bool SetReceiverActive(ObjectRefHandle receiver, bool active);
float QCurrentPlayerFreq();
void EnablePlayerRadio(bool enable, bool playMenuSound);
}

extern "C" BSReadWriteLock DAT_145a6d678;
extern "C" ReceiverData* DAT_145a6be30;
extern "C" bool DAT_145a6be3c;
extern "C" TESObjectREFR* pPlayer;
extern "C" BSTEventSource<RadioManager::PipboyRadioTuningEvent> DAT_145a73290;
extern "C" const char DAT_142c4bb83[];

// src: PC_PDB_2019 0x140cc1b90
void RadioManager::EnablePlayerRadio(bool enable, bool playMenuSound)
{
    AutoMemContext memoryContext(kRadioContext);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(DAT_145a6d678);
    if (DAT_145a6be30 && DAT_145a6be30->active != enable) {
        SetReceiverActive(pPlayer->GetHandle(), enable);
        if (playMenuSound)
            UIUtils::PlayMenuSound(enable ? "UIPipboyRadioOn" : "UIPipboyRadioOff");

        BSMusicEvent musicEvent(BGSAudio::QRadioMusicTypeOverride(), DAT_142c4bb83);
        if (enable) {
            musicEvent.action = BSMusicEvent::Add;
            musicEvent.Send();
            const PipboyRadioTuningEvent tuningEvent = { QCurrentPlayerFreq(), false };
            DAT_145a73290.Notify(tuningEvent);
        } else {
            musicEvent.action = BSMusicEvent::Remove;
            musicEvent.Send();
            const PipboyRadioTuningEvent tuningEvent = { 0.0f, false };
            DAT_145a73290.Notify(tuningEvent);
            DAT_145a6be3c = false;
        }
    }
}
}   // namespace f4m_140cc1b90

// @f4 0x140cc1d30
// RadioManager::GetPlayerDistanceToTransmitter   radiomanager.cpp:2617
namespace f4m_140cc1d40 {
class TESObjectREFR;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : iBits(o.iBits) {}
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& o) : H(o) {}
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    volatile long data[2];
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int data, unsigned int start);
}

struct RangeInfo_140cc1d40
{
    char pad[0x34];
    float fRange;
};

struct RangeEntry_140cc1d40
{
    uint32_t key;
    RangeInfo_140cc1d40* value;
    RangeEntry_140cc1d40* next;
};

struct RangeMap_140cc1d40
{
    char pad0[0xc];
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    RangeEntry_140cc1d40* sentinel;
    void* alloc;
    RangeEntry_140cc1d40* entries;

    __forceinline RangeEntry_140cc1d40* Find(const uint32_t& key)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        RangeEntry_140cc1d40* pResult = 0;
        if (entries)
        {
            RangeEntry_140cc1d40* e = &entries[crc & (capacity - 1)];
            if (e && e->next)
            {
                do
                {
                    if (e->key == key)
                    {
                        pResult = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return pResult;
    }
};

struct ReadGuard_140cc1d40
{
    BSReadWriteLock* lock;
    __forceinline ReadGuard_140cc1d40(BSReadWriteLock* l) : lock(l) { lock->LockForRead(); }
    __forceinline ~ReadGuard_140cc1d40() { lock->UnlockRead(); }
};

struct RangeIter_140cc1d40
{
    RangeEntry_140cc1d40* p;
    __forceinline RangeIter_140cc1d40(RangeEntry_140cc1d40* e) : p(e) {}
};

extern BSReadWriteLock DAT_145a6d678;
extern RangeMap_140cc1d40* DAT_145a6be30;
extern const float DAT_142c48d68;

namespace RadioManager
{
    float GetPlayerDistanceToTransmitter(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aTransmitterRef);
}

// src: PC_PDB_2019 0x140cc1d40
float RadioManager::GetPlayerDistanceToTransmitter(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aTransmitterRef)
{
    ReadGuard_140cc1d40 guard(&DAT_145a6d678);
    RangeMap_140cc1d40* map = DAT_145a6be30;
    float fDistance = DAT_142c48d68;
    if (map)
    {
        RangeIter_140cc1d40 it(map->Find(aTransmitterRef.iBits));
        bool bFound = it.p != 0;
        if (bFound)
            if (bFound) fDistance = it.p->value->fRange;
    }
    return fDistance;
}
}   // namespace f4m_140cc1d40

// @f4 0x140cc3110
// RadioManager::SetReceiverActive   radiomanager.cpp:2478
namespace f4m_140cc3120 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

class TESObjectREFR;

// src: PC_PDB_2019 (class BSSoundHandle, 8 bytes)
class BSSoundHandle
{
public:
    bool Release(bool abUnknown);

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// BSSoundHandle::GetSoundType (pdb name; the bool result is tested here).
bool BSSoundHandle_IsValid(BSSoundHandle* apHandle);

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

// Field names are guesses from their use; offsets are the real ones.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    entry_type* GetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey) const
    {
        entry_type* pFound = 0;
        if (apTable)
        {
            entry_type* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAt(const key_type& aKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.uiHandle, 0);
        entry_type* pEntry = BSTScatterTableKernel<Traits>::GetAt(pTable, uiHash, aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

namespace
{
    // Fields named uiUnknown are not used here; the other names are guesses from their use.
    struct ReceiverData
    {
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        BSSoundHandle staticSound;
        uint64_t uiUnknown38;  // meaning unknown
        uint64_t uiUnknown40;  // meaning unknown
        uint64_t uiUnknown48;  // meaning unknown
        uint64_t uiUnknown50;  // meaning unknown
        uint32_t uiUnknown58;  // meaning unknown
        bool bActive;
    };
}

// `anonymous namespace'::ReceiverData::SetTunedFreq
void ReceiverData_SetTunedFreq(ReceiverData* apReceiver, float afFreq);
// `anonymous namespace'::ReceiverData::RecalcTunedFreq
void ReceiverData_RecalcTunedFreq(ReceiverData* apReceiver);

typedef BSPointerHandle<TESObjectREFR> ReceiverHandle;

extern BSReadWriteLock DAT_145a6d678;   // RadioStateLock
// The receiver table of RadioManager.cpp (its real symbol name is unknown).
extern BSTDefaultScatterTable<ReceiverHandle, ReceiverData*> DAT_143789608;

namespace RadioManager
{
    bool SetReceiverActive(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahReceiverRef, bool abActive);
}

// src: PC_PDB_2019 0x140cc3120
bool RadioManager::SetReceiverActive(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahReceiverRef, bool abActive)
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(47), false, 0, 0);
    ReceiverData* pReceiver = 0;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(DAT_145a6d678);

    if (DAT_143789608.GetAt(ahReceiverRef, pReceiver) && abActive != pReceiver->bActive)
    {
        pReceiver->bActive = abActive;
        if (abActive)
            ReceiverData_RecalcTunedFreq(pReceiver);
        else
        {
            if (BSSoundHandle_IsValid(&pReceiver->staticSound))
                pReceiver->staticSound.Release(false);
            ReceiverData_SetTunedFreq(pReceiver, 0.0f);
        }
    }
    return pReceiver != 0;
}
}   // namespace f4m_140cc3120

// @f4 0x140cc3250
// RadioManager::SetReceiverVolume   radiomanager.cpp:2506
namespace f4m_140cc3260 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForWrite();
	void UnlockWrite();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy>)
template <class T>
struct BSAutoLockWriteLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForWrite(); }
	static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey.iHandle, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

// The per-receiver radio state: only the volume (+0x50) is known.
struct RadioReceiverData_140cc3260
{
	char pad00[0x50];
	float fVolume;   // 0x50
};

typedef BSPointerHandle<TESObjectREFR> ReceiverHandle;
typedef BSTScatterTableEntry<ReceiverHandle, RadioReceiverData_140cc3260*, BSTScatterTableDefaultKVStorage> ReceiverEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<ReceiverHandle, RadioReceiverData_140cc3260*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<ReceiverHandle>, BSTScatterTableHeapAllocator<ReceiverEntry>, 8> > ReceiverKernel;

struct ReceiverMap_140cc3260
{
	unsigned __int64 uiPad00;
	ReceiverKernel kMap;   // 08
};

extern ReceiverMap_140cc3260 DAT_143789600;
extern BSReadWriteLock DAT_145a6d678;   // RadioStateLock
extern const float DAT_142c48d60;       // 1.0f

namespace RadioManager
{
	bool SetReceiverVolume(BSPointerHandle<TESObjectREFR> ahReceiverRef, float afVolume);
}

// src: PC_PDB_2019 0x140cc3260
bool RadioManager::SetReceiverVolume(BSPointerHandle<TESObjectREFR> ahReceiverRef, float afVolume)
{
	if (afVolume > DAT_142c48d60)
		afVolume = DAT_142c48d60;
	else if (!(afVolume >= 0.0f))
		afVolume = 0.0f;

	RadioReceiverData_140cc3260* pReceiver = 0;
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(DAT_145a6d678);
	if (DAT_143789600.kMap.GetAt(ahReceiverRef, pReceiver))
		pReceiver->fVolume = afVolume;
	return pReceiver != 0;
}
}   // namespace f4m_140cc3260

// @f4 0x140cc3330
// RadioManager::SetReceiverFrequency   radiomanager.cpp:2524
namespace f4m_140cc3340 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForWrite();
	void UnlockWrite();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy>)
template <class T>
struct BSAutoLockWriteLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForWrite(); }
	static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey.iHandle, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

// src: PC_PDB_2019 (`anonymous namespace'::ReceiverData). The anonymous namespace's mangled
// name is unit-specific, so the two callees go by their placeholder names.
class ReceiverData
{
public:
	void ReceiverData_SetCurrFreq(float afFrequency);   // SetCurrFreq
	void ReceiverData_RecalcTunedFreq();                    // RecalcTunedFreq

	char pad00[0x5c];
	bool bTuned;   // 5c
};

extern __declspec(thread) int etMemContextS;

struct AutoMemContext
{
	AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
	~AutoMemContext() { etMemContextS = iOld; }
	int iOld;
};

typedef BSPointerHandle<TESObjectREFR> ReceiverHandle;
typedef BSTScatterTableEntry<ReceiverHandle, ReceiverData*, BSTScatterTableDefaultKVStorage> ReceiverEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<ReceiverHandle, ReceiverData*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<ReceiverHandle>, BSTScatterTableHeapAllocator<ReceiverEntry>, 8> > ReceiverKernel;

struct ReceiverMap_140cc3340
{
	unsigned __int64 uiPad00;
	ReceiverKernel kMap;   // 08
};

extern ReceiverMap_140cc3340 DAT_143789600;
extern BSReadWriteLock DAT_145a6d678;   // RadioStateLock

namespace RadioManager
{
	bool SetReceiverFrequency(BSPointerHandle<TESObjectREFR> ahReceiverRef, float afFrequency);
}

// src: PC_PDB_2019 0x140cc3340
bool RadioManager::SetReceiverFrequency(BSPointerHandle<TESObjectREFR> ahReceiverRef, float afFrequency)
{
	AutoMemContext kMemContext(0x2f);
	ReceiverData* pReceiver = 0;
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(DAT_145a6d678);
	if (DAT_143789600.kMap.GetAt(ahReceiverRef, pReceiver))
	{
		pReceiver->ReceiverData_SetCurrFreq(afFrequency);
		if (pReceiver->bTuned)
			pReceiver->ReceiverData_RecalcTunedFreq();
	}
	return pReceiver != 0;
}
}   // namespace f4m_140cc3340

// @f4 0x140cc3440
// RadioManager::Update   radiomanager.cpp:2229
namespace f4m_140cc3450 {
enum MEM_CONTEXT { kAudioContext = 47 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

struct ReceiverData;
struct ReceiverEntry {
    uint32_t handle;
    ReceiverData* value;
    ReceiverEntry* next;
};

struct ReceiverTable {
    class const_iterator {
    public:
        const_iterator(const ReceiverEntry* entries, unsigned capacity, bool atEnd)
            : current(nullptr), limit(nullptr)
        {
            if (entries) {
                limit = entries + capacity;
                if (atEnd) {
                    current = limit;
                } else {
                    current = entries;
                    const ReceiverEntry* link = nullptr;
                    while (!link && current < limit) {
                        link = current->next;
                        if (!link)
                            ++current;
                    }
                }
            }
        }

        bool operator!=(const const_iterator& rhs) const { return current != rhs.current; }
        const ReceiverEntry* operator->() const { return current; }
        const_iterator& operator++()
        {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }

    private:
        const ReceiverEntry* current;
        const ReceiverEntry* limit;
    };

    const_iterator begin() const { return const_iterator(entries, size, false); }
    const_iterator end() const { return const_iterator(entries, size, true); }

    unsigned allocatorPadding;
    unsigned size;
    unsigned freeCount;
    unsigned lastFree;
    const ReceiverEntry* terminator;
    void* allocator;
    ReceiverEntry* entries;
};

struct TransmitterUpdate {};

struct ReceiverUpdate {
    const float& elapsed;

    BSContainer::ForEachResult lambda_d5b93287_op_call(const TransmitterUpdate&, ReceiverData* receiver) const;
};

struct TransmitterTable {
    BSContainer::ForEachResult BSTScatterTableBase_ForEachImpl_3(const TransmitterUpdate& update);
};

extern "C" BSReadWriteLock DAT_145a6d678;
extern "C" float DAT_145b5b6d0;
extern "C" uint32_t DAT_145a6be38;
extern "C" ReceiverTable DAT_143789608;
extern "C" TransmitterTable DAT_1437895d8;
extern "C" bool DAT_1437894e8;

namespace RadioManager {
// src: PC_PDB_2019 0x140cc3450
void Update()
{
    AutoMemContext memoryContext(kAudioContext);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(DAT_145a6d678);
    const float elapsed = DAT_145b5b6d0;
    DAT_145a6be38 = 0;
    const ReceiverUpdate receiverUpdate = {elapsed};
    const TransmitterUpdate transmitterUpdate;

    ReceiverTable::const_iterator entry = DAT_143789608.begin();
    const ReceiverTable::const_iterator end = DAT_143789608.end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; entry != end && result == BSContainer::kContinue; ++entry)
        result = receiverUpdate.lambda_d5b93287_op_call(transmitterUpdate, entry->value);

    DAT_1437895d8.BSTScatterTableBase_ForEachImpl_3(transmitterUpdate);
    DAT_1437894e8 = false;
}
}
}   // namespace f4m_140cc3450

// @f4 0x140cc5030
// <lambda_4d1281f606b1a74235cff0b5d9b32cf9>::operator()   radiomanager.cpp:506
namespace f4m_140cc5040 {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class HandleManager;

struct HandleEntry {
    unsigned int flags;
    BSHandleRefObject* reference;
};
extern "C" HandleEntry BSPointerHandleManager_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // An entry belongs to the handle only while both its index and age agree.
    static bool GetSmartPointer(ObjectRefHandle& handle, NiPointer<T>& pointer)
    {
        const unsigned indexMask = 0x1fffff;
        const unsigned ageMask = 0x3e00000;
        const unsigned activeMask = 0x4000000;
        if (handle.iBits) {
            unsigned int index = handle.iBits & indexMask;
            unsigned int age = handle.iBits & ageMask;
            HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
            pointer = static_cast<T*>(entry.reference);
            if (!(entry.flags & activeMask) || (entry.flags & ageMask) != age ||
                (pointer->m_uiRefCount >> 11) != index) {
                handle.iBits = 0;
                pointer = 0;
            }
        } else {
            pointer = 0;
        }
        return pointer != 0;
    }
};

namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& hash, unsigned int key, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage;
template<class K> struct BSTScatterTableDefaultHashPolicy;
template<class Entry> struct BSTScatterTableHeapAllocator;
template<class K, class V, class Store> struct BSTScatterTableEntry;
template<class K, class V, class Store, class Hash, class Allocator, unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, Store> Entry;
};

template<class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;
    struct NoOpPreviousValueFunctor {};

    template<class Handler>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value, Handler& previous);

    unsigned int pad_0000;
    unsigned int size;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* terminator;
    void* allocator;
    Entry* entries;
};

template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
private:
    void Rehash();

public:
    static unsigned int Hash(const Key& key)
    {
        unsigned int result;
        BSCRC32::GenerateCRC(result, key.iBits, 0);
        return result;
    }
    void Set(const Key& key, const Value& value)
    {
        unsigned int hash = Hash(key);
        NoOpPreviousValueFunctor previous;
        while (!SetAt(entries, hash, key, value, previous))
            Rehash();
    }
};

class NiAVObject;
class BSISoundOutputModel {
public:
    virtual ~BSISoundOutputModel();
};

class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

class BGSSoundOutput : public TESForm, public BSISoundOutputModel {};
class TESFullName : public BaseFormComponent {
    BSFixedString fullName;
};
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {};

class BSSoundHandle {
public:
    BSSoundHandle() : soundID(0xffffffff), flags(0), state(0) {}
    unsigned char GetSoundType_FUN_141ac81f0() const;
    bool IsPlaying() const;
    bool IsPaused() const;
    bool Play();
    void SetObjectToFollow(NiAVObject* object);
    bool SetPosition(const NiPoint3& position);
    void SetOutputModel(const BSISoundOutputModel* output);
    void SetSoundCategory(const BSISoundCategory* category, unsigned short fade);

private:
    unsigned int soundID;
    unsigned char flags;
    unsigned char state;
};

class BSAudioManager {
public:
    void GetSyncedPlaybackSoundHandle(BSSoundHandle& output, BSSoundHandle& source, unsigned int flags);
};

extern "C" BSAudioManager* BSAudioManager_QInstance(); // BSAudioManager::QPlatformInstance
extern "C" BGSSoundCategory* BGSAudio_QPipboyRadioSoundCategory(); // Pip-Boy radio category
extern "C" BGSSoundCategory* BGSAudio_QWorldRadioSoundCategory(); // BGSAudio::QWorldRadioSoundCategory
extern "C" BGSSoundOutput* BGSAudio_QPipboyVoiceOutputModel(); // BGSAudio::QPipboyVoiceOutputModel

namespace {
struct ReceiverData {
    unsigned char pad_0000[0x38];
    ObjectRefHandle reference;
    unsigned char pad_003c[4];
    BGSSoundOutput* outputModel;
};

struct SceneChannel {
    struct Handles {
        BSSoundHandle source;
        BSSoundHandle playback;
    };

    typedef BSTScatterTableEntry<ObjectRefHandle, Handles, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<ObjectRefHandle, Handles, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<ObjectRefHandle>, BSTScatterTableHeapAllocator<Entry>, 8> Traits;

    unsigned int sceneID;
    BSTScatterTableBase<Traits> receivers;
    ObjectRefHandle syncSource;
};

// Only the TESForm slots are declared in the current TESObjectREFR header.
struct ReferenceVTable {
    void* reserved[140];
    NiAVObject* (*Get3D)(TESObjectREFR* reference);
};

inline void PositionSoundForReceiver(BSSoundHandle& sound, const ObjectRefHandle& receiverHandle)
{
    // Handle lookup may clear a stale handle. Leave the receiver key intact.
    ObjectRefHandle receiver = receiverHandle;
    NiPointer<TESObjectREFR> reference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(receiver, reference);
    if (reference) {
        TESObjectREFR* object = reference;
        NiAVObject* root = (*reinterpret_cast<ReferenceVTable**>(object))->Get3D(object);
        if (root)
            sound.SetObjectToFollow(root);
        else
            sound.SetPosition(object->data.Location);
    }
}
}

extern "C" ReceiverData* DAT_145a6be30; // pPipboyReceiver

// The table uses this receiver callback when synchronizing a scene.
struct lambda_4d1281f606b1a74235cff0b5d9b32cf9 {
    ReceiverData& receiver;
    bool& synchronized;
    SceneChannel*& channel;

    BSContainer::ForEachResult operator()(const ObjectRefHandle& ahReceiver, SceneChannel::Handles& ahHandles) const;
};

// src: PC_PDB_2019 0x140cc5040
BSContainer::ForEachResult lambda_4d1281f606b1a74235cff0b5d9b32cf9::operator()(
    const ObjectRefHandle& ahReceiver, SceneChannel::Handles& ahHandles) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (!(ahReceiver == receiver.reference) &&
        (ahHandles.playback.GetSoundType_FUN_141ac81f0() || ahHandles.source.GetSoundType_FUN_141ac81f0())) {
        // Q14: Set the iteration result before publishing synchronization.
        result = BSContainer::kStop;
        synchronized = true;
        bool bisPipboy = &receiver == DAT_145a6be30;
        SceneChannel::Handles newHandles;
        BGSSoundCategory* pradioCat = bisPipboy ? BGSAudio_QPipboyRadioSoundCategory() : BGSAudio_QWorldRadioSoundCategory();
        // Q14: Name the enclosing references captured by both sound updates.
        SceneChannel*& scene = channel;
        ReceiverData& destination = receiver;
        auto sync = [&](BSSoundHandle& sound, BSSoundHandle& original, unsigned int flags) {
            if (original.GetSoundType_FUN_141ac81f0()) {
                BSAudioManager_QInstance()->GetSyncedPlaybackSoundHandle(sound, original, flags);
                scene->syncSource = ahReceiver;
                if (!bisPipboy)
                    PositionSoundForReceiver(sound, destination.reference);
                sound.SetOutputModel(bisPipboy && flags == 0x90 ? BGSAudio_QPipboyVoiceOutputModel() : destination.outputModel);
                sound.SetSoundCategory(pradioCat, 0);
                if (original.IsPlaying() || original.IsPaused())
                    sound.Play();
            }
        };
        sync(newHandles.playback, ahHandles.playback, 0x8090);
        sync(newHandles.source, ahHandles.source, 0x90);
        channel->receivers.Set(receiver.reference, newHandles);
    }
    return result;
}
}   // namespace f4m_140cc5040

// @f4 0x140cc5790
// `anonymous namespace'::UpdateInteriorReception   radiomanager.cpp:600
namespace f4m_140cc57a0 {
// src: PC_PDB_2019 0x140cc57a0
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

class TESObjectREFR;

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();
    void* allocUnk;
};

struct BSTObjectArenaScrapAlloc {};

template <class T, class Alloc, int N>
class BSTObjectArena : public BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArena()
        : pHead(0)
        , ppTail(&pHead)
        , unk18(0)
        , unk20(0)
        , unk28(0)
        , unk30(0)
        , uiCount(0)
    {}
    ~BSTObjectArena();

    void* pHead;
    void** ppTail;
    void* unk18;
    long long unk20;
    long long unk28;
    void* unk30;
    unsigned int uiCount;
};

class TESObjectCELL {
public:
    char unk00[0x40];
    unsigned char flags40;

    void BuildTeleportDoorList(BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& list);
};

struct ArenaWrapper {
    BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* list;
};

extern void* DAT_145a6be30;
extern BSReadWriteLock DAT_145a6d678;
extern char DAT_1437895d8;
extern "C" void BSTScatterTableBase_ForEachImpl_4(void* target, ArenaWrapper* wrapper);

void UpdateInteriorReception(TESObjectCELL* cell) {
    if ((cell->flags40 & 1) == 0 || !DAT_145a6be30) {
        return;
    }

    BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> list;
    cell->BuildTeleportDoorList(list);
    DAT_145a6d678.LockForWrite();
    ArenaWrapper wrapper;
    wrapper.list = &list;
    BSTScatterTableBase_ForEachImpl_4(&DAT_1437895d8, &wrapper);
    DAT_145a6d678.UnlockWrite();
}
}   // namespace f4m_140cc57a0

// @f4 0x140cc5850
// <lambda_2b1b78817d341d68d712c5f70ca456b6>::operator()   radiomanager.cpp:607
namespace f4m_140cc5860 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

struct RADIO_DATA {
    RADIO_DATA() : fFrequency(0), fUnk04(0), fRange(0), unk0C(false) {}

    float fFrequency;
    float fUnk04;
    float fRange;
    bool unk0C;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetTransmitterData(RADIO_DATA& arData) const;
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                object->IncRefCount();
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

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

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index)
            smartPointer = 0;
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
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

// @f4-second-body 0x140ccc570
template <class Traits>
template <class F>
inline bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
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
            BSTScatterTableBase_Rehash_2();
    }

private:
    void BSTScatterTableBase_Rehash_2(); // Rehash
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace BGSAudio {
float BGSAudio_QPipboyRadioMinFrequency(); // QPipboyRadioMinFrequency
float BGSAudio_QPipboyRadioMaxFrequency(); // QPipboyRadioMaxFrequency
}

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

struct BSTObjectArenaScrapAlloc {
    void* pHeap;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    class const_iterator {
    public:
        const_iterator(const T* apElement, const Page* apPage) : pElement(apElement), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const T& operator*() const { return *pElement; }
        const_iterator& operator++()
        {
            ++pElement;
            if (reinterpret_cast<const char*>(pElement) >= pPage->data + sizeof(pPage->data)) {
                pPage = pPage->pNext;
                if (pPage)
                    pElement = reinterpret_cast<const T*>(pPage->data);
            }
            return *this;
        }

        const T* pElement;
        const Page* pPage;
    };

    const T* EndPos() const
    {
        const char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->data + sizeof(pCurr->data)) {
            Page* pNext = pCurr->pNext;
            if (pNext)
                pPos = pNext->data;
        }
        return reinterpret_cast<const T*>(pPos);
    }
    const_iterator end() const { return const_iterator(EndPos(), 0); }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> ReceiverArena;

float RadioPathSearch_f(TESObjectREFR& arTransmitter, TESObjectREFR& arReceiver, float afRange); // RadioPathSearch

namespace {
struct RangeInfo {
    uint8_t unk00[0x3f];
    bool bInRange;
};
}

namespace A0xa30a2e76 {
struct TransmitterData;

struct ReceiverData {
    BSTHashMap<ObjectRefHandle, RangeInfo*, BSTDefaultScatterTable> map;
};

struct RangeInfoCache {
    RangeInfo* StaticObjectCache_Acquire_2(); // Acquire
};
}

extern A0xa30a2e76::ReceiverData* DAT_145a6be30; // pPipboyReceiver
extern A0xa30a2e76::RangeInfoCache DAT_145a6d680; // RangeInfoCache

namespace {

// the receiver range visitor of RadioManager (a lambda capturing the receivers)
struct RangeVisitor {
    BSContainer::ForEachResult lambda_2b1b7881_op_call(ObjectRefHandle& ahTransRef, A0xa30a2e76::TransmitterData* __formal) const;

    ReceiverArena& rReceivers;
};

// src: PC_PDB_2019 0x140cc5860
BSContainer::ForEachResult RangeVisitor::lambda_2b1b7881_op_call(ObjectRefHandle& ahTransRef, A0xa30a2e76::TransmitterData* __formal) const
{
    NiPointer<TESObjectREFR> sptrans;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTransRef, sptrans);
    RADIO_DATA radioData;
    if (sptrans) {
        bool bhasData = false;
        {
            NiPointer<TESObjectREFR> sptransRef;
            ObjectRefHandle htransRef(ahTransRef);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htransRef, sptransRef);
            if (sptransRef)
                bhasData = sptransRef->GetTransmitterData(radioData);
        }
        if (bhasData && !radioData.unk0C) {
            float ffrequency = radioData.fFrequency;
            if (ffrequency >= BGSAudio::BGSAudio_QPipboyRadioMinFrequency() && !(ffrequency > BGSAudio::BGSAudio_QPipboyRadioMaxFrequency())) {
                bool binRange = false;
                for (TESObjectREFR* preceiver : rReceivers) {
                    if (!preceiver->IsDisabled() && !(RadioPathSearch_f(*sptrans, *preceiver, radioData.fRange) > radioData.fRange)) {
                        binRange = true;
                        break;
                    }
                }
                RangeInfo* prangeInfo;
                if (!DAT_145a6be30->map.GetAt(ahTransRef, prangeInfo)) {
                    prangeInfo = DAT_145a6d680.StaticObjectCache_Acquire_2();
                    DAT_145a6be30->map.SetAt(ahTransRef, prangeInfo);
                }
                prangeInfo->bInRange = binRange;
            }
        }
    }
    return BSContainer::kContinue;
}

}
}   // namespace f4m_140cc5860

// @f4 0x140cc5b90
// <lambda_a048067fece284b45142c3b22067cf4f>::operator()   radiomanager.cpp:677
namespace f4m_140cc5ba0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

struct RADIO_DATA {
    RADIO_DATA() : fFrequency(0), fUnk04(0), unk08(0), unk0C(false) {}

    float fFrequency;
    float fUnk04;
    uint32_t unk08;
    bool unk0C;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetTransmitterData(RADIO_DATA& arData) const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                object->IncRefCount();
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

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

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index)
            smartPointer = 0;
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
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

namespace BGSAudio {
float BGSAudio_QPipboyRadioMinFrequency(); // QPipboyRadioMinFrequency
float BGSAudio_QPipboyRadioMaxFrequency(); // QPipboyRadioMaxFrequency
}

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace A0xa30a2e76 {
struct TransmitterData {
    uint8_t unk00[0x34];
    ObjectRefHandle unk34;
    uint8_t unk38[0x06];
    bool bDetected;
};

struct RangeInfo {
    uint8_t unk00[0x3c];
    bool bDetected;
};

struct ReceiverSlot {
    uint8_t unk00[0x20];
    uint32_t unk20;
    uint8_t unk24[0x0c];
    uint32_t unk30;
};

struct ReceiverData {
    RangeInfo* ReceiverData_UpdateRangeInfo(ObjectRefHandle ahTransRef, const RADIO_DATA& arRadioData, ObjectRefHandle ahSource, ReceiverSlot* apSlot); // UpdateRangeInfo

    BSTHashMap<ObjectRefHandle, ReceiverSlot*, BSTDefaultScatterTable> map;
};

void AddDetectedTransmitter_f(TransmitterData* apTransData); // AddDetectedTransmitter
}

extern uint32_t DAT_145a6be38; // uiPathSearchesThisFrame
extern A0xa30a2e76::ReceiverData* DAT_145a6be30; // pPipboyReceiver

namespace {

// the transmitter visitor of RadioManager (a lambda without captures)
struct TransmitterVisitor {
    BSContainer::ForEachResult lambda_a048067f_op_call(const ObjectRefHandle& ahTransRef, A0xa30a2e76::TransmitterData* apTransData) const;
};

// src: PC_PDB_2019 0x140cc5ba0
BSContainer::ForEachResult TransmitterVisitor::lambda_a048067f_op_call(const ObjectRefHandle& ahTransRef, A0xa30a2e76::TransmitterData* apTransData) const
{
    DAT_145a6be38 = 0;
    RADIO_DATA radioData;
    bool bhasData = false;
    {
        NiPointer<TESObjectREFR> sptransRef;
        ObjectRefHandle htransRef(ahTransRef);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htransRef, sptransRef);
        if (sptransRef)
            bhasData = sptransRef->GetTransmitterData(radioData);
    }
    if (bhasData) {
        float ffrequency = radioData.fFrequency;
        if (ffrequency >= BGSAudio::BGSAudio_QPipboyRadioMinFrequency() && !(ffrequency > BGSAudio::BGSAudio_QPipboyRadioMaxFrequency())) {
            A0xa30a2e76::ReceiverData* preceiver = DAT_145a6be30;
            A0xa30a2e76::ReceiverSlot* pslot = 0;
            if (preceiver->map.GetAt(ahTransRef, pslot)) {
                pslot->unk30 = 0;
                pslot->unk20 = 0;
            }
            if (DAT_145a6be30->ReceiverData_UpdateRangeInfo(ahTransRef, radioData, apTransData->unk34, pslot)->bDetected) {
                apTransData->bDetected = true;
                A0xa30a2e76::AddDetectedTransmitter_f(apTransData);
            }
        }
    }
    return BSContainer::kContinue;
}

}
}   // namespace f4m_140cc5ba0

// @f4 0x140cc68a0
// `anonymous namespace'::CheckForDeferredTeleportDoorDistanceResults   radiomanager.cpp:1289
namespace f4m_140cc68b0 {
struct RADIO_DATA
{
    float fRadioStation;
    float fMinWeakSignalRange;
    float fMaxWeakSignalRange;
    bool bIgnoreDistanceCheck;
};

struct ReceiverData;

struct PipboyRadioFlagHolder
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint8_t uiFlags;
};

struct PipboyRadioManager
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0;
    PipboyRadioFlagHolder* pHolder;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
public:
    void Deallocate(void* apMemory, bool abAligned);
    friend inline void FreeGameMemory(void* apMemory);
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern float DAT_143789548;
extern float DAT_1437895c0;
extern float DAT_142c48d60;
extern ReceiverData* DAT_145a6be30;
extern PipboyRadioManager* pPlayer;

inline void FreeGameMemory(void* apMemory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(apMemory, false);
}

class TeleportPath
{
public:
    uint64_t unk00;
    float ComputeLength();
};

class BSPathingRequest
{
public:
    virtual void DeleteThis(unsigned int flags);

    volatile long uiRefCount;
    uint32_t pad0c;
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    TeleportPath Path;

    inline void IncRef()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    inline void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }
};

class BSPathingSolution
{
public:
    volatile long uiRefCount;

    ~BSPathingSolution();

    inline void IncRef()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    inline void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
        {
            this->~BSPathingSolution();
            FreeGameMemory(this);
        }
    }
};

class BSActorPathingMessageQueue;
void* BSActorPathingMessageQueue_scalar_deleting_destructor(BSActorPathingMessageQueue* apQueue, unsigned int auiFlags);

class BSActorPathingMessage;

class BSActorPathingMessageQueue
{
public:
    volatile long uiRefCount;

    bool TryPop(BSActorPathingMessage& arMessage);

    inline void IncRef()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    inline void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            BSActorPathingMessageQueue_scalar_deleting_destructor(this, 1);
    }
};

template <class T>
class BSTSmartPointer
{
public:
    T* pObject;

    inline BSTSmartPointer() : pObject(0) {}
    inline BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    inline BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    inline ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }

    inline BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    inline T* operator->() const { return pObject; }
    inline operator T*() const { return pObject; }
};

class BSActorPathingMessage
{
public:
    uint32_t eType;
    uint32_t pad04;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;

    BSActorPathingMessage();
    inline ~BSActorPathingMessage() {}
};

struct RangeInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSTSmartPointer<BSActorPathingMessageQueue> spQueue;
    uint64_t unk20;
    float fDistance;
    float fSignalLevel;
    float fTimer;
    uint32_t unk34;
    uint32_t unk38;
    uint16_t unk3c;
    bool bInRange;
    bool bPrevInRange;
};

float CalcSignalLevel(float afDistance, float afMinRange, float afMaxRange);

// src: PC_PDB_2019 0x140cc68b0
bool CheckForDeferredTeleportDoorDistanceResults(const ReceiverData* const apReceiverDataC, const RADIO_DATA& arRadioData, RangeInfo* apCurrRange)
{
    bool bResult = false;
    if (apCurrRange && apCurrRange->spQueue)
    {
        BSActorPathingMessage resultMsg;
        if (apCurrRange->spQueue->TryPop(resultMsg))
        {
            apCurrRange->fTimer = DAT_143789548;
            BSTSmartPointer<BSPathingRequest> spRequest(resultMsg.spRequest);
            if (resultMsg.eType == 0 && spRequest)
            {
                float fDist = spRequest->Path.ComputeLength();
                if (apReceiverDataC == DAT_145a6be30)
                {
                    PipboyRadioManager* pMgr = pPlayer;
                    if (pMgr && pMgr->pHolder && (pMgr->pHolder->uiFlags & 1))
                    {
                        if (apCurrRange->bPrevInRange && fDist > arRadioData.fMaxWeakSignalRange)
                        {
                            fDist = arRadioData.fMaxWeakSignalRange - DAT_142c48d60;
                        }
                        else if (!apCurrRange->bPrevInRange && !(fDist > arRadioData.fMaxWeakSignalRange))
                        {
                            fDist = arRadioData.fMaxWeakSignalRange + DAT_142c48d60;
                        }
                    }
                }
                apCurrRange->fDistance = fDist;
                apCurrRange->fSignalLevel = CalcSignalLevel(fDist, arRadioData.fMinWeakSignalRange, arRadioData.fMaxWeakSignalRange);
                bResult = true;
                apCurrRange->bInRange = !(fDist > arRadioData.fMaxWeakSignalRange);
            }
            else
            {
                apCurrRange->fTimer *= DAT_1437895c0;
            }

            spRequest = 0;
            resultMsg.spRequest = 0;
            resultMsg.spSolution = 0;
            apCurrRange->spQueue = 0;
        }
    }
    return bResult;
}
}   // namespace f4m_140cc68b0

// @f4 0x140ccaea0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTable   bstscattertable.h:1505
namespace f4m_140ccadc0 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCountAndHandle)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int uiRefCountAndHandle;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCountAndHandle)); }
    void DecRefCount() { BSHandleRefObject::DecRefCount(); }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};
class HandleManager;
struct BSHandleEntry
{
    unsigned int uiFlags;
    BSHandleRefObject* pObject;
};
// The handle manager's entry table.
extern BSHandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiHandle = arHandle.kHandle.uiHandle;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & 0x1fffff;
            const unsigned int uiAge = uiHandle & 0x3e00000;
            BSHandleEntry& kEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            arSmartPointer = kEntry.pObject ? static_cast<T*>(kEntry.pObject) : 0;
            if (!((kEntry.uiFlags >> 26) & 1) || (kEntry.uiFlags & 0x3e00000) != uiAge ||
                (arSmartPointer->uiRefCountAndHandle >> 11) != uiIndex)
            {
                arHandle.kHandle.uiHandle = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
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

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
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
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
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

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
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

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};


void RegisterRadioTransmitterImpl(TESObjectREFR& arRef, unsigned int auiFrequency, TESObjectREFR* apRadio, bool abForce);

// The lambda passed to ForEach (captures the radio): register every transmitter that still exists.
struct RegisterTransmitterFunctor
{
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& arhRef) const
    {
        BSPointerHandle<TESObjectREFR> hRef = arhRef;
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
        if (spRef)
            RegisterRadioTransmitterImpl(*spRef, 0, pRadio, false);
        return BSContainer::kContinue;
    }
    TESObjectREFR* pRadio;
};

typedef BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > TransmitterSet;

// BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachConstShimFunctor<lambda> >; a lambda type cannot be
// named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x140ccadc0
void BSTScatterTableBase_ForEachImpl_5(const TransmitterSet::table_type* apTable, const TransmitterSet::SetForEachConstShimFunctor<RegisterTransmitterFunctor>& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_140ccadc0
