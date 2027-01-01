#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSTEventSink.h"
#include <float.h>
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140f4d2d0
// StaticAvoidNodeManager::StaticAvoidNodeManager   staticavoidnodemanager.cpp:43
namespace f4m_140f4d2e0 {
struct AvoidMapTraits {};
struct AvoidHashPolicy {};
class AvoidMapKernel : public AvoidMapTraits, public AvoidHashPolicy {
public:
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    AvoidMapKernel(void* terminator) : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(terminator) {}
};
struct AvoidMapAllocator {};
class AvoidScatterTable : public AvoidMapKernel, public AvoidMapAllocator {
public:
    void* pTable;
    AvoidScatterTable(void* terminator) : AvoidMapKernel(terminator), pTable(0) {}
};
struct AvoidHashMapTraits {};
class AvoidIdSet : public AvoidHashMapTraits, public AvoidScatterTable {
public:
    AvoidIdSet(void* terminator) : AvoidScatterTable(terminator) {}
};
class IStaticAvoidNodeManager;
class StaticAvoidNodeManager;
extern IStaticAvoidNodeManager* DAT_1459d75b8;
extern StaticAvoidNodeManager* DAT_145a5cd60;
template<class T> class BSTSingletonExplicit {
public:
    BSTSingletonExplicit() { DAT_1459d75b8 = static_cast<T*>(this); }
};
class IStaticAvoidNodeManager : public BSTSingletonExplicit<IStaticAvoidNodeManager> {
public:
    virtual ~IStaticAvoidNodeManager();
};
struct CellAttachDetachEvent;
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AvoidSingletonTraits {};
struct AvoidSingletonStaticBuffer {};
template<class T> class AvoidSingleton : public AvoidSingletonTraits, public AvoidSingletonStaticBuffer {
public:
    AvoidSingleton() { DAT_145a5cd60 = static_cast<T*>(this); }
};
extern unsigned int DAT_14379ae80;
class StaticAvoidNodeManager : public IStaticAvoidNodeManager, public BSTEventSink<CellAttachDetachEvent>, public AvoidSingleton<StaticAvoidNodeManager> {
public:
    AvoidIdSet AvoidNodeMap;
    BSSpinLock Lock;
    StaticAvoidNodeManager();
    virtual ~StaticAvoidNodeManager();
};
// src: PC_PDB_2019 0x140f4d2e0
StaticAvoidNodeManager::StaticAvoidNodeManager() : AvoidNodeMap(&DAT_14379ae80)
{
    Lock.owningThread = 0;
    Lock.lockCount = 0;
    Lock;
}
}   // namespace f4m_140f4d2e0

// @f4 0x140f4d370
// StaticAvoidNodeManager::~StaticAvoidNodeManager   staticavoidnodemanager.cpp:49
namespace f4m_140f4d380 {
// src: RTTI - StaticAvoidNodeManager / BSTEventSink<CellAttachDetachEvent>
struct CellAttachDetachEvent {};

template <class T>
struct BSTEventSink {
    virtual void OnEvent(T*) {}
};

struct SubObject {};

struct StaticAvoidNodeManager {
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void vf4() {}
    virtual void vf5() {}

    void* field8;
    char pad[0x10];
    SubObject sub;

    StaticAvoidNodeManager(int) {}
};

extern "C" void BSTScatterTableBase_dtor(SubObject* p);
extern "C" void IStaticAvoidNodeManager_dtor(void* p);
extern void* DAT_142d49fa0;
extern void* DAT_145a5cd60;

void StaticAvoidNodeManager_dtor(StaticAvoidNodeManager* self) {
    StaticAvoidNodeManager tmp(0);
    *(void**)self = *(void**)&tmp;
    self->field8 = &DAT_142d49fa0;
    BSTScatterTableBase_dtor(&self->sub);
    DAT_145a5cd60 = 0;
    BSTEventSink<CellAttachDetachEvent> sink;
    self->field8 = *(void**)&sink;
    IStaticAvoidNodeManager_dtor(self);
}
}   // namespace f4m_140f4d380

