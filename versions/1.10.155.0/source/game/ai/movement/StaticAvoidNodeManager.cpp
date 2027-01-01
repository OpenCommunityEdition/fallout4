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

// @f4 0x140f4df60
// BSCRC32::CRC<BSNavmeshInfo const *>   bscrc32.h:107
namespace f4m_140f4df70 {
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
}   // namespace f4m_140f4df70

// @f4 0x140f4df80
// BSCRC32::CRC<BSNavmeshInfo const *>   bscrc32.h:96
namespace f4m_140f4df90 {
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
}   // namespace f4m_140f4df90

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

// @f4 0x140f4e080
// BSTArray<StaticAvoidNode,BSScrapArrayAllocator>::ConstructItems<StaticAvoidNode const &>   bstarray.inl:1352
namespace f4m_140f4e090 {
struct StaticAvoidNode {
    float x, y, z, radius;
    unsigned flags;
    StaticAvoidNode(const StaticAvoidNode& other)
        : x(other.x), y(other.y), z(other.z), radius(other.radius), flags(other.flags) {}
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140f4e090
void BSTArray<StaticAvoidNode, BSScrapArrayAllocator>::ConstructItems<const StaticAvoidNode&>(
    unsigned aiStartIndex, unsigned aiCount, const StaticAvoidNode& aP0)
{
    StaticAvoidNode* next = static_cast<StaticAvoidNode*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) StaticAvoidNode(aP0);
}
}   // namespace f4m_140f4e090

// @f4 0x140f4e1c0
// BSTArray<StaticAvoidNode,BSTArrayHeapAllocator>::ConstructItems<StaticAvoidNode const &>   bstarray.inl:1352
namespace f4m_140f4e1d0 {
struct Element20
{
    Element20(const Element20& other) :
        unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10)
    {
    }

    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
};

struct Element20Array
{
    Element20* data;
};

void BSTArray_ConstructItems(Element20Array* array, uint32_t start, uint32_t count, const Element20& value)
{
    Element20* dst = array->data + start;
    for (uint32_t i = 0; i < count; ++i, ++dst)
    {
        new (dst) Element20(value);
    }
}
}   // namespace f4m_140f4e1d0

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

// @f4 0x140f4e6d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllo   bstscattertable.h:342
namespace f4m_140f4e6e0 {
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
}   // namespace f4m_140f4e6e0

// @f4 0x140f4e740
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAlloca   bstscattertable.h:962
namespace f4m_140f4e750 {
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

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_140f4e750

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

// @f4 0x140f4ea00
// BSTArray<StaticAvoidNode,BSTArrayHeapAllocator>::BSTArray<StaticAvoidNode,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140f4ea10 {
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
}   // namespace f4m_140f4ea10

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

// @f4 0x140f4ecd0
// BSTArray<StaticAvoidNode,BSTArrayHeapAllocator>::~BSTArray<StaticAvoidNode,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f4ece0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140f4ece0

// @f4 0x140f4ed50
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAlloca   bstscattertable.h:1024
namespace f4m_140f4ed60 {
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

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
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
}   // namespace f4m_140f4ed60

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

// @f4 0x140f4eff0
// BSTScatterTableEntry<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140f4f000 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Heap object holding a non-owning pointer at 0x10.
struct PointerHolder
{
    void* vtable;
    uint64_t unk08;
    void* target;  // 0x10

    PointerHolder* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: clears the pointer and frees the object when asked to.
PointerHolder* PointerHolder::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    target = 0;
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140f4f000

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

// @f4 0x140f4f1b0
// BSTArray<StaticAvoidNode,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140f4f1c0 {
// StaticAvoidNode
struct StaticAvoidNode {
    StaticAvoidNode(const StaticAvoidNode& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
};
class ScrapHeap;

// BSTArray<StaticAvoidNode, BSScrapArrayAllocator>
struct StaticAvoidNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const StaticAvoidNode& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t StaticAvoidNodeArrayScrap::Add(const StaticAvoidNode& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(StaticAvoidNode));
    if (index != (uint32_t)-1) {
        new (&static_cast<StaticAvoidNode*>(data)[index]) StaticAvoidNode(item);
    }
    return index;
}
}   // namespace f4m_140f4f1c0

