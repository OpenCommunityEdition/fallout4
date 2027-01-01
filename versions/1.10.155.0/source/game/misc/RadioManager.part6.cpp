#include "f4_common.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include <string.h>
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"

// @f4 0x140cc1df0
// RadioManager::RadioSound   radiomanager.cpp:2084
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140cc1e00 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned current) : previous(etMemContextS) {
    etMemContextS = current;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
extern BSReadWriteLock DAT_145a6d678;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}
class WriteGuard {
  BSReadWriteLock *lock;

public:
  explicit WriteGuard(BSReadWriteLock &l) : lock(&l) { lock->LockForWrite(); }
  ~WriteGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
// The member writes its result through a second argument after the reference.
extern ReferenceHandle *TESObjectREFR_GetHandle(TESObjectREFR *self, ReferenceHandle *result);
template <class T> struct RadioMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    void init(const unsigned &id, T const &data, Entry *chain) {
      key = id;
      value = data;
      next = chain;
    }
    bool matches(const unsigned &value) const { return key == value; }
  };
  char allocator[8];
  struct NoOpPreviousValueHandler {};
  struct Storage {
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    __forceinline Entry *find(const unsigned &key) const {
      unsigned hash;
      BSCRC32::GenerateCRC(hash, key, 0);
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
      return found;
    }
    __forceinline bool get(const unsigned &key, T &out) const {
      Entry *found = find(key);
      bool valid = found != 0;
      if (valid)
        out = found->value;
      return valid;
    }
  } storage;
  static unsigned Hash(const unsigned &key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
};

class BSISoundDescriptor {
public:
  struct ExtraResolutionData;
  void *vtable;
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class BSSoundHandle {
public:
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  BSSoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  BSSoundHandle first, second;
};
class SceneChannel : public RadioMap<SoundPair> {
public:
  unsigned current, soundID;
  float remaining;
  bool active;
};
struct TransmitterData {
  RadioMap<SceneChannel *> channels;
};
struct BSISoundOutputModel {
  void *vtable;
};
struct BSISoundCategory {
  void *vtable;
};
struct BGSSoundOutput : TESForm, BSISoundOutputModel {};
struct CategoryForm : TESForm {
  char categoryData[0x10];
};
struct BGSSoundCategory : CategoryForm, BSISoundCategory {};
struct Receiver {
  char stationData[0x38];
  ReferenceHandle handle;
  BGSSoundOutput *output;
};
extern Receiver *DAT_145a6be30;
extern RadioMap<TransmitterData *> DAT_1437895d0;
extern RadioMap<Receiver *> DAT_143789600;
extern char DAT_145a6ce70[];
extern SceneChannel *StaticObjectCache_Acquire(void *);
typedef RadioMap<SceneChannel *> ChannelMap;
typedef ChannelMap::Entry ChannelEntry;
extern ChannelEntry *BSTScatterTableKernel_GetNewEntry(ChannelMap::Storage *, ChannelEntry *);
// Both table operations receive the storage object in the first argument.
// @f4-second-body 0x140ccc160
bool BSTScatterTableKernel_SetAt(ChannelMap::Storage *self, ChannelEntry *apTable, unsigned auiHashValue,
                   const unsigned &aKey, SceneChannel *const &aValue,
                   ChannelMap::NoOpPreviousValueHandler &arPreviousValueHandler) {
  bool inserted = false;
  if (apTable) {
    ChannelEntry *slot = apTable + (size_t(auiHashValue) & (self->capacity - 1));
    if (!slot->next) {
      slot->init(aKey, aValue, self->sentinel);
      --self->freeCount;
      inserted = true;
    } else {
      ChannelEntry *e = slot;
      do {
        if (e->key == aKey) {
          e->value = aValue;
          inserted = true;
          break;
        }
        e = e->next;
      } while (e != self->sentinel);
      if (!inserted) {
        ChannelEntry *fresh = BSTScatterTableKernel_GetNewEntry(self, apTable);
        if (fresh) {
          unsigned hash = ChannelMap::Hash(slot->key);
          ChannelEntry *home = apTable + (size_t(hash) & (self->capacity - 1));
          if (slot == home) {
            fresh->init(aKey, aValue, slot->next);
            slot->next = fresh;
          } else {
            while (home->next != slot)
              home = home->next;
            memcpy_s(fresh, sizeof(*fresh), slot, sizeof(*slot));
            home->next = fresh;
            slot->init(aKey, aValue, self->sentinel);
          }
          inserted = true;
        }
      }
    }
  }
  return inserted;
}

extern void BSTScatterTableBase_Rehash(RadioMap<SceneChannel *>::Storage *);
extern bool BSTScatterTableKernel_SetAt_2(RadioMap<SoundPair>::Storage *,
                          RadioMap<SoundPair>::Entry *, unsigned,
                          const ReferenceHandle &, const SoundPair &,
                          RadioMap<SoundPair>::NoOpPreviousValueHandler &);
extern void BSTScatterTableBase_Rehash_2(RadioMap<SoundPair>::Storage *);
extern unsigned BSSoundHandle_IsValid(const BSSoundHandle *);
extern unsigned short BGSAudio_QRadioStaticAttackTimeMS();
extern bool BSSoundHandle_FadeOutAndRelease(BSSoundHandle *, unsigned short);
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
extern BSAudio &BSAudioManager_QInstance();
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *, BSSoundHandle &,
                          const BSISoundDescriptor &, float, unsigned,
                          BSISoundDescriptor::ExtraResolutionData *);
