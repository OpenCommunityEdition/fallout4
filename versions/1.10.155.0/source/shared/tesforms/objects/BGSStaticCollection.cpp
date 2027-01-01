#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <string.h>
#include <functional>
#include <intrin.h>
#include "BSTArray.h"
#include <atomic>
#include <xmmintrin.h>

// @f4 0x1402fc760
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402fc770 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402fc770

// @f4 0x1402fc7b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402fc7c0 {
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
}   // namespace f4m_1402fc7c0

// @f4 0x1402fc800
// BGSStaticCollection::BGSStaticCollection   bgsstaticcollection.cpp:146
namespace f4m_1402fc810 {
uint64_t TESBoundObject_ctor();
uint64_t BGSModelMaterialSwap_ctor(uint64_t);

extern unsigned char DAT_142c72df8[];
extern unsigned char DAT_142c73138[];

uint64_t BGSStaticCollection_ctor(uint64_t arg1)
{
    TESBoundObject_ctor();
    BGSModelMaterialSwap_ctor(arg1 + 0x68);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c72df8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x25;
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c73138);
    *reinterpret_cast<uint64_t*>(arg1 + 0xa8) = 0;
    return arg1;
}
}   // namespace f4m_1402fc810

// @f4 0x1402fc860
// BGSStaticCollection::~BGSStaticCollection   bgsstaticcollection.cpp:154
namespace f4m_1402fc870 {
// The static-collection vtable and its BGSModelMaterialSwap sub-vtable.  src: RTTI
extern "C" char DAT_142c72df8[];
extern "C" char DAT_142c73138[];

// The engine's per-thread construction mode.  src: reasoned name
extern "C" __declspec(thread) uint32_t etMemContextS;

// The static collection being constructed.  src: RTTI
struct StaticCollection {
    void* vtable;       // +0x00
    char pad08[0x08];
    uint32_t flags;     // +0x10
    char pad14[0x54];
    void* vtable68;     // +0x68
};

void BGSStaticCollection_ClearDataMap(StaticCollection* self, int mode);
void TESForm_ClearData(StaticCollection* self);
void BGSModelMaterialSwap_dtor(void* materialSwap);
void TESBoundObject_dtor(StaticCollection* self);

// Saves the thread construction mode and restores it when released.  src: reasoned name
struct ModeGuard {
    uint32_t saved;

    explicit ModeGuard(uint32_t mode)
    {
        saved = etMemContextS;
        etMemContextS = mode;
    }

    void Release()
    {
        etMemContextS = saved;
    }
};

// Builds the collection's bases and resets the thread construction mode.  src: reasoned name
void BGSStaticCollection_dtor(StaticCollection* self)
{
    self->vtable = DAT_142c72df8;
    self->vtable68 = DAT_142c73138;

    ModeGuard guard(0x62);

    bool alreadyBuilt = ((self->flags >> 14) & 1) != 0;
    if (!alreadyBuilt)
        BGSStaticCollection_ClearDataMap(self, 0);

    TESForm_ClearData(self);

    guard.Release();

    BGSModelMaterialSwap_dtor((char*)self + 0x68);
    TESBoundObject_dtor(self);
}
}   // namespace f4m_1402fc870

// @f4 0x1402fc900
// BGSStaticCollection::ClearData   bgsstaticcollection.cpp:161
namespace f4m_1402fc910 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_1402fc910
{
    explicit ScopedMemoryContext_1402fc910(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1402fc910() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Form_1402fc910
{
    char pad00[0x10];
    uint32_t flags;         // 0x10

    bool IsLoaded() const { return (flags >> 14) & 1; }
};

void BGSStaticCollection_ClearDataMap(Form_1402fc910* form, uint32_t arg) throw();
void TESForm_ClearData(Form_1402fc910* form) throw();

void BGSStaticCollection_ClearData(Form_1402fc910* form)
{
    ScopedMemoryContext_1402fc910 scope(0x62);
    if (!form->IsLoaded())
        BGSStaticCollection_ClearDataMap(form, 0);
    TESForm_ClearData(form);
}
}   // namespace f4m_1402fc910

// @f4 0x1402fd420
// BGSStaticCollection::ClearDataMap   bgsstaticcollection.cpp:830
namespace f4m_1402fd430 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AnimGraph;
void BSTScatterTableBase_KillTable(AnimGraph* graph, void* result, bool flag);
void BSTScatterTableBase_dtor(AnimGraph* graph);

struct AnimHolder {
    uint64_t unk00;
    uint8_t graph[8];
};

struct AnimOwner {
    void BGSStaticCollection_ClearDataMap();

    uint8_t unk00[0xa8];
    AnimHolder* holder;
};

// Shuts down and frees the animation holder.
void AnimOwner::BGSStaticCollection_ClearDataMap() {
    if (holder) {
        uint8_t result[8];
        BSTScatterTableBase_KillTable(reinterpret_cast<AnimGraph*>(holder->graph), result, true);
        AnimHolder* old = holder;
        if (old) {
            BSTScatterTableBase_dtor(reinterpret_cast<AnimGraph*>(old->graph));
            GetMemoryManager()->Deallocate(old, false);
        }
        holder = 0;
    }
}
}   // namespace f4m_1402fd430

// @f4 0x1402fd7b0
// BGSStaticCollection::RemoveObjectFromDataMap   bgsstaticcollection.cpp:892
namespace f4m_1402fd7c0 {
class MemoryManager;
extern void BSCRC32_GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class TESBoundObject;
class BGSStaticCollection {
public:
  struct REF_COL_DATA {
    float location[3], angle[3];
    float scale;
  };
  typedef BSSimpleList<REF_COL_DATA> RefList;
  struct DataMap;
  char boundObjectState[0x68];
  char modelMaterialSwapState[0x40];
  DataMap *pDataMap;
  void RemoveObjectFromDataMap(TESBoundObject *apObject);
};
typedef BGSStaticCollection::RefList RefList;
extern void BSSimpleList_dtor(RefList *self) throw();

static __forceinline void DeleteList(RefList *p) throw() {
  BSSimpleList_dtor(p);
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
}

struct BGSStaticCollection::DataMap {
  struct Entry {
    TESBoundObject *key;
    RefList *value;
    Entry *next;
  };
  void *mapState;
  unsigned int traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned int Hash(TESBoundObject *const &key) {
    unsigned int hash;
    BSCRC32_GenerateCRC(hash, (unsigned __int64)key, 0);
    return hash;
  }
  __forceinline bool find(TESBoundObject *const &key, Entry *&found) const {
    unsigned int hash = Hash(key);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool GetAt(TESBoundObject *const &key, RefList *&value) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      value = entry->value;
    return found;
  }
  __forceinline bool RemoveAt(TESBoundObject *const &key) {
    unsigned int hash = Hash(key);
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == sentinel) {
              if (prev)
                prev->next = sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++freeCount;
            return true;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != sentinel);
      }
    }
    return false;
  }
};

// src: PC_PDB_2019 0x1402fd7c0
void BGSStaticCollection::RemoveObjectFromDataMap(TESBoundObject *apObject) {
  if (apObject) {
    RefList *plist;
    if (pDataMap->GetAt(apObject, plist) && plist) {
      DeleteList(plist);
      pDataMap->RemoveAt(apObject);
    }
  }
}
}   // namespace f4m_1402fd7c0

// @f4 0x1402fd950
// BGSStaticCollection::ForEach   bgsstaticcollection.cpp:906
namespace f4m_1402fd960 {
struct EntryKey;
struct ObjectEntry;
struct EntryTable
{
    uint32_t liveCount;
    uint32_t capacity;
    void* allocator;
    void* freeEntry;
    void* endOfChain;
    ObjectEntry* entries;
};

struct EntryRegistry
{
    uint64_t generation;
    EntryTable entries;
};

struct EntryOwner
{
    EntryRegistry* Registry() const
    {
        const size_t registryOffset = 0xa8;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<EntryRegistry* const*>(storage + registryOffset);
    }
};

typedef std::function<void(EntryKey*, ObjectEntry*)> EntryVisitor;
void BSTScatterTableBase_ForEachImpl(EntryTable* entries, EntryVisitor** visitor);

// Visits the registered entries and destroys the consumed callback.
void BGSStaticCollection_ForEach(const EntryOwner* owner, EntryVisitor* visitor)
{
    if (EntryRegistry* registry = owner->Registry())
    {
        EntryVisitor* callback = visitor;
        BSTScatterTableBase_ForEachImpl(&registry->entries, &callback);
    }
    visitor->~EntryVisitor();
}
}   // namespace f4m_1402fd960

// @f4 0x1402fded0
// BGSStaticCollection::GenerateNIFID   bgsstaticcollection.cpp:327
namespace f4m_1402fdee0 {
typedef __int64 (*Callback)(__int64);
extern unsigned char DAT_142c73510[];
void BSsprintf(__int64, int, __int64, __int64);
__int64 BSResource_ID_ctor(__int64, __int64);
void BSModelDB_NameContext_ctor(__int64, __int64);
void BSModelDB_NameContext_dtor(__int64);

void BGSStaticCollection_GenerateNIFID(__int64 obj, __int64 obj2, unsigned char flag)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        __int64 item25;
        __int64 item26;
        __int64 item27;
        __int64 item28;
        __int64 item29;
        __int64 item30;
        __int64 item31;
        __int64 item32;
        __int64 item33;
        __int64 item34;
        __int64 item35;
        __int64 item36;
    } locals;
    __int64 ptr2;
    __int64 value2;
    __int64 ptr = *(__int64*)((char*)obj + 0x68);
    __int64 value = obj + 104;
    if (flag != 0) {
        BSModelDB_NameContext_ctor((__int64)&locals.third, ((Callback)*(__int64*)((char*)ptr + 0x38))(value));
        ptr2 = BSResource_ID_ctor((__int64)&locals, (__int64)locals.item36);
        *(int*)((char*)obj2 + 8) = (unsigned int)*(int*)((char*)ptr2 + 8);
        value2 = ((__int64)(unsigned int)*(int*)((char*)ptr2 + 4) << 32) | (unsigned int)*(int*)ptr2;
        *(int*)obj2 = (unsigned int)value2;
        *(int*)((char*)obj2 + 4) = (unsigned int)(__int64)((unsigned __int64)value2 >> 32);
        BSModelDB_NameContext_dtor((__int64)&locals.third);
        return;
    }
    BSsprintf((__int64)&locals.third, 260, (__int64)DAT_142c73510, ((Callback)*(__int64*)((char*)ptr + 0x38))(value));
    __int64 ptr3 = BSResource_ID_ctor((__int64)&locals, (__int64)&locals.third);
    *(int*)((char*)obj2 + 8) = (unsigned int)*(int*)((char*)ptr3 + 8);
    __int64 value3 = ((__int64)(unsigned int)*(int*)((char*)ptr3 + 4) << 32) | (unsigned int)*(int*)ptr3;
    *(int*)obj2 = (unsigned int)value3;
    *(int*)((char*)obj2 + 4) = (unsigned int)(__int64)((unsigned __int64)value3 >> 32);
}
}   // namespace f4m_1402fdee0

// @f4 0x1402fe840
// BGSStaticCollection::BuildCreatedNIFName   bgsstaticcollection.cpp:314
namespace f4m_1402fe850 {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int32_t fileType) throw();
};

class BGSStaticCollection : public TESForm
{
public:
    void BuildCreatedNIFName(char* apFilename, unsigned int aiMaxSize);

    uint8_t pad08[0x14];
    uint32_t formId;
};

extern "C" bool TESFile_GetSmallFile(TESFile* file) throw();
extern "C" int BSsprintf(char* dst, size_t maxSize, const char* format, ...);

extern char DAT_142c59088[];
extern char DAT_142c734f8[];

// src: PC_PDB_2019 0x1402fe850
void BGSStaticCollection::BuildCreatedNIFName(char* apFilename, unsigned int aiMaxSize)
{
    TESFile* file = GetFile(0);
    const char* fileName;
    unsigned int mask;
    if (file) {
        fileName = (const char*)file + 0x70;
        if (TESFile_GetSmallFile(file)) {
            mask = 0xfff;
            goto format;
        }
    }
    else {
        fileName = &DAT_142c59088[0];
    }
    mask = 0xffffff;
format:
    BSsprintf(apFilename, aiMaxSize, &DAT_142c734f8[0], fileName, formId & mask);
}
}   // namespace f4m_1402fe850

// @f4 0x1402fe8e0
// <lambda_ecc785d967bb158cb532a45bf40332a3>::operator()   bgsstaticcollection.cpp:278
namespace f4m_1402fe8f0 {
// Files one loaded static-collection entry list under its resolved base object;
// lists whose base object no longer exists are destroyed and freed.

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

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uintptr_t>(kKey), 0);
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

protected:
    template <class> friend class BSTScatterTableKernel;

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Out-of-line template body so same-TU IPA matches the game's BSTHashMap.h header.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex) const;
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESBoundObject : public TESForm
{
};

class BGSStaticCollection : public TESBoundObject
{
public:
    struct REF_COL_DATA
    {
        char cPad00[0x1c];
    };

    char cPad008[0xa0];
    BSTHashMap<TESBoundObject*, BSSimpleList<REF_COL_DATA>*>* pDataMap;    // 0xa8
};

class RefColDataList : public BSSimpleList<BGSStaticCollection::REF_COL_DATA>
{
public:
    void BSSimpleList_dtor();   // ~BSSimpleList<BGSStaticCollection::REF_COL_DATA>
};

// src: reasoned (BGSStaticCollection::InitItem ForEach functor for loaded REF_COL_DATA lists)
struct LoadRefColDataFunctor
{
    BSContainer::ForEachResult operator()(TESBoundObject* apObjectKey, BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList);

    BGSStaticCollection* pCollection;
};