// @f4 0x140f4d3d0
// StaticAvoidNodeManager::ProcessEvent   staticavoidnodemanager.cpp:58
namespace f4m_140f4d3e0 {
enum BSEventNotifyControl { kContinue, kStop };
class TESObjectCELL;
class BSNavmeshInfo;
struct StaticAvoidNodeArray;
template<class T> class BSTEventSource;

struct CellAttachDetachEvent {
    enum EVENT_TYPE { kDetach = 2 };
    TESObjectCELL& rCell;
    EVENT_TYPE eType;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const& operator[](uint32_t i) const { return static_cast<T const*>(data)[i]; }
};
class NavMeshInfoMap {
public:
    const BSTArray<BSNavmeshInfo*>* FindNavMeshInfoForCell(TESObjectCELL* cell);
};
class TES {
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};
extern TES* tes_f;
namespace BSCRC32 { void GenerateCRC(uint32_t&, uint64_t, uint32_t); }

struct BSTScatterTableDefaultKVStorage;
template<class E> struct BSTScatterTableHeapAllocator;
template<class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template<class K> struct BSTScatterTableDefaultHashPolicy {
    static uint32_t GetHash(const K& key) {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        return hash;
    }
};
template<class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef H HashPolicy;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};
template<class T> class BSTScatterTableKernel {
    uint32_t unk00, capacity, freeCount, freeOffset;
    typename T::Entry* sentinel;
    void* unk18;
    typename T::Entry* entries;
public:
    struct AlwaysMatchExtractValueFunctor {
        typename T::Value& result;
        bool operator()(typename T::Value& value) const { result = value; return true; }
    };
    template<class F> bool ConditionalRemoveAt(typename T::Entry* table, uint32_t hash, const typename T::Key& key, F& match) {
        typedef typename T::Entry Entry;
        if (!table) return false;
        Entry* entry = &table[hash & (capacity - 1)];
        if (!entry->next) return false;
        Entry* prev = 0;
        while (entry->key != key) {
            prev = entry;
            entry = entry->next;
            if (entry == sentinel) return false;
        }
        if (!match(entry->value)) return false;
        Entry* next = entry->next;
        entry->next = 0;
        entry->~Entry();
        if (next == sentinel) {
            if (prev) prev->next = sentinel;
        } else {
            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
            next->next = 0;
        }
        ++freeCount;
        return true;
    }
    bool Remove(const typename T::Key& key, typename T::Value& result) {
        AlwaysMatchExtractValueFunctor extract = { result };
        return ConditionalRemoveAt(entries, T::HashPolicy::GetHash(key), key, extract);
    }
};

typedef BSTScatterTableEntry<const BSNavmeshInfo*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage> AvoidEntry;
typedef BSTScatterTableTraits<const BSNavmeshInfo*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<const BSNavmeshInfo*>, BSTScatterTableHeapAllocator<AvoidEntry>, 8> AvoidTraits;
class IStaticAvoidNodeManager { public: virtual ~IStaticAvoidNodeManager(); };
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};
class StaticAvoidNodeManager : public IStaticAvoidNodeManager, public BSTEventSink<CellAttachDetachEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const CellAttachDetachEvent&, BSTEventSource<CellAttachDetachEvent>*);
    char pad10[8];
    struct {
        void* unk00;
        BSTScatterTableKernel<AvoidTraits> kernel;
    } AvoidNodeMap;
    BSSpinLock Lock;
};

// src: PC_PDB_2019 0x140f4d3e0
BSEventNotifyControl StaticAvoidNodeManager::ProcessEvent(const CellAttachDetachEvent& arEvent, BSTEventSource<CellAttachDetachEvent>*)
{
    if (arEvent.eType == CellAttachDetachEvent::kDetach) {
        const BSTArray<BSNavmeshInfo*>* infos = tes_f->GetNavMeshInfoMap()->FindNavMeshInfoForCell(&arEvent.rCell);
        if (infos) {
            StaticAvoidNodeArray* pignore;
            for (uint32_t i = 0; i < infos->size; ++i) {
                AvoidNodeMap.kernel.Remove((*infos)[i], pignore);
            }
        }
    }
    return kContinue;
}
}   // namespace f4m_140f4d3e0