extern void BSAudioManager_GetSyncedPlaybackSoundHandle(BSAudioManager *, BSSoundHandle &, BSSoundHandle &,
                          unsigned);
// The receiver argument is passed indirectly using a fresh handle copy.
extern void SetSoundPositionFromReceiver(BSSoundHandle &, const ReferenceHandle &);
extern BGSSoundCategory *BGSAudio_QPipboyRadioSoundCategory();
extern BGSSoundCategory *BGSAudio_QWorldRadioSoundCategory();
extern void BSSoundHandle_SetOutputModel(BSSoundHandle *, const BSISoundOutputModel *);
extern void BSSoundHandle_SetSoundCategory(BSSoundHandle *, const BSISoundCategory *,
                          unsigned short);
extern bool BSSoundHandle_Play(BSSoundHandle *);
struct ReceiverArray : BSScrapArrayAllocator, BSTArrayBase {
  explicit ReceiverArray(unsigned n) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    InitialReserve(functor, n, sizeof(Receiver *));
  }
  ~ReceiverArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  struct Iterator {
    Receiver **p;
    Iterator(Receiver **at) : p(at) {}
    Receiver *const &operator*() const { return *p; }
    Iterator &operator++() { ++p; return *this; }
    bool operator!=(const Iterator &other) const { return p != other.p; }
  };
  Receiver **buffer() const { return static_cast<Receiver **>(data); }
  Iterator begin() const {
    return Iterator(size == 0 ? nullptr : buffer());
  }
  Iterator end() const {
    return Iterator(size == 0 ? nullptr : buffer() + size);
  }
};
struct CollectReceivers {
  TransmitterData *transmitter;
  ReceiverArray &active;
};
extern void BSTScatterTableBase_ForEachImpl(void *, const CollectReceivers &);