BSContainer::ForEachResult LoadRefColDataFunctor::operator()(TESBoundObject* apObjectKey, BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList)
{
    unsigned int uiFormID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(apObjectKey));
    TESForm::AddCompileIndex(uiFormID, pCollection->GetFile(-1));
    TESBoundObject* pObject = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(uiFormID));
    if (pObject)
    {
        pCollection->pDataMap->SetAt(pObject, apList);
    }
    else if (apList)
    {
        static_cast<RefColDataList*>(apList)->BSSimpleList_dtor();
        MemoryManager::Instance().Deallocate(apList, false);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1402fe8f0

// @f4 0x1402fea40
// <lambda_fc72efbd854bd25c192f1686e44bde2e>::operator()   bgsstaticcollection.cpp:358
namespace f4m_1402fea50 {
// A reference-counted object: the count at +0x08, the release slot at +0x08.
// src: reasoned name
class RefObject {
public:
    virtual void slot0();      // +0x00
    virtual void DeleteThis(); // +0x08
    long m_iRefCount;          // +0x08
};

// A raw pointer slot.  src: reasoned name
struct NiPointer {
    RefObject* m_pObject;   // +0x00
};

// The lookup source: the table at +0x00 and two bytes at +0x08/+0x09.
// src: reasoned name
struct LookupSource {
    void* m_pTable0;    // +0x00
    uint8_t m_uc8;      // +0x08
    uint8_t m_uc9;      // +0x09
};

// Looks the object up.  src: traced callee
extern "C" RefObject* BGSStaticCollection_Build3D(void* pTable, uint8_t uc9, uint8_t uc8);

// Stores the looked-up object into the slot, keeping the reference counts.
// src: reasoned name
void lambda_fc72efbd_op_call(LookupSource* self, NiPointer* pOut)
{
    RefObject* pNew = BGSStaticCollection_Build3D(self->m_pTable0, self->m_uc9, self->m_uc8);

    RefObject* pOld = pOut->m_pObject;
    if (pOld != pNew)
    {
        if (pNew != NULL)
            _InterlockedIncrement(&pNew->m_iRefCount);
        pOut->m_pObject = pNew;

        if (pOld != NULL &&
            _InterlockedDecrement(&pOld->m_iRefCount) == 0)
            pOld->DeleteThis();
    }
}
}   // namespace f4m_1402fea50

// @f4 0x1402feac0
// <lambda_6d69de543a893de83d0db4a3da61300d>::operator()   bgsstaticcollection.cpp:501
namespace f4m_1402fead0 {
struct ModelCache;
struct ModelCacheOwner;

class TESBoundObject
{
public:
    virtual ~TESBoundObject();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint64_t reserved20[9];
};

class TESModel
{
public:
    virtual ~TESModel();

    const char* modelPath;
};

// Bound object of form type 0x24, which keeps its model right after the bound-object data.
class ModelledObject : public TESBoundObject
{
public:
    TESModel model;
};

ModelCache** BSAutoQueuedResourceCollection_op_arrow(ModelCacheOwner* owner);
void TESModelDB_TESQueuedHandles_AddRequest(ModelCache* cache, TESModel* model, void* request);

// Visitor that queues the model of every visited object.
struct ModelVisitor
{
    ModelCacheOwner* owner;
    void* request;

    uint32_t lambda_6d69de54_op_call(TESBoundObject* object);
};

// Returns 1 so that the visit continues.
uint32_t ModelVisitor::lambda_6d69de54_op_call(TESBoundObject* object)
{
    TESModel* model;
    if (object->formType == 0x24)
    {
        model = &static_cast<ModelledObject*>(object)->model;
    }
    else
    {
        model = dynamic_cast<TESModel*>(object);
    }
    if (model)
    {
        TESModelDB_TESQueuedHandles_AddRequest(*BSAutoQueuedResourceCollection_op_arrow(owner), model, request);
    }
    return 1;
}
}   // namespace f4m_1402fead0

// @f4 0x1402ffcb0
// <lambda_cbeb122faefbafc6a4e812a6704c41a2>::operator()   bgsstaticcollection.cpp:705
namespace f4m_1402ffcc0 {
// src: PC_PDB_2019 0x1402ffcc0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c4a948[];
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);
void bhkNPCollisionObject_GetCollisionFilterInfo(uint64_t, uint8_t*);

uint32_t lambda_cbeb122f_op_call(uint64_t a0, uint64_t a1)
{
    uint64_t l18[2];
    uint32_t h10;
    uint64_t t0;
    uint32_t t1;
    uint32_t r2;
    if ((a1 != (uint64_t)0)) {
        bhkNPCollisionObject_GetCollisionFilterInfo(a1, (uint8_t*)&h10);
        if (((h10 & 0x7f) == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0)))) {
            t0 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8);
            t1 = *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x8);
            *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c4a948;
            *(uint64_t*)((uint8_t*)l18 + 0x8) = t0;
            r2 = BSTArrayBase_AddUninitialized((uint8_t*)(t0 + (uint64_t)0x10), ((uint8_t*)l18), t1, 8);
            if ((r2 != 0xffffffffu)) {
                if (((*(uint64_t*)((uint8_t*)(uint8_t*)t0) + ((uint64_t)r2 * (uint64_t)8)) != (uint64_t)0)) {
                    *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t0) + ((uint64_t)r2 * (uint64_t)8))) = a1;
                    return 1;
                } else {
                    return 1;
                }
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_1402ffcc0

// @f4 0x140300110
// <lambda_49257cc9076d0b3e5bb63f525363a5ef>::operator()   bgsstaticcollection.cpp:909
namespace f4m_140300120 {
struct VisitContext;

struct ListNode
{
    void* value;
    ListNode* previous;
    uint32_t flags;
    void* owner;
    ListNode* next;
};

struct ListVisitor
{
    const std::function<void(VisitContext*, ListNode&) >* callback;
};

uint32_t lambda_49257cc9_op_call(const ListVisitor* visitor, VisitContext* context, ListNode* node)
{
    while (node)
    {
        (*visitor->callback)(context, *node);
        node = node->next;
    }
    return 1;
}
}   // namespace f4m_140300120

// @f4 0x140300190
// <lambda_8d3735476248c26e3a46041a986ed6d6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403001a0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8d373547_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403001a0

// @f4 0x140300210
// <lambda_49af9ff8354f7f0ee1c5495799070160>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140300220 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_49af9ff8_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140300220

// @f4 0x1403002d0
// <lambda_719add227222aa911e7a7da05abdb076>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403002e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_719add22_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1403002e0

// @f4 0x140300320
// <lambda_719add227222aa911e7a7da05abdb076>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140300330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_719add22(ManagedObject* const& object)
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
}   // namespace f4m_140300330

// @f4 0x1403003a0
// <lambda_339158d6fc1d6a511aa8536a2df7c6dc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403003b0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_339158d6_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403003b0

// @f4 0x1403003c0
// <lambda_339158d6fc1d6a511aa8536a2df7c6dc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403003d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_339158d6(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1403003d0

// @f4 0x1403003f0
// <lambda_9ad1a97a0c4faad282cdecf6baae3342>::operator()   niobjectnet.h:127
namespace f4m_140300400 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_9ad1a97a_op_call()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140300400

// @f4 0x140300450
// <lambda_9ad1a97a0c4faad282cdecf6baae3342>::<helper_func_cdecl>   niobjectnet.h:127
namespace f4m_140300460 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_9ad1a97a()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140300460

// @f4 0x1403004c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire<<l   bsresourceentrycache.h:415
namespace f4m_1403004d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class NiNode;
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BSModelDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::BSResource_SDirectory2_Retrieve(*cursor, entry.pStream);
  }
};
extern ResourceEntry DAT_1436d4100;
ResourceEntry **BSResource_REntryCache_Search(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones(Cache *);

// src: PC_PDB_2019 0x1403004d0
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search(this, arID, &DAT_1436d4100);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d4100;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436d4100)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_1403004d0

// @f4 0x140300880
// BSCRC32::CRC<TESBoundObject *>   bscrc32.h:107
namespace f4m_140300890 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140300890

// @f4 0x1403008a0
// BSCRC32::CRC<TESBoundObject *>   bscrc32.h:96
namespace f4m_1403008b0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1403008b0

// @f4 0x140300900
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTSca   bstscattertable.h:606
namespace f4m_140300910 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140300910(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140300910

// @f4 0x140300a90
// BSTArray<bhkNPCollisionObject *,BSTArrayHeapAllocator>::ForEach<<lambda_2e21cd3517be8f9ef3e71d9e4082a469> >   bstarray.h:700
namespace f4m_140300aa0 {
struct Item;
struct Context;

uint32_t lambda_2e21cd35_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_2e21cd35_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140300aa0

// @f4 0x140300b90
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,32>::ForEach<<lambda_cbeb122faefbafc6a4e812a6704c41a2> >   bstobjectarena.h:401
namespace f4m_140300ba0 {
class ScrapHeap;

// The collision layer and group bits of a collision object.  src: PC_PDB_2019 (CFilter layout)
class CFilter {
public:
    CFilter() : uiFilter(0) {}

    uint32_t GetLayer() const { return uiFilter & 0x7f; }

    uint32_t uiFilter;
};

// A collision object of the physics system.  src: f4decomp_symbols.json (bhkNPCollisionObject::GetCollisionFilterInfo)
class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140300ba0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<bhkNPCollisionObject*> on the heap allocator.
class Unknown140300ba0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(bhkNPCollisionObject* const& item)
    {
        Unknown140300ba0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(bhkNPCollisionObject*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<bhkNPCollisionObject**>(data) + index) bhkNPCollisionObject*(item);
        }
    }
};

// The lambda visited on every object: collects the objects on one collision layer.
struct Unknown140300ba0Lambda {
    BSContainer::ForEachResult operator()(bhkNPCollisionObject* const& apObject) const
    {
        bhkNPCollisionObject* pObject = apObject;
        if (pObject) {
            CFilter filter = pObject->GetCollisionFilterInfo();
            if (filter.GetLayer() == *layer) {
                objects->Add(pObject);
            }
        }
        return BSContainer::kContinue;
    }

    const uint32_t* layer;
    Unknown140300ba0Array* objects;
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x140300ba0
class Unknown140300ba0Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        bhkNPCollisionObject* cBuffer[32];
        Page* pNext;
    };

    // Visits every object from the head on; stops when the functor does not continue.
    BSContainer::ForEachResult BSTObjectArena_ForEach(const Unknown140300ba0Lambda& aFunctor) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    bhkNPCollisionObject** pCurrAddPos;
    bhkNPCollisionObject** pCurrHeadPos;
    uint32_t Size;
};