// @f4 0x140f4d7f0
// StaticAvoidNodeManager::RemoveAvoidNode   staticavoidnodemanager.cpp:178
namespace f4m_140f4d800 {
// src: PC_PDB_2019 0x140f4d800

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct BSPathingLocation {
    float x;
    float y;
    float z;
};

struct SphereQuery {
    float x;
    float y;
    float z;
    float radius;
    uint32_t id;
};

struct NodeMapEntry {
    void* key;
    void* val;
    NodeMapEntry* next;
};

extern "C" {
    bool BSPathingLocation_ResolveNavMeshInfoOnly(const BSPathingLocation& a_loc);
    void* BSPathingLocation_GetBestNavMeshInfo(const BSPathingLocation& a_loc);
    void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
    extern float DAT_14379ae70;
    int32_t Find_f(void* a_cellNodes, const SphereQuery* a_query, uint32_t a_unk, const float* a_rSq);
    void BSTArray_Remove(void* a_cellNodes, int32_t a_idx, uint32_t a_count);
}

struct NodeMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t unk10;
    NodeMapEntry* sentinel;
    uint64_t unk20;
    NodeMapEntry* entries;

    bool Find(void* a_key, void*& a_out) const {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, a_key, 0);
        NodeMapEntry* entries = this->entries;
        NodeMapEntry* found = nullptr;
        if (entries) {
            NodeMapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == a_key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = (found != nullptr);
        if (ok) {
            a_out = found->val;
        }
        return ok;
    }
};

struct StaticAvoidNodeManager {
    uint64_t unk00[0x10 / 8];
    NodeMap nodeMap;
    BSSpinLock m_lock;

    virtual ~StaticAvoidNodeManager();
    virtual bool RemoveAvoidNode(BSPathingLocation& a_loc, float a_radius, uint32_t a_id);
};

bool StaticAvoidNodeManager::RemoveAvoidNode(BSPathingLocation& a_loc, float a_radius, uint32_t a_id) {
    bool removed = false;
    if (BSPathingLocation_ResolveNavMeshInfoOnly(a_loc)) {
        LockGuard guard(&m_lock);
        void* key = BSPathingLocation_GetBestNavMeshInfo(a_loc);
        void* cellNodes;
        if (key && nodeMap.Find(key, cellNodes)) {
            SphereQuery q;
            q.x = a_loc.x;
            q.y = a_loc.y;
            q.z = a_loc.z;
            q.radius = a_radius;
            q.id = a_id;
            float rSq = DAT_14379ae70 * DAT_14379ae70;
            int32_t idx = Find_f(cellNodes, &q, 0, &rSq);
            if (idx != -1) {
                BSTArray_Remove(cellNodes, idx, 1);
                removed = true;
            }
        }
    }
    return removed;
}
}   // namespace f4m_140f4d800

// @f4 0x140f4d980
// StaticAvoidNodeManager::GetAvoidNodesForNavmesh   staticavoidnodemanager.cpp:221
namespace f4m_140f4d990 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiStart);
}

class BSNavmeshInfo;

// One avoid node: a spot a navmesh's avoidance data keeps its agents away from.
struct StaticAvoidNode {};

// A dynamic array of T; CopyTo hands the elements to an array with another allocator.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDest) const;
};

// A dynamic array whose block goes away with it.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

// One bucket of the map: the key, the value, and the next entry of the bucket's chain.
struct AvoidNodeMapEntry {
    const BSNavmeshInfo* key;
    BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>* value;
    AvoidNodeMapEntry* next;
};

// BSTHashMap<BSNavmeshInfo const*, StaticAvoidNodeArray*, BSTDefaultScatterTable>.
struct AvoidNodeHashMap {
    uint8_t pad00[0x0c];
    uint32_t capacity;
    uint8_t pad10[0x08];
    AvoidNodeMapEntry* sentinel;
    uint8_t pad20[0x08];
    AvoidNodeMapEntry* entries;