namespace RadioManager {
static __forceinline void Set(RadioMap<SoundPair>::Storage &table,
                       const ReferenceHandle &key, SoundPair const &value) {
  RadioMap<SoundPair>::NoOpPreviousValueHandler previous;
  unsigned hash = RadioMap<SoundPair>::Hash(key.iBits);
  while (!BSTScatterTableKernel_SetAt_2(&table, table.entries, hash, key, value, previous))
    BSTScatterTableBase_Rehash_2(&table);
}

static __forceinline void Set(RadioMap<SceneChannel *>::Storage &table,
                       const unsigned &key, SceneChannel *value) {
  RadioMap<SceneChannel *>::NoOpPreviousValueHandler previous;
  unsigned hash = RadioMap<SceneChannel *>::Hash(key);
  while (!BSTScatterTableKernel_SetAt(&table, table.entries, hash, key, value, previous))
    BSTScatterTableBase_Rehash(&table);
}

// src: PC_PDB_2019 0x140cc1e00
unsigned RadioSound(unsigned auiSceneID, TESObjectREFR &arTransmitterRef,
                    BGSSoundDescriptorForm &arSound, float afDurationRemaining) {
  unsigned result = ~0u;
  MemoryContext context(47);
  WriteGuard guard(DAT_145a6d678);
  ReceiverArray activeReceiversA(DAT_143789600.storage.capacity -
                                 DAT_143789600.storage.freeCount);
  ReferenceHandle htransRef;
  TESObjectREFR_GetHandle(&arTransmitterRef, &htransRef);
  TransmitterData *transmitter;
  if (!DAT_1437895d0.storage.get(htransRef.iBits, transmitter))
    return result;
  {
    CollectReceivers collect = {transmitter, activeReceiversA};
    BSTScatterTableBase_ForEachImpl(&DAT_143789600.storage, collect);
  }
  if (activeReceiversA.size > 0u) {
    SceneChannel *pchannel;
    RadioMap<SceneChannel *>::Storage &channels = transmitter->channels.storage;
    bool present;
    {
      auto *entry = channels.find(auiSceneID);
      present = entry != 0;
      if (present)
        pchannel = entry->value;
    }
    if (!present) {
      pchannel = StaticObjectCache_Acquire(DAT_145a6ce70);
      Set(channels, auiSceneID, pchannel);
    }
    BSSoundHandle hfirstOne;
    for (Receiver *const &receiver : activeReceiversA) {
      SoundPair receiverHandles;
      RadioMap<SoundPair>::Entry *entry =
          pchannel->storage.find(receiver->handle.iBits);
      if (entry)
        receiverHandles = entry->value;
      if (static_cast<unsigned char>(BSSoundHandle_IsValid(&receiverHandles.second)))
        BSSoundHandle_FadeOutAndRelease(&receiverHandles.second, BGSAudio_QRadioStaticAttackTimeMS());
      if (hfirstOne.instance == ~0u) {
        BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), receiverHandles.second, arSound,
                      0.0f, 0x8090, 0);
        hfirstOne = receiverHandles.second;
        pchannel->current = receiver->handle.iBits;
      } else
        BSAudioManager_GetSyncedPlaybackSoundHandle(&BSAudioManager_QInstance(), receiverHandles.second, hfirstOne,
                      0x8090);
      if (receiver != DAT_145a6be30)
        SetSoundPositionFromReceiver(receiverHandles.second, ReferenceHandle(receiver->handle));
      BSSoundHandle_SetOutputModel(&receiverHandles.second, receiver->output);
      BGSSoundCategory *category =
          receiver == DAT_145a6be30 ? BGSAudio_QPipboyRadioSoundCategory() : BGSAudio_QWorldRadioSoundCategory();
      BSSoundHandle_SetSoundCategory(&receiverHandles.second, category, 0);
      BSSoundHandle_Play(&receiverHandles.second);
      Set(pchannel->storage, receiver->handle, receiverHandles);
    }
    pchannel->active = true;
    pchannel->remaining = afDurationRemaining > 0 ? afDurationRemaining : 0;
    pchannel->soundID = result = arSound.iFormID;
  }
  return result;
}
} // namespace RadioManager
}   // namespace f4m_140cc1e00
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140cc2330
// RadioManager::RadioFile   radiomanager.cpp:2014
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140cc2340 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140cc2340

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~AutoMemContext() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

class TESObjectREFR;

template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { this->handle = arOther.handle; }
    bool operator==(const BSPointerHandle& arOther) const { return this->handle == arOther.handle; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

namespace BSResource {
struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;
};

struct ID : public FileID {
    unsigned int uiDir;
};
}

class BSISoundOutputModel {
public:
    virtual ~BSISoundOutputModel();
};