BSContainer::ForEachResult Unknown140300ba0Arena::BSTObjectArena_ForEach(const Unknown140300ba0Lambda& aFunctor) const
{
    Page* pPage = pHead;
    uint32_t count = Size;
    bhkNPCollisionObject** pPos = pCurrHeadPos;
    bhkNPCollisionObject** pEnd = pPage->cBuffer + 32;
    while (count) {
        --count;
        aFunctor(*pPos);
        ++pPos;
        if (pPos >= pEnd) {
            pPage = pPage->pNext;
            if (pPage) {
                pPos = pPage->cBuffer;
                pEnd = pPage->cBuffer + 32;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140300ba0

// @f4 0x140300c90
// BSTObjectArena<enum COL_LAYER,BSTObjectArenaScrapAlloc,32>::ForEach<<lambda_e6d70c674457c8c8950a90ff3fb17e47> >   bstobjectarena.h:401
namespace f4m_140300ca0 {
// Pushes one value through the consumer.  src: reasoned name
extern "C" int lambda_e6d70c67_op_call(void* aDestination, unsigned int aValue);

// One 0x80-byte bucket of values, followed by the next bucket.
// src: reasoned name
struct ValueBucket
{
    unsigned int m_uiValues[0x20];  // +0x00
    ValueBucket* m_pNext;           // +0x80
};

// The cursor the values are read from.
// src: reasoned name
struct ValueCursor
{
    char pad0[0x08];
    ValueBucket* m_pNode;          // +0x08
    char pad10[0x30 - 0x10];
    unsigned int* m_pCurrent;      // +0x30
    unsigned int m_uiCount;        // +0x38
};

// Feeds the pending values to the consumer, stopping on the first failure.
// src: reasoned name
int BSTObjectArena_ForEach_2(ValueCursor* self, void* aDestination)
{
    ValueBucket* node = self->m_pNode;
    unsigned int count = self->m_uiCount;
    unsigned int* current = self->m_pCurrent;
    unsigned int* end = node->m_uiValues + 0x20;

    int result = 1;
    while (count != 0)
    {
        --count;
        if (result != 1)
            break;

        result = lambda_e6d70c67_op_call(aDestination, *current);
        ++current;

        if (current >= end)
        {
            node = node->m_pNext;
            if (node)
            {
                current = node->m_uiValues;
                end = node->m_uiValues + 0x20;
            }
        }
    }
    return result;
}
}   // namespace f4m_140300ca0

// @f4 0x140300d40
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatt   bstscattertable.h:1505
namespace f4m_140300d50 {
// src: PC_PDB_2019 0x140300d50
// Walks every occupied entry of the static-collection reference table and hands each
// (base object, reference data) pair to a std::function-style callback.

struct TESBoundObject;

struct REF_COL_DATA
{
    uint8_t placement[0x20];
};

struct RefColNode
{
    REF_COL_DATA item;
    RefColNode* next;
};

// Callable implementation object held by the callback (VC++ 2012 std::function layout).
struct CallbackImpl
{
    virtual void Copy() = 0;
    virtual void Move() = 0;
    virtual void Call(TESBoundObject*& object, REF_COL_DATA& data) = 0;
};



struct RefCallback
{
    uint8_t space[0x18];
    CallbackImpl* impl;

    void operator()(TESBoundObject* object, REF_COL_DATA& data) const
    {
        if (!impl)
            std::_Xbad_function_call();
        impl->Call(object, data);
    }
};

struct ForEachRefFunctor
{
    const RefCallback& callback;

    void operator()(TESBoundObject* object, RefColNode* list) const
    {
        for (RefColNode* node = list; node; node = node->next)
            callback(object, node->item);
    }
};

struct RefTableEntry
{
    TESBoundObject* key;
    RefColNode* value;
    RefTableEntry* next;
};

struct RefCollectionTable
{
    uint32_t pad0;
    uint32_t capacity;
    uint32_t free;
    uint32_t pad0c;
    RefTableEntry* sentinel;
    uint64_t pad18;
    RefTableEntry* entries;

    struct Iterator
    {
        RefTableEntry* current;
        RefTableEntry* end;
        Iterator() : current(0), end(0) {}
        void Start(RefTableEntry* a, RefTableEntry* b)
        {
            current = a;
            end = b;
            bool found = false;
            while (!found && current < end)
            {
                if (current->next)
                    found = true;
                else
                    ++current;
            }
        }
        void Advance()
        {
            do
                ++current;
            while (current < end && !current->next);
        }
    };

    void BSTScatterTableBase_ForEachImpl(const ForEachRefFunctor& functor) const;
};

void RefCollectionTable::BSTScatterTableBase_ForEachImpl(const ForEachRefFunctor& functor) const
{
    Iterator it;
    if (entries)
        it.Start(entries, entries + capacity);
    RefTableEntry* stop = 0;
    if (entries)
        stop = entries + capacity;
    for (; it.current != stop; it.Advance())
        functor(it.current->key, it.current->value);
}
}   // namespace f4m_140300d50

// @f4 0x140300e20
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatt   bstscattertable.h:1505
#pragma push_macro("ArgsType_140300e30")
#pragma push_macro("BSModelDB_140300e30")
#pragma push_macro("DBTraits_140300e30")
#pragma push_macro("TESBoundObject_140300e30")
#pragma push_macro("TESForm_140300e30")
#pragma push_macro("TESModelDB_140300e30")
#pragma push_macro("TESModel_140300e30")
#pragma push_macro("TESObjectSTAT_140300e30")
#pragma push_macro("TESQueuedHandles_140300e30")
namespace f4m_140300e30 {
// addr: 0x140300e30
// src: public symbol PC_PDB_2019 0x140300e30

#define TESForm_140300e30 TESForm
#define TESBoundObject_140300e30 TESBoundObject
#define TESModel_140300e30 TESModel
#define TESObjectSTAT_140300e30 TESObjectSTAT
#define DBTraits_140300e30 DBTraits
#define ArgsType_140300e30 ArgsType
#define TESQueuedHandles_140300e30 TESQueuedHandles
#define BSModelDB_140300e30 BSModelDB
#define TESModelDB_140300e30 TESModelDB

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm_140300e30
{
public:
    virtual ~TESForm_140300e30();
    unsigned char auc08[0x1a - 0x08];
    unsigned char formType;
    unsigned char auc1b[0x20 - 0x1b];
};

// src: PC_PDB_2019 (TESBoundObject, reduced)
class TESBoundObject_140300e30 : public TESForm_140300e30
{
public:
    unsigned char auc20[0x68 - 0x20];
};

// src: PC_PDB_2019 (TESModel, reduced)
class TESModel_140300e30
{
public:
    virtual ~TESModel_140300e30();
};

// src: PC_PDB_2019 (TESObjectSTAT, reduced)
class TESObjectSTAT_140300e30 : public TESBoundObject_140300e30, public TESModel_140300e30
{
};

namespace BSModelDB_140300e30
{
// src: PC_PDB_2019 (BSModelDB::DBTraits)
struct DBTraits_140300e30
{
    struct ArgsType_140300e30;
};
}

namespace TESModelDB_140300e30
{
// src: PC_PDB_2019 (TESModelDB::TESQueuedHandles)
class TESQueuedHandles_140300e30
{
public:
    void AddRequest(TESModel_140300e30* apModel, const BSModelDB_140300e30::DBTraits_140300e30::ArgsType_140300e30& arArgs);
};
}

struct HandlesSource_140300e30;
struct HandlesOwner_140300e30
{
    TESModelDB_140300e30::TESQueuedHandles_140300e30* pHandles;
};
extern HandlesOwner_140300e30& BSAutoQueuedResourceCollection_op_arrow(HandlesSource_140300e30* apSource);

// src: PC_PDB_2019 (BSTScatterTableEntry)
struct Entry_140300e30
{
    TESBoundObject_140300e30* pKey;   // 0x00
    void* pValue;                     // 0x08
    Entry_140300e30* pNext;           // 0x10
};

// src: PC_PDB_2019 (BSTScatterTableBase)
struct Table_140300e30
{
    unsigned int pad00;               // 0x00
    unsigned int uiSize;              // 0x04
    unsigned char pad08[0x18];        // 0x08
    Entry_140300e30* pTable;          // 0x20
};

struct Functor_140300e30
{
    HandlesSource_140300e30* pSource;
    const BSModelDB_140300e30::DBTraits_140300e30::ArgsType_140300e30* pArgs;
};

static inline bool IsSlotUnused_140300e30(const Entry_140300e30* apEntry, const Entry_140300e30* apEnd) // src: public symbol PC_PDB_2019 0x140300e30
{
    return apEntry < apEnd && !apEntry->pNext;
}

void BSTScatterTableBase_ForEachImpl_2(const Table_140300e30* apTable, const Functor_140300e30& arFunctor)
{
    const Entry_140300e30* pEntry = 0;
    const Entry_140300e30* pEnd = 0;
    if (apTable->pTable)
    {
        pEntry = apTable->pTable;
        pEnd = pEntry + apTable->uiSize;
        while (IsSlotUnused_140300e30(pEntry, pEnd))
            ++pEntry;
    }
    const Entry_140300e30* pLast;
    if (apTable->pTable)
        pLast = apTable->pTable + apTable->uiSize;
    else
        pLast = 0;
    while (pEntry != pLast)
    {
        TESBoundObject_140300e30* pObject = pEntry->pKey;
        TESModel_140300e30* pModel;
        if (pObject->formType == 0x24)
            pModel = static_cast<TESObjectSTAT_140300e30*>(pObject);
        else
            pModel = dynamic_cast<TESModel_140300e30*>(pObject);
        if (pModel)
            BSAutoQueuedResourceCollection_op_arrow(arFunctor.pSource).pHandles->AddRequest(pModel, *arFunctor.pArgs);
        do
        {
            ++pEntry;
        } while (IsSlotUnused_140300e30(pEntry, pEnd));
    }
}
}   // namespace f4m_140300e30
#pragma pop_macro("ArgsType_140300e30")
#pragma pop_macro("BSModelDB_140300e30")
#pragma pop_macro("DBTraits_140300e30")
#pragma pop_macro("TESBoundObject_140300e30")
#pragma pop_macro("TESForm_140300e30")
#pragma pop_macro("TESModelDB_140300e30")
#pragma pop_macro("TESModel_140300e30")
#pragma pop_macro("TESObjectSTAT_140300e30")
#pragma pop_macro("TESQueuedHandles_140300e30")

// @f4 0x140300f00
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatt   bstscattertable.h:1505
namespace f4m_140300f10 {
extern "C" uint32_t lambda_ecc785d9_op_call(void* visitor, uint64_t key, uint64_t val);

struct _140300f10_Entry {
    uint64_t key;
    uint64_t val;
    _140300f10_Entry* next;
};

struct _140300f10_Iter {
    _140300f10_Entry* cur;
    _140300f10_Entry* end;

    _140300f10_Iter(_140300f10_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140300f10_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140300f10_Entry* entries;

    _140300f10_Iter Begin() const {
        return _140300f10_Iter(entries, cap);
    }

    _140300f10_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140300f10_TraverseEntries(_140300f10_Table* table, void* visitor) {
    _140300f10_Iter it = table->Begin();
    _140300f10_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_ecc785d9_op_call(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140300f10

// @f4 0x140300fa0
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatt   bstscattertable.h:1505
namespace f4m_140300fb0 {
extern "C" uint32_t lambda_f59c794c_op_call(void* visitor, uint64_t key, uint64_t val);

struct _140300fb0_Entry {
    uint64_t key;
    uint64_t val;
    _140300fb0_Entry* next;
};

struct _140300fb0_Iter {
    _140300fb0_Entry* cur;
    _140300fb0_Entry* end;

    _140300fb0_Iter(_140300fb0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140300fb0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140300fb0_Entry* entries;

    _140300fb0_Iter Begin() const {
        return _140300fb0_Iter(entries, cap);
    }

    _140300fb0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140300fb0_TraverseEntries(_140300fb0_Table* table, void* visitor) {
    _140300fb0_Iter it = table->Begin();
    _140300fb0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_f59c794c_op_call(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140300fb0

// @f4 0x140301040
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTSca   bstscattertable.h:342
namespace f4m_140301050 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140301050

// @f4 0x1403010c0
// NiExtraDataContainer::GetOrCreate<<lambda_9ad1a97a0c4faad282cdecf6baae3342> >   niextradata.h:166
namespace f4m_1403010d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Read/write lock taken for writing here.
struct BSReadWriteLock
{
    uint32_t threadID;
    long lockCount;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock) throw();

// Holds the write lock for the lifetime of the scope.
struct ScopedWriteLock
{
    BSReadWriteLock* lock;

    explicit ScopedWriteLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~ScopedWriteLock()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

struct CachedEntry;
struct EntryKey;

CachedEntry* BSXFlags_ctor(void* memory) throw();

// Sorted cache of entries guarded by a lock.
struct EntryCache
{
    CachedEntry** entries;  // 0x00
    uint64_t pad08[2];
    BSReadWriteLock lock;   // 0x18

    CachedEntry* NiExtraDataContainer_GetOrCreate(const EntryKey* key);
};

int NiExtraDataContainer_FindIndex(EntryCache* cache, const EntryKey* key) throw();
void BSTArray_Add(EntryCache* cache, CachedEntry* entry) throw();
void NiExtraDataContainer_CheckLargeSize(EntryCache* cache) throw();

// Returns the entry for the key, creating and adding a new one (then re-sorting) when it is missing.
CachedEntry* EntryCache::NiExtraDataContainer_GetOrCreate(const EntryKey* key)
{
    ScopedWriteLock locker(&lock);
    CachedEntry* entry;
    int index = NiExtraDataContainer_FindIndex(this, key);
    if (index >= 0)
    {
        entry = entries[(uint32_t)index];
    }
    else
    {
        void* memory = GameHeapAlloc(0x20);
        entry = memory ? BSXFlags_ctor(memory) : 0;
        if (entry)
        {
            BSTArray_Add(this, entry);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return entry;
}
}   // namespace f4m_1403010d0

// @f4 0x140301180
// NiObjectNET::GetOrCreateExtraData<<lambda_9ad1a97a0c4faad282cdecf6baae3342> >   niobjectnet.h:107
namespace f4m_140301190 {
struct SubMap_140301190 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap_140301190* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_dtor(SubMap_140301190* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate(SubMap_140301190* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr_140301190() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_140301190 {
    void* lock;
    AutoWriteLock_140301190(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock_140301190() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag_140301190 {
    uint32_t prev;
    AutoTag_140301190(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag_140301190() { etMemContextS = prev; }
};

struct Handler_140301190 {
    uint64_t unk00[4];
    SubMap_140301190* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler_140301190::Dispatch(void* a2, void* a3) {
    AutoTag_140301190 tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr_140301190(), sizeof(SubMap_140301190), 0, false);
        SubMap_140301190* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_140301190 guard(&created->lock);
            }
            BSTArray_dtor(created);
            MemoryManager_Deallocate(GetMemMgr_140301190(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate(subMap, a2, a3);
}
}   // namespace f4m_140301190

// @f4 0x1403012c0
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatt   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403012d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_2(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1403012d0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140301380
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatt   bstscattertable.h:962
namespace f4m_140301390 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BSSimpleList_dtor(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BSSimpleList_dtor(data);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_140301390

// @f4 0x140301480
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTSca   bstscattertable.h:438
namespace f4m_140301490 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140301490

// @f4 0x1403015f0
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatt   bstscattertable.h:1058
namespace f4m_140301600 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140301600

// @f4 0x140301680
// BSVisit::TraverseScenegraphNPCollision<<lambda_0b16fda26ca05d3ba1c840cc36a7c1e8> >   bsnodevisitation.h:241
namespace f4m_140301690 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_0b16fda2_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_0b16fda2_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140301690

// @f4 0x140301780
// hkAllocateStack<hknpBodyCinfo>   hkmemoryrouter.h:372
namespace f4m_140301790 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ScratchArena
{
    char* slabStart;
    char* previousSlab;
    int32_t maxBumpSize;
    char* cursor;
    char* limit;
};

char* hkLifoAllocator_allocateFromNewSlab(ScratchArena* arena, int32_t bytes);

char* hkAllocateStack_f(int32_t entryCount)
{
    ScratchArena* arena = static_cast<ScratchArena*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (entryCount * 96 + 127) & -128;
    char* current = arena->cursor;
    char* next = current + bytes;
    if (bytes > arena->maxBumpSize || next > arena->limit)
    {
        return hkLifoAllocator_allocateFromNewSlab(arena, bytes);
    }
    arena->cursor = next;
    return current;
}
}   // namespace f4m_140301790

// @f4 0x1403017e0
// hkDeallocateStack<hknpBodyCinfo>   hkmemoryrouter.h:385
namespace f4m_1403017f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hknpBodyCinfo {
    uint8_t data[96];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpBodyCinfo>(hknpBodyCinfo* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpBodyCinfo)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_1403017f0

// @f4 0x140301970
// BSTArray<BSMeshCombiner::DescEntry,BSTArrayHeapAllocator>::BSTArray<BSMeshCombiner::DescEntry,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140301980 {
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
}   // namespace f4m_140301980

// @f4 0x140301990
// BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1403019a0 {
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
}   // namespace f4m_1403019a0

// @f4 0x1403019b0
// BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBT   bstarray.inl:56
namespace f4m_1403019c0 {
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
PointerEntryArray* BSTArray_ctor_3(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1403019c0

// @f4 0x140301a70
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140301a80 {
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
}   // namespace f4m_140301a80

// @f4 0x140301ab0
// BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140301ac0 {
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

void* BSTObjectArena_ctor_2(void* apArg1)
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
}   // namespace f4m_140301ac0

// @f4 0x140301af0
// BSTObjectArena<enum COL_LAYER,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<enum COL_LAYER,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140301b00 {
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

void* BSTObjectArena_ctor_3(void* apArg1)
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
}   // namespace f4m_140301b00

// @f4 0x140301c20
// ConcreteFormFactory<BGSStaticCollection,37>::ConcreteFormFactory<BGSStaticCollection,37>   tesform.h:206
namespace f4m_140301c30 {
class TESForm;
class BGSStaticCollection;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSStaticCollection, 37>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(37, this);
}
}   // namespace f4m_140301c30

// @f4 0x140301c90
// hkLocalArray<hknpBodyCinfo>::hkLocalArray<hknpBodyCinfo>   hklocalarray.h:35
namespace f4m_140301ca0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hknpBodyCinfo {
    uint8_t data[0x60];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpBodyCinfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpBodyCinfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_140301ca0

// @f4 0x140301d10
// BSMeshCombiner::BSMeshCombiner   bsmeshcombiner.h:36
namespace f4m_140301d20 {
// addr: 0x140301d20
// src: reasoned from BSTArray pair layout and callee store widths

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);

struct ArrayPairMember140301d20
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;

    void Init()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct Object_140301d20
{
    ArrayPairMember140301d20 first;
    ArrayPairMember140301d20 second;
    uint8_t                  unk30;

    Object_140301d20* BSMeshCombiner_ctor();
};

Object_140301d20* Object_140301d20::BSMeshCombiner_ctor()
{
    first.Init();
    second.Init();
    unk30 = 0;
    return this;
}
}   // namespace f4m_140301d20

// @f4 0x140301d60
// BGSStaticCollection::RootFacade::HandleArray::HandleArray   bgsstaticcollection.cpp:78
namespace f4m_140301d70 {
extern const unsigned char DAT_142c4a948[];

// Callees of the handle-array constructor, bound by their addresses.
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* arrayBase);
void BSTArrayBase_InitialReserve(void* arrayBase, void* functor, unsigned int count, unsigned int itemSize);

// The heap allocator and the element-count base of a handle array.  src: PDB 1.10.155
struct HandleArrayData {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase arrayBase;
};

// BGSStaticCollection::RootFacade::HandleArray  // src: PDB 1.10.155
struct BGSStaticCollection {
    struct RootFacade {
        struct HandleArray {
            unsigned int refCount;
            HandleArrayData handles;
            HandleArray(unsigned int handleCount);  // src: PDB 1.10.155
        };
    };
};

typedef BGSStaticCollection::RootFacade::HandleArray HandleArray;

HandleArray::HandleArray(unsigned int handleCount)
{
    HandleArrayData* handleData = &this->handles;
    this->refCount = 0;
    BSTArrayHeapAllocator_ctor(handleData);
    BSTArrayBase_ctor(&handleData->arrayBase);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&handleData->allocator);
    BSTArrayBase_InitialReserve(&handleData->arrayBase, &functor, handleCount, 8);
}
}   // namespace f4m_140301d70

// @f4 0x140301e90
// `anonymous namespace'::QueuedBGSStaticCollection::QueuedBGSStaticCollection   bgsstaticcollection.cpp:450
namespace f4m_140301ea0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x20];
    unsigned int m88; // +0x88
    uint8_t pad8c[0x34];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x7];
    unsigned int mc8; // +0xc8
    uint8_t padcc[0x4];
    void* md0; // +0xd0
};

extern unsigned char DAT_142c4f558[];
extern unsigned char DAT_142c4f610[];
extern unsigned char DAT_142c73528[];
extern unsigned char DAT_142c735e0[];
void BSTArrayBase_ctor(void*);
void BSQueuedResourceCollectionBase_ctor(void*, void*, void*, unsigned char);

void* QueuedBGSStaticCollection_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    BSQueuedResourceCollectionBase_ctor(apArg1, apArg2, apArg3, 1);
    apArg1->m0 = DAT_142c4f558;
    (&apArg1->m60)[0] = DAT_142c4f610;
    apArg1->m88 = 0x80000000;
    BSTArrayBase_ctor(&apArg1->mc0);
    apArg1->mc8 = 0xffffffff;
    apArg1->m0 = DAT_142c73528;
    (&apArg1->m60)[0] = DAT_142c735e0;
    apArg1->md0 = 0;
    return apArg1;
}
}   // namespace f4m_140301ea0

// @f4 0x140302080
// BGSStaticCollection::RootFacade::RootFacade   bgsstaticcollection.cpp:103
namespace f4m_140302090 {
extern "C" void BSFadeNode_ctor(void* self);
extern "C" void* DAT_142c732b8;

struct RootFacade_140302090 {
    void* vtable;
    uint8_t unk08[0x1b8];
    void* unk1c0;
    void* unk1c8;
};

extern "C" RootFacade_140302090* BGSStaticCollection_RootFacade_ctor(RootFacade_140302090* self)
{
    BSFadeNode_ctor(self);
    self->vtable = &DAT_142c732b8;
    self->unk1c0 = nullptr;
    self->unk1c8 = nullptr;
    return self;
}
}   // namespace f4m_140302090

// @f4 0x1403020c0
// BSAutoQueuedResourceCollection<`anonymous namespace'::QueuedBGSStaticCollection>::~BSAutoQueuedResourceCollection<`anonymous namespace'::QueuedBGSStaticCollection>   bsqueuedresourcecollection.h:310
namespace f4m_1403020d0 {
class DispatchInterface1403020d0_3d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t QueuedFile_QueueMe(uint64_t);

extern unsigned char DAT_142c73600[];

void BSAutoQueuedResourceCollection_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c73600);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value191 == 0)) {
        QueuedFile_QueueMe(value191);
    }
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value331 == 0)) {
        const uint32_t atomicValue421 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value331 + 0x30)->fetch_sub(1) - 1);
        if (!(atomicValue421 != 0)) {
            const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value331);
            reinterpret_cast<DispatchInterface1403020d0_3d*>(value331)->Invoke(1);
        }
    }
}
}   // namespace f4m_1403020d0

// @f4 0x140302110
// BSSimpleList<BGSStaticCollection::REF_COL_DATA>::~BSSimpleList<BGSStaticCollection::REF_COL_DATA>   bssimplelist.inl:40
namespace f4m_140302120 {
// src: PC_PDB_2019 0x140302120
// BSSimpleList<BGSStaticCollection::REF_COL_DATA>::~BSSimpleList (Shared/TESForms/Objects/BGSStaticCollection.cpp):
// RemoveAll inlined. Written free because the shared BSSimpleList template does not declare the destructor yet.

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }

    float x;
    float y;
    float z;

};

// NiPoint3::ZERO (built at startup)
extern const NiPoint3 NiPoint3_ZERO;

class BGSStaticCollection
{
public:
    struct REF_COL_DATA
    {
        REF_COL_DATA() : kLocation(NiPoint3_ZERO), kAngle(NiPoint3_ZERO), fScale(-1.0f) {}

        NiPoint3 kLocation;
        NiPoint3 kAngle;
        float    fScale;
    };
};

void BSSimpleList_dtor(BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList)
{
    while (apList->m_pkNext)
    {
        BSSimpleList<BGSStaticCollection::REF_COL_DATA>* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = 0;
        BSSimpleList<BGSStaticCollection::REF_COL_DATA>* pNode = apList->m_pkNext;
        if (pNode) {
            BSSimpleList_dtor(pNode);
            MemoryManager::GetSingleton().Deallocate(pNode, false);
        }
        apList->m_pkNext = pNext;
    }
    apList->m_item = BGSStaticCollection::REF_COL_DATA();
}
}   // namespace f4m_140302120

// @f4 0x1403021f0
// BSTArray<BSMeshCombiner::DescEntry,BSTArrayHeapAllocator>::~BSTArray<BSMeshCombiner::DescEntry,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140302200 {
extern void BSMeshCombiner_DescEntry_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_2(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSMeshCombiner_DescEntry_dtor(data);
                data += 0x60;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140302200

// @f4 0x140302260
// BSTArray<BSMeshCombiner::ShapeEntry,BSTArrayHeapAllocator>::~BSTArray<BSMeshCombiner::ShapeEntry,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140302270 {
// An intrusively reference-counted object held by pointer in the array.
struct RefCountedItem {
    virtual void Unk00();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// One array element: a smart pointer to a reference-counted object and a second word.
struct RefCountedItemEntry {
    RefCountedItem* item;
    uint64_t unk08;
};

// A BSTArray of entries holding reference-counted objects.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void BSTArray_dtor_3(RefCountedItemArray* array)
{
    RefCountedItemEntry* items = (RefCountedItemEntry*)array->allocator.data;
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            uint64_t remaining = count;
            do {
                RefCountedItem* item = items->item;
                if (item) {
                    item->DecRefCount();
                }
                ++items;
            } while (--remaining);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_140302270

// @f4 0x1403022d0
// BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1403022e0 {
struct RefBase_1403022e0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1403022e0 { RefBase_1403022e0* obj; };

struct ScrapArr_1403022e0 {
    Elem_1403022e0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_4();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1403022e0::BSTArray_dtor_4() {
    Elem_1403022e0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1403022e0

// @f4 0x140302340
// BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBT   bstarray.inl:155
namespace f4m_140302350 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_5(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_140302350

// @f4 0x1403024d0
// BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1403024e0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct RefObj_1403024e0 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr_1403024e0 {
    RefObj_1403024e0* ptr;
    ~SmartPtr_1403024e0() {
        if (ptr) ptr->DecRef();
    }
};
struct Page_1403024e0 { SmartPtr_1403024e0 items[32]; Page_1403024e0* next; };
struct ChunkQueue_1403024e0 {
    uint64_t unk00; Page_1403024e0* head; Page_1403024e0** tailNext; Page_1403024e0* tail;
    Page_1403024e0* freeList; SmartPtr_1403024e0* headPtr; SmartPtr_1403024e0* curItem; uint32_t count;
    void PopFront() {
        Page_1403024e0* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }
    ~ChunkQueue_1403024e0();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1403024e0::~ChunkQueue_1403024e0() {
    while (count != 0) { curItem->~SmartPtr_1403024e0(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_1403024e0* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1403024e0

// @f4 0x140302600
// BSTObjectArena<enum COL_LAYER,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<enum COL_LAYER,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_140302610 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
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
}   // namespace f4m_140302610

// @f4 0x140302730
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatt   bstscattertable.h:1024
namespace f4m_140302740 {
struct CacheKey;
struct CacheValue;
struct MemoryManager;

extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor(CacheKey** key, CacheValue** value);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct CacheEntry
{
    CacheKey* key;
    CacheValue* value;
    CacheEntry* next;

    void Clear()
    {
        if (next)
        {
            BSTScatterTableKernel_NoOpFunctor(&key, &value);
            next = 0;
        }
    }
};

struct CacheTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    CacheEntry* chainEnd;
    void* allocator;
    CacheEntry* entries;
};

inline void ReleaseEntries(CacheEntry* entries)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

void BSTScatterTableBase_dtor(CacheTable* table)
{
    CacheEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining--)
        {
            entry->Clear();
            ++entry;
        }
        ReleaseEntries(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->lastFreeIndex = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFreeIndex = 0;
    }
}
}   // namespace f4m_140302740

// @f4 0x140302860
// ConcreteFormFactory<BGSStaticCollection,37>::~ConcreteFormFactory<BGSStaticCollection,37>   tesform.h:207
namespace f4m_140302870 {
class TESForm;
class BGSStaticCollection;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(37);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140302870

// @f4 0x1403028c0
// std::_Func_class<void,TESBoundObject *,BGSStaticCollection::REF_COL_DATA const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,TESBoundObject *,BGSStaticCollection::REF_COL_DAT   functional:516
namespace f4m_1403028d0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1403028d0

// @f4 0x1403028f0
// std::function<void __cdecl(TESBoundObject *,BGSStaticCollection::REF_COL_DATA const &)>::~function<void __cdecl(TESBoundObject *,BGSStaticCollection::REF_COL_DATA const &)>   functional:637
namespace f4m_140302900 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140302900

// @f4 0x140302b00
// BSMeshCombiner::~BSMeshCombiner
namespace f4m_140302b10 {
void BSTArray_dtor_4(uint64_t);
void BSMeshCombiner_DescEntry_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSMeshCombiner_dtor(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  BSTArray_dtor_4((uint64_t)(argument1 + 3));
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSMeshCombiner_DescEntry_dtor((uint64_t)(value1));
        value1 = value1 + 0x60;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140302b10

// @f4 0x140302b80
// BSMeshCombiner::DescEntry::~DescEntry
namespace f4m_140302b90 {
// addr: 0x140302b90
// src: PC_PDB_2019 0x140302b90
// src: public symbol name BSMeshCombiner::DescEntry::~DescEntry

void BSTArrayBase_dtor(void* self);   // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(void* self);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

struct NiRefObject_140302b90
{
    virtual ~NiRefObject_140302b90();
    virtual void DeleteThis();

    long refCount;
};

struct ShapeEntry_140302b90
{
    ~ShapeEntry_140302b90()
    {
        NiRefObject_140302b90* p = shape;
        if (p)
        {
            uint32_t newCount = _InterlockedDecrement(&p->refCount);
            if (newCount == 0)
                p->DeleteThis();
        }
    }

    NiRefObject_140302b90* shape;
    uint64_t unk08;
};

struct ShapeArray_140302b90
{
    ~ShapeArray_140302b90()
    {
        ShapeEntry_140302b90* items = (ShapeEntry_140302b90*)alloc.data;
        if (items)
        {
            int n = base.size;
            if (n)
            {
                uint64_t left = (uint32_t)n;
                for (uint64_t i = 0; i < left; ++i)
                    items[i].~ShapeEntry_140302b90();
            }
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&alloc);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct DescEntry_140302b90
{
    void BSMeshCombiner_DescEntry_dtor();

    uint64_t uldesc;
    uint8_t shapes[3 * sizeof(ShapeArray_140302b90)];
    uint32_t uiNumVerts;
    float fExtraLeafAnimData[2];
    bool bHasExtraLeafAnimData;
};

void DescEntry_140302b90::BSMeshCombiner_DescEntry_dtor()
{
    int count = 3;
    ShapeArray_140302b90* p = (ShapeArray_140302b90*)shapes + count;
    while (--count >= 0)
        (--p)->~ShapeArray_140302b90();
}
}   // namespace f4m_140302b90

// @f4 0x140302c10
// BGSStaticCollection::RootFacade::HandleArray::~HandleArray   bgsstaticcollection.cpp:80
namespace f4m_140302c20 {
struct BSTArray_140302c20 {
    BSTArrayBase base;   
};

void BSTArray_Clear(BSTArray_140302c20* array, uint8_t flag);
void BSTArrayBase_dtor(void* functor);
void BSTArrayHeapAllocator_dtor(BSTArray_140302c20* array);

struct BSTArrayHolder_140302c20 {
    uint64_t unk00;   
    BSTArray_140302c20 array;  
};

void RootFacade_HandleArray_dtor(BSTArrayHolder_140302c20* holder)
{
    BSTArray_140302c20* array = &holder->array;
    BSTArray_Clear(array, 1);
    BSTArrayBase_dtor((uint8_t*)array + 0x10);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_140302c20

// @f4 0x140302ce0
// BGSStaticCollection::RootFacade::~RootFacade   bgsstaticcollection.cpp:105
namespace f4m_140302cf0 {
// addr: 0x140302cf0
// src: PC_PDB_2019 0x140302cf0
// src: RTTI class BGSStaticCollection::RootFacade
extern "C" void BSResource_EntryQueue_Push(void* queue, void* entry);
extern "C" void BSTSmartPointerIntrusiveRefCount_Release(void* handleArray);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
extern "C" void BSFadeNode_dtor(void* self);
extern "C" char* DAT_1458cd0a0;
extern void* DAT_142c732b8[];
struct RootFacade_140302cf0 {
    void** vt;
    char pad[0x1b8];
    void* handleArray;
    void* entry;
};
void BGSStaticCollection_RootFacade_dtor(RootFacade_140302cf0* self) {
    self->vt = DAT_142c732b8;
    void* entry = self->entry;
    if (entry) {
        char* db = DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            unsigned t = *(unsigned*)(db + 0x8b700) + 0x1ff;
            unsigned long long idx = t ^ (t & 0xfffffe00u);
            BSResource_EntryQueue_Push(db + (idx + idx * 2 + 0x110e0) * 8, entry);
        }
    }
    BSTSmartPointerIntrusiveRefCount_Release(self->handleArray);
    BSFadeNode_dtor(self);
}
}   // namespace f4m_140302cf0

// @f4 0x140302d90
// BSTSmartPointer<BGSStaticCollection::RootFacade::HandleArray,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140302da0 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefObject* object);

RefPtr* BSTSmartPointer_op_assign(RefPtr* self, RefPtr* source)
{
    RefObject* newObject = source->object;
    RefObject* oldObject = self->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        self->object = newObject;
        BSTSmartPointerIntrusiveRefCount_Release(oldObject);
    }
    return self;
}
}   // namespace f4m_140302da0

// @f4 0x140302dc0
// BSTSmartPointer<`anonymous namespace'::QueuedBGSStaticCollection,BSTSmartPointerGamebryoRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140302dd0 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_2(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140302dd0

// @f4 0x140302e20
// SettingT<INISettingCollection>::operator=   setting.h:1061
namespace f4m_140302e30 {
struct FlaggedObject_140302e30 {
    void* unk00;
    uint8_t flag;
};

void SettingHandlerMap_SettingUpdated(FlaggedObject_140302e30* self);

FlaggedObject_140302e30* SettingT_op_assign(FlaggedObject_140302e30* self, bool value)
{
    self->flag = (uint8_t)value;
    SettingHandlerMap_SettingUpdated(self);
    return self;
}
}   // namespace f4m_140302e30

// @f4 0x140302e50
// hkRefPtr<hkLocalFrame>::operator=   hkrefptr.inl:73
namespace f4m_140302e60 {
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a

    void AddRef()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    }

    void Release()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            DeleteThis();
    }
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void hkRefPtr_op_assign(const PackedRefPointer& other);
};

// Copy assignment: takes a reference on the new object, then drops the old one.
void PackedRefPointer::hkRefPtr_op_assign(const PackedRefPointer& other)
{
    PackedRefObject* newObject = other.object;
    if (newObject && newObject->ownerCount)
        newObject->AddRef();
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject->ownerCount)
        oldObject->Release();
    object = other.object;
}
}   // namespace f4m_140302e60

// @f4 0x140302f30
// Setting::operator=   setting.h:213
namespace f4m_140302f40 {
struct FlaggedObject_140302e30;

struct FlaggedObject {
    void* unk00;
    uint8_t flag;
};
void SettingHandlerMap_SettingUpdated(FlaggedObject_140302e30*);

FlaggedObject* Setting_op_assign(FlaggedObject* self, bool value)
{
    self->flag = (uint8_t)value;
    SettingHandlerMap_SettingUpdated((FlaggedObject_140302e30*)self);
    return self;
}
}   // namespace f4m_140302f40

// @f4 0x140302f70
// hknpBodyCinfo::operator=
namespace f4m_140302f80 {
struct Ref { virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

struct Name{const char* text;void hkStringPtr_op_assign(const Name&);};
struct hknpBodyCinfo{void* shape;unsigned reserved,motion;unsigned char quality;unsigned short material;unsigned filter,flags;float distance;Name name;unsigned long long user;__m128 position,orientation;unsigned char spu;Ref* frame;hknpBodyCinfo& operator=(const hknpBodyCinfo&);};
// src: PC_PDB_2019 0x140302f80
hknpBodyCinfo& hknpBodyCinfo::operator=(const hknpBodyCinfo& other){shape=other.shape;reserved=other.reserved;motion=other.motion;quality=other.quality;material=other.material;filter=other.filter;flags=other.flags;distance=other.distance;name.hkStringPtr_op_assign(other.name);user=other.user;position=other.position;orientation=other.orientation;spu=other.spu;if(other.frame)other.frame->Add();if(frame)frame->Drop();frame=other.frame;return *this;}
}   // namespace f4m_140302f80

// @f4 0x140303080
// hknpMaterial::operator=
namespace f4m_140303090 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
	unsigned char u11;
	unsigned short u12;
	unsigned short u14;
	unsigned short u16;
	unsigned char u18;
	unsigned char u19;
	unsigned short u1a;
	unsigned int u1c;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x1];
	unsigned short u26;
	unsigned short u28;
	unsigned short u2a;
	unsigned char u2c;
	char pad2d[0x3];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x6];
	unsigned __int64 u40;
	unsigned char u48;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
	unsigned char u11;
	unsigned short u12;
	unsigned short u14;
	unsigned short u16;
	unsigned char u18;
	unsigned char u19;
	unsigned short u1a;
	unsigned int u1c;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x1];
	unsigned short u26;
	unsigned short u28;
	unsigned short u2a;
	unsigned char u2c;
	char pad2d[0x3];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x6];
	unsigned __int64 u40;
	unsigned char u48;
};

void hkStringPtr_op_assign();

Object* hknpMaterial_op_assign(Object* apThis, Arg1* apArg1)
{
	hkStringPtr_op_assign();
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = (unsigned char)apArg1->u10;
	apThis->u11 = (unsigned char)apArg1->u11;
	apThis->u12 = (unsigned short)apArg1->u12;
	apThis->u14 = (unsigned short)apArg1->u14;
	apThis->u16 = (unsigned short)apArg1->u16;
	apThis->u18 = (unsigned char)apArg1->u18;
	apThis->u19 = (unsigned char)apArg1->u19;
	apThis->u1a = (unsigned short)apArg1->u1a;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = (unsigned char)apArg1->u24;
	apThis->u26 = (unsigned short)apArg1->u26;
	apThis->u28 = (unsigned short)apArg1->u28;
	apThis->u2a = (unsigned short)apArg1->u2a;
	apThis->u2c = (unsigned char)apArg1->u2c;
	apThis->u30 = apArg1->u30;
	apThis->u38 = (unsigned short)apArg1->u38;
	apThis->u40 = apArg1->u40;
	apThis->u48 = (unsigned char)apArg1->u48;
	return apThis;
}
}   // namespace f4m_140303090

// @f4 0x140303160
// BGSStaticCollection::REF_COL_DATA::operator==   bgsstaticcollection.h:125
namespace f4m_140303170 {
extern "C" {
    int32_t memcmp(const void* param1, const void* param2, size_t param3);
}

bool BGSStaticCollection_REF_COL_DATA_op_equals(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x1c;
    int32_t result = memcmp(param_rdi, param_rsi, compare_size);

    return (result == 0);
}
}   // namespace f4m_140303170

// @f4 0x140303180
// hkStringPtr::operator==   hkstringptr.inl:30
namespace f4m_140303190 {
struct Holder_140303190
{
    uint64_t bits;      // low bit is a flag
};

int hkString_strCmp(const char* a, const char* b) throw();

static inline int Compare_140303190(const char* a, const char* b)
{
    int order;
    if (a)
    {
        if (b)
            order = hkString_strCmp(a, b);
        else
            order = 1;
    }
    else
        order = b ? -1 : 0;
    return order;
}

int hkStringPtr_op_equals(Holder_140303190* holder, const char* key)
{
    const char* text = (const char*)(holder->bits & ~(uint64_t)1);
    return Compare_140303190(text, key) == 0;
}
}   // namespace f4m_140303190

// @f4 0x1403031d0
// hknpMaterial::operator==   hknpmaterial.inl:11
namespace f4m_1403031e0 {
int32_t hkString_strCmp(void* a_lhs, void* a_rhs);
int32_t hkString_memCmp(const void* a_lhs, const void* a_rhs, uint32_t a_size);

struct TaggedPointer
{
	void* Get() const { return reinterpret_cast<void*>(bits & ~static_cast<uint64_t>(1)); }

	uint64_t bits;  // 00
};

inline int32_t Compare(const TaggedPointer& a_lhs, const TaggedPointer& a_rhs)
{
	void* rhs = a_rhs.Get();
	void* lhs = a_lhs.Get();
	if (lhs) {
		if (rhs)
			return hkString_strCmp(lhs, rhs);
		return 1;
	}
	return rhs ? -1 : 0;
}

struct NamedKey
{
	bool hknpMaterial_op_equals(const NamedKey& a_rhs) const;

	TaggedPointer name;      // 00
	uint8_t       data[0x40];  // 08
};

bool NamedKey::hknpMaterial_op_equals(const NamedKey& a_rhs) const
{
	return Compare(name, a_rhs.name) == 0 && hkString_memCmp(data, a_rhs.data, sizeof(data)) == 0;
}
}   // namespace f4m_1403031e0

// @f4 0x140303260
// BGSStaticCollection::REF_COL_DATA::operator!=   bgsstaticcollection.h:126
namespace f4m_140303270 {
extern "C" {
    int32_t memcmp(const void* param1, const void* param2, size_t param3);
}

extern "C" bool BGSStaticCollection_REF_COL_DATA_op_differs(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x1c;
    int32_t result = memcmp(param_rdi, param_rsi, compare_size);

    return (result != 0);
}
}   // namespace f4m_140303270

// @f4 0x1403032c0
// BSAutoQueuedResourceCollection<`anonymous namespace'::QueuedBGSStaticCollection>::operator->   bsqueuedresourcecollection.h:291
namespace f4m_1403032d0 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd8 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* QueuedBGSStaticCollection_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner3032d0
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& BSAutoQueuedResourceCollection_op_arrow();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwner3032d0::BSAutoQueuedResourceCollection_op_arrow()
{
	if (!m_object.m_object) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = DAT_1438cc980.Allocate(0xd8, 0, false);
		RefObjectCountAt30* object = memory ? QueuedBGSStaticCollection_ctor(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace f4m_1403032d0

// @f4 0x1403033f0
// BSContainer::HashMapDeleter<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>::operator()   bsthashmaputils.h:36
namespace f4m_140303400 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSSimpleList_dtor(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSSimpleList_dtor(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_140303400

// @f4 0x140303440
// std::_Func_class<void,TESBoundObject *,BGSStaticCollection::REF_COL_DATA const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:516
namespace f4m_140303450 {
// addr: 0x140303450
// src: reasoned name
void std_Func_class_op_call(void* self, void* arg)
{
    void* impl = *reinterpret_cast<void**>(static_cast<char*>(self) + 0x18);
    if (!impl)
        std::_Xbad_function_call();
    void** vt = *reinterpret_cast<void***>(impl);
    typedef void (*Invoker)(void*, void*);
    (reinterpret_cast<Invoker>(vt[2]))(impl, &arg);
}
}   // namespace f4m_140303450

// @f4 0x140303490
// BSAutoQueuedResourceCollection<`anonymous namespace'::QueuedBGSStaticCollection>::`scalar deleting destructor'
namespace f4m_1403034a0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

namespace
{
    class QueuedBGSStaticCollection
    {
    public:
        virtual ~QueuedBGSStaticCollection();

        long& ReferenceCount()
        {
            const size_t referenceCountOffset = 0x30;
            return *reinterpret_cast<long*>(reinterpret_cast<char*>(this) + referenceCountOffset);
        }
    };
}

void QueuedFile_QueueMe(QueuedBGSStaticCollection* collection);

struct StaticCollectionOperations;
extern const StaticCollectionOperations DAT_142c73600;

struct StaticCollectionRequest
{
    const StaticCollectionOperations* operations;
    QueuedBGSStaticCollection* queued;

    void Destroy()
    {
        operations = &DAT_142c73600;
        if (queued)
            QueuedFile_QueueMe(queued);

        QueuedBGSStaticCollection* collection = queued;
        if (collection && _InterlockedDecrement(&collection->ReferenceCount()) == 0)
            delete collection;
    }
};

StaticCollectionRequest* BSAutoQueuedResourceCollection_scalar_deleting_destructor(StaticCollectionRequest* request, unsigned int flags)
{
    request->Destroy();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, request, false);
    }
    return request;
}
}   // namespace f4m_1403034a0

// @f4 0x140303520
// BSSimpleList<BGSStaticCollection::REF_COL_DATA>::`scalar deleting destructor'
namespace f4m_140303530 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSSimpleList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSSimpleList_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSSimpleList_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140303530

// @f4 0x140303580
// BSTHashMap<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTDefaultScatterTable>::`scalar deleting destructor'
namespace f4m_140303590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor(void*, int);

void* BSTHashMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_140303590

// @f4 0x1403035e0
// BSTScatterTableEntry<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1403035f0 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1403035f0

// @f4 0x140303630
// ConcreteFormFactory<BGSStaticCollection,37>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140303640 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSStaticCollection;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSStaticCollection, 37>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSStaticCollection, 37>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140303640
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403036a0
// ConcreteObjectFormFactory<BGSStaticCollection,37,69,9>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403036b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSStaticCollection;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSStaticCollection, 37>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSStaticCollection, 37>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403036b0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140303710
// NiPointer<BSTriShape>::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_140303720 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140303720
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140303780
// NiPointer<NiNode>::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_140303790 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_scalar_deleting_destructor_2(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140303790
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1403037f0
// BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits> >:
namespace f4m_140303800 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_1458cd0a0;

struct HandleBucket_1401c7e90
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
};

struct HandleRegistry_1401c7e90
{
    unsigned char pad[0x88700];
    HandleBucket_1401c7e90 buckets[512];
    unsigned uiStep;
};

struct HandleList_1401c7e90
{
    void* hHandle;
    HandleList_1401c7e90* pNext;
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
void BSResource_EntryQueue_Push(HandleBucket_1401c7e90* bucket, void* entry);
void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
void MemoryManager_Deallocate(void* cbuffer, void* self, bool freeMemory);

// BSModelDB::HandleListHead::HandleList::`scalar deleting destructor'  // src: PC_PDB_2019 0x1401c7e90
// src: PC_PDB_2019 0x140303800 (BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits> > scalar deleting destructor)
void* RHandleType_CArgs_ScalarDeletingDestructor(HandleList_1401c7e90* self, unsigned int flags)
{
    void* entry = self->hHandle;
    if (entry != nullptr)
    {
        HandleRegistry_1401c7e90* registry =
            (HandleRegistry_1401c7e90*)DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            unsigned current = registry->uiStep;
            const unsigned* pCurrent = &current;
            const unsigned& queueStep = *pCurrent + 0x1ff;
            unsigned index = queueStep & 0x1ff;
            BSResource_EntryQueue_Push(&registry->buckets[index], entry);
        }
    }
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140303800

// @f4 0x1403038a0
// BGSStaticCollection::`scalar deleting destructor'
namespace f4m_1403038b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSStaticCollection_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSStaticCollection_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSStaticCollection_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403038b0

// @f4 0x140303900
// BSMeshCombiner::DescEntry::`scalar deleting destructor'
namespace f4m_140303910 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSMeshCombiner_DescEntry_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSMeshCombiner_DescEntry_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSMeshCombiner_DescEntry_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140303910

// @f4 0x140303960
// BGSStaticCollection::RootFacade::HandleArray::`scalar deleting destructor'
namespace f4m_140303970 {
extern "C" void BSTArray_Clear(void* self, uint8_t flag);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* RootFacade_HandleArray_scalar_deleting_destructor(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTArray_Clear(p + 8, 1);
    BSTArrayBase_dtor(p + 0x18);
    BSTArrayHeapAllocator_dtor(p + 8);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140303970

// @f4 0x1403039e0
// `anonymous namespace'::QueuedBGSStaticCollection::`scalar deleting destructor'
namespace f4m_1403039f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void QueuedBGSStaticCollection_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* QueuedBGSStaticCollection_scalar_deleting_destructor(void* object, uint32_t flags)
{
    QueuedBGSStaticCollection_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403039f0

// @f4 0x140303a40
// BGSStaticCollection::RootFacade::`scalar deleting destructor'
namespace f4m_140303a50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSStaticCollection_RootFacade_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSStaticCollection_RootFacade_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSStaticCollection_RootFacade_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_140303a50

// @f4 0x140303aa0
// BSMeshCombiner::ShapeEntry::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_140303ab0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** BSMeshCombiner_ShapeEntry_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140303ab0
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140303b30
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>::Add   bsqueuedresourcecollection.h:167
namespace f4m_140303b40 {
extern void BSQueuedResourceCollection_Add(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t BSFixedString_ctor(uint64_t);
extern void BSFixedString_dtor(uint64_t);

void BSQueuedResourceCollection_Add_2(uint64_t argument1,int64_t *argument2)
{
  uint64_t value1;
  bool value2;
  uint8_t buffer10 [8];
  uint32_t kind;

  value2 = false;
  if (*argument2 != 0) {
    kind = *(uint32_t *)(*argument2 + 0xc) & 0x70000000;
    value2 = (kind == 0x10000000 || kind == 0x20000000);
  }
  value1 = BSFixedString_ctor((uint64_t)(buffer10));
  BSQueuedResourceCollection_Add((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value2), (uint64_t)(value1));
  BSFixedString_dtor((uint64_t)(buffer10));
  return;
}
}   // namespace f4m_140303b40

// @f4 0x140303ba0
// BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBT   bstarray.inl:602
namespace f4m_140303bb0 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_0
{
	unsigned __int64 u0;
};



unsigned int BSTArray_Add_2(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	apArg1->u0 = 0;
	}
	return r0;
}
}   // namespace f4m_140303bb0

// @f4 0x140303c00
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140303c10 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140303c10

// @f4 0x140303c30
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140303c40 {
struct SourceObject
{
    void* unknown000;
};

struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct ResultObject
{
    void* unknown000;
};

struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

extern "C" long _InterlockedIncrement(long* addend);

extern "C" ResultObject* BSTObjectArena_Reserve_2();

uint32_t BSTObjectArena_Add_2(TargetObject* object, SourceObject* source)
{
    ResultObject* result = BSTObjectArena_Reserve_2();
    if (result != NULL)
    {
        result->unknown000 = source->unknown000;
        RefCounted* value = (RefCounted*)source->unknown000;
        if (value != NULL)
            _InterlockedIncrement(&value->refCount);
        result->unknown000 = value;
    }
    return object->unknown038 - 1;
}
}   // namespace f4m_140303c40

// @f4 0x140303c70
// BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140303c80 {
struct Obj_140303c80
{
    long long pad;
    volatile long refCount;   // 0x8
};

struct Ptr_140303c80
{
    Obj_140303c80* ptr;
};

struct Array_140303c80
{
    char pad[0x38];
    uint32_t size;  // 0x38

    uint32_t BSTObjectArena_Add_3(Ptr_140303c80* src);
};

Ptr_140303c80* BSTObjectArena_Reserve_3(Array_140303c80* self);

uint32_t Array_140303c80::BSTObjectArena_Add_3(Ptr_140303c80* src)
{
    Ptr_140303c80* slot = BSTObjectArena_Reserve_3(this);
    if (slot)
    {
        slot->ptr = src->ptr;
        Obj_140303c80* o = src->ptr;
        if (o)
            _InterlockedIncrement(&o->refCount);
        slot->ptr = o;
    }
    return size - 1;
}
}   // namespace f4m_140303c80

// @f4 0x140303cb0
// BSTObjectArena<enum COL_LAYER,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:185
namespace f4m_140303cc0 {
void* BSTObjectArena_Reserve_4(void*, void*);

int BSTObjectArena_Add_4(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve_4(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_140303cc0

// @f4 0x140303ce0
// BGSStaticCollection::RootFacade::HandleArray::AddHandle   bgsstaticcollection.cpp:82
namespace f4m_140303cf0 {
// RootFacade_HandleArray_AddHandle: appends an owning pointer to the array at +0x08, taking it over from a_item
// and leaving a_item empty.

class BSTArrayHeapAllocator
{
public:
    void* data;
    unsigned int capacity;
};

class BSTArrayBase
{
public:
    class IAllocatorFunctor
    {
    public:
        virtual bool Allocate(unsigned int a_num, unsigned int a_valueSize);
    };

    unsigned int size;
};

template <class Allocator>
class BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
{
public:
    BSTArrayAllocatorFunctor(Allocator* a_allocator) : allocator(a_allocator) {}

    virtual bool Allocate(unsigned int a_num, unsigned int a_valueSize);

    Allocator* allocator;
};

unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor* a_functor,
                           unsigned int a_capacity, unsigned int a_valueSize);

struct OwnedPtr
{
    OwnedPtr(OwnedPtr& a_rhs) : ptr(a_rhs.ptr)
    {
        a_rhs.ptr = 0;
    }

    void* ptr;
};

struct OwnedPtrArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ArrayOwner
{
    void* unk00;
    OwnedPtrArray items;
};

void RootFacade_HandleArray_AddHandle(ArrayOwner* a_owner, OwnedPtr* a_item)
{
    OwnedPtrArray& items = a_owner->items;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&items.allocator);
    unsigned int index = BSTArrayBase_AddUninitialized(&items.base, &functor, items.allocator.capacity, sizeof(OwnedPtr));
    OwnedPtr* slot = static_cast<OwnedPtr*>(items.allocator.data) + index;
    new (slot) OwnedPtr(*a_item);
}
}   // namespace f4m_140303cf0

// @f4 0x140303d40
// BGSStaticCollection::RootFacade::AddHandle   bgsstaticcollection.cpp:108
namespace f4m_140303d50 {
struct ItemArray {
    uint8_t m_pad00[8];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
struct ArrayOwner { uint8_t m_pad000[0x1c0]; ItemArray* m_array; };

void MoveIntoArray(ArrayOwner* self, void** item)
{
    ItemArray* array = self->m_array;
    BSTArrayHeapAllocator* allocator = &array->allocator;
    uint32_t capacity = allocator->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
    BSTArrayBase* base = (BSTArrayBase*)((char*)allocator + 0x10);

    uint32_t index = base->AddUninitialized(functor, capacity, 8);

    void** slot = (void**)allocator->data + index;
    if (slot != NULL) {
        *slot = *item;
        *item = NULL;
    }
}
}   // namespace f4m_140303d50

// @f4 0x140303fb0
// BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBT   bstarray.inl:731
namespace f4m_140303fc0 {
struct BSResource_RHandleTypeBSResource_EntryNiPointerNiNodeBSResource_EntryDBTraitsBSModelDB_DBTraitsBSResource_EntryDBBSModelDB_DBTraits_CArgsBSResource_EntryDBBSModelDB_DBTraits;  // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits>>

// BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>
struct BSResource_RHandleTypeBSResource_EntryNiPointerNiNodeBSResource_EntryDBTraitsBSModelDB_DBTraitsBSResource_EntryDBBSModelDB_DBTraits_CArgsBSResource_EntryDBBSModelDB_DBTraitsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_RHandleTypeBSResource_EntryNiPointerNiNodeBSResource_EntryDBTraitsBSModelDB_DBTraitsBSResource_EntryDBBSModelDB_DBTraits_CArgsBSResource_EntryDBBSModelDB_DBTraitsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits>>) */);
}
}   // namespace f4m_140303fc0

// @f4 0x140303ff0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140304000 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESBoundObject*, BSSimpleList<BGSStaticCollection::REF_COL_DATA>*>: one slot of the hash table.
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry {
    void* key;
    void* value;
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject*, BSSimpleList<BGSStaticCollection::REF_COL_DATA>*>>
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry), 0, false);
}
}   // namespace f4m_140304000

// @f4 0x140304040
// BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_140304050 {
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
}   // namespace f4m_140304050

// @f4 0x1403040f0
// BSTArray<BSMeshCombiner::DescEntry,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140304100 {
extern "C" void BSMeshCombiner_DescEntry_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSMeshCombiner_DescEntry_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140304100

// @f4 0x140304160
// BSTArray<BSMeshCombiner::ShapeEntry,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140304170 {
struct RefBase_140304170 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_140304170 {
    RefBase_140304170* obj;
};
struct Elem16_140304170 {
    RefBase_140304170* obj;
    uint64_t unk08;
};

struct ScrapArr_140304170 {
    Elem16_140304170* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_3(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140304170::BSTArray_Clear_3(bool freeMem) {
    Elem16_140304170* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140304170

// @f4 0x1403041e0
// BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403041f0 {
// Reference-counted render shape: vtable at offset 0, intrusive count at offset 8 // src: PDB 1.10.155
struct BSTriShape
{
    virtual void FirstVirtual() {}
    virtual void ReleaseRef() {}
    long uiRefCount;
};

// BSTArrayHeapAllocator::Deallocate // src: PDB 1.10.155
struct ShapeArray;
void BSTArrayHeapAllocator_Deallocate(ShapeArray* apArray);

// BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct ShapeArray
{
    BSTriShape** pBuffer;
    unsigned __int64 reserved;
    unsigned int iSize;
};

// BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator>::Clear // src: PDB 1.10.155
void BSTArray_Clear_4(ShapeArray* this_, bool abFreeMemory)
{
    BSTriShape** pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                BSTriShape* pObject = *pBuffer;
                if (pObject != nullptr)
                {
                    long oldCount = _InterlockedDecrement(&pObject->uiRefCount);
                    if (oldCount == 0)
                        pObject->ReleaseRef();
                }
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this_);
        this_->iSize = 0;
    }
}
}   // namespace f4m_1403041f0

// @f4 0x140304260
// BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBT   bstarray.inl:1188
namespace f4m_140304270 {

class NiNode;
template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelDB> ModelHandle;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" ModelDB* DAT_1458cd0a0;

template <>
inline ModelHandle::~RHandleType() {
    ModelEntry* pEntry = this->pEntry;
    if (pEntry) {
        ModelDB* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140304270
template <>
void BSTArray<ModelHandle, BSTArrayHeapAllocator>::Clear(bool abFreeMemory) {
    ModelHandle* pData = (ModelHandle*)this->data;
    if (pData) {
        uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize; ++i)
            pData[i].~ModelHandle();
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140304270

// @f4 0x140304310
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140304320 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 32 pointers, then the link to the next page.
struct PointerQueuePage_140304320
{
	NiPointer<NiRefObject>      m_items[32];  // 000
	PointerQueuePage_140304320* m_next;       // 100
};

// A queue of reference-counted pointers kept in a chain of pages, with a list of spare pages for reuse.
struct PointerQueue_140304320
{
	void*                        unk00;       // 00
	PointerQueuePage_140304320*  m_frontPage; // 08
	PointerQueuePage_140304320** m_tailLink;  // 10
	PointerQueuePage_140304320*  m_backPage;  // 18
	PointerQueuePage_140304320*  m_freePages; // 20
	NiPointer<NiRefObject>*      m_back;      // 28
	NiPointer<NiRefObject>*      m_front;     // 30
	unsigned int                 m_count;     // 38

	void BSTObjectArenaScrapAlloc_Deallocate(PointerQueuePage_140304320* a_page);

	void RemoveFrontPage(bool a_freeMemory)
	{
		PointerQueuePage_140304320* next = m_frontPage->m_next;
		if (m_frontPage == m_backPage) { m_back = 0; m_front = 0; m_tailLink = &m_frontPage; m_backPage = 0; }
		else { m_front = next->m_items; }
		if (a_freeMemory) { BSTObjectArenaScrapAlloc_Deallocate(m_frontPage); }
		else { m_frontPage->m_next = m_freePages; m_freePages = m_frontPage; }
		m_frontPage = next;
	}

	void BSTObjectArena_Clear(bool a_freeMemory);
};

// Empties the queue: releases every pointer front to back, returns each emptied page to the spare list (or frees it
// when a_freeMemory is set), then resets the queue and, when a_freeMemory is set, frees the spare pages too.
void PointerQueue_140304320::BSTObjectArena_Clear(bool a_freeMemory)
{
	while (m_count) {
		m_front->Release();
		++m_front;
		if (m_front >= m_frontPage->m_items + 32) {
			RemoveFrontPage(a_freeMemory);
		}
		--m_count;
	}

	while (m_frontPage) {
		RemoveFrontPage(a_freeMemory);
	}

	m_backPage = 0;
	m_back = 0;
	m_front = 0;
	m_tailLink = &m_frontPage;

	if (a_freeMemory) {
		while (m_freePages) {
			PointerQueuePage_140304320* next = m_freePages->m_next;
			BSTObjectArenaScrapAlloc_Deallocate(m_freePages);
			m_freePages = next;
		}
	}
}
}   // namespace f4m_140304320

// @f4 0x140304470
// BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140304480 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 32 pointers, then the link to the next page.
struct PointerQueuePage_140304480
{
	NiPointer<NiRefObject>      m_items[32];  // 000
	PointerQueuePage_140304480* m_next;       // 100
};

// A queue of reference-counted pointers kept in a chain of pages, with a list of spare pages for reuse.
struct PointerQueue_140304480
{
	void*                        unk00;       // 00
	PointerQueuePage_140304480*  m_frontPage; // 08
	PointerQueuePage_140304480** m_tailLink;  // 10
	PointerQueuePage_140304480*  m_backPage;  // 18
	PointerQueuePage_140304480*  m_freePages; // 20
	NiPointer<NiRefObject>*      m_back;      // 28
	NiPointer<NiRefObject>*      m_front;     // 30
	unsigned int                 m_count;     // 38

	void BSTObjectArenaScrapAlloc_Deallocate(PointerQueuePage_140304480* a_page);

	void RemoveFrontPage(bool a_freeMemory)
	{
		PointerQueuePage_140304480* next = m_frontPage->m_next;
		if (m_frontPage == m_backPage) { m_back = 0; m_front = 0; m_tailLink = &m_frontPage; m_backPage = 0; }
		else { m_front = next->m_items; }
		if (a_freeMemory) { BSTObjectArenaScrapAlloc_Deallocate(m_frontPage); }
		else { m_frontPage->m_next = m_freePages; m_freePages = m_frontPage; }
		m_frontPage = next;
	}

	void BSTObjectArena_Clear_2(bool a_freeMemory);
};

// Empties the queue: releases every pointer front to back, returns each emptied page to the spare list (or frees it
// when a_freeMemory is set), then resets the queue and, when a_freeMemory is set, frees the spare pages too.
void PointerQueue_140304480::BSTObjectArena_Clear_2(bool a_freeMemory)
{
	while (m_count) {
		m_front->Release();
		++m_front;
		if (m_front >= m_frontPage->m_items + 32) {
			RemoveFrontPage(a_freeMemory);
		}
		--m_count;
	}

	while (m_frontPage) {
		RemoveFrontPage(a_freeMemory);
	}

	m_backPage = 0;
	m_back = 0;
	m_front = 0;
	m_tailLink = &m_frontPage;

	if (a_freeMemory) {
		while (m_freePages) {
			PointerQueuePage_140304480* next = m_freePages->m_next;
			BSTObjectArenaScrapAlloc_Deallocate(m_freePages);
			m_freePages = next;
		}
	}
}
}   // namespace f4m_140304480

// @f4 0x1403045d0
// BSTObjectArena<enum COL_LAYER,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1403045e0 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_3(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1403045e0

// @f4 0x140304720
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140304730 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue_140304730;
void BSTObjectArena_RemoveHeadPage(SmartPointerQueue_140304730* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue_140304730
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_ClearFront(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue_140304730::BSTObjectArena_ClearFront(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage(this, a_flag);
	--m_count;
}
}   // namespace f4m_140304730

// @f4 0x140304780
// BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140304790 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue_140304790;
void BSTObjectArena_RemoveHeadPage_2(SmartPointerQueue_140304790* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue_140304790
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_ClearFront_2(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue_140304790::BSTObjectArena_ClearFront_2(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage_2(this, a_flag);
	--m_count;
}
}   // namespace f4m_140304790

// @f4 0x1403047e0
// BSTObjectArena<enum COL_LAYER,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1403047f0 {
struct Page_1403047f0 {
    uint32_t items[32];
    Page_1403047f0* next;
};

struct ChunkQueue_1403047f0 {
    uint64_t unk00;
    Page_1403047f0* head;
    Page_1403047f0** tailNext;
    Page_1403047f0* tail;
    Page_1403047f0* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem_1403047f0(ChunkQueue_1403047f0* q, bool freePages)
{
    q->curItem += 1;
    Page_1403047f0* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(cur) + 0x80)) {
        Page_1403047f0* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace f4m_1403047f0

// @f4 0x140304890
// BGSStaticCollection::RootFacade::CopyMembers   bgsstaticcollection.cpp:122
namespace f4m_1403048a0 {
// Stand-in pointee with an atomic refcount at +0x00 (lock-inc'd here).  src: reasoned
class RefCountedThing {
public:
    volatile long refCount;
};

// Stand-in owner of BGSStaticCollection_RootFacade_CopyMembers.  src: reasoned (staging file, no RTTI for it yet)
class Holder {
public:
    uint8_t          unknown_00[0x1C0];
    RefCountedThing* field1C0;   // +0x1C0, refcounted pointer
    uint64_t         field1C8;   // +0x1C8, copied by the tail call

    void BGSStaticCollection_RootFacade_CopyMembers(Holder* other);
};

// Placeholder callees (Q9 debt): bound by address, signatures inferred from this call site.
extern void BSFadeNode_CopyMembers(Holder* holder);
extern void BSTSmartPointerIntrusiveRefCount_Release(RefCountedThing* thing);
extern void BSResource_RHandleType_op_assign(void* destField, void* srcField);

void Holder::BGSStaticCollection_RootFacade_CopyMembers(Holder* other)
{
    BSFadeNode_CopyMembers(this);
    RefCountedThing* src = field1C0;
    RefCountedThing* old = other->field1C0;
    if (src != old) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        other->field1C0 = src;
        BSTSmartPointerIntrusiveRefCount_Release(old);
    }
    return BSResource_RHandleType_op_assign(&other->field1C8, &field1C8);
}
}   // namespace f4m_1403048a0

// @f4 0x1403048f0
// ConcreteFormFactory<BGSStaticCollection,37>::Create   tesform.h:210
namespace f4m_140304900 {
extern uint8_t DAT_142c72df8[];
extern uint8_t DAT_142c73138[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void TESBoundObject_ctor(uint64_t);
void BGSModelMaterialSwap_ctor(uint64_t);

uint64_t * ConcreteFormFactory_Create(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0xb0),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    TESBoundObject_ctor((uint64_t)(destination1));
    BGSModelMaterialSwap_ctor((uint64_t)(destination1 + 0xd));
    *destination1 = (uint64_t)DAT_142c72df8;
    *(uint8_t *)((int64_t)destination1 + 0x1a) = 0x25;
    destination1[0xd] = (uint64_t)DAT_142c73138;
    destination1[0x15] = 0;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_140304900

// @f4 0x140304980
// BGSStaticCollection::RootFacade::CreateClone   bgsstaticcollection.cpp:113
namespace f4m_140304990 {
// The derived vtable of the created facade.  src: RTTI
extern "C" char DAT_142c732b8[];

// The memory manager's one-time construction flag.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;

// The engine memory manager singleton.  src: reasoned name
extern "C" char DAT_1438cc980[];

// Builds the memory manager on first use.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* manager, void* once);

// Allocates a block through the memory manager.  src: traced callee
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t align, bool flag);

// Initialises the new facade and copies the base from the source.
// src: traced callee
extern "C" void BSFadeNode_ctor(void* facade);
extern "C" void BSFadeNode_CopyMembers(void* self, void* facade, void* arg);

// Releases the replaced reference.  src: traced callee
extern "C" void BSTSmartPointerIntrusiveRefCount_Release(void* object);

// Copies the second reference member.  src: traced callee
extern "C" void BSResource_RHandleType_op_assign(void* dest, void* source);

// A reference-counted object: the count leads the object.
// src: reasoned name
struct RefCounted {
    volatile long count;  // 0x00
};

// A facade owning two reference members at 0x1c0 and 0x1c8.  src: reasoned name
struct RootFacade {
    void* vtable;            // 0x000
    uint8_t pad08[0x1b8];    // 0x008
    void* field1c0;          // 0x1c0
    void* field1c8;          // 0x1c8
};

// Creates a copy of the facade and fills it from the source.
// src: reasoned name
RootFacade* RootFacade_Clone(RootFacade* self, void* arg)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    RootFacade* facade = (RootFacade*)MemoryManager_Allocate(DAT_1438cc980, 0x1d0, 0x10, true);
    if (facade != NULL) {
        BSFadeNode_ctor(facade);
        void*& vtable = facade->vtable;
        vtable = DAT_142c732b8;
        facade->field1c0 = NULL;
        facade->field1c8 = NULL;
    } else {
        facade = NULL;
    }

    BSFadeNode_CopyMembers(self, facade, arg);

    void* source = self->field1c0;
    void* old = facade->field1c0;
    if (source != old) {
        if (source != NULL)
            _InterlockedIncrement(&((RefCounted*)source)->count);
        facade->field1c0 = source;
        BSTSmartPointerIntrusiveRefCount_Release(old);
    }

    BSResource_RHandleType_op_assign(&facade->field1c8, &self->field1c8);
    return facade;
}
}   // namespace f4m_140304990

// @f4 0x140304a60
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140304a70 {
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
}   // namespace f4m_140304a70

// @f4 0x140304ab0
// BSTArray<BSMeshCombiner::DescEntry,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140304ac0 {
struct Element96_140304ac0 { char bytes[0x60]; };
void BSMeshCombiner_DescEntry_dtor(Element96_140304ac0* e);
struct Element96Array_140304ac0 { Element96_140304ac0* data; void DestroyRange(uint32_t index, uint32_t count); };
void Element96Array_140304ac0::DestroyRange(uint32_t index, uint32_t count) { Element96_140304ac0* p = data + index; for (uint32_t i = 0; i < count; i++) BSMeshCombiner_DescEntry_dtor(&p[i]); }
}   // namespace f4m_140304ac0

// @f4 0x140304af0
// BSTArray<BSMeshCombiner::ShapeEntry,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140304b00 {
// BSTArray_DestructItems: destroys a run of entries of an array (from the given position, the given count): each entry's object
// pointer lets go of its reference. NiRefObject and NiPointer are private stand-ins with CommonLibF4's names
// (NiRefObject.h, NiSmartPointer.h); the array and its entries are in own words.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    T* _ptr;
};

struct ObjectEntry
{
    NiPointer<NiRefObject> object;
    uint8_t unknown008[0x8];
};

struct ObjectEntryArray
{
    void BSTArray_DestructItems(uint32_t index, uint32_t count);

    ObjectEntry* data;
};

void ObjectEntryArray::BSTArray_DestructItems(uint32_t index, uint32_t count)
{
    ObjectEntry* first = data + index;
    for (uint32_t i = 0; i < count; ++i)
        first[i].~ObjectEntry();
}
}   // namespace f4m_140304b00

// @f4 0x140304b40
// BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140304b50 {
struct RefCounted  // src: reasoned
{
	virtual ~RefCounted() {}
	virtual void DeleteThis() {}
	long refCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &refCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

template <typename T>
struct RefPtr  // src: reasoned
{
	T* ptr;

	~RefPtr()
	{
		if ( ptr )
		{
			ptr->DecRef();
		}
	}
};

template <typename T>
struct ArrayView  // src: reasoned
{
	T* data;

	void BSTArray_DestructItems_2( uint32_t startIndex, uint32_t count );  // src: reasoned
};

template <typename T>
void ArrayView<T>::BSTArray_DestructItems_2( uint32_t startIndex, uint32_t count )
{
	T* item = &data[startIndex];
	for ( uint32_t i = 0; i < count; ++i )
	{
		item->~T();
		++item;
	}
}

template void ArrayView< RefPtr<RefCounted> >::BSTArray_DestructItems_2( uint32_t startIndex, uint32_t count );
}   // namespace f4m_140304b50

// @f4 0x140304b90
// BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBT   bstarray.inl:1452
namespace f4m_140304ba0 {
class NiNode;
template<class T> class NiPointer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource {
template<class Value, class Args> class Entry;
template<class Traits> class EntryDB;
template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
typedef EntryDB<BSModelDB::DBTraits> ModelDB;
typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;
template<class T> class EntryQueue {
    unsigned lock;
    T* head;
    T** tail;
public:
    void BSResource_EntryQueue_Push(T*) throw();
};
template<class T, unsigned Count> struct EntryBucketQueue {
    EntryQueue<T> Buckets[Count];
    volatile unsigned uiStep;
    void PushAbsolute(T* apEntry, unsigned step) {
        Buckets[step % Count].BSResource_EntryQueue_Push(apEntry);
    }
    void Push(T* apEntry, unsigned auiStepDelay) {
        PushAbsolute(apEntry, uiStep + auiStepDelay);
    }
};
template<> class EntryDB<BSModelDB::DBTraits> {
    unsigned char databaseInterface[0x100];
    unsigned char baseState[0x80];
    unsigned char ECache[0x80];
    unsigned char EStreamer[0x88500];
public:
    EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
};
}
extern BSResource::ModelDB* DAT_1458cd0a0;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::ModelEntry*) throw();

namespace BSResource {
template<class T, class DB> class RHandleType {
    T* pEntry;
public:
    ~RHandleType() {
        T* entry = pEntry;
        if (entry) {
            DB* db = DAT_1458cd0a0;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
                db->ReleaseQueue.Push(entry, 511);
            }
        }
    }
};
}
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::ModelDB> ModelHandle;
template<>
// src: PC_PDB_2019 0x140304ba0
void BSTArray<ModelHandle, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    ModelHandle* next = static_cast<ModelHandle*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ModelHandle();
}
}   // namespace f4m_140304ba0