    // Looks the key up by the CRC of its address, then walks that bucket's chain until the
    // sentinel. The value is written only when an entry was found.
    bool GetAt(const BSNavmeshInfo* const& key, BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>*& outVal) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
        AvoidNodeMapEntry* table = entries;
        AvoidNodeMapEntry* found = 0;
        if (table) {
            AvoidNodeMapEntry* entry = &table[crc & (capacity - 1)];
            if (entry && entry->next != 0) {
                do {
                    if (entry->key == key) { found = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) outVal = found->value;
        return ok;
    }
};

// Holds the avoid nodes of every navmesh that has them.
class StaticAvoidNodeManager {
public:
    virtual void GetAvoidNodesForNavmesh(BSNavmeshInfo const& arNavmeshInfo, BSScrapArray<StaticAvoidNode>& arOutStaticNodes);
    uint8_t pad08[0x10];
    AvoidNodeHashMap AvoidNodeMap;
    BSSpinLock Lock;
};

// src: PC_PDB_2019 0x140f4d990
void StaticAvoidNodeManager::GetAvoidNodesForNavmesh(BSNavmeshInfo const& arNavmeshInfo, BSScrapArray<StaticAvoidNode>& arOutStaticNodes) {
    BSSpinLock* pLock = &Lock;
    pLock->Lock();
    BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>* arr;
    if (AvoidNodeMap.GetAt(&arNavmeshInfo, arr)) {
        arr->CopyTo(arOutStaticNodes);
    }
    if (pLock) pLock->Unlock();
}
}   // namespace f4m_140f4d990

// @f4 0x140f4da50
// StaticAvoidNodeManager::IsLocationInAvoidNode   staticavoidnodemanager.cpp:237
namespace f4m_140f4da60 {
extern void BSSpinLock_Lock(BSSpinLock *, const char *);
struct TableGuard {
  BSSpinLock *lock;
  TableGuard(BSSpinLock &value) : lock(&value) { BSSpinLock_Lock(lock, 0); }
  ~TableGuard() {
    if (lock) {
      lock->Unlock();
    }
  }
};
struct Point {
  float x, y, z;
};
struct Sphere {
  Point center;
  float radius;
  unsigned flags;
  bool contains(const Point &point) const {
    float x = center.x - point.x, y = center.y - point.y,
          z = center.z - point.z;
    return x * x + y * y + z * z <= radius * radius;
  }
};
struct Spheres {
  Sphere *items;
  unsigned long long allocation;
  unsigned count;
};
struct Entry {
  void *key;
  Spheres *spheres;
  Entry *next;
  bool occupied() const { return next != 0; }
};
struct StaticAvoidNodeManager;
struct Iterator {
  enum Position { First, End };
  Iterator(const StaticAvoidNodeManager &table, Position position);
  Entry *entry;
  Entry *limit;
  ~Iterator() {}
  bool atOccupiedOrEnd() const { return entry >= limit || entry->occupied(); }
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
// src: RTTI, manager singleton constructor
struct StaticAvoidNodeManager {
  char managerData[0x24];
  unsigned capacity, freeCount;
  char mapState[0x14];
  Entry *entries;
  BSSpinLock lock;
};
inline Iterator::Iterator(const StaticAvoidNodeManager &t, Position position)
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

bool StaticAvoidNodeManager_IsLocationInAvoidNode(StaticAvoidNodeManager *table, const Point &point) {
  bool found = false;
  if (table->capacity - table->freeCount) {
    TableGuard guard(table->lock);
    for (Iterator it(*table, Iterator::First);
         it != Iterator(*table, Iterator::End) && !found; ++it) {
      Spheres *set = 0;
      if (it.operator->())
        set = it->spheres;
      for (unsigned i = 0; i < set->count && !found; ++i)
        found = set->items[i].contains(point);
    }
  }
  return found;
}
}   // namespace f4m_140f4da60

// @f4 0x140f4dfa0
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllo   bstscattertable.h:606
namespace f4m_140f4dfb0 {
struct ScatterTableEntry140f4dfb0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry140f4dfb0* next;
};

struct ScatterTable140f4dfb0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140f4dfb0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140f4dfb0(ScatterTable140f4dfb0* table, ScatterTableEntry140f4dfb0* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140f4dfb0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140f4dfb0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140f4dfb0* next = entry->next;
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
}   // namespace f4m_140f4dfb0

// @f4 0x140f4e300
// BSTArray<StaticAvoidNode,BSTArrayHeapAllocator>::CopyTo<StaticAvoidNode,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_140f4e310 {
struct NavPoint
{
    NavPoint& operator=(const NavPoint& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

struct StaticAvoidNode
{
    NavPoint kPoint;
    uint32_t unk0C;
    uint32_t unk10;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140f4e310
template <>
template <>
bool BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>::CopyTo<StaticAvoidNode, BSScrapArrayAllocator>(BSTArray<StaticAvoidNode, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(StaticAvoidNode)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140f4e310

// @f4 0x140f4e800
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllo   bstscattertable.h:438
namespace f4m_140f4e810 {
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
}   // namespace f4m_140f4e810

// @f4 0x140f4e970
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAlloca   bstscattertable.h:1058
namespace f4m_140f4e980 {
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
}   // namespace f4m_140f4e980

// @f4 0x140f4eca0
// StaticAvoidNodeArray::StaticAvoidNodeArray   staticavoidnodemanager.h:55
namespace f4m_140f4ecb0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint8_t unknown14[4];
    void* f18;
};
// Constructs the array and stores the associated pointer.
Obj* StaticAvoidNodeArray_ctor(Obj* self, void* a)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    self->f18 = a;
    return self;
}
}   // namespace f4m_140f4ecb0

// @f4 0x140f4eea0
// StaticAvoidNodeArray::~StaticAvoidNodeArray
namespace f4m_140f4eeb0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void StaticAvoidNodeArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140f4eeb0

// @f4 0x140f4f040
// IStaticAvoidNodeManager::`scalar deleting destructor'
namespace f4m_140f4f050 {
struct MenuShaderTarget;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void IStaticAvoidNodeManager_dtor(MenuShaderTarget* target);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

MenuShaderTarget* IStaticAvoidNodeManager_scalar_deleting_destructor(MenuShaderTarget* target, uint32_t flags)
{
    IStaticAvoidNodeManager_dtor(target);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, target, false);
    }
    return target;
}
}   // namespace f4m_140f4f050

// @f4 0x140f4f0a0
// StaticAvoidNodeArray::`scalar deleting destructor'
namespace f4m_140f4f0b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* StaticAvoidNodeArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f4f0b0

// @f4 0x140f4f120
// StaticAvoidNodeManager::`scalar deleting destructor'
namespace f4m_140f4f130 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// StaticAvoidNodeManager (src: RTTI)
struct StaticAvoidNodeManager {
    const void* const* vtable;
    const void* const* vtable08;
    char unknown10[0x10];
    char member20[8];
};

// src: RTTI vtable ??_7?$BSTEventSink@UCellAttachDetachEvent@@@@6B@
extern const void* const DAT_142cff5b8[];
// src: RTTI vtable ??_7StaticAvoidNodeManager@@6B@
extern const void* const DAT_142d49f78[];
// src: RTTI vtable ??_7StaticAvoidNodeManager@@6B?$BSTSingletonExplicit@VIStaticAvoidNodeManager@@@@@
extern const void* const DAT_142d49fa0[];
extern void* DAT_145a5cd60;
void BSTScatterTableBase_dtor(void* object);
void IStaticAvoidNodeManager_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the StaticAvoidNodeManager vtable)
StaticAvoidNodeManager* StaticAvoidNodeManager_ScalarDeletingDestructor(StaticAvoidNodeManager* object, uint32_t flags)
{
    object->vtable = DAT_142d49f78;
    object->vtable08 = DAT_142d49fa0;
    BSTScatterTableBase_dtor(object->member20);
    DAT_145a5cd60 = 0;
    object->vtable08 = DAT_142cff5b8;
    IStaticAvoidNodeManager_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f4f130

// @f4 0x142ab16b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142ab16c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab16c0

// @f4 0x142ab16c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ab16d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab16d0

// @f4 0x142be6520
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142be6530 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be6530

// @f4 0x142be6530
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be6540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be6540