class BGSSoundOutputBase {
public:
    virtual ~BGSSoundOutputBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class BGSSoundOutput : public BGSSoundOutputBase, public BSISoundOutputModel {
};

class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

class BGSSoundCategoryBase {
public:
    virtual ~BGSSoundCategoryBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BGSSoundCategory : public BGSSoundCategoryBase, public BSISoundCategory {
};

class BSSoundHandle {
public:
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}
    void Clear() { iSoundID = 0xffffffff; bAssumeSuccess = false; eState = 0; }
    bool BSSoundHandle_IsValid() const;
    bool FadeOutAndRelease(unsigned short ausFadeTimeMS);
    void SetOutputModel(const BSISoundOutputModel* apOutputModel);
    void SetSoundCategory(const BSISoundCategory* apCategory, unsigned short ausFlags);
    bool Play();

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

class BSAudioManager {
public:
    void GetSoundHandleByFile(BSSoundHandle& arHandle, const BSResource::ID& arFile, unsigned int auiFlags, unsigned char aePriority, const char* apDebugName);
    void GetSyncedPlaybackSoundHandle(BSSoundHandle& arHandle, BSSoundHandle& arSyncHandle, unsigned int auiFlags);
};

BSAudioManager* BSAudioManager_QInstance();

namespace BGSAudio {
unsigned short QRadioStaticAttackTimeMS();
}

BGSSoundOutput* BGSAudio_QPipboyVoiceOutputModel();
BGSSoundCategory* BGSAudio_QPipboyRadioSoundCategory();
BGSSoundCategory* BGSAudio_QWorldRadioSoundCategory();

void SetSoundPositionFromReceiver(BSSoundHandle& arHandle, ObjectRefHandle ahReceiver);

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(unsigned int auiCapacity)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCapacity, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    unsigned int QSize() const { return size; }
    struct iterator {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        iterator(const iterator& o) : ptr(o.ptr) {}
        bool operator!=(const iterator& o) const { return ptr != o.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
    };
    iterator begin()
    {
        T* p = static_cast<T*>(this->data);
        if (!size)
            p = 0;
        return iterator(p);
    }
    iterator end()
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(this->data) + size;
        return iterator(p);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned int auiCapacity) : BSTArray<T, BSScrapArrayAllocator>(auiCapacity) {}
};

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

template <>
struct BSTScatterTableDefaultHashPolicy<ObjectRefHandle> {
    static bool Equal(const ObjectRefHandle& left, const ObjectRefHandle& right) { return left == right; }
    static unsigned int Hash(const ObjectRefHandle& key)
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

    bool BSTScatterTableKernel_SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor);
    bool BSTScatterTableKernel_SetAt_2(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140ccc160
template <class Traits>
bool BSTScatterTableKernel<Traits>::BSTScatterTableKernel_SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor)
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

// @f4-second-body 0x140cccb30
template <class Traits>
bool BSTScatterTableKernel<Traits>::BSTScatterTableKernel_SetAt_2(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor)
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

    __forceinline void SetAtCh(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::BSTScatterTableKernel_SetAt(this->entries, hash, key, value, functor))
            BSTScatterTableBase_Rehash();
    }

    __forceinline void SetAtHd(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::BSTScatterTableKernel_SetAt_2(this->entries, hash, key, value, functor))
            BSTScatterTableBase_Rehash_2();
    }

    void BSTScatterTableBase_Rehash();
    void BSTScatterTableBase_Rehash_2();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> Traits;

    uint32_t GetSize() const { return table.size - table.freeCount; }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<Traits> table;
};

struct ReceiverData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ObjectRefHandle hReceiver;
    uint32_t unk3c;
    BGSSoundOutput* pOutputModel;
};

struct SceneChannel {
    struct Handles {
        BSSoundHandle First;
        BSSoundHandle Second;
    };

    typedef BSTHashMap<ObjectRefHandle, Handles, BSTDefaultScatterTable> HandlesMap;

    HandlesMap handlesMap;
    ObjectRefHandle hPrimaryReceiver;
};

struct TransmitterData {
    typedef BSTHashMap<unsigned int, SceneChannel*, BSTDefaultScatterTable> ChannelMap;

    ChannelMap channels;
};