// @f4 0x140304cb0
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTSca   bstscattertable.h:301
namespace f4m_140304cc0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_140304cc0

// @f4 0x140304d10
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatt   bstscattertable.h:1133
namespace f4m_140304d20 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140304d20

// @f4 0x140304db0
// ConcreteFormFactory<BGSStaticCollection,37>::GetFormID   tesform.h:219
namespace f4m_140304dc0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSStaticCollection factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSStaticCollectionFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x25);
}
}   // namespace f4m_140304dc0

// @f4 0x140304dc0
// ConcreteFormFactory<BGSStaticCollection,37>::GetFormName   tesform.h:215
namespace f4m_140304dd0 {
struct Object_140304dd0
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteFormFactory_GetFormName(const Object_140304dd0* object)
{
    return object->value;
}
}   // namespace f4m_140304dd0

// @f4 0x140304dd0
// BSSimpleList<BGSStaticCollection::REF_COL_DATA>::GetItem   bssimplelist.inl:80
namespace f4m_140304de0 {
// Returns the object itself.
void* BSSimpleList_GetItem(void* self) { return self; }
}   // namespace f4m_140304de0

// @f4 0x140304de0
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTSca   bstscattertable.h:236
namespace f4m_140304df0 {
// BSTScatterTableEntry<TESBoundObject*, BSSimpleList<BGSStaticCollection::REF_COL_DATA>*>: one slot of the hash table.
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry {
    void* key;
    void* value;
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* next;
};

// BSTScatterTableKernel for keys TESBoundObject* and values BSSimpleList<BGSStaticCollection::REF_COL_DATA>*: the counts of a hash table.
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* BSTScatterTableKernel_GetNewEntry(TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryKernel::BSTScatterTableKernel_GetNewEntry(TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* entries)
{
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* entry = nullptr;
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
}   // namespace f4m_140304df0

// @f4 0x140304e50
// ConcreteObjectFormFactory<BGSStaticCollection,37,69,9>::GetObjectCategory   tesform.h:235
namespace f4m_140304e60 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSStaticCollection factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSStaticCollectionFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace f4m_140304e60

// @f4 0x140304e60
// ConcreteObjectFormFactory<BGSStaticCollection,37,69,9>::GetObjectName   tesform.h:233
namespace f4m_140304e70 {
struct Object_140304e70
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteObjectFormFactory_GetObjectName(const Object_140304e70* object)
{
    return object->value;
}
}   // namespace f4m_140304e70

// @f4 0x140304e70
// ConcreteObjectFormFactory<BGSStaticCollection,37,69,9>::GetObjectType   tesform.h:234
namespace f4m_140304e80 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSStaticCollection factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSStaticCollectionFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x45);
}
}   // namespace f4m_140304e80