// @f4 0x140f4f240
// BSTArray<StaticAvoidNode,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140f4f250 {
struct ArrayRecord
{
    uint32_t key;
    uint32_t value;
    uint32_t flags;
    uint32_t firstIndex;
    uint32_t lastIndex;
};

struct RecordArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;

    uint32_t BSTArray_Add(const ArrayRecord& record);
};

uint32_t RecordArray::BSTArray_Add(const ArrayRecord& record)
{
    const uint32_t capacity = storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&storage);
    const uint32_t index = count.AddUninitialized(functor, capacity, sizeof(ArrayRecord));
    if (index != uint32_t(-1)) {
        ArrayRecord* slot = static_cast<ArrayRecord*>(storage.data) + index;
        if (slot) {
            slot->key = record.key;
            slot->value = record.value;
            slot->flags = record.flags;
            slot->firstIndex = record.firstIndex;
            slot->lastIndex = record.lastIndex;
        }
    }
    return index;
}
}   // namespace f4m_140f4f250

// @f4 0x140f4f2c0
// BSTArray<StaticAvoidNode,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f4f2d0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 20);
}
}   // namespace f4m_140f4f2d0

// @f4 0x140f4f300
// BSTArray<StaticAvoidNode,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f4f310 {
struct StaticAvoidNode;  // StaticAvoidNode

// BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>
struct StaticAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t StaticAvoidNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(StaticAvoidNode) */);
}
}   // namespace f4m_140f4f310

// @f4 0x140f4f340
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140f4f350 {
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
}   // namespace f4m_140f4f350

// @f4 0x140f4f410
// BSTArray<StaticAvoidNode,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f4f420 {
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
}   // namespace f4m_140f4f420

// @f4 0x140f4f440
// BSTArray<StaticAvoidNode,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f4f450 {
struct StaticAvoidNode;  // StaticAvoidNode

// BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>
struct StaticAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void StaticAvoidNodeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f4f450

// @f4 0x140f4f4d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140f4f4e0 {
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
}   // namespace f4m_140f4f4e0

// @f4 0x140f4f5d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllo   bstscattertable.h:301
namespace f4m_140f4f5e0 {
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
}   // namespace f4m_140f4f5e0

// @f4 0x140f4f650
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAlloca   bstscattertable.h:1133
namespace f4m_140f4f660 {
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
}   // namespace f4m_140f4f660

// @f4 0x140f4f6f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllo   bstscattertable.h:236
namespace f4m_140f4f700 {
// BSTScatterTableEntry<BSNavmeshInfo*, StaticAvoidNodeArray*>: one slot of the hash table.
struct BSNavmeshInfoStaticAvoidNodeArrayEntry {
    void* key;
    void* value;
    BSNavmeshInfoStaticAvoidNodeArrayEntry* next;
};

// BSTScatterTableKernel for keys BSNavmeshInfo* and values StaticAvoidNodeArray*: the counts of a hash table.
struct BSNavmeshInfoStaticAvoidNodeArrayEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSNavmeshInfoStaticAvoidNodeArrayEntry* GetNewEntry(BSNavmeshInfoStaticAvoidNodeArrayEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSNavmeshInfoStaticAvoidNodeArrayEntry* BSNavmeshInfoStaticAvoidNodeArrayEntryKernel::GetNewEntry(BSNavmeshInfoStaticAvoidNodeArrayEntry* entries)
{
    BSNavmeshInfoStaticAvoidNodeArrayEntry* entry = nullptr;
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
}   // namespace f4m_140f4f700

// @f4 0x140f4f790
// BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>::Hash   bstscattertable.h:1634
namespace f4m_140f4f7a0 {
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
}   // namespace f4m_140f4f7a0

// @f4 0x140f4f820
// BSTArray<StaticAvoidNode,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140f4f830 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize14(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x14);
}
}   // namespace f4m_140f4f830

// @f4 0x140f4f850
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllo   bstscattertable.h:148
namespace f4m_140f4f860 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140f4f860

