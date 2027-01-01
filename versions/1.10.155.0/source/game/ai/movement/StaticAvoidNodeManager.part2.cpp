#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include <new>

// @f4 0x140f4d490
// StaticAvoidNodeManager::AddAvoidNode   staticavoidnodemanager.cpp:120
namespace f4m_140f4d4a0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class BSNavmeshInfo;
class BSPathingLocation {
  public:
    NiPoint3 position;
    bool ResolveNavMeshInfoOnly();
    const BSNavmeshInfo *GetBestNavMeshInfo() const;
};
struct StaticAvoidNode {
    NiPoint3 center;
    float radius;
    unsigned flags;
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct StaticAvoidNodeArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase nodes;
    const BSNavmeshInfo *info;
};
struct Bucket {
    const BSNavmeshInfo *key;
    StaticAvoidNodeArray *value;
    Bucket *next;
};
struct NodeMap {
    unsigned reserved, capacity;
    unsigned available, freeIndex;
    Bucket *sentinel;
    void *heap;
    Bucket *entries;
    bool find(const BSNavmeshInfo *, StaticAvoidNodeArray *&) const;
};
class StaticAvoidNodeManager {
    char managerState[0x18];
    NodeMap AvoidNodeMap;
    BSSpinLock Lock;

  public:
    virtual void AddAvoidNode(BSPathingLocation &, float, unsigned);
};
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_SetAt(void *, Bucket *, unsigned, const BSNavmeshInfo *const &,
                          StaticAvoidNodeArray *const &, void *);
extern void BSTScatterTableBase_Rehash(void *);
extern unsigned Find(void *, const StaticAvoidNode &, unsigned, void *);
extern float DAT_14379ae70;
inline bool NodeMap::find(const BSNavmeshInfo *key, StaticAvoidNodeArray *&value) const {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<size_t>(key), 0);
    Bucket *found = 0;
    if (entries) {
        Bucket *entry = &entries[hash & (capacity - 1)];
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
    bool present = found != 0;
    if (present)
        value = found->value;
    return present;
}
// src: PC_PDB_2019 0x140f4d4a0
void StaticAvoidNodeManager::AddAvoidNode(BSPathingLocation &arLocation, float afRadius,
                                          unsigned auiFlags) {
    if (!arLocation.ResolveNavMeshInfoOnly())
        return;
    BSAutoLock<BSSpinLock> guard(Lock);
    const BSNavmeshInfo *const storedKey = arLocation.GetBestNavMeshInfo();
    const BSNavmeshInfo *pinfo = storedKey;
    if (!pinfo)
        return;
    NodeMap &map = AvoidNodeMap;
    StaticAvoidNodeArray *parray;
    StaticAvoidNodeArray *cached;
    bool found = map.find(pinfo, parray);
    if (found)
        cached = parray;
    else {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        void *memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(StaticAvoidNodeArray), 0, false);
        StaticAvoidNodeArray *fresh = static_cast<StaticAvoidNodeArray *>(memory);
        if (fresh) {
            BSTArrayHeapAllocator_ctor(&fresh->allocator);
            BSTArrayBase_ctor(&fresh->nodes);
            fresh->info = pinfo;
            parray = fresh;
        } else
            parray = 0;
        cached = parray;
        unsigned crc;
        BSCRC32_GenerateCRC(crc, reinterpret_cast<size_t>(pinfo), 0);
        const unsigned keyHash = crc;
        struct PreviousValueHandler {
        } handler;
        while (!BSTScatterTableKernel_SetAt(&map, map.entries, keyHash, storedKey, parray, &handler))
            BSTScatterTableBase_Rehash(&map);
    }
    if (!cached)
        return;
    const NiPoint3 position(arLocation.position);
    const StaticAvoidNode newNode = {position, afRadius, auiFlags};
    float findPrevNode = DAT_14379ae70 * DAT_14379ae70;
    unsigned index = Find(cached, newNode, 0, &findPrevNode);
    if (index == ~0u) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&cached->allocator);
        index = cached->nodes.AddUninitialized(functor, cached->allocator.capacity,
                                               sizeof(StaticAvoidNode));
        if (index != ~0u) {
            StaticAvoidNode *slot = static_cast<StaticAvoidNode *>(cached->allocator.data) + index;
            if (slot) {
                StaticAvoidNode copy = {position, afRadius, auiFlags};
                new (slot) StaticAvoidNode(copy);
            }
        }
    } else {
        StaticAvoidNode &old = static_cast<StaticAvoidNode *>(cached->allocator.data)[index];
        NiPoint3 delta = old.center;
        delta.x -= position.x;
        delta.y -= position.y;
        delta.z -= position.z;
        float radius = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) + afRadius;
        if (radius > old.radius)
            old.radius = radius;
    }
}
}   // namespace f4m_140f4d4a0