// @f4 0x140304e80
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTSca   bstscattertable.h:171
namespace f4m_140304e90 {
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
}   // namespace f4m_140304e90

// @f4 0x140304ea0
// BGSStaticCollection::RootFacade::GetRTTI   bgsstaticcollection.cpp:68
namespace f4m_140304eb0 {
// src: reasoned name

extern unsigned char BGSStaticCollection_RootFacade_ms_RTTI[];

void* BGSStaticCollection_RootFacade_GetRTTI()
{
    return BGSStaticCollection_RootFacade_ms_RTTI;
}
}   // namespace f4m_140304eb0

// @f4 0x140304eb0
// NiAVObject::GetWorldScale   niavobject.inl:334
namespace f4m_140304ec0 {
struct Obj {
    char m_pad_0x0[0xac];
    float m_value;
};

float NiAVObject_GetWorldScale(Obj* self) { return self->m_value; }
}   // namespace f4m_140304ec0

// @f4 0x140304ec0
// BSTScatterTableDefaultHashPolicy<TESBoundObject *>::Hash   bstscattertable.h:1634
namespace f4m_140304ed0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140304ed0

// @f4 0x140304f30
// BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBT   bstarray.inl:1486
namespace f4m_140304f40 {
struct DispatchView140304f40 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView140304f40* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView140304f40 view = { DAT_142c4a948, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_140304f40

// @f4 0x140304f90
// BSFadeNode::IsFadeNode   bsfadenode.h:85
namespace f4m_140304fa0 {
class BGSStaticCollection
{
public:
    class RootFacade;
};

BGSStaticCollection::RootFacade* BSFadeNode_IsFadeNode(BGSStaticCollection::RootFacade* self)
{
    return self;
}
}   // namespace f4m_140304fa0

// @f4 0x140304fa0
// BSFadeNode::IsLeafAnimNode   bsfadenode.h:88
namespace f4m_140304fb0 {
// Virtual slot 68 of BGSStaticCollection::RootFacade: always reports zero.
int BSFadeNode_IsLeafAnimNode()
{
    return 0;
}
}   // namespace f4m_140304fb0

// @f4 0x140304fb0
// BSFadeNode::IsLeafAnimNode   bsfadenode.h:87
namespace f4m_140304fc0 {
// Virtual slot 69 of BGSStaticCollection::RootFacade: a no-op that returns 0.
int BSFadeNode_IsLeafAnimNode_2() { return 0; }
}   // namespace f4m_140304fc0

// @f4 0x140304fc0
// BSFadeNode::IsTreeNode   bsfadenode.h:86
namespace f4m_140304fd0 {
class BGSStaticCollection
{
public:
    class RootFacade;
};

int BSFadeNode_IsTreeNode(const BGSStaticCollection::RootFacade*)
{
    return 0;
}
}   // namespace f4m_140304fd0

// @f4 0x140304fd0
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTSca   bstscattertable.h:148
namespace f4m_140304fe0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140304fe0

// @f4 0x140304fe0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_140304ff0 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_140304ff0

// @f4 0x140304ff0
// BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_140305000 {
void* BSTObjectArena_PageEnd_2(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_140305000

// @f4 0x140305000
// BSTObjectArena<enum COL_LAYER,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_140305010 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_3(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_140305010

// @f4 0x140305010
// BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_140305020 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_140305020

// @f4 0x140305020
// BSTObjectArena<enum COL_LAYER,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_140305030 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_2(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_140305030

// @f4 0x140305030
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_140305040 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty()
{
    return flags == 0;
}
}   // namespace f4m_140305040

// @f4 0x140305040
// BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_140305050 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_2();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_2()
{
    return flags == 0;
}
}   // namespace f4m_140305050

// @f4 0x140305050
// BSTObjectArena<enum COL_LAYER,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_140305060 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_3();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_3()
{
    return flags == 0;
}
}   // namespace f4m_140305060