// @f4 0x140f4f860
// BSTArray<StaticAvoidNode,BSScrapArrayAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_140f4f870 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int BSTArray_QAllocSize(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_140f4f870

// @f4 0x140f4f870
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllo   bstscattertable.h:163
namespace f4m_140f4f880 {
extern char DAT_14379ae80;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14379ae80;
}
}   // namespace f4m_140f4f880

// @f4 0x140f4f880
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAlloca   bstscattertable.h:916
namespace f4m_140f4f890 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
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

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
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
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140f4f890

// @f4 0x140f4f990
// BSTArray<StaticAvoidNode,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140f4f9a0 {
void BSTArray_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x0) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x0), index, index + count, base->size - index - count, 0x14);
        base->size -= count;
    }
}
}   // namespace f4m_140f4f9a0

// @f4 0x140f4f9f0
// BSTHashMapBase<BSTHashMapTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTDefaultScatterTable<BSNavmeshInfo const *,StaticAvoidNodeArray *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140f4fa00 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140f4fa00
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140f4fa00
{
	void*           vtbl;   // 00
	Table_140f4fa00 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_140f4fa00::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_140f4fa00* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140f4fa00

// @f4 0x140f4fa50
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllo   bstscattertable.h:681
namespace f4m_140f4fa60 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140f4fa60

// @f4 0x140f4fa80
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAlloca   bstscattertable.h:1150
namespace f4m_140f4fa90 {
// The lookup owner keeps its bucket table at offset 0x20.  src: reasoned name
struct LookupOwner {
    void* owner;
    uint64_t generation;
    uint64_t reserved;
    uint64_t checksum;
    void* table;
};

// Hashes the key into the 32-bit value written through out.  src: modding community
void BSCRC32_GenerateCRC(uint32_t* out, const void* key, int flags, uint64_t seed);

// One table operation using the precomputed hash and an in/out result slot.  src: reasoned name
void BSTScatterTableKernel_ConditionalRemoveAt(LookupOwner* self, void* table, uint32_t hash, const void* key, uint64_t* slot);

// Hash the key, then run one table operation with the hash and caller-supplied slot.
// src: reasoned name (no RTTI or string binds this address, Q9)
void BSTScatterTableBase_RemoveAtImpl(LookupOwner* self, const void** key, uint64_t initial, uint64_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0, seed);

    uint64_t slot = initial;
    BSTScatterTableKernel_ConditionalRemoveAt(self, self->table, hash, key, &slot);
}
}   // namespace f4m_140f4fa90

// @f4 0x140f4fae0
// BSTArray<StaticAvoidNode,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140f4faf0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 20);
}
}   // namespace f4m_140f4faf0

// @f4 0x140f4fb30
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllo   bstscattertable.h:370
namespace f4m_140f4fb40 {
struct ScatterEntry
{
    uint64_t key;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_140f4fb40

// @f4 0x140f4fc80
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAlloca   bstscattertable.h:1077
namespace f4m_140f4fc90 {
struct HashMap_140f4fc90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140f4fc90* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140f4fc90* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140f4fc90* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140f4fc90

// @f4 0x140f4fd10
// BSTArray<StaticAvoidNode,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_140f4fd20 {
struct StaticAvoidNode;  // StaticAvoidNode
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<StaticAvoidNode, BSScrapArrayAllocator>
struct StaticAvoidNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool StaticAvoidNodeArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, 20  /* sizeof(StaticAvoidNode) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 20  /* sizeof(StaticAvoidNode) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140f4fd20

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

// @f4 0x142be6540
// `anonymous namespace'::`dynamic atexit destructor for 'fNodeDistanceThresholdSC''
namespace f4m_142be6550 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379ae68;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fNodeDistanceThreshold:Pathfinding" (the key of the setting at DAT_14379ae68)
void DestroyINISetting_fNodeDistanceThreshold_Pathfinding()
{
	DAT_14379ae68 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379ae68));
	Setting_dtor(&DAT_14379ae68);
}
}   // namespace f4m_142be6550