struct CollectActiveReceivers {
    CollectActiveReceivers(TransmitterData* apTransmitter, BSScrapArray<ReceiverData*>& arActive)
        : pTransmitter(apTransmitter), activeReceiversA(arActive) {}

    TransmitterData* pTransmitter;
    BSScrapArray<ReceiverData*>& activeReceiversA;
};

struct ActiveReceiverTable {
    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;

    uint32_t GetSize() const { return size - freeCount; }

    void BSTScatterTableBase_ForEachImpl(const CollectActiveReceivers& arFunctor) const;
};

struct SceneChannelCache {
    SceneChannel* StaticObjectCache_Acquire();
};

extern BSReadWriteLock DAT_145a6d678;
extern BSTHashMap<ObjectRefHandle, TransmitterData*, BSTDefaultScatterTable> DAT_1437895d0;
extern ActiveReceiverTable DAT_143789608;
extern SceneChannelCache DAT_145a6ce70;
extern ReceiverData* DAT_145a6be30;

namespace RadioManager {

// src: PC_PDB_2019 0x140cc2340
void RadioFile(unsigned int auiSceneID, TESObjectREFR& arTransmitterRef, BSSoundHandle& ahOutHandle, const BSResource::ID& arFile, const char* apDebugName)
{
    AutoMemContext memContext(47);
    ahOutHandle.Clear();
    BSAutoWriteLock lock(DAT_145a6d678);

    BSScrapArray<ReceiverData*> activeReceiversA(DAT_143789608.GetSize());
    ObjectRefHandle htransRef = arTransmitterRef.GetHandle();

    TransmitterData* ptransmitter = 0;
    DAT_1437895d0.GetAt(htransRef, ptransmitter);
    if (ptransmitter) {
        DAT_143789608.BSTScatterTableBase_ForEachImpl(CollectActiveReceivers(ptransmitter, activeReceiversA));

        if (activeReceiversA.QSize() > 0) {
            SceneChannel* pchannel = 0;
            if (!ptransmitter->channels.GetAt(auiSceneID, pchannel)) {
                pchannel = DAT_145a6ce70.StaticObjectCache_Acquire();
                ptransmitter->channels.table.SetAtCh(auiSceneID, pchannel);
            }

            for (BSScrapArray<ReceiverData*>::iterator it = activeReceiversA.begin(), end = activeReceiversA.end(); it != end; ++it) {
                SceneChannel::Handles receiverHandles;
                pchannel->handlesMap.GetAt((*it)->hReceiver, receiverHandles);

                if (receiverHandles.First.BSSoundHandle_IsValid())
                    receiverHandles.First.FadeOutAndRelease(BGSAudio::QRadioStaticAttackTimeMS());

                if (ahOutHandle.iSoundID == 0xffffffff) {
                    BSAudioManager_QInstance()->GetSoundHandleByFile(receiverHandles.First, arFile, 0x90, 0x80, apDebugName);
                    ahOutHandle = receiverHandles.First;
                    pchannel->hPrimaryReceiver = (*it)->hReceiver;
                } else {
                    BSAudioManager_QInstance()->GetSyncedPlaybackSoundHandle(receiverHandles.First, ahOutHandle, 0x90);
                }

                bool bpipboy = (*it == DAT_145a6be30);
                BGSSoundOutput* poutputModel;
                if (!bpipboy) {
                    ObjectRefHandle hrec = (*it)->hReceiver;
                    SetSoundPositionFromReceiver(receiverHandles.First, hrec);
                    poutputModel = (*it)->pOutputModel;
                } else {
                    poutputModel = BGSAudio_QPipboyVoiceOutputModel();
                }
                receiverHandles.First.SetOutputModel(poutputModel);

                BGSSoundCategory* pcategory = bpipboy ? BGSAudio_QPipboyRadioSoundCategory() : BGSAudio_QWorldRadioSoundCategory();
                receiverHandles.First.SetSoundCategory(pcategory, 0);
                receiverHandles.First.Play();

                pchannel->handlesMap.table.SetAtHd((*it)->hReceiver, receiverHandles);
            }
        }
    }
}

}
}   // namespace f4m_140cc2340
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