// @f4 0x140305060
// NiAVObject::QIsMeshLOD   niavobject.h:161
namespace f4m_140305070 {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t NiAVObject_QIsMeshLOD() const;
};

// The 1-bit field at bit 12.
uint32_t Flags::NiAVObject_QIsMeshLOD() const
{
    return (bits >> 12) & 1;
}
}   // namespace f4m_140305070

// @f4 0x140305070
// BSTScatterTableDefaultKVStorage<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>::QKey   bstscattertable.h:1615
namespace f4m_140305080 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_140305080

// @f4 0x140305080
// BSTScatterTableEntry<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140305090 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_140305090

// @f4 0x140305090
// bhkNPCollisionObject::QPhysicsSystem   bhknpcollisionobject.h:192
namespace f4m_1403050a0 {
struct Object_1403050a0
{
    uint8_t unk00[0x20];
    uint64_t value; // 0x20
};

// Returns the 64-bit field at offset 0x20.
uint64_t bhkNPCollisionObject_QPhysicsSystem(const Object_1403050a0* object)
{
    return object->value;
}
}   // namespace f4m_1403050a0

// @f4 0x1403050a0
// NiCloningProcess::QScaleU   nicloningprocess.h:157
namespace f4m_1403050b0 {
// A record of 32-bit values; only the field at offset 0x68 is read here.
struct ScaledRecord {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    float unk60;
    float unk64;
    float unk68;
};

// Returns the record's field at offset 0x68.
float NiCloningProcess_QScaleU(ScaledRecord* record)
{
    return record->unk68;
}
}   // namespace f4m_1403050b0

// @f4 0x1403050b0
// BSTHashMapBase<BSTHashMapTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTDefaultScatterTable<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *> > >::QSize   bsthashmap.h:309
namespace f4m_1403050c0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1403050c0

// @f4 0x1403050c0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_1403050d0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403050d0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_QSize(Owner_1403050d0* p) { return p->value; }
}   // namespace f4m_1403050d0

// @f4 0x1403050d0
// BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_1403050e0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403050e0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_QSize_2(Owner_1403050e0* p) { return p->value; }
}   // namespace f4m_1403050e0

// @f4 0x1403050e0
// BSTObjectArena<enum COL_LAYER,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_1403050f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403050f0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_QSize_3(Owner_1403050f0* p) { return p->value; }
}   // namespace f4m_1403050f0

// @f4 0x1403050f0
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatt   bstscattertable.h:1243
namespace f4m_140305100 {
struct Record_140305100
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_140305100* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_140305100

// @f4 0x140305100
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTSca   bstscattertable.h:163
namespace f4m_140305110 {
// src: reasoned name

extern unsigned char DAT_1436e25e0[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436e25e0;
}
}   // namespace f4m_140305110

// @f4 0x140305110
// BSTScatterTableDefaultKVStorage<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>::QValue   bstscattertable.h:1616
namespace f4m_140305120 {
struct Object_140305120
{
    uint8_t unk00[0x8];
    uint8_t value; // 0x08
};

// Returns the address of the member at offset 0x8.
uint8_t* BSTScatterTableDefaultKVStorage_QValue(Object_140305120* object)
{
    return &object->value;
}
}   // namespace f4m_140305120

// @f4 0x140305120
// BSTScatterTableEntry<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140305130 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140305130

// @f4 0x140305130
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatt   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140305140 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140305140
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140305260
// BSTSmartPointerIntrusiveRefCount<BGSStaticCollection::RootFacade::HandleArray>::Release   bstsmartpointer.h:428
namespace f4m_140305270 {
// BSTSmartPointerIntrusiveRefCount_Release: drops one reference to a shared array block. The last reference clears the
// array, tears down its count and allocator, and returns the block to the pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct ArrayAllocator
{
    void* data;
    unsigned int capacity;
};

struct ArrayCount
{
    unsigned int size;
};

void BSTArrayHeapAllocator_dtor(ArrayAllocator* a_alloc);
void BSTArrayBase_dtor(ArrayCount* a_count);

struct SharedArray
{
    ArrayAllocator alloc;
    ArrayCount count;
};

void BSTArray_Clear(SharedArray* a_array, bool a_freeMemory);

struct SharedArrayBlock
{
    volatile long refCount;
    SharedArray array;
};

void BSTSmartPointerIntrusiveRefCount_Release(SharedArrayBlock* a_block)
{
    if (a_block && _InterlockedDecrement(&a_block->refCount) == 0) {
        BSTArray_Clear(&a_block->array, true);
        BSTArrayBase_dtor(&a_block->array.count);
        BSTArrayHeapAllocator_dtor(&a_block->array.alloc);
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, a_block, 0);
    }
}
}   // namespace f4m_140305270

// @f4 0x1403052d0
// BSTHashMapBase<BSTHashMapTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTDefaultScatterTable<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *> > >::Remov   bsthashmap.h:238
namespace f4m_1403052e0 {
struct UnkTable_1403052e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1403052e0
{
    uint64_t unk00;
    UnkTable_1403052e0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1403052e0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_1403052e0* owner, uint64_t* key)
{
    UnkTable_1403052e0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1403052e0

// @f4 0x140305320
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTSca   bstscattertable.h:691
namespace f4m_140305330 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_140305330

// @f4 0x140305340
// BSSimpleList<BGSStaticCollection::REF_COL_DATA>::RemoveAll   bssimplelist.inl:19
namespace f4m_140305350 {
// src: PC_PDB_2019 0x140305350

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }

    float x;
    float y;
    float z;

};

// NiPoint3::ZERO (built at startup)
extern const NiPoint3 NiPoint3_ZERO;

class BGSStaticCollection
{
public:
    struct REF_COL_DATA
    {
        REF_COL_DATA() : kLocation(NiPoint3_ZERO), kAngle(NiPoint3_ZERO), fScale(-1.0f) {}

        NiPoint3 kLocation;
        NiPoint3 kAngle;
        float    fScale;
    };
};

void BSSimpleList_scalar_deleting_destructor(BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apNode, unsigned int auiFlags);

// BSSimpleList<BGSStaticCollection::REF_COL_DATA>::RemoveAll (member of the shared template, written free)
void BSSimpleList_RemoveAll(BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList, void (*apDeallocateFn)(BSSimpleList<BGSStaticCollection::REF_COL_DATA>*, void*), void* apArg)
{
    while (apList->m_pkNext)
    {
        BSSimpleList<BGSStaticCollection::REF_COL_DATA>* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = 0;
        if (apDeallocateFn)
            apDeallocateFn(apList->m_pkNext, apArg);
        else if (apList->m_pkNext)
            BSSimpleList_scalar_deleting_destructor(apList->m_pkNext, 1);
        apList->m_pkNext = pNext;
    }
    apList->m_item = BGSStaticCollection::REF_COL_DATA();
}
}   // namespace f4m_140305350

// @f4 0x140305400
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140305410 {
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
}   // namespace f4m_140305410

// @f4 0x140305480
// BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140305490 {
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
void BSTObjectArena_RemoveHeadPage_2(NodeQueue* queue, bool release)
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
}   // namespace f4m_140305490

// @f4 0x140305500
// BSTObjectArena<enum COL_LAYER,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140305510 {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_3(Object* object, bool removeNow)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_140305510

// @f4 0x140305580
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatt   bstscattertable.h:1159
namespace f4m_140305590 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_140305590(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_140305590

// @f4 0x1403055d0
// BSResource::EntryDB<BSModelDB::DBTraits>::RequestUserCreate   bsresourceentrydb.h:1483
namespace f4m_1403055e0 {
struct Resource;
struct ResourceKey;
struct ResourceCache;
struct ResourcePtr
{
    Resource* resource;
};

typedef void (*ResourceInitializer)(Resource* resource);

Resource* BSResource_REntryCache_Acquire(ResourceCache* cache, const ResourceKey& key, ResourceInitializer initialize);
void BSResource_REntryCache_NoOpFunctor(Resource* resource);
ResourcePtr* BSResource_RHandleType_op_assign_2(ResourcePtr* pointer, Resource* replacement);
uint32_t BSResource_EntryDBBaseUtil_RequestUserCreateAction(Resource* resource);

struct ResourceManager
{
    ResourceCache* Cache()
    {
        const size_t cacheOffset = 0x180;
        return reinterpret_cast<ResourceCache*>(reinterpret_cast<char*>(this) + cacheOffset);
    }

    uint32_t BSResource_EntryDB_RequestUserCreate(const ResourceKey& key, ResourcePtr& output);
};

uint32_t ResourceManager::BSResource_EntryDB_RequestUserCreate(const ResourceKey& key, ResourcePtr& output)
{
    const uint32_t missingResource = 8;
    uint32_t status = missingResource;
    Resource* resource = BSResource_REntryCache_Acquire(Cache(), key, BSResource_REntryCache_NoOpFunctor);
    if (resource)
    {
        if (output.resource == resource)
            BSResource_RHandleType_op_assign_2(&output, 0);
        status = BSResource_EntryDBBaseUtil_RequestUserCreateAction(resource);
    }
    BSResource_RHandleType_op_assign_2(&output, resource);
    return status;
}
}   // namespace f4m_1403055e0

// @f4 0x140305640
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140305650 {
struct PoolBlock_140305650
{
    void* items[32];
    PoolBlock_140305650* next;
};

struct BlockPool_140305650
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140305650** tailLink;
    PoolBlock_140305650* current;
    PoolBlock_140305650* freeList;
    void** cursor;
    PoolBlock_140305650* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_140305650* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_140305650* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140305650* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140305650*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_140305650));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140305650

// @f4 0x1403056d0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1403056e0 {
struct PoolBlock_1403056e0
{
    void* items[32];
    PoolBlock_1403056e0* next;
};

struct BlockPool_1403056e0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1403056e0** tailLink;
    PoolBlock_1403056e0* current;
    PoolBlock_1403056e0* freeList;
    void** cursor;
    PoolBlock_1403056e0* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_1403056e0* pool, size_t size);

void** BSTObjectArena_Reserve_2(BlockPool_1403056e0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1403056e0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1403056e0*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_1403056e0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1403056e0

// @f4 0x140305760
// BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140305770 {
struct PoolBlock_140305770
{
    void* items[32];
    PoolBlock_140305770* next;
};

struct BlockPool_140305770
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140305770** tailLink;
    PoolBlock_140305770* current;
    PoolBlock_140305770* freeList;
    void** cursor;
    PoolBlock_140305770* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_140305770* pool, size_t size);

void** BSTObjectArena_Reserve_3(BlockPool_140305770* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140305770* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140305770*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_140305770));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140305770

// @f4 0x1403057f0
// BSTObjectArena<enum COL_LAYER,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140305800 {
// One 32-entry block of a ChunkedQueue140305800.
struct ChunkedQueueBlock140305800 {
    uint32_t items[32];
    ChunkedQueueBlock140305800* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator140305800 {
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue140305800 {
    ChunkedQueueAllocator140305800 allocator;
    ChunkedQueueBlock140305800** tailLink;
    ChunkedQueueBlock140305800* writeBlock;
    ChunkedQueueBlock140305800* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock140305800* headBlock;
    uint32_t count;

    uint32_t* AddEntry_140305800();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue140305800::AddEntry_140305800()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock140305800* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock140305800*>(allocator.BSTObjectArenaScrapAlloc_Allocate(sizeof(ChunkedQueueBlock140305800)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}
}   // namespace f4m_140305800

// @f4 0x140305890
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTSca   bstscattertable.h:370
namespace f4m_1403058a0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1403058a0

// @f4 0x1403059e0
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,BSSimpleList<BGSStaticCollection::REF_COL_DATA> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatt   bstscattertable.h:1077
namespace f4m_1403059f0 {
struct HashMap_1403059f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1403059f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1403059f0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1403059f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1403059f0

// @f4 0x140305b90
// std::_Func_class<void,TESBoundObject *,BGSStaticCollection::REF_COL_DATA const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140305ba0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140305ba0

// @f4 0x140305bc0
// BSTObjectArena<NiPointer<NiNode>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140305bd0 {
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
}   // namespace f4m_140305bd0

// @f4 0x1429c26a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429c26b0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c26b0

// @f4 0x1429c26b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429c26c0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429c26c0

// @f4 0x1429c26c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c26d0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429c26d0

// @f4 0x1429c26d0
// `dynamic initializer for 'BGSStaticCollection::RootFacade::ms_RTTI''   bgsstaticcollection.cpp:143
namespace f4m_1429c26e0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void NiRTTI_ctor(void* object, const char* name, void* data);

extern unsigned char BGSStaticCollection_RootFacade_ms_RTTI[];
extern unsigned char BSFadeNode_ms_RTTI[];

void init_ms_RTTI()
{
    NiRTTI_ctor(BGSStaticCollection_RootFacade_ms_RTTI, "BSFadeNode", BSFadeNode_ms_RTTI);
}
}   // namespace f4m_1429c26e0

// @f4 0x1429c26f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c2700 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c2700

// @f4 0x1429c2700
// `dynamic initializer for 'bCombineStaticCollectionArtOnClone''   bgsstaticcollection.cpp:58
namespace f4m_1429c2710 {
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
extern Setting bCombineStaticCollectionArtOnClone_f;   // INISetting "bCombineStaticCollectionArtOnClone:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bCombineStaticCollectionArtOnClone();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCombineStaticCollectionArtOnClone:General": registers it with the INISettingCollection.
// src: STRING "bCombineStaticCollectionArtOnClone:General" (the key of the setting at bCombineStaticCollectionArtOnClone_f)
void InitINISetting_bCombineStaticCollectionArtOnClone_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bCombineStaticCollectionArtOnClone_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bCombineStaticCollectionArtOnClone);
}
}   // namespace f4m_1429c2710

// @f4 0x1429c2760
// `anonymous namespace'::`dynamic initializer for 'bMergeSCOLHavokShapes''   bgsstaticcollection.cpp:56
namespace f4m_1429c2770 {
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
extern Setting DAT_1436e25b0;   // INISetting "bMergeHavokShape:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bMergeSCOLHavokShapes();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bMergeHavokShape:General": registers it with the INISettingCollection.
// src: STRING "bMergeHavokShape:General" (the key of the setting at DAT_1436e25b0)
void InitINISetting_bMergeHavokShape_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1436e25b0);
    etMemContextS = uiSaved;
    atexit_f(destroy_bMergeSCOLHavokShapes);
}
}   // namespace f4m_1429c2770

// @f4 0x1429c27c0
// `anonymous namespace'::`dynamic initializer for 'bUsePreCreatedSCOL''   bgsstaticcollection.cpp:53
namespace f4m_1429c27d0 {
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
extern Setting DAT_1436e2598;   // INISetting "bUsePreCreatedSCOL:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUsePreCreatedSCOL();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUsePreCreatedSCOL:General": registers it with the INISettingCollection.
// src: STRING "bUsePreCreatedSCOL:General" (the key of the setting at DAT_1436e2598)
void InitINISetting_bUsePreCreatedSCOL_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1436e2598);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUsePreCreatedSCOL);
}
}   // namespace f4m_1429c27d0

// @f4 0x1429c2820
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c2830 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c2830

// @f4 0x1429c2840
// `anonymous namespace'::`dynamic initializer for 'sStaticCollFactory''   bgsstaticcollection.cpp:51
namespace f4m_1429c2850 {
extern void* sStaticCollFactory_f;
extern void* DAT_142c731e8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sStaticCollFactory();
int atexit_f(void (*apFunc)());

void init_sStaticCollFactory()
{
	IFormFactory_RegisterFormFactory(0x25, &sStaticCollFactory_f);
	sStaticCollFactory_f = DAT_142c731e8;
	atexit_f(destroy_sStaticCollFactory);
}
}   // namespace f4m_1429c2850

// @f4 0x1429c2870
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c2880 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e3144;
extern "C" float DAT_1458e3148;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e3144 = v;
    DAT_1458e3148 = v;
}
}   // namespace f4m_1429c2880

// @f4 0x1429c28a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c28b0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e3134;
extern "C" float DAT_1458e3138;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e3134 = v;
    DAT_1458e3138 = v;
}
}   // namespace f4m_1429c28b0

// @f4 0x142b63600
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b63610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b63610

// @f4 0x142b63610
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b63620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b63620

// @f4 0x142b63620
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b63630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b63630

// @f4 0x142b63630
// `dynamic atexit destructor for 'bCombineStaticCollectionArtOnClone''
namespace f4m_142b63640 {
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

// The INI setting "bCombineStaticCollectionArtOnClone:General".
extern SettingT<INISettingCollection> bCombineStaticCollectionArtOnClone_f;

// Exit-time destructor of the INI setting "bCombineStaticCollectionArtOnClone:General".  src: STRING "bCombineStaticCollectionArtOnClone:General" (the setting's key)
void DestroyINISetting_bCombineStaticCollectionArtOnClone_General()
{
    bCombineStaticCollectionArtOnClone_f.~SettingT();
}
}   // namespace f4m_142b63640

// @f4 0x142b63670
// `anonymous namespace'::`dynamic atexit destructor for 'bMergeSCOLHavokShapes''
namespace f4m_142b63680 {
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

// The INI setting "bMergeHavokShape:General".
extern SettingT<INISettingCollection> DAT_1436e25b0;

// Exit-time destructor of the INI setting "bMergeHavokShape:General".  src: STRING "bMergeHavokShape:General" (the setting's key)
void DestroyINISetting_bMergeHavokShape_General()
{
    DAT_1436e25b0.~SettingT();
}
}   // namespace f4m_142b63680

// @f4 0x142b636b0
// `anonymous namespace'::`dynamic atexit destructor for 'bUsePreCreatedSCOL''
namespace f4m_142b636c0 {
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

// The INI setting "bUsePreCreatedSCOL:General".
extern SettingT<INISettingCollection> DAT_1436e2598;

// Exit-time destructor of the INI setting "bUsePreCreatedSCOL:General".  src: STRING "bUsePreCreatedSCOL:General" (the setting's key)
void DestroyINISetting_bUsePreCreatedSCOL_General()
{
    DAT_1436e2598.~SettingT();
}
}   // namespace f4m_142b636c0
