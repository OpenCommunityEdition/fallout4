#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <DirectXMath.h>
#include <float.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <stddef.h>
#include <cstdint>
#include "BSSpinLock.h"
#include <atomic>
#include <utility>
#include <xlocale>

// @f4 0x1424ac6f0
// BSNavmeshWaypoint::Write   bsnavmesh.cpp:4064
namespace f4m_1424ac700 {
struct Cls_1424ac700 {
    float f00;
    float f04;
    float f08;
    uint16_t u0c;
    uint32_t u10;
};

extern "C" void BSNavmeshWaypoint_Write(Cls_1424ac700* self, void* writer)
{
    void** vtbl = *reinterpret_cast<void***>(writer);
    typedef void (*SetFloatFn)(void*, float);
    typedef void (*SetWordFn)(void*, uint16_t);
    typedef void (*SetDwordFn)(void*, uint32_t);
    reinterpret_cast<SetFloatFn>(vtbl[1])(writer, self->f00);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<SetFloatFn>(vtbl[1])(writer, self->f04);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<SetFloatFn>(vtbl[1])(writer, self->f08);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<SetWordFn>(vtbl[6])(writer, self->u0c);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<SetDwordFn>(vtbl[4])(writer, self->u10);
}
}   // namespace f4m_1424ac700

// @f4 0x1424ac760
// BSNavmeshWaypoint::Read   bsnavmesh.cpp:4073
namespace f4m_1424ac770 {
struct Cls_1424ac770 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void BSNavmeshWaypoint_Read(Cls_1424ac770* self, void* reader)
{
    void** vtbl = *reinterpret_cast<void***>(reader);
    typedef void (*Fn8)(void*, void*);
    typedef void (*Fn30)(void*, void*);
    typedef void (*Fn20)(void*, void*);
    reinterpret_cast<Fn8>(vtbl[1])(reader, &self->unk00);
    vtbl = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn8>(vtbl[1])(reader, &self->unk04);
    vtbl = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn8>(vtbl[1])(reader, &self->unk08);
    vtbl = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn30>(vtbl[6])(reader, &self->unk0c);
    vtbl = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn20>(vtbl[4])(reader, &self->unk10);
}
}   // namespace f4m_1424ac770

// @f4 0x1424ac7d0
// BSNavmesh::BSNavmesh   bsnavmesh.cpp:89
namespace f4m_1424ac7e0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
void BSTArrayBase_ctor(BSTArrayBase *);
struct NavArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  NavArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
};
extern char DAT_1438a3a94, DAT_1438a3a98, DAT_1436d13e4, DAT_1436cdad4,
    DAT_1438a3a9c;
struct NavTable {
  __int64 allocator;
  unsigned bucketPolicy, capacity, freeCount, lastFree;
  const void *sentinel;
  void *allocationPolicy, *entries;
  NavTable(const void *end)
      : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
};
struct BSNavmeshGrid;
void BSNavmeshGrid_ctor(BSNavmeshGrid *);
struct BSNavmeshGrid {
  BSNavmeshGrid() { BSNavmeshGrid_ctor(this); }
  unsigned gridSize;
  float columnLength, rowLength, minBounds[3], maxBounds[3];
  void *gridData;
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryScope {
  unsigned previous;
  MemoryScope(unsigned n) : previous(etMemContextS) { etMemContextS = n; }
  void restore() { etMemContextS = previous; }
};
extern unsigned DAT_1438cce00;
struct NavMemoryManager {
  void MemoryManager_UpdateInitState(unsigned *);
  void *MemoryManager_Allocate(size_t, unsigned, bool);
};
extern NavMemoryManager DAT_1438cc980;
// src: RTTI and public BSNavmesh layout
struct BSIntrusiveRefCounted {
  unsigned refCount;
  BSIntrusiveRefCounted() : refCount(0) {}
};
struct CellPointer {
  void *ptr;
  CellPointer() : ptr(0) {}
};
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  virtual unsigned QNavmeshID() const = 0;
  NavArray vertices, triangles, extraEdgeInfo, doorPortals, closedDoors,
      coverArray;
  NavTable coverMap;
  BSNavmeshGrid meshGrid;
  NavArray obstacles;
  NavTable *triangleToObstacleMap;
  NavArray obstaclePOVs;
  NavTable precuts, activePrecuts, portalSwaps;
  NavArray disabledLinks;
  CellPointer parentCell;
  void *navmeshInfo;
  NavArray waypoints;
  BSNavmesh();
};
BSNavmesh::BSNavmesh()
    : coverMap(&DAT_1438a3a94), triangleToObstacleMap(0),
      precuts(&DAT_1438a3a98), activePrecuts(&DAT_1436d13e4),
      portalSwaps(&DAT_1436cdad4), navmeshInfo(0) {
  MemoryScope context(72);
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  void *storage = DAT_1438cc980.MemoryManager_Allocate(sizeof(NavTable), 0, false);
  triangleToObstacleMap = storage ? new (storage) NavTable(&DAT_1438a3a9c) : 0;
  context.restore();
}
}   // namespace f4m_1424ac7e0

// @f4 0x1424acdd0
// BSNavmesh::QParentCell   bsnavmesh.cpp:173
namespace f4m_1424acde0 {
struct Obj { char m_pad[1]; };
Obj* BSNavmesh_QParentCell(Obj* self) { return (Obj*)((char*)self + 0x1e0); }
}   // namespace f4m_1424acde0

// @f4 0x1424acde0
// BSNavmesh::QNavmeshInfo   bsnavmesh.cpp:163
namespace f4m_1424acdf0 {
struct Obj {
    char m_pad_0x0[0x1e8];
    void* m_value;
};

void* BSNavmesh_QNavmeshInfo(Obj* self) { return self->m_value; }
}   // namespace f4m_1424acdf0

// @f4 0x1424ad080
// BSNavmesh::GetTriangle   bsnavmesh.cpp:364
namespace f4m_1424ad090 {
struct Entry_1424ad090
{
    char data[24];
};


class Holder_1424ad090
{
public:
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;         // 0x08
    char pad10[0x18];
    Entry_1424ad090* entries;       // 0x28
    char pad30[8];
    uint32_t count;                 // 0x38
};

struct Handle_1424ad090
{
    void* object;                   // 0x00
    uint16_t index;                 // 0x08
};

bool BSNavmeshInfo_GetNavMesh(void* object, Holder_1424ad090** out);

Entry_1424ad090* BSNavmesh_GetTriangle(Handle_1424ad090* handle)
{
    Entry_1424ad090* result = 0;
    Holder_1424ad090* holder = 0;
    if (handle->object && BSNavmeshInfo_GetNavMesh(handle->object, &holder))
    {
        if (handle->index < holder->count)
            result = holder->entries + handle->index;
    }
    Holder_1424ad090* p = holder;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->Destroy(1);
    return result;
}
}   // namespace f4m_1424ad090

// @f4 0x1424ad530
// BSNavmesh::AddVertex   bsnavmesh.cpp:705
namespace f4m_1424ad540 {
extern __declspec(thread) uint32_t etMemContextS;

struct Part1424ad540;

struct Object1424ad540 {
    uint8_t unk00[0x10];
    uint8_t part[0x8];
};

void BSTArray_Add(void* part, void* argument);

// Runs the part's update under memory context 0x48.
void BSNavmesh_AddVertex(Object1424ad540* object, void* argument)
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x48;
    BSTArray_Add(object->part, argument);
    etMemContextS = savedContext;
}
}   // namespace f4m_1424ad540

// @f4 0x1424ae3f0
// BSNavmesh::ClearDisabledTriangleLinks   bsnavmesh.cpp:3753
namespace f4m_1424ae400 {
// src: PC_PDB_2019 0x1424ae400

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t adjacent[3];
    uint32_t pad0c;
    uint32_t flags;
    uint32_t pad14;

    bool IsDisabled() const {
        return ((flags >> 5) & 1) != 0;
    }
};

class BSNavmesh {
public:
    void ClearDisabledTriangleLinks();

    uint8_t pad00[0x28];
    BSTArrayHeapAllocator triangleAlloc;
    BSTArrayBase triangleBase;
};

void BSNavmesh::ClearDisabledTriangleLinks() {
    const int count = static_cast<uint16_t>(triangleBase.size);
    for (uint16_t i = 0; i < count; ++i) {
        BSNavmeshTriangle* triangles = static_cast<BSNavmeshTriangle*>(triangleAlloc.data);
        BSNavmeshTriangle& tri = triangles[i];
        if (!tri.IsDisabled()) {
            for (int edge = 0; edge < 3; ++edge) {
                if ((tri.flags & (1 << edge)) == 0) {
                    const uint16_t adj = tri.adjacent[edge];
                    if (adj != 0xFFFF) {
                        BSNavmeshTriangle* tris = static_cast<BSNavmeshTriangle*>(triangleAlloc.data);
                        if (tris[adj].IsDisabled()) {
                            tri.flags &= ~(1 << edge);
                            tri.adjacent[edge] = 0xFFFF;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1424ae400

// @f4 0x1424ae4c0
// BSNavmesh::LinkAdjacentTriangleEdges   bsnavmesh.cpp:3781
namespace f4m_1424ae4d0 {
struct BSNavmeshTriangle {
    unsigned short vertices[3], triangles[3];
    float height;
    unsigned triangleFlags;
    signed char traversalFlags;

    bool disabled() const { return ((triangleFlags >> 5) & 1) != 0; }
    bool hasExternalEdge(unsigned edge) const { return (triangleFlags & (1u << edge)) != 0; }
    void setNeighbor(unsigned edge, unsigned short triangle) {
        triangleFlags &= ~(1u << edge);
        triangles[edge] = triangle;
    }
};

template <class T>
struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
};

struct NavVertex { float x, y, z; };
struct BSNavmesh {
    void* vtable;
    unsigned long long meshState;
    NavArray<NavVertex> vertices;
    NavArray<BSNavmeshTriangle> triangles;
};

// src: reasoned from reciprocal triangle-edge updates in BSNavmesh.
void LinkMissingTriangleNeighbors(BSNavmesh* mesh) {
    const unsigned short count = static_cast<unsigned short>(mesh->triangles.size);
    for (unsigned short index = 0; index < count; ++index) {
        BSNavmeshTriangle& triangle = mesh->triangles[index];
        if (triangle.disabled())
            continue;
        for (unsigned edge = 0; edge < 3; ++edge) {
            if (triangle.hasExternalEdge(edge) || triangle.triangles[edge] != 0xffff)
                continue;
            unsigned short start = triangle.vertices[edge];
            unsigned short end = triangle.vertices[(edge + 1) % 3];
            bool found = false;
            for (unsigned short neighbor = index + 1; neighbor < count && !found; ++neighbor) {
                BSNavmeshTriangle& other = mesh->triangles[neighbor];
                if (other.disabled())
                    continue;
                for (unsigned side = 0; side < 3 && !found; ++side) {
                    if (other.hasExternalEdge(side) ||
                        (other.triangles[side] != 0xffff && other.triangles[side] != index))
                        continue;
                    unsigned short first = other.vertices[side];
                    unsigned short second = other.vertices[(side + 1) % 3];
                    if ((start == first && end == second) || (end == first && start == second)) {
                        triangle.setNeighbor(edge, neighbor);
                        other.setNeighbor(side, index);
                        found = true;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1424ae4d0

// @f4 0x1424ae6e0
// BSNavmesh::AddCoverEdge   bsnavmesh.cpp:775
namespace f4m_1424ae6f0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(this->data)[index]) T(item);
        }
        return index;
    }
};

class BSNavmeshCoverEdge
{
public:
    uint16_t vertex[2];
    uint32_t data;
};

class BSNavmesh
{
public:
    unsigned short AddCoverEdge(const BSNavmeshCoverEdge& edge);

    char pad000[0x88];
    BSTArray<BSNavmeshCoverEdge> coverEdges;  // 88
};

// src: PC_PDB_2019 0x1424ae6f0
unsigned short BSNavmesh::AddCoverEdge(const BSNavmeshCoverEdge& edge)
{
    return (unsigned short)coverEdges.Add(edge);
}
}   // namespace f4m_1424ae6f0

// @f4 0x1424ae750
// BSNavmesh::AddCoverToEdge   bsnavmesh.cpp:784
namespace f4m_1424ae760 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    void* __restrict m28;
    uint8_t pad30[0x78];
    unsigned char ma8;
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* __restrict m20;
};

extern uint32_t NAVMESH_COVER_EDGE_HAS_COVER_MASK[];
unsigned char BSTScatterTableKernel_SetAt(Object3*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash(Object3*);
void BSCRC32_GenerateCRC(void*, int, int);

struct StackPair1_1424ae760
{
    unsigned short usedgeKey;
    int tmp;
};

void BSNavmesh_AddCoverToEdge(Object* __restrict apArg1, unsigned short ausTriIndex, int aiEdgeIndex, unsigned short ausCoverEdgeIndex)
{
    StackPair1_1424ae760 pair1;
    uint32_t crc;
    unsigned short oldVal;
    if (ausTriIndex < 0x4000)
    {
        pair1.usedgeKey = ausTriIndex;
        unsigned int index;
        pair1.usedgeKey <<= 2;
        index = ausTriIndex;
        Object2* __restrict triangle = (Object2*)((((bool*)apArg1->m28)) + ((unsigned __int64)index * 3) * 8);
        (&triangle->m10)[0] = ((&triangle->m10)[0]) | NAVMESH_COVER_EDGE_HAS_COVER_MASK[(unsigned __int64)(__int64)aiEdgeIndex];
        pair1.usedgeKey |= (unsigned short)aiEdgeIndex;
        Object3* __restrict map;
        map = (Object3*)&apArg1->ma8;
        void* entry = (&map->m20)[0];
        BSCRC32_GenerateCRC(&pair1.tmp, pair1.usedgeKey, 0);
        crc = pair1.tmp;
        if (BSTScatterTableKernel_SetAt(map, entry, crc, &pair1.usedgeKey, &ausCoverEdgeIndex, &oldVal) != 0)
            return;
        do
        {
            BSTScatterTableBase_Rehash(map);
            entry = (&map->m20)[0];
        } while (0 == BSTScatterTableKernel_SetAt(map, entry, crc, &pair1.usedgeKey, &ausCoverEdgeIndex, &oldVal));
    }
}
}   // namespace f4m_1424ae760

// @f4 0x1424ae830
// BSNavmesh::RemoveCoverFromEdge   bsnavmesh.cpp:805
namespace f4m_1424ae840 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern const unsigned int NAVMESH_COVER_EDGE_HAS_COVER_MASK[3];

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }
};

struct BSNavmeshVertex;
struct BSNavmeshEdgeExtraInfo;
struct BSNavmeshTriangleDoorPortal;
struct BSNavmeshClosedDoorInfo;
class BSNavmeshCoverEdge;

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short edges[3];
    float height;
    unsigned int edgeFlags;
    unsigned char flags;
};

class BSTDefaultScatterTable;

template <class Key, class Value, class ScatterTable>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    unsigned char mapAndKernelPrefix[0x0c];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    unsigned char allocatorState[8];
    Entry* entries;
};

class BSNavmesh {
public:
    void RemoveCoverFromEdge(unsigned short triangleIndex, int edgeIndex);

private:
    unsigned char referenceObjectPrefix[0x10];
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal> DoorPortals;
    BSTArray<BSNavmeshClosedDoorInfo> ClosedDoors;
    BSTArray<BSNavmeshCoverEdge> CoverArray;
    BSTHashMap<unsigned short, unsigned short, BSTDefaultScatterTable> CoverMap;
};

// src: PC_PDB_2019 0x1424ae840
void BSNavmesh::RemoveCoverFromEdge(unsigned short triangleIndex, int edgeIndex)
{
    BSNavmeshTriangle& triangle = Triangles[triangleIndex];
    const unsigned int mask = NAVMESH_COVER_EDGE_HAS_COVER_MASK[edgeIndex];
    if (triangle.edgeFlags & mask) {
        triangle.edgeFlags &= ~mask;
        const unsigned short key = static_cast<unsigned short>((triangleIndex << 2) | edgeIndex);
        typedef BSTHashMap<unsigned short, unsigned short, BSTDefaultScatterTable>::Entry Entry;
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        if (!CoverMap.entries)
            return;
        Entry* entry = &CoverMap.entries[(CoverMap.capacity - 1) & hash];
        if (!entry->next)
            return;
        Entry* previous = nullptr;
        do {
            if (entry->key == key) {
                Entry* next = entry->next;
                if (next == CoverMap.sentinel) {
                    if (previous)
                        previous->next = CoverMap.sentinel;
                    entry->next = nullptr;
                } else {
                    entry->next = nullptr;
                    memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                    next->next = nullptr;
                }
                ++CoverMap.freeCount;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != CoverMap.sentinel);
    }
}
}   // namespace f4m_1424ae840

// @f4 0x1424ae950
// BSNavmesh::RemoveCoverFromTriangle   bsnavmesh.cpp:821
namespace f4m_1424ae960 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern "C" const uint32_t NAVMESH_COVER_EDGE_HAS_COVER_MASK[3]; // Cover flag for each triangle edge.

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t adjacentTriangles[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;
};

struct BSIntrusiveRefCounted {
    long refCount;
};

class BSNavmesh {
    struct CoverIndexTable {
        struct Entry {
            uint16_t edge;
            uint16_t coverIndex;
            Entry* next;
        };

        void Remove(const uint16_t& edge)
        {
            uint32_t hash;
            BSCRC32::GenerateCRC(hash, edge, 0);
            if (!entries)
                return;

            Entry* entry = entries + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (!entry->next)
                return;

            Entry* previous = 0;
            do {
                if (entry->edge == edge) {
                    Entry* next = entry->next;
                    if (next == terminator) {
                        if (previous)
                            previous->next = terminator;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++freeCount;
                    return;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != terminator);
        }

        unsigned char tableState[0xc];
        uint32_t capacity;
        uint32_t freeCount;
        uint32_t lastFree;
        Entry* terminator;
        uint64_t allocator;
        Entry* entries;
    };

public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const = 0;
    void RemoveCoverFromTriangle(uint16_t triangleIndex);

private:
    BSIntrusiveRefCounted refCount;
    BSTArrayHeapAllocator vertices;
    BSTArrayBase vertexCount;
    BSNavmeshTriangle* triangles;
    uint64_t navigationData[(0xa0 - 0x30) / sizeof(uint64_t)];
    CoverIndexTable coverIndices;
};

// src: PC_PDB_2019 0x1424ae960
void BSNavmesh::RemoveCoverFromTriangle(uint16_t triangleIndex)
{
    for (unsigned int edge = 0; edge < 3; ++edge) {
        BSNavmeshTriangle& triangle = triangles[triangleIndex];
        const uint32_t mask = NAVMESH_COVER_EDGE_HAS_COVER_MASK[static_cast<int>(edge)];
        if (triangle.edgeFlags & mask) {
            const uint16_t edgeKey = static_cast<uint16_t>((triangleIndex << 2) | edge);
            triangle.edgeFlags &= ~mask;
            coverIndices.Remove(edgeKey);
        }
    }
}
}   // namespace f4m_1424ae960

// @f4 0x1424aea80
// BSNavmesh::GetCoverIndexForEdge   bsnavmesh.cpp:832
namespace f4m_1424aea90 {
struct RemapEntry
{
    uint16_t key;
    uint16_t index;
    RemapEntry* next;
};

struct RemapTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    RemapEntry* chainEnd;
    void* allocator;
    RemapEntry* entries;

    RemapEntry* Find(uint32_t hash, uint16_t key) const
    {
        RemapEntry* buckets = entries;
        RemapEntry* found = 0;
        if (!buckets)
            return 0;
        RemapEntry* entry = buckets + (size_t(capacity - 1) & hash);
        if (!entry || !entry->next)
            return 0;
        do
        {
            if (entry->key == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        }
        while (entry && entry != chainEnd);
        return found;
    }
};

struct RemapOwner
{
    RemapTable& GetRemapTable()
    {
        return *reinterpret_cast<RemapTable*>(reinterpret_cast<uint8_t*>(this) + 0xa8);
    }
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint16_t key, uint32_t seed);

uint16_t BSNavmesh_GetCoverIndexForEdge(RemapOwner* owner, uint16_t index, uint16_t kind)
{
    const uint16_t key = (index << 2) | kind;
    uint16_t result = UINT16_MAX;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    RemapEntry* entry = owner->GetRemapTable().Find(hash, key);
    if (entry)
        result = entry->index;
    return result;
}
}   // namespace f4m_1424aea90

// @f4 0x1424aeb30
// BSNavmesh::GetCoverIndexForVertex   bsnavmesh.cpp:845
namespace f4m_1424aeb40 {
// src: PC_PDB_2019 0x1424aeb40

extern "C" const unsigned int BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;   // cover edge: first vertex unused
extern "C" const unsigned int DAT_1438a55e8;   // cover edge: second vertex unused

class BSNavmeshCoverEdge
{
public:
    unsigned short GetVertex0() const { return (uiFlags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) != 0 ? (unsigned short)-1 : usVertex[0]; }
    unsigned short GetVertex1() const { return (uiFlags & DAT_1438a55e8) != 0 ? (unsigned short)-1 : usVertex[1]; }

    unsigned short usVertex[2];
    unsigned int uiFlags;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

class BSNavmesh
{
public:
    unsigned short GetCoverIndexForVertex(unsigned short ausVertexIndex) const;

    char pad000[0x88];
    BSTArray<BSNavmeshCoverEdge> CoverArray;   // +0x88
};

unsigned short BSNavmesh::GetCoverIndexForVertex(unsigned short ausVertexIndex) const
{
    unsigned short usResult = 0xFFFF;
    for (unsigned short i = 0; i < CoverArray.GetSize(); ++i) {
        const BSNavmeshCoverEdge& rEdge = CoverArray[i];
        if (rEdge.GetVertex0() == ausVertexIndex || rEdge.GetVertex1() == ausVertexIndex) {
            usResult = i;
            break;
        }
    }
    return usResult;
}
}   // namespace f4m_1424aeb40

// @f4 0x1424aebe0
// BSNavmesh::GetEdgeForCoverEdge   bsnavmesh.cpp:869
namespace f4m_1424aebf0 {
struct EventArg;
struct EventData;
struct EventDispatcher;

// State handed to the per-listener visit: the request and where to record a hit.
struct DispatchVisitor
{
    const uint16_t* eventId;
    EventArg* argument;      // 0x08
    EventData* data;         // 0x10
    EventDispatcher* owner;  // 0x18
    bool* handled;           // 0x20
};

// Dispatcher with its listeners at 0xa8.
struct EventDispatcher
{
    uint8_t headerData[0xa8];
    uint8_t listeners[0x30];  // 0xa8

    bool BSNavmesh_GetEdgeForCoverEdge(uint16_t eventId, EventArg* argument, EventData* data);
};

void BSTScatterTableBase_ForEachImpl(void* listeners, DispatchVisitor* visitor);

// Offers the event to every listener; true when one handled it.
bool EventDispatcher::BSNavmesh_GetEdgeForCoverEdge(uint16_t eventId, EventArg* argument, EventData* data)
{
    bool handled = false;
    DispatchVisitor visitor = { &eventId, argument, data, this, &handled };
    BSTScatterTableBase_ForEachImpl(listeners, &visitor);
    return handled;
}
}   // namespace f4m_1424aebf0

// @f4 0x1424aec30
// BSNavmesh::QCoverEdgeCount   bsnavmesh.cpp:892
namespace f4m_1424aec40 {
uint32_t BSNavmesh_QCoverEdgeCount(const void* self)
{
    return *reinterpret_cast<const uint16_t*>(static_cast<const unsigned char*>(self) + 0x98);
}
}   // namespace f4m_1424aec40

// @f4 0x1424aec40
// BSNavmesh::QCoverEdge   bsnavmesh.cpp:900
namespace f4m_1424aec50 {
struct FUN_1424aec50_Entry
{
    uint64_t data;
};

// Reasoned: the entry at a 16-bit index (entries at 0x88).
struct FUN_1424aec50_Table
{
    FUN_1424aec50_Entry* BSNavmesh_QCoverEdge(uint16_t index);

    uint8_t              unk00[0x88];
    FUN_1424aec50_Entry* entries; // 0x88
};

FUN_1424aec50_Entry* FUN_1424aec50_Table::BSNavmesh_QCoverEdge(uint16_t index)
{
    return &entries[index];
}
}   // namespace f4m_1424aec50

// @f4 0x1424aec60
// BSNavmesh::IsCoverEdgeDynamic   bsnavmesh.cpp:908
namespace f4m_1424aec70 {
struct Holder_1424aec70
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    void** unk100;
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110;
};

struct Inner_1424aec70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

bool BSNavmesh_IsCoverEdgeDynamic(Holder_1424aec70* holder, uint16_t value)
{
    bool result = false;
    if (holder->unk110 != 0)
    {
        Inner_1424aec70* inner = (Inner_1424aec70*)*holder->unk100;
        if ((int)inner->unk30 <= (int)value)
            result = true;
    }
    return result;
}
}   // namespace f4m_1424aec70

// @f4 0x1424aeca0
// BSNavmesh::GetEdgeVertices   bsnavmesh.cpp:210
namespace f4m_1424aecb0 {
bool BSNavmesh_GetEdgeVertices(void *object, uint16_t element, uint32_t index,
                   uint16_t *first, uint16_t *second) {
  char *base = *reinterpret_cast<char **>(static_cast<char *>(object) + 0x28);
  uint64_t offset = static_cast<uint64_t>(element) * 0x18;
  uint16_t *entry = reinterpret_cast<uint16_t *>(base + offset);
  if (entry) {
    *first = entry[index];
    uint32_t next = (static_cast<int32_t>(index) + 1) % 3;
    *second = entry[next];
  }
  return entry != nullptr;
}
}   // namespace f4m_1424aecb0

// @f4 0x1424aed00
// BSNavmesh::GetEdge   bsnavmesh.cpp:183
namespace f4m_1424aed10 {
struct TableHolder
{
    uint8_t unknown000[0x28];
    uint16_t* table;
};

uint16_t* BSNavmesh_GetEdge(TableHolder* holder, uint16_t* output, uint16_t first, uint32_t count)
{
    uint64_t base = (uint64_t)first * 12;
    uint16_t* table = holder->table;
    int32_t next = (int32_t)count + 1;
    output[0] = table[base + count];
    output[1] = table[base + (uint32_t)(next % 3)];
    return output;
}
}   // namespace f4m_1424aed10

// @f4 0x1424aed60
// BSNavmesh::GetEdgeVertices   bsnavmesh.cpp:231
namespace f4m_1424aed70 {
// src: reasoned from the heap-backed array layout
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
};

// src: PC_PDB_2019 0x1424aed70 (mesh type names and member layout)
struct BSNavmeshVertex {
    float x;
    float y;
    float z;
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

struct BSNavmeshEdgeVertices {
    BSNavmeshVertex* Vertices[2];
};

class BSIntrusiveRefCounted {
    unsigned int refCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    BSNavmeshEdgeVertices GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex);

private:
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
};

// src: PC_PDB_2019 0x1424aed70
BSNavmeshEdgeVertices BSNavmesh::GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex) {
    const unsigned short vertexIndices[2] = {
        Triangles.GetData()[ausTriIndex].Vertices[static_cast<unsigned int>(aiEdgeIndex)],
        Triangles.GetData()[ausTriIndex].Vertices[static_cast<unsigned int>((aiEdgeIndex + 1) % 3)],
    };
    BSNavmeshEdgeVertices edgeVertices;
    edgeVertices.Vertices[0] = &Vertices.GetData()[vertexIndices[0]];
    edgeVertices.Vertices[1] = &Vertices.GetData()[vertexIndices[1]];
    return edgeVertices;
}
}   // namespace f4m_1424aed70

// @f4 0x1424aede0
// BSNavmesh::GetEdgeVertices   bsnavmesh.cpp:256
namespace f4m_1424aedf0 {
struct BSNavmeshVertex
{
    NiPoint3 location;
};

struct BSNavmeshTriangle
{
    uint16_t vertices[3];
    uint16_t neighbors[3];
    float height;
    uint32_t flags;
    uint8_t traversalFlags;

    inline uint16_t GetVertex(uint32_t auiIndex) const
    {
        return vertices[auiIndex];
    }
};

class BSIntrusiveRefCounted
{
    uint32_t uiRefCount;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    inline const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(data)[auiIndex];
    }
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;

    bool GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex, NiPoint3* apRetVert1, NiPoint3* apRetVert2);
};

// src: PC_PDB_2019 0x1424aedf0
bool BSNavmesh::GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex, NiPoint3* apRetVert1, NiPoint3* apRetVert2)
{
    uint16_t usVert2 = Triangles[ausTriIndex].GetVertex((aiEdgeIndex + 1) % 3);
    const BSNavmeshVertex* pVerts = static_cast<const BSNavmeshVertex*>(Vertices.data);
    uint16_t usVert1 = Triangles[ausTriIndex].GetVertex(aiEdgeIndex);
    apRetVert1->x = pVerts[usVert1].location.x;
    apRetVert1->y = pVerts[usVert1].location.y;
    apRetVert1->z = pVerts[usVert1].location.z;
    apRetVert2->x = pVerts[usVert2].location.x;
    apRetVert2->y = pVerts[usVert2].location.y;
    apRetVert2->z = pVerts[usVert2].location.z;
    return true;
}
}   // namespace f4m_1424aedf0

// @f4 0x1424aee80
// BSNavmesh::GetTriangleVertices   bsnavmesh.cpp:280
namespace f4m_1424aee90 {
struct Vertex
{
    float x;
    float y;
    float z;
};

// A triangle: three vertex indices plus per-triangle data.
struct Triangle
{
    uint16_t vertices[3];
    uint8_t data[0x12];
};

struct TriangleMesh
{
    uint8_t pad00[0x10];
    Vertex* vertices;     // 0x10
    uint8_t pad18[0x10];
    Triangle* triangles;  // 0x28

    void BSNavmesh_GetTriangleVertices(uint16_t triangle, Vertex** first, Vertex** second, Vertex** third);
};

// Returns the three corner vertices of a triangle.
void TriangleMesh::BSNavmesh_GetTriangleVertices(uint16_t triangle, Vertex** first, Vertex** second, Vertex** third)
{
    Triangle* tri = &triangles[triangle];
    *first = &vertices[tri->vertices[0]];
    *second = &vertices[tri->vertices[1]];
    *third = &vertices[tri->vertices[2]];
}
}   // namespace f4m_1424aee90

// @f4 0x1424aeee0
// BSNavmesh::GetTriangleVertices   bsnavmesh.cpp:294
namespace f4m_1424aeef0 {
struct Cls_1424aeef0 {
    uint8_t unk00[0x10];
    uint8_t* table10;
    uint8_t unk18[0x10];
    uint8_t* table28;
};

extern "C" void BSNavmesh_GetTriangleVertices_2(Cls_1424aeef0* self, uint16_t index, void** out0, void** out1, void** out2)
{
    uint8_t* entry = self->table28 + static_cast<uint64_t>(index) * 24;
    uint16_t a = *reinterpret_cast<uint16_t*>(entry);
    *out0 = self->table10 + static_cast<uint64_t>(a) * 12;
    uint16_t b = *reinterpret_cast<uint16_t*>(entry + 2);
    *out1 = self->table10 + static_cast<uint64_t>(b) * 12;
    uint16_t c = *reinterpret_cast<uint16_t*>(entry + 4);
    *out2 = self->table10 + static_cast<uint64_t>(c) * 12;
}
}   // namespace f4m_1424aeef0

// @f4 0x1424aef40
// BSNavmesh::GetMatchingTri   bsnavmesh.cpp:309
namespace f4m_1424aef50 {
class BSIntrusiveRefCounted
{
public:
	volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
	template <class T>
	static void Release(T* apObject)
	{
		if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
		{
			delete apObject;
		}
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer& operator=(T* const& apObject)
	{
		T* oldObject = apObject;
		if (apObject)
		{
			RefManager::Acquire(apObject);
		}
		if (pObject != apObject)
		{
			oldObject = pObject;
			pObject = apObject;
		}
		if (oldObject)
		{
			RefManager::Release(oldObject);
		}
		return *this;
	}

	T* pObject;
};

class BSNavmesh
{
public:
	virtual ~BSNavmesh();

	bool GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmesh*& arpOtherNavmesh, unsigned short& arOtherTriangleIndex, int& arOtherEdgeIndex);
	bool GetMatchingTri(unsigned short ausTriangleIndex, int aiEdgeIndex, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspReturnNavMesh, unsigned short& arOtherTriangleIndex);

	volatile long uiRefCount;
};

// src: PC_PDB_2019 0x1424aef50
bool BSNavmesh::GetMatchingTri(unsigned short ausTriangleIndex, int aiEdgeIndex, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspReturnNavMesh, unsigned short& arOtherTriangleIndex)
{
	BSNavmesh* otherNavmesh = 0;
	int otherEdgeIndex;
	const bool found = GetMatchingEdge(ausTriangleIndex, aiEdgeIndex, otherNavmesh, arOtherTriangleIndex, otherEdgeIndex);
	if (found)
	{
		aspReturnNavMesh = otherNavmesh;
	}
	return found;
}
}   // namespace f4m_1424aef50

// @f4 0x1424aefd0
// BSNavmesh::GetMatchingTri   bsnavmesh.cpp:327
namespace f4m_1424aefe0 {
bool BSNavmesh_GetMatchingEdge(void* a, void* b, void* c, void** result, void* e, uint8_t* extra);

bool BSNavmesh_GetMatchingTri(void* a, void* b, void* c, void** out, void* e)
{
    void* result = 0;
    uint8_t extra;
    bool ok = BSNavmesh_GetMatchingEdge(a, b, c, &result, e, &extra);
    if (ok)
        *out = result;
    return ok;
}
}   // namespace f4m_1424aefe0

// @f4 0x1424af020
// BSNavmesh::GetMatchingTri   bsnavmesh.cpp:343
namespace f4m_1424af030 {
struct BSNavmeshInfo;  // src: PDB 1.10.155

struct BSNavmeshTriHandle  // src: PDB 1.10.155
{
    BSNavmeshInfo* pNavMeshInfo;
    unsigned short usTriangle;
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle  // src: PDB 1.10.155
{
    int iEdgeIndex;
};

struct BSNavmesh  // src: PDB 1.10.155
{
    char unused[0x1e8];
    BSNavmeshInfo* pNavmeshInfo;
};

// BSNavmesh::GetMatchingEdge  // src: PDB 1.10.155
bool BSNavmesh_GetMatchingEdge(BSNavmesh* pMesh, unsigned short usTriangle, int iEdgeIndex,
                   BSNavmesh** arpReturnNavMesh, unsigned short* pusOtherTriangle,
                   int* piOtherEdgeIndex);

// BSNavmesh::GetMatchingTri  // src: PDB 1.10.155
bool BSNavmesh_GetMatchingTri_2(BSNavmesh* pMesh, const BSNavmeshEdgeHandle* arThisEdge,
                   BSNavmeshTriHandle* arRetOtherTri)
{
    int iEdgeIndex = arThisEdge->iEdgeIndex;
    unsigned short usTriangle = arThisEdge->usTriangle;
    unsigned short usOtherTriangle = 0xffff;
    BSNavmesh* pReturnNavMesh = nullptr;
    int iOtherEdgeIndex;

    bool matched = BSNavmesh_GetMatchingEdge(pMesh, usTriangle, iEdgeIndex, &pReturnNavMesh,
                                 &usOtherTriangle, &iOtherEdgeIndex);
    if (matched)
    {
        BSNavmeshInfo* pNavmeshInfo = pReturnNavMesh->pNavmeshInfo;
        arRetOtherTri->usTriangle = usOtherTriangle;
        arRetOtherTri->pNavMeshInfo = pNavmeshInfo;
    }
    return matched;
}
}   // namespace f4m_1424af030

// @f4 0x1424af090
// BSNavmesh::GetMatchingTri   bsnavmesh.cpp:379
namespace f4m_1424af0a0 {
class BSNavmesh;

struct BSFastNavmeshTriHandle {
    BSNavmesh* navmesh;
    unsigned short triangleIndex;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edgeIndex;
};

static_assert(sizeof(BSFastNavmeshTriHandle) == 0x10, "Triangle handle stride");
static_assert(sizeof(BSFastNavmeshEdgeHandle) == 0x18, "Edge handle stride");

class BSNavmesh {
public:
    static bool GetMatchingTri(const BSFastNavmeshEdgeHandle& edge, BSFastNavmeshTriHandle& triangle);
    bool GetMatchingEdge(unsigned short triangleIndex, int edgeIndex, BSNavmesh*& matchingMesh,
                         unsigned short& matchingTriangle, int& matchingEdge);
};

// src: PC_PDB_2019 0x1424af0a0
bool BSNavmesh::GetMatchingTri(const BSFastNavmeshEdgeHandle& edge, BSFastNavmeshTriHandle& triangle)
{
    BSNavmesh* matchingMesh = 0;
    int matchingEdge;
    const bool found = edge.navmesh->GetMatchingEdge(edge.triangleIndex, edge.edgeIndex, matchingMesh,
                                                    triangle.triangleIndex, matchingEdge);
    if (found)
        triangle.navmesh = matchingMesh;
    return found;
}
}   // namespace f4m_1424af0a0

// @f4 0x1424af0f0
// BSNavmesh::GetMatchingEdge   bsnavmesh.cpp:419
namespace f4m_1424af100 {
inline long AtomicDecrement(volatile long* v)
{
    return _InterlockedDecrement(v);
}

class BSNavmesh
{
public:
    virtual void DeleteThis(uint32_t flags);
    long refCount;                                  // 0x08

    bool GetMatchingEdge(unsigned short edge, int triangle, BSNavmesh*& matchedMesh, unsigned short& matchedEdge, int& matchedTriangle);
    bool BSNavmesh_GetMatchingEdge_2(unsigned short edge, int triangle, BSNavmesh** out, unsigned short& matchedEdge, int& matchedTriangle);
};

bool BSNavmesh::BSNavmesh_GetMatchingEdge_2(unsigned short edge, int triangle, BSNavmesh** out, unsigned short& matchedEdge, int& matchedTriangle)
{
    BSNavmesh* found = 0;
    bool result = GetMatchingEdge(edge, triangle, found, matchedEdge, matchedTriangle);
    if (result)
    {
        BSNavmesh* held = found;
        if (held)
            _InterlockedIncrement(&held->refCount);
        BSNavmesh* old = *out;
        if (old != found)
        {
            held = old;
            *out = found;
        }
        if (held && AtomicDecrement(&held->refCount) == 0)
            held->DeleteThis(1);
    }
    return result;
}
}   // namespace f4m_1424af100

// @f4 0x1424af180
// BSNavmesh::GetMatchingEdge   bsnavmesh.cpp:437
namespace f4m_1424af190 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](int index) {
        return static_cast<T*>(this->data)[index];
    }
};

class BSNavmesh;

struct BSNavmeshVertex {
    float x;
    float y;
    float z;
};

struct BSNavmeshTriangle {
    uint16_t Vertices[3];   // +0x00
    uint16_t Triangles[3];  // +0x06 neighbour triangle, or extra edge info index on a portal edge
    float height;           // +0x0c
    uint32_t TriangleFlags; // +0x10 low bits: edge is a portal
    uint32_t TraversalFlags;// +0x14

    bool IsEdgePortal(unsigned int auiEdge) const {
        return (TriangleFlags & (1 << auiEdge)) != 0;
    }
};

struct BSNavmeshEdgeExtraInfo {
    uint32_t Type;            // +0x00
    uint32_t NavmeshID;       // +0x04
    uint16_t Triangle;        // +0x08
    uint8_t EdgeIndex;        // +0x0a
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSNavmesh*& arpNavmesh) const;
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual void Unk01();
    virtual BSNavmeshInfo* GetNavMeshInfo(uint32_t aID);
};

extern BSNavmeshInfoMap* DAT_145a05f90;

class BSNavmesh {
public:
    virtual ~BSNavmesh();

    bool GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmesh*& arpReturnNavMesh, unsigned short& arOtherTriangleIndex, int& arOtherEdgeIndex);
    void ResolvePortal(unsigned short ausTriangle, int aiEdge, unsigned short& arTriangle, int& arEdge) const;

    BSNavmeshTriangle* GetTriangle(unsigned short ausIndex) {
        return ausIndex < Triangles.size ? &Triangles[ausIndex] : 0;
    }
    BSNavmeshEdgeExtraInfo* GetExtraEdgeInfo(int aiIndex) {
        return (unsigned int)aiIndex < ExtraEdgeInfo.size ? &ExtraEdgeInfo[aiIndex] : 0;
    }
    BSNavmeshEdgeExtraInfo* GetExtraEdgeInfo(unsigned short ausTriangle, int aiEdge) {
        if (aiEdge >= 0 && aiEdge <= 2 && Triangles[ausTriangle].IsEdgePortal(aiEdge)) {
            return GetExtraEdgeInfo(Triangles[ausTriangle].Triangles[aiEdge]);
        }
        return 0;
    }

    uint32_t uiRefCount;                                                    // +0x08
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;             // +0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;          // +0x28
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo; // +0x40
};

// src: PC_PDB_2019 0x1424af190
bool BSNavmesh::GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmesh*& arpReturnNavMesh, unsigned short& arOtherTriangleIndex, int& arOtherEdgeIndex)
{
    bool bFound = false;
    BSNavmeshTriangle* pTriangle = GetTriangle(ausTriangleIndex);
    if (pTriangle && pTriangle->Triangles[aiEdgeIndex] != 0xFFFF) {
        if (pTriangle->IsEdgePortal(aiEdgeIndex)) {
            BSNavmeshEdgeExtraInfo* pInfo = GetExtraEdgeInfo(ausTriangleIndex, aiEdgeIndex);
            if (pInfo && pInfo->NavmeshID) {
                BSNavmeshInfo* pNavmeshInfo = DAT_145a05f90->GetNavMeshInfo(pInfo->NavmeshID);
                BSNavmesh* potherMesh;
                if (pNavmeshInfo && pNavmeshInfo->GetNavMesh(potherMesh)) {
                    unsigned short otherTriangleIndex = 0xFFFF;
                    int otherEdgeIndex = -1;
                    potherMesh->ResolvePortal(pInfo->Triangle, pInfo->EdgeIndex, otherTriangleIndex, otherEdgeIndex);
                    if (otherTriangleIndex != 0xFFFF) {
                        if (otherTriangleIndex < potherMesh->Triangles.size && (unsigned int)otherEdgeIndex <= 2) {
                            arpReturnNavMesh = potherMesh;
                            bFound = true;
                            arOtherTriangleIndex = otherTriangleIndex;
                            arOtherEdgeIndex = otherEdgeIndex;
                        }
                    } else {
                        arpReturnNavMesh = this;
                        arOtherTriangleIndex = 0xFFFF;
                    }
                }
            }
        } else {
            arpReturnNavMesh = this;
            arOtherTriangleIndex = pTriangle->Triangles[(unsigned int)aiEdgeIndex];
            if (arOtherTriangleIndex < Triangles.size) {
                BSNavmeshTriangle& rOther = Triangles[arOtherTriangleIndex];
                for (int i = 0; i < 3 && !bFound; ++i) {
                    if (!rOther.IsEdgePortal(i) && rOther.Triangles[i] == ausTriangleIndex) {
                        arOtherEdgeIndex = i;
                        bFound = true;
                    }
                }
            }
        }
    }
    return bFound;
}
}   // namespace f4m_1424af190

// @f4 0x1424af440
// BSNavmesh::GetMatchingEdge   bsnavmesh.cpp:513
namespace f4m_1424af450 {
// Keyed source record: a pointer, a 16-bit kind, and a 32-bit count.
struct KeyedSource {
    void* data;
    uint16_t kind;
    uint16_t field_0a;
    uint32_t field_0c;
    uint32_t count;
};

// Target record whose first field is passed through as the address of the record itself.
struct KeyedTarget {
    void* field00;
    uint64_t field08;
    uint64_t field10;
};

int32_t BSNavmesh_GetMatchingEdge(void* data, uint16_t kind, uint32_t count, KeyedTarget* target, uint64_t* field08,
                      uint64_t* field10);

// Forwards the source's data, kind and count to BSNavmesh_GetMatchingEdge together with the target and the addresses of its
// two trailing fields. Returns the callee's result.
int32_t BSNavmesh_GetMatchingEdge_3(KeyedSource* source, KeyedTarget* target) {
    int32_t result = BSNavmesh_GetMatchingEdge(source->data, source->kind, source->count, target, &target->field08,
                                   &target->field10);
    return result;
}
}   // namespace f4m_1424af450

// @f4 0x1424af480
// BSNavmesh::GetConnectingEdge   bsnavmesh.cpp:523
namespace f4m_1424af490 {
struct BSNavmeshTriangle {
  unsigned short vertex[3];
  unsigned short neighbor[3];
  float height;
  unsigned flags;
  signed char traversalFlags;
};

struct BSNavmeshTriangleEdgePortal {
  unsigned otherMeshID;
  unsigned short triangle;
  unsigned char edgeIndex;
};
struct BSNavmeshEdgeExtraInfo {
  unsigned type;
  BSNavmeshTriangleEdgePortal portal;
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *begin() const { return static_cast<T *>(data); }
  T &operator[](unsigned index) const { return begin()[index]; }
  T *at(unsigned index) const { return index < size ? &(*this)[index] : 0; }
};
struct BSNavmeshVertex {
  float x, y, z;
};
struct BSNavmesh {
  virtual ~BSNavmesh();
  unsigned refCount;
  BSTArray<BSNavmeshVertex> vertices;
  BSTArray<BSNavmeshTriangle> triangles;
  BSTArray<BSNavmeshEdgeExtraInfo> connections;
  const BSNavmeshEdgeExtraInfo *extraInfo(unsigned short index,
                                          int edge) const {
    if (unsigned(edge) > 2 || !(triangles[index].flags & (1u << edge)))
      return 0;
    return connections.at(triangles[index].neighbor[edge]);
  }
};
struct NavTriangleRef {
  BSNavmesh *mesh;
  unsigned short triangle;
};

struct BSNavmeshInfo;
struct BSNavmeshInfoMap {
  virtual ~BSNavmeshInfoMap();
  virtual BSNavmeshInfo *GetNavMeshInfoFixID(unsigned id) = 0;
  virtual BSNavmeshInfo *GetNavmeshInfo(unsigned id) = 0;
};
extern BSNavmeshInfoMap *DAT_145a05f90;
extern bool BSNavmeshInfo_GetNavMesh_2(BSNavmeshInfo *, BSNavmesh **);
extern void BSNavmesh_ResolvePortal(BSNavmesh *, unsigned short, int, unsigned short *,
                          unsigned *);

struct NavTraversal {
  static bool neighborAcross(BSNavmesh *fromMesh, unsigned short index,
                             int edge, BSNavmesh *&mesh,
                             unsigned short &neighbor, unsigned &outEdge) {
    bool connected = false;
    const BSNavmeshTriangle *tri =
        index < fromMesh->triangles.size ? &fromMesh->triangles[index] : 0;
    if (!tri || tri->neighbor[edge] == 0xffff)
      return false;
    if (tri->flags & (1u << edge)) {
      const BSNavmeshEdgeExtraInfo *connection =
          fromMesh->extraInfo(index, edge);
      if (connection && connection->portal.otherMeshID) {
        BSNavmeshInfo *info =
            DAT_145a05f90->GetNavmeshInfo(connection->portal.otherMeshID);
        BSNavmesh *adjoining;
        if (info && BSNavmeshInfo_GetNavMesh_2(info, &adjoining)) {
          int otherEdge = connection->portal.edgeIndex;
          unsigned short otherTriangle = connection->portal.triangle;
          unsigned short adjacent = 0xffff;
          unsigned side = ~0u;
          BSNavmesh_ResolvePortal(adjoining, otherTriangle, otherEdge, &adjacent, &side);
          if (adjacent == 0xffff) {
            mesh = fromMesh;
            neighbor = adjacent;
            return false;
          }
          if (adjacent >= adjoining->triangles.size || side > 2)
            return false;
          mesh = adjoining;
          neighbor = adjacent;
          outEdge = side;
          connected = true;
        }
      }
    } else {
      mesh = fromMesh;
      neighbor = tri->neighbor[edge];
      if (neighbor < fromMesh->triangles.size) {
        const BSNavmeshTriangle &adjacent = fromMesh->triangles[neighbor];
        for (int side = 0; side < 3 && !connected; ++side) {
          if (!(adjacent.flags & (1u << side)) &&
              adjacent.neighbor[side] == index) {
            outEdge = side;
            connected = true;
          }
        }
      }
    }
    return connected;
  }
};

bool BSNavmesh_GetConnectingEdge(const NavTriangleRef &from, const NavTriangleRef &to,
                   unsigned &foundEdge) {
  foundEdge = ~0u;
  for (int edge = 0; edge < 3; ++edge) {
    BSNavmesh *mesh;
    unsigned short neighbor;
    unsigned outEdge;
    if (!NavTraversal::neighborAcross(from.mesh, from.triangle, edge, mesh,
                                      neighbor, outEdge))
      continue;
    if (mesh == to.mesh && neighbor == to.triangle) {
      foundEdge = edge;
      break;
    }
  }
  return foundEdge != ~0u;
}
}   // namespace f4m_1424af490

// @f4 0x1424af6a0
// BSNavmesh::GetEdgeType   bsnavmesh.cpp:547
namespace f4m_1424af6b0 {
struct Entry
{
    uint8_t unknown000[6];
    uint16_t indices[5];
    uint32_t flags;
    uint8_t unknown014[4];
};

struct Table
{
    uint8_t unknown000[0x28];
    Entry* entries;
    uint8_t unknown030[0x10];
    int32_t* values;
};

struct Container
{
    Table* table;
    uint16_t count;
    uint8_t unknown00a[6];
    int32_t index;
};

int32_t BSNavmesh_GetEdgeType(Container* object)
{
    uint16_t count = object->count;
    Entry* entry = &object->table->entries[count];
    int32_t index = object->index;
    if (entry->flags & (1u << index))
    {
        uint16_t value = entry->indices[index];
        return object->table->values[value * 3];
    }
    return -1;
}
}   // namespace f4m_1424af6b0

// @f4 0x1424af6e0
// BSNavmesh::GetDoorPortalForTriangle   bsnavmesh.cpp:558
namespace f4m_1424af6f0 {
struct Entry
{
    uint8_t unknown000[0x8];
    uint16_t unknown008;
    uint8_t unknown00a[0x6];
};

struct Container
{
    uint8_t unknown000[0x58];
    Entry* entries;
    uint8_t unknown060[0x8];
    uint32_t count;
};

Entry* BSNavmesh_GetDoorPortalForTriangle(Container* object, uint16_t value)
{
    uint32_t count = object->count;
    Entry* result = 0;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (result != 0)
                break;
            if (object->entries[index].unknown008 == value)
                result = object->entries + index;
            ++index;
        } while (index < count);
    }
    return result;
}
}   // namespace f4m_1424af6f0

// @f4 0x1424af730
// BSNavmesh::GetDoorPortalFromArray   bsnavmesh.cpp:575
namespace f4m_1424af740 {
struct Rec1424af740_1424af740 {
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
    uint64_t base;
};

uint64_t BSNavmesh_GetDoorPortalFromArray(Rec1424af740_1424af740* self, uint16_t index)
{
    return (uint64_t)index * 16 + self->base;
}
}   // namespace f4m_1424af740

// @f4 0x1424af750
// BSNavmesh::GetDoorPortalForTriangle   bsnavmesh.cpp:586
namespace f4m_1424af760 {
struct Entry
{
    uint8_t unknown000[0x8];
    uint16_t unknown008;
    uint8_t unknown00a[0x6];
};

struct Container
{
    uint8_t unknown000[0x58];
    Entry* entries;
    uint8_t unknown060[0x8];
    uint32_t count;
};

Entry* BSNavmesh_GetDoorPortalForTriangle_2(Container* object, uint16_t value)
{
    uint32_t count = object->count;
    Entry* result = 0;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (result != 0)
                break;
            if (object->entries[index].unknown008 == value)
                result = object->entries + index;
            ++index;
        } while (index < count);
    }
    return result;
}
}   // namespace f4m_1424af760

// @f4 0x1424af7a0
// BSNavmesh::GetDoorPortalFromArray   bsnavmesh.cpp:603
namespace f4m_1424af7b0 {
struct Rec1424af7b0 {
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
    uint64_t base;
};

uint64_t BSNavmesh_GetDoorPortalFromArray_2(Rec1424af7b0* self, uint16_t index)
{
    return (uint64_t)index * 16 + self->base;
}
}   // namespace f4m_1424af7b0

// @f4 0x1424af7c0
// BSNavmesh::GetDoorPortalArrayIndex   bsnavmesh.cpp:612
namespace f4m_1424af7d0 {
struct Item
{
    uint8_t unknown000[0x8];
    uint16_t value;
    uint8_t unknown00a[0x6];
};

struct Object
{
    uint8_t unknown000[0x58];
    Item* items;
    uint8_t unknown060[0x8];
    uint32_t count;
};

int32_t BSNavmesh_GetDoorPortalArrayIndex(Object* object, uint16_t value)
{
    int64_t count = object->count;
    uint32_t index = 0;
    int64_t position = 0;
    if (count > 0)
    {
        Item* item = object->items;
        do
        {
            if (item->value == value)
                return index;
            ++position;
            ++index;
            ++item;
        } while (position < count);
    }
    return -1;
}
}   // namespace f4m_1424af7d0

// @f4 0x1424af800
// BSNavmesh::Write   bsnavmesh.cpp:3897
namespace f4m_1424af810 {
class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual bool WriteBytes(const void*, uint32_t) = 0;
    virtual bool WriteByte(uint8_t) = 0;
    virtual bool WriteShort(uint16_t) = 0;
    virtual bool WriteInt(uint32_t) = 0;
    virtual bool WriteVersion(uint32_t) = 0;
};

class BSNavmeshExtension {
public:
    virtual ~BSNavmeshExtension();
    virtual uint32_t GetType() const = 0;
    virtual void Write(BSPathingStreamWrite&) = 0;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap {
    uint64_t scatterTable[6];
};
class BSPathingStream {
public:
    template <class T>
    class Trait {
    public:
        static bool Write(BSPathingStreamWrite&, const T&);
    };
};

class BSNavmeshVertex {
    float position[3];
public:
    void Write(BSPathingStreamWrite&) const;
};
class BSNavmeshTriangle {
    uint32_t triangleData[6];
public:
    void Write(BSPathingStreamWrite&) const;
};
class BSNavmeshEdgeExtraInfo {
    uint32_t extraInfo[3];
public:
    void Write(BSPathingStreamWrite&) const;
};
class BSNavmeshTriangleDoorPortal {
    uint64_t portalData[2];
public:
    void Write(BSPathingStreamWrite&) const;
};
class BSNavmeshCoverEdge {
    uint16_t edgeData[4];
public:
    void Write(BSPathingStreamWrite&) const;
};
struct BSNavmeshWaypoint;
class BSNavmeshGrid {
    uint64_t gridData[34];
public:
    void Write(BSPathingStreamWrite&);
};

class BSNavmesh {
    uint64_t baseData[2];
    BSTArray<BSNavmeshVertex> vertices;
    BSTArray<BSNavmeshTriangle> triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> edgeExtraInfo;
    BSTArray<BSNavmeshTriangleDoorPortal> doorPortals;
    uint64_t portalData[3];
    BSTArray<BSNavmeshCoverEdge> coverEdges;
    BSTHashMap<uint16_t, uint16_t> coverEdgeMap;
    BSNavmeshGrid grid;
    BSNavmeshExtension* extension;
    uint64_t extensionData;
    BSTArray<BSNavmeshWaypoint> waypoints;
public:
    void Write(BSPathingStreamWrite&);
};

template <class T>
static void WriteArray(BSPathingStreamWrite& stream, const BSTArray<T>& array)
{
    const uint32_t count = array.size;
    stream.WriteInt(count);
    for (uint32_t i = 0; i < count; ++i) {
        array[i].Write(stream);
    }
}

// src: PC_PDB_2019 0x1424af810
void BSNavmesh::Write(BSPathingStreamWrite& stream)
{
    stream.WriteVersion(15);
    if (extension) {
        const uint32_t extensionType = extension->GetType();
        stream.WriteInt(extensionType);
        extension->Write(stream);
    } else {
        stream.WriteInt(0);
    }
    WriteArray(stream, vertices);
    WriteArray(stream, triangles);
    WriteArray(stream, edgeExtraInfo);
    WriteArray(stream, doorPortals);
    WriteArray(stream, coverEdges);
    BSPathingStream::Trait<BSTHashMap<uint16_t, uint16_t>>::Write(stream, coverEdgeMap);
    BSPathingStream::Trait<BSTArray<BSNavmeshWaypoint>>::Write(stream, waypoints);
    grid.Write(stream);
}
}   // namespace f4m_1424af810

// @f4 0x1424afd30
// BSNavmesh::FixupNumericIDs   bsnavmesh.cpp:3991
namespace f4m_1424afd40 {
void BSNavmeshEdgeExtraInfo_FixupNumericID(void* pChild, void* pContext);
void BSNavmeshTriangleDoorPortal_FixupNumericID(void* pChild, void* pContext);

// An entry of the first visited block; the visit is handed its second word.  src: reasoned name
struct ChildA
{
    uint32_t m_uiUnk00;     // 0x00
    uint8_t m_uiUnk04[0x08];  // 0x04
};

// An entry of the second visited block; the visited object is its first member.  src: reasoned name
struct ChildB
{
    void* m_pObject;        // 0x00
    uint8_t m_uiUnk08[0x08];  // 0x08
};

// The object refreshed before the child blocks are visited.  src: reasoned name
class VisitContext
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Refresh();  // 0x20
};

// Two child blocks and the context that visits them.  src: reasoned name
struct ChildContainer
{
    uint8_t m_uiUnk000[0x40];
    ChildA* m_pChildrenA;    // 0x40
    uint8_t m_uiUnk048[0x08];
    uint32_t m_uiCountA;     // 0x50
    ChildB* m_pChildrenB;    // 0x58
    uint8_t m_uiUnk060[0x08];
    uint32_t m_uiCountB;     // 0x68
    uint8_t m_uiUnk06C[0x1E0 - 0x6C];
    VisitContext* m_pContext;  // 0x1E0
};

// Visits every child of both blocks with the given context.  src: reasoned name
void VisitChildren(ChildContainer* pContainer, void* pContext)
{
    pContainer->m_pContext->Refresh();

    ChildA*& pChildrenA = pContainer->m_pChildrenA;
    uint32_t uiCountA = pContainer->m_uiCountA;
    for (uint32_t i = 0; i < uiCountA; ++i)
        BSNavmeshEdgeExtraInfo_FixupNumericID(&pChildrenA[i], pContext);

    ChildB*& pChildrenB = pContainer->m_pChildrenB;
    uint32_t uiCountB = pContainer->m_uiCountB;
    for (uint32_t i = 0; i < uiCountB; ++i)
        BSNavmeshTriangleDoorPortal_FixupNumericID(&pChildrenB[i], pContext);
}
}   // namespace f4m_1424afd40

// @f4 0x1424aff60
// BSNavmesh::HasPortalTriangles   bsnavmesh.cpp:2135
namespace f4m_1424aff70 {
struct BSNavmeshVertex;

struct BSNavmeshTriangle
{
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

struct BSNavmeshTriangleEdgePortal
{
    uint32_t OtherMeshID;
    uint16_t sTriangle;
    uint8_t EdgeIndex;
};

enum EDGE_EXTRA_INFO_TYPE : int;

struct BSNavmeshEdgeExtraInfo
{
    EDGE_EXTRA_INFO_TYPE eType;
    BSNavmeshTriangleEdgePortal Portal;
};

class BSNavmeshInfo
{
public:
    uint32_t NavMeshID;
};

class BSNavmesh;
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    bool HasPortalTriangles(BSNavmeshInfo const& arTargetNavmeshInfo);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
};

// src: PC_PDB_2019 0x1424aff70
bool BSNavmesh::HasPortalTriangles(BSNavmeshInfo const& arTargetNavmeshInfo)
{
    const auto GetEdgeType = [](const BSFastNavmeshEdgeHandle& handle) -> EDGE_EXTRA_INFO_TYPE
    {
        const BSNavmesh* mesh = handle.pNavMesh;
        const BSNavmeshTriangle& triangle = static_cast<const BSNavmeshTriangle*>(mesh->Triangles.data)[handle.usTriangle];
        const int edge = handle.iEdgeIndex;
        if (triangle.TriangleFlags & (1u << edge))
            return static_cast<const BSNavmeshEdgeExtraInfo*>(mesh->ExtraEdgeInfo.data)[triangle.Triangles[edge]].eType;
        return static_cast<EDGE_EXTRA_INFO_TYPE>(-1);
    };

    const auto LookupEdge = [this](uint16_t triangleIndex, int edge, const BSNavmeshTriangle& triangle)
        -> const BSNavmeshEdgeExtraInfo*
    {
        const BSNavmeshTriangle* triangles = static_cast<const BSNavmeshTriangle*>(Triangles.data);
        const BSNavmeshEdgeExtraInfo* extraEdges = static_cast<const BSNavmeshEdgeExtraInfo*>(ExtraEdgeInfo.data);
        const BSNavmeshEdgeExtraInfo* extraEdge = 0;
        if (static_cast<unsigned int>(edge) <= 2 && (triangle.TriangleFlags & (1u << static_cast<unsigned int>(edge))))
        {
            // Q14: Keep the portal index lookup separate from the flag test.
            const uint32_t index = triangles[triangleIndex].Triangles[edge];
            if (index < ExtraEdgeInfo.size)
                extraEdge = &extraEdges[index];
        }
        return extraEdge;
    };

    const int triangleCount = static_cast<uint16_t>(Triangles.size);
    const uint32_t targetNavMeshID = arTargetNavmeshInfo.NavMeshID;
    bool found = false;
    BSFastNavmeshEdgeHandle handle;
    handle.pNavMesh = this;
    for (uint16_t triangleIndex = 0; triangleIndex < triangleCount && !found; ++triangleIndex)
    {
        handle.usTriangle = triangleIndex;
        for (int edge = 0; edge < 3 && !found; ++edge)
        {
            handle.iEdgeIndex = edge;
            if (GetEdgeType(handle) != static_cast<EDGE_EXTRA_INFO_TYPE>(-1))
            {
                const BSNavmeshTriangle* triangles = static_cast<const BSNavmeshTriangle*>(Triangles.data);
                const BSNavmeshTriangle& triangle = triangles[triangleIndex];
                const BSNavmeshEdgeExtraInfo* extraEdge = LookupEdge(triangleIndex, edge, triangle);
                // A portal edge with extra data is expected to reference a valid record.
                found = extraEdge->Portal.OtherMeshID == targetNavMeshID;
            }
        }
    }
    return found;
}
}   // namespace f4m_1424aff70

// @f4 0x1424b0080
// BSNavmesh::GetVerticesForTriangles   bsnavmesh.cpp:993
namespace f4m_1424b0090 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424b0090Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(pBuffer)[index]; }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1424b0090Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        T* slot = static_cast<T*>(pBuffer) + index;
        if (slot) {
            *slot = item;
        }
    }
};

// A navmesh triangle: its three vertices and its three neighbours.  src: PC_PDB_2019 BSNavmeshTriangle
struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

// The triangles of a BSNavmesh, on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1424b0090TriangleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSNavmeshTriangle& operator[](uint32_t index) { return static_cast<BSNavmeshTriangle*>(data)[index]; }
};

// A navigation mesh.  src: PC_PDB_2019 BSNavmesh
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void GetVerticesForTriangles(const BSScrapArray<uint16_t>& arTrianglesList, BSScrapArray<uint16_t>& arReturnVertexArray);

    uint32_t refCount;
    uint64_t Vertices;
    uint64_t unk18;
    uint64_t unk20;
    Unknown1424b0090TriangleArray Triangles;
};

// src: PC_PDB_2019 0x1424b0090
// Collects the vertices of the listed triangles, each vertex once.
void BSNavmesh::GetVerticesForTriangles(const BSScrapArray<uint16_t>& arTrianglesList, BSScrapArray<uint16_t>& arReturnVertexArray)
{
    uint32_t count = arTrianglesList.size;
    for (uint32_t i = 0; i < count; ++i) {
        BSNavmeshTriangle& triangle = Triangles[arTrianglesList[i]];
        for (uint32_t j = 0; j < 3; ++j) {
            uint16_t vertex = triangle.Vertices[j];
            if (arReturnVertexArray.GetItemIndex(vertex) == (uint32_t)-1) {
                arReturnVertexArray.Add(vertex);
            }
        }
    }
}
}   // namespace f4m_1424b0090

// @f4 0x1424b01d0
// BSNavmesh::GetExtraEdgeInfoForTriangles   bsnavmesh.cpp:1014
namespace f4m_1424b01e0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown1424b01e0ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424b01e0Functor {
    const void* const* vtable;
    Unknown1424b01e0ScrapAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x1424b01e0 (BSScrapArray)
template <class T>
class BSScrapArray : public Unknown1424b01e0ScrapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(pBuffer)[index]; }

    void Add(const T& item)
    {
        Unknown1424b01e0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        new (static_cast<T*>(pBuffer) + index) T(item);
    }
};

// One triangle of a navmesh: its vertices, the triangles across its edges and its flags.
// src: PC_PDB_2019 (class BSNavmeshTriangle)
struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

// A BSTArray of triangles on the heap allocator.
class Unknown1424b01e0TriangleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSNavmeshTriangle& operator[](uint32_t index) { return static_cast<BSNavmeshTriangle*>(data)[index]; }
};

// A navigation mesh.  src: PC_PDB_2019 0x1424b01e0 (class layout)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void GetExtraEdgeInfoForTriangles(const BSScrapArray<uint16_t>& arTrianglesList, BSScrapArray<uint16_t>& arReturnInfoArray);

    uint32_t uiRefCount;
    BSTArrayHeapAllocator Vertices;
    uint32_t VerticesSize;
    Unknown1424b01e0TriangleArray Triangles;
};

// src: PC_PDB_2019 0x1424b01e0
void BSNavmesh::GetExtraEdgeInfoForTriangles(const BSScrapArray<uint16_t>& arTrianglesList, BSScrapArray<uint16_t>& arReturnInfoArray)
{
    for (uint32_t i = 0; i < arTrianglesList.size; ++i) {
        BSNavmeshTriangle& triangle = Triangles[arTrianglesList[i]];
        for (uint32_t edge = 0; edge < 3; ++edge) {
            if (triangle.TriangleFlags & (1 << edge)) {
                uint16_t edgeInfo = triangle.Triangles[edge];
                arReturnInfoArray.Add(edgeInfo);
            }
        }
    }
}
}   // namespace f4m_1424b01e0

// @f4 0x1424b0300
// BSNavmesh::FlipTriangle   bsnavmesh.cpp:1033
namespace f4m_1424b0310 {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3], Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;
};
struct BSNavmeshTriangleEdgePortal {
    unsigned otherMeshID;
    unsigned short triangle;
    unsigned char edgeIndex;
};
struct BSNavmeshEdgeExtraInfo {
    unsigned type;
    BSNavmeshTriangleEdgePortal portal;
};
struct BSNavmeshVertex;
extern unsigned NAVMESH_COVER_HAS_COVER_MASK;

class BSNavmesh;
struct TriangleLocation {
    BSNavmesh *mesh;
    unsigned short triangle;
};
struct EdgeLocation {
    TriangleLocation location;
    int index;
};
class BSNavmesh {
  public:
    virtual ~BSNavmesh();
    virtual unsigned QNavmeshID() const = 0;
    unsigned refCount;
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    bool BSNavmesh_GetMatchingEdge(unsigned short, int, BSNavmesh *&, unsigned short &, int &);
    unsigned short BSNavmesh_GetCoverIndexForEdge(unsigned short, int);
    void BSNavmesh_RemoveCoverFromTriangle(unsigned short);
    void BSNavmesh_AddCoverToEdge(unsigned short, int, unsigned short);
    BSNavmeshEdgeExtraInfo *FindOtherEdge(unsigned short aiTriIndex, int edge) {
        EdgeLocation otherEdge;
        BSNavmesh_GetMatchingEdge(aiTriIndex, edge, otherEdge.location.mesh, otherEdge.location.triangle,
                      otherEdge.index);
        if (!otherEdge.location.mesh || static_cast<unsigned>(otherEdge.index) > 2)
            return 0;
        if (!(otherEdge.location.mesh->Triangles[otherEdge.location.triangle].TriangleFlags &
              (1u << otherEdge.index)))
            return 0;
        unsigned index = otherEdge.location.mesh->Triangles[otherEdge.location.triangle]
                             .Triangles[otherEdge.index];
        return index < otherEdge.location.mesh->ExtraEdgeInfo.size
                   ? &otherEdge.location.mesh->ExtraEdgeInfo[index]
                   : 0;
    }
    void FlipTriangle(unsigned short aiTriIndex);
};

// src: PC_PDB_2019 0x1424b0310
void BSNavmesh::FlipTriangle(unsigned short aiTriIndex) {
    BSNavmeshTriangle &tri = Triangles[aiTriIndex];
    unsigned short vertex = tri.Vertices[1];
    tri.Vertices[1] = tri.Vertices[0];
    tri.Vertices[0] = vertex;
    bool first = (tri.TriangleFlags & 1) != 0;
    bool second = (tri.TriangleFlags & 2) != 0;
    if (first) {
        BSNavmeshEdgeExtraInfo *info = FindOtherEdge(aiTriIndex, 0);
        if (info) {
            info->portal.otherMeshID = QNavmeshID();
            info->portal.triangle = aiTriIndex;
            info->portal.edgeIndex = 1;
        }
    }
    if (second) {
        BSNavmeshEdgeExtraInfo *info = FindOtherEdge(aiTriIndex, 1);
        if (info) {
            info->portal.otherMeshID = QNavmeshID();
            info->portal.triangle = aiTriIndex;
            info->portal.edgeIndex = 0;
        }
    }
    unsigned short other = tri.Triangles[1];
    tri.Triangles[1] = tri.Triangles[0];
    if (first)
        tri.TriangleFlags |= 2;
    else
        tri.TriangleFlags &= ~2u;
    tri.Triangles[0] = other;
    if (second)
        tri.TriangleFlags |= 1;
    else
        tri.TriangleFlags &= ~1u;
    if ((tri.TriangleFlags & NAVMESH_COVER_HAS_COVER_MASK) > 0u) {
        unsigned short uscoverEdgeIndexArray[3];
        uscoverEdgeIndexArray[0] = BSNavmesh_GetCoverIndexForEdge(aiTriIndex, 0);
        uscoverEdgeIndexArray[1] = BSNavmesh_GetCoverIndexForEdge(aiTriIndex, 1);
        uscoverEdgeIndexArray[2] = BSNavmesh_GetCoverIndexForEdge(aiTriIndex, 2);
        BSNavmesh_RemoveCoverFromTriangle(aiTriIndex);
        for (unsigned edge = 0; edge < 3; ++edge) {
            if (uscoverEdgeIndexArray[edge] != 0xffff)
                BSNavmesh_AddCoverToEdge(aiTriIndex, edge < 2 ? !edge : edge, uscoverEdgeIndexArray[edge]);
        }
    }
}
}   // namespace f4m_1424b0310

// @f4 0x1424b0820
// BSNavmesh::ComputeGeometricBounds   bsnavmesh.cpp:1154
namespace f4m_1424b0830 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
};

struct BSNavmeshVertex {
    NiPoint3 location;
};
struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short triangles[3];
    unsigned short extraInfo;
    unsigned short flags;
    unsigned char pad[8];
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    unsigned int GetTriangleCount() const { return Triangles.size; }
    const BSNavmeshTriangle& GetTriangle(unsigned short aTriangle) const { return Triangles[aTriangle]; }
    const NiPoint3& GetVertexLocation(unsigned short aVertex) const { return Vertices[aVertex].location; }
    bool ComputeGeometricBounds(NiPoint3& arRetMin, NiPoint3& arRetMax);
};

// src: PC_PDB_2019 0x1424b0830
bool BSNavmesh::ComputeGeometricBounds(NiPoint3& arRetMin, NiPoint3& arRetMax) {
    if (GetTriangleCount()) {
        NiPoint3 max = GetVertexLocation(GetTriangle(0).vertices[0]);
        NiPoint3 min = max;
        for (unsigned int i = 0; i < GetTriangleCount(); ++i) {
            const BSNavmeshTriangle& tri = GetTriangle((unsigned short)i);
            for (int j = 0; j < 3; ++j) {
                NiPoint3 v = GetVertexLocation(tri.vertices[j]);
                if (!(v.x >= min.x)) min.x = v.x;
                if (!(v.y >= min.y)) min.y = v.y;
                if (!(v.z >= min.z)) min.z = v.z;
                if (v.x > max.x) max.x = v.x;
                if (v.y > max.y) max.y = v.y;
                if (v.z > max.z) max.z = v.z;
            }
        }
        arRetMin = min;
        arRetMax = max;
        return true;
    }
    return false;
}
}   // namespace f4m_1424b0830

// @f4 0x1424b1d20
// BSNavmesh::GetNormal   bsnavmesh.cpp:1973
namespace f4m_1424b1d30 {
extern "C" const __m128 DirectX_g_XMMask3;  // Mask for the three spatial lanes.
extern "C" const __m128 DirectX_g_XMInfinity;  // Positive infinity in every lane.

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3& operator-=(const NiPoint3& other)
    {
        z -= other.z;
        y -= other.y;
        x -= other.x;
        return *this;
    }

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    explicit NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}

    NiPoint3A Cross(const NiPoint3A& other) const
    {
        const __m128 right = _mm_load_ps(&other.x);
        const __m128 left = _mm_load_ps(&x);
        const __m128 leftYZX = _mm_shuffle_ps(left, left, _MM_SHUFFLE(3, 0, 2, 1));
        const __m128 rightZXY = _mm_shuffle_ps(right, right, _MM_SHUFFLE(3, 1, 0, 2));
        const __m128 leftProduct = _mm_mul_ps(leftYZX, rightZXY);
        const __m128 leftZXY = _mm_shuffle_ps(leftYZX, leftYZX, _MM_SHUFFLE(3, 0, 2, 1));
        const __m128 rightYZX = _mm_shuffle_ps(rightZXY, rightZXY, _MM_SHUFFLE(3, 1, 0, 2));
        const __m128 cross = _mm_sub_ps(leftProduct, _mm_mul_ps(leftZXY, rightYZX));
        return NiPoint3A(_mm_and_ps(cross, DirectX_g_XMMask3));
    }

    void Unitize()
    {
        const __m128 vector = _mm_load_ps(&x);
        const __m128 length = _mm_sqrt_ps(DirectX::XMVector3Dot(vector, vector));
        const __m128 normal = _mm_div_ps(vector, length);
        const __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
        const __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
        _mm_store_ps(&x, _mm_and_ps(_mm_and_ps(normal, nonzero), finite));
    }

private:
    explicit NiPoint3A(__m128 value)
    {
        _mm_store_ps(&x, value);
    }
    float w;
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t adjacentTriangles[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;
};

struct BSNavmeshVertex : NiPoint3 {};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct BSIntrusiveRefCounted {
    long refCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    NiPoint3 GetNormal(uint16_t triangleIndex) const;

private:
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> triangles;
};

// src: PC_PDB_2019 0x1424b1d30
NiPoint3 BSNavmesh::GetNormal(uint16_t triangleIndex) const
{
    const BSNavmeshVertex* points = static_cast<const BSNavmeshVertex*>(vertices.data);
    const BSNavmeshTriangle* triangleData = static_cast<const BSNavmeshTriangle*>(triangles.data);
    const BSNavmeshTriangle& triangle = triangleData[triangleIndex];
    const BSNavmeshVertex& origin = points[triangle.vertices[0]];
    const NiPoint3 second = points[triangle.vertices[1]];
    const BSNavmeshVertex& third = points[triangle.vertices[2]];
    NiPoint3A firstEdge(second);
    firstEdge -= origin;
    const NiPoint3A secondEdge(third - origin);
    NiPoint3A normal = firstEdge.Cross(secondEdge);
    normal.Unitize();
    return normal;
}
}   // namespace f4m_1424b1d30

// @f4 0x1424b1e60
// BSNavmesh::GetCircumCenter   bsnavmesh.cpp:1988
namespace f4m_1424b1e70 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    float x, y, z;
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    float height;
    uint32_t traversalFlags;
    uint8_t flags;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

struct BSIntrusiveRefCounted {
    long refCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    NiPoint3 GetCircumCenter(uint16_t triangleIndex) const;

private:
    BSTArray<NiPoint3> vertices;
    BSTArray<BSNavmeshTriangle> triangles;
};

// src: PC_PDB_2019 0x1424b1e70
NiPoint3 BSNavmesh::GetCircumCenter(uint16_t triangleIndex) const
{
    const BSNavmeshTriangle& triangle = triangles[triangleIndex];
    const NiPoint3 a = vertices[triangle.vertices[0]];
    const NiPoint3 b = vertices[triangle.vertices[1]];
    const NiPoint3 c = vertices[triangle.vertices[2]];
    const float bx = b.x - a.x;
    const float by = b.y - a.y;
    const float cx = c.x - a.x;
    const float cy = c.y - a.y;
    const float bLength = by * by + bx * bx;
    const float cLength = cy * cy + cx * cx;
    const float reciprocal = 0.5f / (cy * bx - cx * by);
    float z = c.z;
    if (a.z >= b.z && a.z >= c.z)
        z = a.z;
    else if (b.z >= c.z)
        z = b.z;
    return NiPoint3(a.x - (cLength * by - bLength * cy) * reciprocal,
        (cLength * bx - bLength * cx) * reciprocal + a.y, z);
}
}   // namespace f4m_1424b1e70

// @f4 0x1424b2000
// BSNavmesh::GetCircumCenter2D   bsnavmesh.cpp:2038
namespace f4m_1424b2010 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;
    float y;
    float z;
};

struct BSNavmeshVertex {
    NiPoint3 location;
};

struct BSNavmeshTriangle {
    uint16_t vertexIndices[3];
    uint8_t remainingFields[18];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    void GetCircumCenter2D(unsigned short triangleIndex, NiPoint3& center) const;

private:
    uint32_t refCount;
    BSTArray<BSNavmeshVertex> vertices;
    BSTArray<BSNavmeshTriangle> triangles;
};

// src: PC_PDB_2019 0x1424b2010
void BSNavmesh::GetCircumCenter2D(unsigned short triangleIndex, NiPoint3& center) const {
    const BSNavmeshTriangle& triangle = triangles[triangleIndex];
    const NiPoint3 first = vertices[triangle.vertexIndices[0]].location;
    const NiPoint3 second = vertices[triangle.vertexIndices[1]].location;
    const NiPoint3 third = vertices[triangle.vertexIndices[2]].location;

    const float dx1 = second.x - first.x;
    const float dy1 = second.y - first.y;
    const float dx2 = third.x - first.x;
    const float dy2 = third.y - first.y;
    const float length1Squared = dy1 * dy1 + dx1 * dx1;
    const float length2Squared = dy2 * dy2 + dx2 * dx2;

    center.z = 0.0f;
    const float determinant = dy2 * dx1 - dx2 * dy1;
    const float scale = 0.5f / determinant;
    const float xNumerator = length2Squared * dy1 - length1Squared * dy2;
    const float yNumerator = length2Squared * dx1 - length1Squared * dx2;
    center.x = first.x - xNumerator * scale;
    center.y = yNumerator * scale + first.y;
}
}   // namespace f4m_1424b2010

// @f4 0x1424b26a0
// BSNavmesh::FindTriangleForLocation   bsnavmesh.cpp:1591
namespace f4m_1424b26b0 {
struct Holder1424b26b0 {
    uint64_t pad00;
    uint8_t member[8];   // 08
};
extern Holder1424b26b0* DAT_1458ceb18;
uint16_t BSNavmesh_FindTriangleForLocation(void* a, void* b, void* c, void* out);

uint16_t BSNavmesh_FindTriangleForLocation_2(void* a, void* b)
{
    uint64_t out;
    return BSNavmesh_FindTriangleForLocation(a, b, DAT_1458ceb18->member, &out);
}
}   // namespace f4m_1424b26b0

// @f4 0x1424b26d0
// BSNavmesh::FindTriangleForLocation   bsnavmesh.cpp:1657
namespace f4m_1424b26e0 {
void BSNavmesh_FindTriangleForLocation(void* apA, void* apB, void* apC, void* apOut);

void BSNavmesh_FindTriangleForLocation_3(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	BSNavmesh_FindTriangleForLocation(apA, apB, apC, acBuffer);
}
}   // namespace f4m_1424b26e0

// @f4 0x1424b2880
// BSNavmesh::FindClosestTriangleForLocation   bsnavmesh.cpp:1670
namespace f4m_1424b2890 {
extern unsigned __int64 DAT_1458ceb18;
void BSNavmesh_FindClosestTriangleForLocation(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSNavmesh_FindClosestTriangleForLocation_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	BSNavmesh_FindClosestTriangleForLocation(auiArg0, auiArg1, DAT_1458ceb18 + 8, auiArg2, auiArg3, auiArg4);
}
}   // namespace f4m_1424b2890

// @f4 0x1424b3110
// BSNavmesh::IsPointInsideNavmesh   bsnavmesh.cpp:2159
namespace f4m_1424b3120 {
// The global owner of the queried object.  src: reasoned name
extern "C" void* DAT_1458ceb18;

// Queries the object for its identifier.  src: reasoned name
extern "C" unsigned short BSNavmesh_FindTriangleForLocation(void* a1, void* a2, void* a3, void* aOut);

// Reports whether the object has a valid identifier.
// src: reasoned name
bool BSNavmesh_IsPointInsideNavmesh(void* a1, void* a2)
{
    unsigned short local;
    unsigned short id = BSNavmesh_FindTriangleForLocation(a1, a2, (char*)DAT_1458ceb18 + 8, &local);
    return id != 0xFFFF;
}
}   // namespace f4m_1424b3120

// @f4 0x1424b3140
// BSNavmesh::IsPointInsideNavmesh   bsnavmesh.cpp:2169
namespace f4m_1424b3150 {
uint16_t BSNavmesh_FindTriangleForLocation(void* a, void* b, void* c, void* out);

bool BSNavmesh_IsPointInsideNavmesh_2(void* a, void* b, void* c)
{
    uint64_t out;
    return BSNavmesh_FindTriangleForLocation(a, b, c, &out) != 0xffff;
}
}   // namespace f4m_1424b3150

// @f4 0x1424b3170
// BSNavmesh::IsPointInsideTriangle   bsnavmesh.cpp:2270
namespace f4m_1424b3180 {
extern unsigned __int64 DAT_1458ceb18;
void BSNavmesh_IsPointInsideTriangle(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSNavmesh_IsPointInsideTriangle_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSNavmesh_IsPointInsideTriangle(auiArg0, auiArg1, auiArg2, DAT_1458ceb18 + 8, auiArg3);
}
}   // namespace f4m_1424b3180

// @f4 0x1424b31a0
// BSNavmesh::IsPointInsideTriangle   bsnavmesh.cpp:2282
namespace f4m_1424b31b0 {
// src: PC_PDB_2019 0x1424b31b0

class NiPoint3 {
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
	NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct BSNavmeshTriangle {
	unsigned short Vertex0;
	unsigned short Vertex1;
	unsigned short Vertex2;
	unsigned short Triangle0;
	unsigned short Triangle1;
	unsigned short Triangle2;
	float fHeight;
	unsigned int TriangleFlags;
	unsigned char ucTraversalFlags;
};

struct NavVertexAllocator {
	NiPoint3* data;
	unsigned int capacity;
};

struct NavVertexArray : NavVertexAllocator {
	unsigned int size;
};

struct NavTriangleAllocator {
	BSNavmeshTriangle* data;
	unsigned int capacity;
};

struct NavTriangleArray : NavTriangleAllocator {
	unsigned int size;
};

class BSNavmesh;

class FindTriangleForLocationFilter {
public:
	virtual void Reserved00();
	virtual bool Accept(const NiPoint3& arLocation, const BSNavmesh& arNavmesh, unsigned short asTriangleIndex, const NiPoint3& arAdjusted);
};

class BSNavmeshMath {
public:
	static bool IsPointInsideTriangle(const NiPoint3& arP0, const NiPoint3& arP1, const NiPoint3& arP2,
	                                  const NiPoint3& arPoint, float& arfRetZDiff, float afEpsilon0, float afEpsilon1);
};

class BSNavmesh {
public:
	void* vtable;
	int refCount;
	NavVertexArray Vertices;
	NavTriangleArray Triangles;

	bool IsPointInsideTriangle(unsigned short asTriangleIndex, const NiPoint3& arLocation,
	                           FindTriangleForLocationFilter& arFilter, float& arfRetZDiff) const;
};

bool BSNavmesh::IsPointInsideTriangle(unsigned short asTriangleIndex, const NiPoint3& arLocation,
                                      FindTriangleForLocationFilter& arFilter, float& arfRetZDiff) const
{
	const BSNavmeshTriangle& kTriangle = Triangles.data[asTriangleIndex];
	unsigned short usV0 = kTriangle.Vertex0;
	unsigned short usV1 = kTriangle.Vertex1;
	unsigned short usV2 = kTriangle.Vertex2;
	NiPoint3 kP0 = Vertices.data[usV0];
	NiPoint3 kP1 = Vertices.data[usV1];
	NiPoint3 kP2 = Vertices.data[usV2];
	float fZDiff = FLT_MAX;
	bool bResult = false;
	if (BSNavmeshMath::IsPointInsideTriangle(kP0, kP1, kP2, arLocation, fZDiff, FLT_MAX, FLT_MAX)) {
		float fRetZDiff;
		if (fZDiff > kTriangle.fHeight) {
			fRetZDiff = fZDiff - kTriangle.fHeight;
		} else {
			fRetZDiff = 0.0f;
			if (!(fZDiff >= 0.0f)) {
				fRetZDiff = fZDiff;
			}
		}
		arfRetZDiff = fRetZDiff;
		NiPoint3 kAdjusted;
		kAdjusted.x = arLocation.x;
		kAdjusted.y = arLocation.y;
		kAdjusted.z = arLocation.z - fZDiff;
		bResult = arFilter.Accept(arLocation, *this, asTriangleIndex, kAdjusted);
	}
	return bResult;
}
}   // namespace f4m_1424b31b0

// @f4 0x1424b34c0
// BSNavmesh::ComputeNavMeshZForLocation   bsnavmesh.cpp:2374
namespace f4m_1424b34d0 {
struct FindTriangleForLocationFilterCheckDeltaZ {
  virtual void Check();
  float x;
  float z;
};

void BSNavmesh_ComputeNavMeshZForLocation(void *object, void *location,
                   FindTriangleForLocationFilterCheckDeltaZ *filter,
                   void *extra);

void BSNavmesh_ComputeNavMeshZForLocation_2(void *object, void *location, float x, float z,
                   void *extra) {
  FindTriangleForLocationFilterCheckDeltaZ filter;
  filter.x = x;
  filter.z = z;
  BSNavmesh_ComputeNavMeshZForLocation(object, location, &filter, extra);
}
}   // namespace f4m_1424b34d0

// @f4 0x1424b3500
// BSNavmesh::ComputeNavMeshZForLocation   bsnavmesh.cpp:2386
namespace f4m_1424b3510 {
// A point or direction in world space.
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x;
    float y;
    float z;
};

// One triangle of the mesh: the indices of its three corners.
struct MeshTriangle {
    uint16_t vertices[3];
    uint16_t unk06;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
};

// A BSTArray of triangle indices on the heap allocator.
struct TriangleIndexArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The spatial lookup that returns the triangles near a point.
struct TriangleGrid {
    void* unk00;
};

// A triangle mesh with a lookup grid.
struct TriangleMesh {
    void* unk00;
    void* unk08;
    NiPoint3* vertices;
    void* unk18;
    void* unk20;
    MeshTriangle* triangles;
    char unk30[0xD0 - 0x30];
    TriangleGrid grid;
};

// Decides whether a hit on a triangle is accepted.
class TriangleHitFilter {
public:
    virtual void Unk_00();
    virtual bool Accept(const NiPoint3* point, TriangleMesh* mesh, uint16_t triangle, NiPoint3* hitPoint);
};

void BSNavmeshGrid_GetTriangleData(TriangleGrid* grid, const NiPoint3* point, TriangleIndexArray** triangles);
bool BSNavmeshMath_IsPointInsideTriangle(const NiPoint3* corner0, const NiPoint3* corner1, const NiPoint3* corner2, const NiPoint3* point,
                   float* distance, float tolerance, float maxDistance);

bool BSNavmesh_ComputeNavMeshZForLocation(TriangleMesh* mesh, const NiPoint3* point, TriangleHitFilter* filter, float* height)
{
    bool hit = false;
    TriangleIndexArray* triangles = 0;
    BSNavmeshGrid_GetTriangleData(&mesh->grid, point, &triangles);
    if (triangles) {
        float distance = 0.0f;
        uint32_t count = triangles->base.size;
        for (uint32_t i = 0; i < count && !hit; ++i) {
            uint16_t index = static_cast<uint16_t*>(triangles->allocator.data)[i];
            const MeshTriangle& triangle = mesh->triangles[index];
            const NiPoint3& vertex0 = mesh->vertices[triangle.vertices[0]];
            NiPoint3 corner0;
            corner0.x = vertex0.x;
            corner0.y = vertex0.y;
            corner0.z = vertex0.z;
            const NiPoint3& vertex1 = mesh->vertices[triangle.vertices[1]];
            NiPoint3 corner1;
            corner1.x = vertex1.x;
            corner1.y = vertex1.y;
            corner1.z = vertex1.z;
            const NiPoint3& vertex2 = mesh->vertices[triangle.vertices[2]];
            NiPoint3 corner2;
            corner2.x = vertex2.x;
            corner2.y = vertex2.y;
            corner2.z = vertex2.z;
            hit = BSNavmeshMath_IsPointInsideTriangle(&corner0, &corner1, &corner2, point, &distance, FLT_MAX, FLT_MAX);
            if (hit) {
                NiPoint3 hitPoint;
                hitPoint.x = point->x;
                hitPoint.y = point->y;
                hitPoint.z = point->z - distance;
                hit = filter->Accept(point, mesh, index, &hitPoint);
                if (hit)
                    *height = hitPoint.z;
            }
        }
    }
    return hit;
}
}   // namespace f4m_1424b3510

// @f4 0x1424b40d0
// BSNavmesh::BuildEdgeList   bsnavmesh.cpp:2177
namespace f4m_1424b40e0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1424b40e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray.  src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }

    void Add(const T& item)
    {
        Unknown1424b40e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};

// An edge between two navmesh vertices.  src: PC_PDB_2019 (layout)
struct BSNavmeshEdge {
    bool operator==(const BSNavmeshEdge& other) const
    {
        return (Vertices[0] == other.Vertices[0] && Vertices[1] == other.Vertices[1])
            || (Vertices[0] == other.Vertices[1] && Vertices[1] == other.Vertices[0]);
    }

    uint16_t Vertices[2];
};

// A navmesh triangle.  src: PC_PDB_2019 (layout)
struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

struct BSNavmeshVertex;

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted {
    uint32_t uiRefCount;
};

// A navmesh.  src: PC_PDB_2019 (layout, up to the triangles)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void BuildEdgeList(BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator>* apReturnArray);

    BSIntrusiveRefCounted refCounted;
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// Adds every edge of every triangle to the array, once whichever its direction.
// src: PC_PDB_2019 0x1424b40e0
void BSNavmesh::BuildEdgeList(BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator>* apReturnArray)
{
    for (uint32_t i = 0; i < Triangles.size; ++i) {
        BSNavmeshTriangle& triangle = Triangles[i];
        BSNavmeshEdge newEdges[3];
        newEdges[0].Vertices[0] = triangle.Vertices[0];
        newEdges[0].Vertices[1] = triangle.Vertices[1];
        newEdges[1].Vertices[0] = triangle.Vertices[1];
        newEdges[1].Vertices[1] = triangle.Vertices[2];
        newEdges[2].Vertices[0] = triangle.Vertices[2];
        newEdges[2].Vertices[1] = triangle.Vertices[0];
        for (uint32_t j = 0; j < 3; ++j) {
            bool found = false;
            for (uint32_t k = 0; k < apReturnArray->size; ++k) {
                BSNavmeshEdge edge = (*apReturnArray)[k];
                if (edge == newEdges[j]) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                apReturnArray->Add(newEdges[j]);
            }
        }
    }
}
}   // namespace f4m_1424b40e0

// @f4 0x1424b4520
// BSNavmesh::FindInterectingEdge   bsnavmesh.cpp:2588
namespace f4m_1424b4530 {
class NiPoint2 {
public:
  float x, y;
  NiPoint2() {}
  NiPoint2(float fX, float fY) : x(fX), y(fY) {}
  NiPoint2 &operator=(const NiPoint2 &p) {
    x = p.x;
    y = p.y;
    return *this;
  }
  NiPoint2 &operator-=(const NiPoint2 &other) {
    x -= other.x;
    y -= other.y;
    return *this;
  }
  NiPoint2 operator-(const NiPoint2 &rhs) const {
    NiPoint2 copy(*this);
    copy -= rhs;
    return copy;
  }
};
typedef NiPoint3 BSNavmeshVertex;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short triangles[3];
  float height;
  unsigned triangleFlags;
  char traversalFlags[4];
};
template <class T> struct NavArray {
  T *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
  unsigned pad2;
  T &operator[](unsigned i) const { return data[i]; }
};

extern bool BSNavmeshMath_Find2DIntersection(const NiPoint2 &aSegment1Start,
                          const NiPoint2 &aSegment1End,
                          const NiPoint2 &aSegment2Start,
                          const NiPoint2 &aSegment2End,
                          NiPoint2 *apReturnIntersection);

class BSNavmesh {
public:
  char header[0x10];
  NavArray<BSNavmeshVertex> Vertices;
  NavArray<BSNavmeshTriangle> Triangles;
  int FindInterectingEdge(unsigned short ausTri, int aIgnoreEdge,
                          const NiPoint2 &aStartPoint,
                          const NiPoint2 &aEndPoint,
                          NiPoint2 *apReturnIntersection);
};

// src: PC_PDB_2019 0x1424b4530
int BSNavmesh::FindInterectingEdge(unsigned short ausTri, int aIgnoreEdge,
                                   const NiPoint2 &aStartPoint,
                                   const NiPoint2 &aEndPoint,
                                   NiPoint2 *apReturnIntersection) {
  NiPoint2 edgeVerts2D[3];
  for (int i = 0; i < 3; ++i) {
    const BSNavmeshVertex &vert = Vertices[Triangles[ausTri].vertices[i]];
    edgeVerts2D[i] = NiPoint2(vert.x, vert.y);
  }
  int iEdge = -1;
  for (int i = 0; i < 3 && iEdge == -1; ++i) {
    int iNext = (i + 1) % 3;
    if (i != aIgnoreEdge &&
        BSNavmeshMath_Find2DIntersection(edgeVerts2D[i], edgeVerts2D[iNext], aStartPoint,
                      aEndPoint, apReturnIntersection)) {
      NiPoint2 vec = aEndPoint - aStartPoint;
      NiPoint2 edgeVec = edgeVerts2D[iNext] - edgeVerts2D[i];
      if (vec.x * edgeVec.y - vec.y * edgeVec.x > 0.0f)
        iEdge = i;
    }
  }
  return iEdge;
}
}   // namespace f4m_1424b4530

// @f4 0x1424b5170
// BSNavmesh::FindSphereIntersectingEdge   bsnavmesh.cpp:2912
namespace f4m_1424b5180 {
struct CirclePoint {
  float x, y, z;
  CirclePoint() {}
  CirclePoint &operator=(const CirclePoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  CirclePoint(const CirclePoint &p) : x(p.x), y(p.y), z(p.z) {}
};
struct FlatCircle {
  CirclePoint center;
  float radius;
};
struct CircleSegment {
  CirclePoint start, end;
  CircleSegment(const CirclePoint &a, const CirclePoint &b)
      : start(a), end(b) {}
};

enum IntersectionKind {
  NoContact,
  SecondOnly,
  FirstOnly,
  Tangent,
  TwoCrossings,
  Enclosed
};
enum SegmentLocation { Unclassified, Interior, Endpoint };

struct NavXY {
  float x, y;
  NavXY &operator=(const NavXY &rhs) {
    x = rhs.x;
    y = rhs.y;
    return *this;
  }
};
struct CircleContact {
  SegmentLocation location;
  NavXY point;
  float fraction;
};

struct CircleIntersections {
  IntersectionKind kind;
  CircleContact contacts[2];
};

struct NavTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  float height;
  unsigned flags;
  signed char traversal;
};

template <class T> struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned index) const {
    return static_cast<const T *>(data)[index];
  }
};

struct NavMeshGeometry {
  void *vtable;
  unsigned referenceCount;
  NavArray<CirclePoint> vertices;
  NavArray<NavTriangle> triangles;
};

extern bool BSNavmeshMath_CircleSegmentIntersection(const FlatCircle &, const CircleSegment &,
                          CircleIntersections &);
extern float BSRandom_Float(float low, float high);

struct NavCrossing {
  int found, edge;
  NavXY point;
};

struct EdgeContact {
  int edge;
  NavXY point;
  NavXY start;
  int direction;
  void assign(int index, const NavXY &hit, const NavXY &origin, int ordering) {
    edge = index;
    point = hit;
    start = origin;
    direction = ordering;
  }
};
extern int IntersectionCompareFunction_f(const void *, const void *);

void BSNavmesh_FindSphereIntersectingEdge(const NavMeshGeometry &mesh, NavCrossing &out,
                   unsigned short face, const NavXY &start, int direction,
                   FlatCircle &circle) {
  out.found = 0;
  CirclePoint corners[3];
  for (int i = 0; i < 3; ++i)
    corners[i] = mesh.vertices[mesh.triangles[face].vertices[i]];
  EdgeContact contacts[6];
  unsigned count = 0;
  for (int edge = 0; edge < 3; ++edge) {
    CircleSegment segment(corners[edge], corners[(edge + 1) % 3]);
    CircleIntersections hits;
    BSNavmeshMath_CircleSegmentIntersection(circle, segment, hits);
    switch (hits.kind) {
    case TwoCrossings:
      contacts[count++].assign(edge, hits.contacts[1].point, start, direction);
      // Fall through to record the first contact as well.
    case SecondOnly:
    case FirstOnly:
      contacts[count++].assign(edge, hits.contacts[0].point, start, direction);
      break;
    case Tangent:
      circle.radius += BSRandom_Float(-0.1f, 0.1f);
      --edge;
      break;
    }
  }
  if (count) {
    qsort(contacts, count, sizeof(EdgeContact), IntersectionCompareFunction_f);
    const EdgeContact &hit = direction ? contacts[count - 1] : contacts[0];
    out.found = 1;
    out.point = hit.point;
    out.edge = hit.edge;
  }
}
}   // namespace f4m_1424b5180

// @f4 0x1424b5440
// BSNavmesh::DoesSegmentCrossEdge   bsnavmesh.cpp:2998
namespace f4m_1424b5450 {
class NiPoint2
{
public:
    NiPoint2(float aX, float aY) : x(aX), y(aY) {}
    float x;
    float y;
};

struct BSNavmeshVertex
{
    float x, y, z;
};

struct BSNavmeshTriangle
{
    uint16_t vertices[3];  // Three corner indices; field name inferred.
    uint16_t edges[3];     // Three neighbor indices; field name inferred.
    float uiUnknown0C;      // meaning unknown
    uint32_t uiUnknown10;   // meaning unknown
    uint8_t uiUnknown14;   // meaning unknown
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

struct BSIntrusiveRefCounted
{
    uint32_t uiRefCount;
};

struct BSNavmeshEdge
{
    uint16_t first, second;  // Endpoint names inferred.
    BSNavmeshEdge() {}
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;

    BSNavmeshEdge GetEdge(unsigned short aiTriangle, int aiEdge)
    {
        BSNavmeshEdge edge;
        edge.first = Triangles[aiTriangle].vertices[static_cast<unsigned int>(aiEdge)];
        edge.second = Triangles[aiTriangle].vertices[static_cast<unsigned int>((aiEdge + 1) % 3)];
        return edge;
    }

    bool DoesSegmentCrossEdge(unsigned short aiTriangle, int aiEdge,
        const NiPoint2& aSegmentStart, const NiPoint2& aSegmentEnd);
};

class BSNavmeshMath
{
public:
    static bool Find2DIntersection(const NiPoint2&, const NiPoint2&,
        const NiPoint2&, const NiPoint2&);
};

// src: PC_PDB_2019 0x1424b5450
bool BSNavmesh::DoesSegmentCrossEdge(unsigned short aiTriangle, int aiEdge,
    const NiPoint2& aSegmentStart, const NiPoint2& aSegmentEnd)
{
    const BSNavmeshEdge edge = GetEdge(aiTriangle, aiEdge);
    const BSNavmeshVertex& start = Vertices[edge.first];
    const BSNavmeshVertex& end = Vertices[edge.second];
    NiPoint2 vert1(start.x, start.y);
    NiPoint2 vert2(end.x, end.y);
    return BSNavmeshMath::Find2DIntersection(vert1, vert2, aSegmentStart, aSegmentEnd);
}
}   // namespace f4m_1424b5450

// @f4 0x1424b5500
// BSNavmesh::AddObstacle   bsnavmesh.cpp:3255
namespace f4m_1424b5510 {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSlot {
    uint32_t old;
    explicit ContextSlot(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
};

struct Work {
    uint8_t body[0x30];
};

void BSNavmeshObstacleCutter_ctor(Work* w);
bool BSNavmeshObstacleCutter_CutNavmesh(Work* w, void* a, void* b, bool x, bool y);
void BSNavmeshObstacleCutter_dtor(Work* w);

bool BSNavmesh_AddObstacle(void* a, void* b)
{
    ContextSlot context(0x48);
    Work w;
    BSNavmeshObstacleCutter_ctor(&w);
    bool ok = BSNavmeshObstacleCutter_CutNavmesh(&w, a, b, true, true);
    BSNavmeshObstacleCutter_dtor(&w);
    context.Restore();
    return ok;
}
}   // namespace f4m_1424b5510

// @f4 0x1424b59f0
// BSNavmesh::ClearAllClosedDoors   bsnavmesh.cpp:3516
namespace f4m_1424b5a00 {
class DoorReference {
public:
    virtual ~DoorReference();
    volatile long references;
};
struct BSNavmeshClosedDoorInfo {
    DoorReference* door;
    unsigned long long triangles;
    ~BSNavmeshClosedDoorInfo() {
        DoorReference* ref = door;
        if (ref && _InterlockedDecrement(&ref->references) == 0) delete ref;
    }
};
struct BSNavmeshTriangle {
    unsigned short vertexIndices[3], adjacentTriangles[3];
    unsigned edgeData, traversalData;
    unsigned char flags;
};
template<class T> struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* items() { return static_cast<T*>(data); }
    void clear() {
        T* it = items();
        if (it) {
            if (size) { size_t remaining = size; do { it->~T(); ++it; } while (--remaining); }
            Deallocate();
            size = 0;
        }
    }
};
class BSNavmesh {
public:
    void* methods;
    unsigned long long refState;
    NavArray<void*> Vertices;
    NavArray<BSNavmeshTriangle> Triangles;
    NavArray<void*> ExtraEdgeInfo;
    NavArray<void*> DoorPortals;
    NavArray<BSNavmeshClosedDoorInfo> ClosedDoors;
    void ClearAllClosedDoors();
};
// src: PC_PDB_2019 0x1424b5a00
void BSNavmesh::ClearAllClosedDoors() {
    const unsigned short count = static_cast<unsigned short>(Triangles.size);
    for (unsigned short index = 0; index < count; ++index)
        Triangles.items()[index].flags &= ~8;
    ClosedDoors.clear();
}
}   // namespace f4m_1424b5a00

// @f4 0x1424b6270
// BSNavmesh::GetOverlappedTriangleList   bsnavmesh.cpp:3238
namespace f4m_1424b6280 {
void BSNavmesh_GetOverlappedTriangleList_Priv();

void BSNavmesh_GetOverlappedTriangleList(void)
{
    BSNavmesh_GetOverlappedTriangleList_Priv();
    return;
}
}   // namespace f4m_1424b6280

// @f4 0x1424b6410
// BSNavmesh::GetUndoDataIndexForObstacle   bsnavmesh.cpp:3407
namespace f4m_1424b6420 {
struct Entry
{
    uint8_t unknown000[0x18];
    void* value;
};

struct SearchList
{
    uint8_t unknown000[0x100];
    Entry** entries;
    uint8_t unknown108[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int BSNavmesh_GetUndoDataIndexForObstacle(SearchList* list, SearchValue* target)
{
    uint32_t count = list->count;
    uint32_t index = 0;
    if (count != 0)
    {
        void* wanted = target->value;
        Entry** entries = list->entries;
        do
        {
            Entry* entry = *entries;
            if (entry->value == wanted)
                return (int)index;
            ++index;
            ++entries;
        } while (index < count);
    }
    return -1;
}
}   // namespace f4m_1424b6420

// @f4 0x1424b6450
// BSNavmesh::GetUndoDataForObstacle   bsnavmesh.cpp:3424
namespace f4m_1424b6460 {
struct Object
{
    uint8_t unknown000[0x100];
    void** entries;
    uint8_t unknown108[0x8];
    uint32_t count;
};

struct Node
{
    uint8_t unknown000[0x18];
    void* value;
};

struct Key
{
    void* value;
};

int BSNavmesh_GetUndoDataForObstacle(Object* object, Key* key, void** result)
{
    uint32_t index = 0;
    uint32_t count = object->count;
    if (count != 0)
    {
        void** entries = object->entries;
        void** cursor = entries;
        do
        {
            Node* node = (Node*)*cursor;
            if (node->value == key->value)
            {
                if (index == 0xffffffff)
                    break;
                *result = entries[index];
                return (int)index;
            }
            ++index;
            ++cursor;
        } while (index < count);
    }
    *result = 0;
    return -1;
}
}   // namespace f4m_1424b6460

// @f4 0x1424b64b0
// BSNavmesh::GetUndoDataMaxObstacleCount   bsnavmesh.cpp:3441
namespace f4m_1424b64c0 {
template <class T>
struct SimpleArray_1424b64c0 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        T* p;
        iterator(T* a) : p(a) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        void operator++() { ++p; }
        T& operator*() const { return *p; }
    };
    iterator begin() { return iterator(!size ? 0 : (T*)data); }
    iterator end() { return iterator(!size ? 0 : (T*)data + size); }
};

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    unsigned int pad0c;
    unsigned int TriangleFlags;
    unsigned int pad14;

    unsigned short GetCoverCount() const { return (unsigned short)(TriangleFlags >> 13) & 7; }
};

class BSNavmeshObstacleUndoData
{
public:
    char pad00[0x38];
    SimpleArray_1424b64c0<unsigned short> DisabledTrianglesA;
    SimpleArray_1424b64c0<unsigned short> BoundsTrianglesA;
};

class BSNavmesh
{
public:
    unsigned int GetUndoDataMaxObstacleCount(BSNavmeshObstacleUndoData* apUndoData);

    char pad00[0x28];
    SimpleArray_1424b64c0<BSNavmeshTriangle> Triangles;
};

// src: PC_PDB_2019 0x1424b64c0
unsigned int BSNavmesh::GetUndoDataMaxObstacleCount(BSNavmeshObstacleUndoData* apUndoData)
{
    unsigned int uiMax = 0;
    for (SimpleArray_1424b64c0<unsigned short>::iterator it = apUndoData->DisabledTrianglesA.begin(), e = apUndoData->DisabledTrianglesA.end(); it != e; ++it)
    {
        unsigned short c = ((BSNavmeshTriangle*)Triangles.data)[*it].GetCoverCount();
        if (uiMax <= c)
            uiMax = c;
    }
    for (SimpleArray_1424b64c0<unsigned short>::iterator it = apUndoData->BoundsTrianglesA.begin(), e = apUndoData->BoundsTrianglesA.end(); it != e; ++it)
    {
        unsigned short c = ((BSNavmeshTriangle*)Triangles.data)[*it].GetCoverCount();
        if (uiMax <= c)
            uiMax = c;
    }
    return uiMax;
}
}   // namespace f4m_1424b64c0

// @f4 0x1424b6580
// BSNavmesh::GetObstacleForTriangle   bsnavmesh.cpp:3463
namespace f4m_1424b6590 {
struct Object;
struct Type1_118;
struct Local8;

struct Object
{
	char pad00[0x118];
	Type1_118* p118;
};

struct Member8_Type1_118
{
	char data[0x20];
	unsigned __int64 u20;
};

struct Type1_118
{
	char pad00[0x8];
	Member8_Type1_118 k8;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

void BSCRC32_GenerateCRC(void*, unsigned int, unsigned int);
void BSTScatterTableKernel_GetAt(void*, unsigned __int64, unsigned int, void*, unsigned __int64);

void BSNavmesh_GetObstacleForTriangle(Object* apThis, unsigned short auiArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	Member8_Type1_118* t = &apThis->p118->k8;
	BSCRC32_GenerateCRC(&kLocal8, (unsigned short)auiArg1, 0);
	BSTScatterTableKernel_GetAt(t, t->u20, kLocal8.u0, &auiArg1, auiArg2);
}
}   // namespace f4m_1424b6590

// @f4 0x1424b6f90
// BSNavmesh::GetGridCellCount   bsnavmesh.cpp:921
namespace f4m_1424b6fa0 {
struct Record_1424b6fa0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90, field98, fielda0, fielda8, fieldb0, fieldb8, fieldc0, fieldc8;
    unsigned int value;
};

// src: reasoned - squares the record's 32-bit value with unsigned wrapping.
unsigned int GetSquaredValue(const Record_1424b6fa0* record)
{
    return record->value * record->value;
}
}   // namespace f4m_1424b6fa0

// @f4 0x1424b6fa0
// BSNavmesh::GetTrianglesForGridCell   bsnavmesh.cpp:927
namespace f4m_1424b6fb0 {
struct Object;

struct Object
{
	char pad00[0xd0];
	unsigned int ud0;
	char padd4[0x24];
	unsigned __int64 uf8;
};



unsigned __int64 BSNavmesh_GetTrianglesForGridCell(Object* apThis, unsigned int auiArg1)
{
	unsigned int v0 = apThis->ud0 * apThis->ud0;
	if ((unsigned int)auiArg1 >= (v0))
	{
	return 0;
	}
	return apThis->uf8 + (((unsigned __int64)((unsigned int)auiArg1) * 3) * 8);
}
}   // namespace f4m_1424b6fb0

// @f4 0x1424b6fd0
// BSNavmesh::GetTrianglesForGridCell   bsnavmesh.cpp:933
namespace f4m_1424b6fe0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct NavmeshGrid {
    unsigned int width;
    char unknown04[0x24];
    BSTArray<unsigned short, BSTArrayHeapAllocator>* cells;

    const BSTArray<unsigned short, BSTArrayHeapAllocator>* GetTriangles(unsigned int row,
                                                                        unsigned int column) const {
        const unsigned int rowStart = row * width;
        return &cells[rowStart + column];
    }
};

class BSNavmesh {
public:
    const BSTArray<unsigned short, BSTArrayHeapAllocator>* GetTrianglesForGridCell(unsigned int row,
                                                                                  unsigned int column) const;

private:
    char unknown00[0xD0];
    NavmeshGrid triangleGrid;
};

// src: PC_PDB_2019 0x1424b6fe0
const BSTArray<unsigned short, BSTArrayHeapAllocator>* BSNavmesh::GetTrianglesForGridCell(
    unsigned int row, unsigned int column) const {
    return triangleGrid.GetTriangles(row, column);
}
}   // namespace f4m_1424b6fe0

// @f4 0x1424b6ff0
// BSNavmesh::GetGridIndex   bsnavmesh.cpp:941
namespace f4m_1424b7000 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void BSNavmeshGrid_GetGridIndex(void*);

void BSNavmesh_GetGridIndex(Object* apArg1)
{
    BSNavmeshGrid_GetGridIndex(&apArg1->md0);
}
}   // namespace f4m_1424b7000

// @f4 0x1424b7270
// BSNavmesh::GetTrianglesForAABB   bsnavmesh.cpp:4018
namespace f4m_1424b7280 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void BSNavmeshGrid_GetTriangleDataForAABB(void*);

void BSNavmesh_GetTrianglesForAABB(Object* apArg1)
{
    BSNavmeshGrid_GetTriangleDataForAABB(&apArg1->md0);
}
}   // namespace f4m_1424b7280

// @f4 0x1424b76d0
// BSNavmesh::ClipByPlane   bsnavmesh.cpp:3863
namespace f4m_1424b76e0 {
struct MeshPoint {
    float x, y, z;
    MeshPoint() {}
    MeshPoint(const MeshPoint& other) : x(other.x), y(other.y), z(other.z) {}
};

struct MeshTriangle {
    unsigned short vertices[3];
    unsigned short edges[3];
    unsigned metadata;
    unsigned flags;
    unsigned extra;
    bool isDisabled() const { return ((flags >> 5) & 1) != 0; }
};

struct MeshBuilder {
    void* objectState[2];
    MeshPoint* points;
    unsigned pointCapacity;
    unsigned vertexState;
    unsigned pointCount;
    MeshTriangle* triangles;
    unsigned triangleCapacity;
    unsigned triangleState;
    unsigned short triangleCount;
};

extern bool BSNavmeshMath_GetIntersectionOfPlaneAndSegment(MeshPoint point, float tolerance, MeshPoint start,
                          MeshPoint end, MeshPoint& intersection);
extern unsigned short BSNavmesh_GetOrCreateVertexAt(MeshBuilder* mesh, const MeshPoint& point, float tolerance);
extern void BSNavmesh_BreakTriangleOnEdge(MeshBuilder* mesh, unsigned short triangle, unsigned edge,
                          unsigned short vertex);

void BSNavmesh_ClipByPlane(MeshBuilder* mesh, const MeshPoint& point, float edgeTolerance,
                   float vertexTolerance) {
    for (unsigned short index = 0; index < mesh->triangleCount; ++index) {
        const MeshTriangle& triangle = mesh->triangles[index];
        if (triangle.isDisabled())
            continue;
        unsigned short a = triangle.vertices[0];
        unsigned short b = triangle.vertices[1];
        unsigned short c = triangle.vertices[2];
        MeshPoint corners[] = {mesh->points[a], mesh->points[b], mesh->points[c]};
        for (unsigned edge = 0; edge < 3; ++edge) {
            MeshPoint intersection;
            if (BSNavmeshMath_GetIntersectionOfPlaneAndSegment(point, edgeTolerance, corners[edge], corners[(edge + 1) % 3],
                              intersection)) {
                unsigned short vertex = BSNavmesh_GetOrCreateVertexAt(mesh, intersection, vertexTolerance);
                if (vertex != a && vertex != b && vertex != c) {
                    BSNavmesh_BreakTriangleOnEdge(mesh, index, edge, vertex);
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1424b76e0

// @f4 0x1424b7920
// BSNavmesh::AddPrecut   bsnavmesh.cpp:4083
namespace f4m_1424b7930 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {};
template <> class BSTArray<unsigned short, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
    static void* operator new(size_t size) throw() {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& array, const T& element);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(Key key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef HashPolicy Hash;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits> class BSTScatterTableKernel {
protected:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    unsigned int tableState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    Entry* endOfChain;
    unsigned char allocatorState[8];
    Entry* entries;

public:
    struct NoOpPreviousValueFunctor {};
    template <class PreviousValueFunctor>
    bool SetAt(Entry*, unsigned int, const Key&, const Value&, PreviousValueFunctor&);

    Entry* Find(unsigned int hash, Key key) const {
        Entry* found = nullptr;
        if (entries) {
            Entry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return found;
    }
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    bool GetAt(unsigned int hash, typename Traits::KeyType key, typename Traits::ValueType& value) const {
        typename Traits::Entry* found = this->Find(hash, key);
        const bool present = found != nullptr;
        if (present)
            value = found->value;
        return present;
    }
    __forceinline void SetAt(const typename Traits::KeyType& key, const typename Traits::ValueType& value, typename Traits::KeyType hashKey) {
        const unsigned int keyHash = Traits::Hash::Hash(hashKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->entries, keyHash, key, value, previousValue))
            Rehash();
    }
private:
    void Rehash();
};

typedef BSTArray<unsigned short> PrecutTriangles;
typedef BSTScatterTableEntry<unsigned int, PrecutTriangles*, BSTScatterTableDefaultKVStorage> PrecutEntry;
typedef BSTScatterTableTraits<unsigned int, PrecutTriangles*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned int>,
                              BSTScatterTableHeapAllocator<PrecutEntry>, 8> PrecutTraits;

class BSNavmesh {
public:
    void AddPrecut(unsigned int id, unsigned short triangle);
private:
    unsigned char meshData[0x140];
    BSTScatterTableBase<PrecutTraits> precuts;
};

// src: PC_PDB_2019 0x1424b7930
void BSNavmesh::AddPrecut(unsigned int id, unsigned short triangle) {
    BSTScatterTableBase<PrecutTraits>& table = precuts;
    PrecutTriangles* triangles;
    const unsigned int key = id;
    const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(key);
    if (!table.GetAt(hash, key, triangles)) {
        PrecutTriangles* insertedTriangles = new PrecutTriangles;
        triangles = insertedTriangles;
        table.SetAt(id, insertedTriangles, key);
    }
    AddUnique(*triangles, triangle);
}
}   // namespace f4m_1424b7930

// @f4 0x1424b7a80
// BSNavmesh::RemovePrecutsForTriangle   bsnavmesh.cpp:4096
namespace f4m_1424b7a90 {
// src: PC_PDB_2019 0x141b114b0
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}

    void Deallocate();

    class ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);

// src: PC_PDB_2019 0x1424b7a90
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayBase_ctor(this);
    }

    void Release()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    class Iterator {
    public:
        explicit Iterator(T* item = nullptr) : item(item) {}

        T& operator*() const { return *item; }
        void operator++() { ++item; }
        bool operator!=(const Iterator& other) const { return item != other.item; }

        T* item;
    };

    T* begin() const
    {
        auto item = static_cast<T*>(this->data);
        if (!size)
            item = nullptr;
        return item;
    }

    T* end() const
    {
        T* last = nullptr;
        if (size)
            last = static_cast<T*>(this->data) + size;
        return last;
    }
};

// src: modding community
template <class Key, class Value>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    class Iterator {
    public:
        bool SkipIfEmpty()
        {
            if (entry >= limit || entry->next)
                return false;
            ++entry;
            return true;
        }

        Iterator() : entry(nullptr), limit(nullptr) {}

        void operator++()
        {
            do {
                ++entry;
            } while (entry < limit && !entry->next);
        }

        bool operator!=(const Iterator& other) const { return entry != other.entry; }
        const Entry* operator->() const { return entry; }

        Entry* entry;
        Entry* limit;
    };

    Iterator begin() const
    {
        Iterator iterator;
        if (entries) {
            iterator.entry = entries;
            iterator.limit = entries + capacity;
            while (iterator.SkipIfEmpty()) {
            }
        }
        return iterator;
    }

    Iterator end() const
    {
        Iterator iterator;
        iterator.entry = entries ? entries + capacity : nullptr;
        return iterator;
    }

private:
    uint64_t hashState;
    uint32_t sizeMask;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    void* allocatorContext;
    Entry* entries;
};

// src: PC_PDB_2019 0x1424b7a90
class BSIntrusiveRefCounted {
    uint32_t refCount;
};

// src: reasoned from the grid's bounding extents and triangle data
struct BSNavmeshGrid {
    struct Point {
        float x;
        float y;
        float z;
    };

    Point boundsMin;
    Point boundsMax;
    BSTArray<BSTArray<unsigned short>> triangleData;
};

// src: PC_PDB_2019 0x1424b7a90
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    void RemovePrecutsForTriangle(unsigned short aTriangleIndex);
    void RemovePrecutsForID(unsigned int aPrecutID);

private:
    BSTArray<class BSNavmeshVertex> Vertices;
    BSTArray<class BSNavmeshTriangle> Triangles;
    BSTArray<class BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    BSTArray<class BSNavmeshTriangleDoorPortal> DoorPortals;
    BSTArray<class BSNavmeshClosedDoorInfo> ClosedDoors;
    BSTArray<class BSNavmeshCoverEdge> CoverArray;
    BSTHashMap<unsigned short, unsigned short> CoverMap;
    BSNavmeshGrid MeshGrid;
    BSTArray<class BSNavmeshObstacleUndoData*> Obstacles;
    BSTHashMap<unsigned short, class BSNavmeshObstacleData*>* pTriangleToObstacleMap;
    BSTArray<unsigned short> ObstaclePOVs;
    BSTHashMap<unsigned int, BSTArray<unsigned short>*> Precuts;
};

namespace {
    // src: reasoned from the triangle index and precut IDs captured by reference
    struct CollectPrecutIDs {
        unsigned short& triangleIndex;
        BSTArray<unsigned int, BSScrapArrayAllocator>& precutIDs;
    };
}

// src: PC_PDB_2019 ForEachResult
enum ForEachResult { Stop = 0, Continue = 1 };

extern "C" ForEachResult lambda_7d0a68da_op_call(const CollectPrecutIDs* collect, unsigned int precutID,
                                     BSTArray<unsigned short>* triangles);

// src: PC_PDB_2019 0x1424b7a90
void BSNavmesh::RemovePrecutsForTriangle(unsigned short aTriangleIndex)
{
    BSTArray<unsigned int, BSScrapArrayAllocator> removePrecutIDsA;
    CollectPrecutIDs collect = {aTriangleIndex, removePrecutIDsA};

    auto entry = Precuts.begin();
    const auto end = Precuts.end();
    ForEachResult result = Continue;
    for (; entry != end && result == Continue; ++entry)
        result = lambda_7d0a68da_op_call(&collect, entry->key, entry->value);

    for (auto id = removePrecutIDsA.begin(), endID = removePrecutIDsA.end(); id != endID; ++id)
        RemovePrecutsForID(*id);

    removePrecutIDsA.Release();
}
}   // namespace f4m_1424b7a90

// @f4 0x1424b7bd0
// BSNavmesh::RemovePrecutsForID   bsnavmesh.cpp:4160
namespace f4m_1424b7be0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

class MemoryManager {
public:
    static MemoryManager& Instance();
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* memory, unsigned int* state);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const Key& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Value>
class BSTScatterTable {
public:
    struct Entry {
        unsigned int key;
        Value value;
        Entry* next;
    };

    bool GetAt(const unsigned int& key, Value& value) const
    {
        const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>()(key);
        const Entry* found = 0;
        if (entries) {
            const Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        const bool present = found != 0;
        if (present) {
            value = found->value;
        }
        return present;
    }

    __forceinline void RemoveAt(const unsigned int& key)
    {
        const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>()(key);
        if (!entries) {
            return;
        }
        Entry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            return;
        }
        Entry* previous = 0;
        do {
            if (entry->key == key) {
                Entry* next = entry->next;
                if (next == end) {
                    if (previous) {
                        previous->next = end;
                    }
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++freeCount;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != end);
    }

private:
    unsigned int growth;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* end;
    unsigned int allocator;
    Entry* entries;
};

class BSNavmesh {
public:
    void RemovePrecutsForID(unsigned int id);

private:
    unsigned char meshData[0x140];
    BSTScatterTable<BSTArray<unsigned short>*> precuts;
};

// src: reasoned name, confirmed by the registered symbol
void BSNavmesh::RemovePrecutsForID(unsigned int id)
{
    BSTArray<unsigned short>* triangles = 0;
    if (precuts.GetAt(id, triangles) && triangles) {
        delete triangles;
        precuts.RemoveAt(id);
    }
}
}   // namespace f4m_1424b7be0

// @f4 0x1424b7d60
// BSNavmesh::RemovePrecutsForTriangleRange   bsnavmesh.cpp:4127
namespace f4m_1424b7d70 {
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pOwner;
    void* data;
    uint32_t capacity;
};

struct BSScrapArrayU32 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

extern void BSTArrayBase_ctor(BSTArrayBase* apBase);
extern void BSTArrayBase_dtor(BSTArrayBase* apBase);

struct PrecutEntry {
    uint32_t key;
    void* value;
    PrecutEntry* next;
};

enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};

struct RemovePrecutsFunctor {
    const unsigned short* pStart;
    const unsigned short* pEnd;
    BSScrapArrayU32* pRemoveIDs;
};

extern ForEachResult lambda_ea94318d_op_call(const RemovePrecutsFunctor* apFunctor, uint32_t aKey, void* apValue);

inline bool IsEmpty(const PrecutEntry* apEntry) { return apEntry->next == 0; }
inline bool IsEmpty(const PrecutEntry* apCurrent, const PrecutEntry* apEnd) { return apCurrent < apEnd && apCurrent->next == 0; }

struct PrecutIterator {
    PrecutEntry* pCurrent;
    PrecutEntry* pLast;

    PrecutIterator& operator++()
    {
        do {
            ++pCurrent;
        } while (pCurrent < pLast && IsEmpty(pCurrent));
        return *this;
    }
};

struct PrecutTable {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad1[0x20 - 8];
    PrecutEntry* pTable;

    PrecutIterator begin() const
    {
        PrecutIterator it;
        it.pCurrent = 0;
        it.pLast = 0;
        if (pTable) {
            it.pLast = pTable + uiSize;
            it.pCurrent = pTable;
            while (IsEmpty(it.pCurrent, it.pLast))
                ++it.pCurrent;
        }
        return it;
    }

    PrecutEntry* end() const
    {
        PrecutEntry* last;
        if (pTable)
            last = pTable + uiSize;
        else
            last = 0;
        return last;
    }
};

struct BSNavmesh {
    uint8_t pad0[0x140];
    PrecutTable Precuts;

    // src: PC_PDB_2019 0x1424b7d70
    void RemovePrecutsForTriangleRange(unsigned short aStartingTriIndex, unsigned short aEndingTriIndex);
    void RemovePrecutsForID(uint32_t aID);
};

void BSNavmesh::RemovePrecutsForTriangleRange(unsigned short aStartingTriIndex, unsigned short aEndingTriIndex)
{
    BSScrapArrayU32 removeIDsA;
    removeIDsA.allocator.pOwner = 0;
    removeIDsA.allocator.data = 0;
    removeIDsA.allocator.capacity = 0;
    BSTArrayBase_ctor(&removeIDsA.base);

    RemovePrecutsFunctor functor;
    functor.pStart = &aStartingTriIndex;
    functor.pEnd = &aEndingTriIndex;
    functor.pRemoveIDs = &removeIDsA;

    PrecutIterator it = Precuts.begin();
    PrecutEntry* end = Precuts.end();
    ForEachResult result = FOR_EACH_CONTINUE;
    while (it.pCurrent != end && result == FOR_EACH_CONTINUE) {
        result = lambda_ea94318d_op_call(&functor, it.pCurrent->key, it.pCurrent->value);
        ++it;
    }

    uint32_t* ids = (uint32_t*)removeIDsA.allocator.data;
    uint32_t* first = ids;
    if (!removeIDsA.base.size)
        first = 0;
    uint32_t* idsEnd = 0;
    if (removeIDsA.base.size)
        idsEnd = ids + removeIDsA.base.size;
    for (; first != idsEnd; ++first)
        RemovePrecutsForID(*first);

    if (removeIDsA.allocator.data) {
        removeIDsA.allocator.Deallocate();
        removeIDsA.base.size = 0;
    }
    BSTArrayBase_dtor(&removeIDsA.base);
}
}   // namespace f4m_1424b7d70

// @f4 0x1424b7ec0
// BSNavmesh::ClearPrecuts   bsnavmesh.cpp:119
namespace f4m_1424b7ed0 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

extern "C" {
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, bool);
void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void BSTScatterTableBase_ForEachImpl_2(void*, void*);
}

struct PrecutEntry
{
    uint8_t pad0[0x10];
    void* callback;
};

struct PrecutMap
{
    uint8_t pad0[0x4];
    uint32_t count;
    uint8_t pad8[0x4];
    uint32_t capacity;
    uint8_t pad10[0x10];
    void* entries;
};

class BSNavmesh
{
public:
    void BSNavmesh_ClearPrecuts();
private:
    uint8_t pad0[0x140];
    PrecutMap Precuts;
};

void BSNavmesh::BSNavmesh_ClearPrecuts()
{
    uint64_t tmp;
    BSTScatterTableBase_ForEachImpl_2(&Precuts, &tmp);

    PrecutMap& map = Precuts;
    void* entries = map.entries;
    if (map.entries != 0)
    {
        uint32_t count = map.count;
        PrecutEntry* entry = (PrecutEntry*)entries;
        if (count != 0)
        {
            for (; count != 0; )
            {
                --count;
                if (entry->callback != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor(entry, (uint8_t*)entry + 8);
                    entry->callback = 0;
                }
                entry = (PrecutEntry*)((uint8_t*)entry + 0x18);
            }
        }
        void* entriesAfter = map.entries;
        if (DAT_1438cce00 != 2)
        {
            void* entriesBeforeUpdate = map.entries;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            entriesAfter = entriesBeforeUpdate;
        }
        MemoryManager_Deallocate(DAT_1438cc980, entriesAfter, false);
        map.entries = 0;
    }
    (&map.capacity)[0] = 0;
    *(void**)&map.count = 0;
}
}   // namespace f4m_1424b7ed0

// @f4 0x1424b8590
// BSNavmesh::GetPrecutIDsForTriangle   bsnavmesh.cpp:134
namespace f4m_1424b85a0 {
struct CodeList_1424b85a0 {
    uint16_t* data;
    uint64_t unk08;
    uint32_t count;
};

struct Entry_1424b85a0 {
    uint32_t value;
    CodeList_1424b85a0* codes;
    uint64_t unk10;
};

struct ScrapHeap_1424b85a0 {
    void* heap;
    uint32_t* items;
    uint32_t capacity;
};

struct ResultArray_1424b85a0 : ScrapHeap_1424b85a0 {
    BSTArrayBase base;
};

struct Source_1424b85a0 {
    uint64_t pad[0x28];
    uint32_t unk140;
    uint32_t count;
    uint64_t pad2[3];
    Entry_1424b85a0* entries;
};

struct PrivateFunctor_1424b85a0 {
    const void* const* vtable;
    ScrapHeap_1424b85a0* allocator;
};

extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

static bool IsEmpty_1424b85a0(const Entry_1424b85a0* cur, const Entry_1424b85a0* end)
{
    return cur < end && cur->unk10 == 0;
}

static Entry_1424b85a0* EndOf_1424b85a0(Source_1424b85a0* source)
{
    return source->entries ? source->entries + source->count : 0;
}

// src: PC_PDB_2019 0x1424b85a0
void BSNavmesh_GetPrecutIDsForTriangle(Source_1424b85a0* source, uint16_t word, ResultArray_1424b85a0* result)
{
    Entry_1424b85a0* entries = source->entries;
    Entry_1424b85a0* it = 0;
    Entry_1424b85a0* endA = 0;
    if (entries != 0) {
        uint32_t count = source->count;
        it = entries;
        endA = entries + count;
        while (IsEmpty_1424b85a0(it, endA))
            ++it;
    }
    Entry_1424b85a0* endB = EndOf_1424b85a0(source);

    if (it == endB)
        return;

    for (;;) {
        CodeList_1424b85a0* codes = it->codes;
        uint32_t value = it->value;
        uint32_t found = UINT32_MAX;
        for (uint32_t i = 0; i < codes->count && found == UINT32_MAX; ++i) {
            if (codes->data[i] == word)
                found = i;
        }
        if (found != UINT32_MAX) {
            PrivateFunctor_1424b85a0 functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = result;
            uint32_t index = result->base.AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                result->capacity, sizeof(uint32_t));
            functor.vtable = DAT_142c496c8;
            if (index != UINT32_MAX) {
                uint32_t* slot = result->items + index;
                if (slot)
                    *slot = value;
            }
        }
        ++it;
        while (IsEmpty_1424b85a0(it, endA))
            ++it;
        if (it == endB)
            break;
    }
}
}   // namespace f4m_1424b85a0

// @f4 0x1424b86d0
// BSNavmesh::ApplyActivePrecuts   bsnavmesh.cpp:150
namespace f4m_1424b86e0 {
extern "C" void BSNavmesh_UpdatePrecutState(void* ctx, uint32_t key, bool flag);
struct _1424b86e0_Entry {
    uint32_t key;
    uint32_t pad04;
    _1424b86e0_Entry* next;
};

struct _1424b86e0_Iter {
    _1424b86e0_Entry* cur;
    _1424b86e0_Entry* end;

    _1424b86e0_Iter(_1424b86e0_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _1424b86e0_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1424b86e0_Entry* entries;

    _1424b86e0_Iter Begin() const {
        return _1424b86e0_Iter(entries, cap);
    }

    _1424b86e0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied precut entries and applies each active precut.
// src: PC_PDB_2019 0x1424b86e0
void _1424b86e0_ApplyActivePrecuts(void* ctx, _1424b86e0_Table* table) {
    _1424b86e0_Iter it = table->Begin();
    _1424b86e0_Entry* end = table->End();
    while (it.cur != end) {
        BSNavmesh_UpdatePrecutState(ctx, it.cur->key, true);
        it.Advance();
    }
}
}   // namespace f4m_1424b86e0

// @f4 0x1424b8770
// BSNavmesh::ResolvePortal   bsnavmesh.cpp:4333
namespace f4m_1424b8780 {
struct Slot_1424b8780
{
    uint32_t key;                           
    uint32_t value;                         
    Slot_1424b8780* next;                   
};

struct Table_1424b8780
{
    uint8_t unk00[0x1a4];                   
    uint32_t size;                          
    uint8_t unk1a8[8];                      
    Slot_1424b8780* end;                    
    uint8_t unk1b8[8];                      
    Slot_1424b8780* slots;                  
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

static inline bool Find_1424b8780(Table_1424b8780* table, uint32_t key, uint32_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);

    Slot_1424b8780* found = 0;
    if (table->slots) {
        Slot_1424b8780* slot = &table->slots[(table->size - 1) & hash];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }

    bool any = found != 0;
    if (any)
        *value = found->value;
    return any;
}

void BSNavmesh_ResolvePortal(Table_1424b8780* table, uint16_t value, int key, uint16_t* out, uint32_t* resultOut)
{
    int combined = key;
    if (value == 0xffff || key == 3)
        *out = value;
    else {
        combined = key % 3 | ((int)value << 2);
        for (;;) {
            uint32_t slotValue;
            if (Find_1424b8780(table, (uint32_t)combined, &slotValue)) {
                combined = (int)slotValue;
                continue;
            }
            *out = (uint16_t)((uint32_t)combined >> 2);
            combined &= 3;
            break;
        }
    }
    *resultOut = (uint32_t)combined;
}
}   // namespace f4m_1424b8780

// @f4 0x1424b8860
// BSNavmesh::SetPortalSwap   bsnavmesh.cpp:4359
namespace f4m_1424b8870 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int aValue, unsigned int aSeed);
}

struct PortalTableEntry;

struct PortalScatterTable {
    struct NoOpPreviousValueFunctor {};

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PortalTableEntry* pEntries;

    bool BSTScatterTableKernel_SetAt_2(PortalTableEntry* apEntries, unsigned int auiHash, const unsigned int& arKey, const unsigned int& arValue, NoOpPreviousValueFunctor& arPrev);
    void BSTScatterTableBase_Rehash_2();

    static unsigned int Hash(const unsigned int& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }

    void SetAt(const unsigned int& arKey, const unsigned int& arValue) {
        unsigned int uiHash = Hash(arKey);
        NoOpPreviousValueFunctor kPrev;
        while (!BSTScatterTableKernel_SetAt_2(pEntries, uiHash, arKey, arValue, kPrev)) {
            BSTScatterTableBase_Rehash_2();
        }
    }
};

struct BSNavmeshArrayStub {
    void* pData;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;
    uint32_t uiPad14;
};

struct BSNavmeshMapStub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct BSNavmeshGridStub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BSNavmesh {
public:
    void* pVftable;
    uint64_t iRefCount;
    BSNavmeshArrayStub Vertices;
    BSNavmeshArrayStub Triangles;
    BSNavmeshArrayStub ExtraEdgeInfo;
    BSNavmeshArrayStub DoorPortals;
    BSNavmeshArrayStub ClosedDoors;
    BSNavmeshArrayStub CoverArray;
    BSNavmeshMapStub CoverMap;
    BSNavmeshGridStub MeshGrid;
    BSNavmeshArrayStub Obstacles;
    void* pTriangleToObstacleMap;
    BSNavmeshArrayStub ObstaclePOVs;
    BSNavmeshMapStub Precuts;
    BSNavmeshMapStub ActivePrecutsA;
    uint64_t portalSwapsHeader;
    PortalScatterTable PortalSwapsA;

    void SetPortalSwap(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex, unsigned short aNewTriIndex, int aNewEdgeIndex);
};

static inline unsigned int PackPortalEdge(unsigned short aTriIndex, int aEdgeIndex)
{
    return (static_cast<unsigned int>(aTriIndex) << 2) | static_cast<unsigned int>(aEdgeIndex % 3);
}

// src: PC_PDB_2019 0x1424b8870
void BSNavmesh::SetPortalSwap(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex, unsigned short aNewTriIndex, int aNewEdgeIndex)
{
    PortalSwapsA.SetAt(PackPortalEdge(aOriginalTriIndex, aOriginalEdgeIndex), PackPortalEdge(aNewTriIndex, aNewEdgeIndex));
}
}   // namespace f4m_1424b8870

// @f4 0x1424b8950
// BSNavmesh::ClearPortalSwap   bsnavmesh.cpp:4371
namespace f4m_1424b8960 {
void BSTScatterTableBase_ConditionalRemoveImpl(void* table, const uint32_t* key);

struct Object_1424b8960
{
    void BSNavmesh_ClearPortalSwap(uint16_t index, int32_t value);

    uint8_t unk000[0x1a0];
    uint8_t table[8]; // 0x1a0
};

void Object_1424b8960::BSNavmesh_ClearPortalSwap(uint16_t index, int32_t value)
{
    uint32_t key = (value % 3) | ((uint32_t)index << 2);
    BSTScatterTableBase_ConditionalRemoveImpl(table, &key);
}
}   // namespace f4m_1424b8960

// @f4 0x1424b89a0
// BSNavmesh::DisablePortal   bsnavmesh.cpp:4323
namespace f4m_1424b89b0 {
void BSNavmesh_SetPortalSwap(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void BSNavmesh_DisablePortal(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	BSNavmesh_SetPortalSwap(auiArg0, auiArg1, auiArg2, 0xffff, 0);
}
}   // namespace f4m_1424b89b0

// @f4 0x1424b89d0
// BSNavmesh::ReenablePortal   bsnavmesh.cpp:4405
namespace f4m_1424b89e0 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

struct PortalSwapEntry {
    unsigned key;
    unsigned value;
    PortalSwapEntry* next;
};

struct PortalSwapTable {
    unsigned allocator, capacity;
    struct Availability {
        unsigned freeCount, freeIndex;
    } availability;
    PortalSwapEntry* sentinel;
    void* context;
    PortalSwapEntry* entries;

    static unsigned Hash(unsigned key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
    bool Get(unsigned key, unsigned& value) const {
        unsigned hash = Hash(key);
        PortalSwapEntry* found = 0;
        if (entries) {
            PortalSwapEntry* e = entries + (hash & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool exists = found != 0;
        if (exists)
            value = found->value;
        return exists;
    }
    __forceinline void Erase(unsigned key) {
        unsigned hash = Hash(key);
        if (entries) {
            PortalSwapEntry* cursor = entries + (hash & (capacity - 1));
            if (cursor->next) {
                PortalSwapEntry* previous = 0;
                do {
                    if (cursor->key == key) {
                        PortalSwapEntry* next = cursor->next;
                        if (next == sentinel) {
                            if (previous)
                                previous->next = sentinel;
                            cursor->next = 0;
                        } else {
                            cursor->next = 0;
                            memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
                            next->next = 0;
                        }
                        ++availability.freeCount;
                        break;
                    }
                    previous = cursor;
                    cursor = cursor->next;
                } while (cursor != sentinel);
            }
        }
    }
};

class BSNavmesh {
public:
    void ReenablePortal(unsigned short aTriangleIndex, int aEdgeIndex);

    char pad000[0x198];
    void* pad198;
    PortalSwapTable PortalSwapsA;
};

// src: PC_PDB_2019 0x1424b89e0
void BSNavmesh::ReenablePortal(unsigned short aTriangleIndex, int aEdgeIndex)
{
    unsigned key = (aEdgeIndex % 3) | (aTriangleIndex << 2);
    unsigned value;
    if (PortalSwapsA.Get(key, value)) {
        if (static_cast<unsigned short>(value >> 2) == 0xffff)
            PortalSwapsA.Erase(key);
    }
}
}   // namespace f4m_1424b89e0

// @f4 0x1424b8b50
// BSNavmesh::ClearPortalSwapsForTriangleRange   bsnavmesh.cpp:4385
namespace f4m_1424b8b60 {
uint64_t BSTScatterTableBase_ConditionalRemoveImpl_2(uint64_t, uint64_t, uint64_t, uint64_t);

void BSNavmesh_ClearPortalSwapsForTriangleRange(uint64_t arg1, uint16_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint16_t value1;
        uint16_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value1 = arg2;
    localState1.value2 = static_cast<uint16_t>(arg3);
    BSTScatterTableBase_ConditionalRemoveImpl_2((arg1 + 0x1a0), reinterpret_cast<uintptr_t>(&localState1), arg3, arg4);
    return;
}
}   // namespace f4m_1424b8b60

// @f4 0x1424b8b80
// BSNavmesh::IsWaterTriangle   bsnavmesh.cpp:4565
namespace f4m_1424b8b90 {
struct Entry {
    uint8_t data[0x14];
    uint8_t flags;
    uint8_t rest[3];
};

class EntryTable {
public:
    bool HasFlag(uint16_t index);

    uint8_t pad0[0x28];
    Entry* entries;
    uint32_t unk30;
    uint8_t pad34[0x4];
    uint32_t count;
};

bool EntryTable::HasFlag(uint16_t index)
{
    if (index < count) {
        Entry* entry = &entries[index];
        if (entry && (entry->flags & 4)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1424b8b90

// @f4 0x1424b9080
// BSNavmesh::TryGetDisabledLinkForEdge   bsnavmesh.cpp:4176
namespace f4m_1424b9090 {
struct DisabledLinkArray1424b9090;

class BSNavmesh
{
public:
    struct DisabledLink
    {
        unsigned short TriIndexA;
        unsigned short TriIndexB;
        int EdgeIndexA;
        int EdgeIndexB;
    };

    struct LinkArray
    {
        DisabledLink* data;
        unsigned int capacity;
        unsigned int pad0c;
        unsigned int size;
        unsigned int pad14;
        const DisabledLink* begin() const { return !size ? 0 : data; }
        const DisabledLink* end() const { return !size ? 0 : data + size; }
    };

protected:
    bool TryGetDisabledLinkForEdge(unsigned short aTriIndex, int aEdgeIndex, unsigned short& arOUTAdjTriIndex, int& arOUTAdjEdgeIndex) const;
public:

    char pad000[0x1c8];
    LinkArray DisabledLinksA;
};

// src: PC_PDB_2019 0x1424b9090
bool BSNavmesh::TryGetDisabledLinkForEdge(unsigned short aTriIndex, int aEdgeIndex, unsigned short& arOUTAdjTriIndex, int& arOUTAdjEdgeIndex) const
{
    bool bFound = false;
    const DisabledLink* pLink = DisabledLinksA.begin();
    const DisabledLink* const pEnd = DisabledLinksA.end();
    for (; pLink != pEnd; ++pLink)
    {
        if (pLink->TriIndexA == aTriIndex && pLink->EdgeIndexA == aEdgeIndex)
        {
            arOUTAdjTriIndex = pLink->TriIndexB;
            arOUTAdjEdgeIndex = pLink->EdgeIndexB;
            bFound = true;
        }
        else if (pLink->TriIndexB == aTriIndex && pLink->EdgeIndexB == aEdgeIndex)
        {
            arOUTAdjTriIndex = pLink->TriIndexA;
            arOUTAdjEdgeIndex = pLink->EdgeIndexA;
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace f4m_1424b9090

// @f4 0x1424b9170
// <lambda_7b14c6602cffe62b4bee6c5ee15a6380>::operator()   bsnavmesh.cpp:122
namespace f4m_1424b9180 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned) throw();

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class PointerArray_1424b9180 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~PointerArray_1424b9180() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }
};

int lambda_7b14c660_op_call(void* a, void* b, PointerArray_1424b9180* array)
{
    delete array;
    return 1;
}
}   // namespace f4m_1424b9180

// @f4 0x1424b91f0
// <lambda_7b14c6602cffe62b4bee6c5ee15a6380>::<helper_func_cdecl>   bsnavmesh.cpp:125
namespace f4m_1424b9200 {
// lambda_7b14c660: deletes a heap array (its block goes back to its allocator, then the array to the heap) and returns
// 1. The first argument is not used. The array uses include/ BSTArray.h; its base destructors (0x141b10fc0,
// 0x141b11250 in BSTArray.h's list) are called as placeholders; MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int lambda_7b14c660(void* context, HeapArray* array)
{
    delete array;
    return 1;
}
}   // namespace f4m_1424b9200

// @f4 0x1424b9380
// <lambda_91034c7380eae62857d8e42fc945bdc9>::operator()   bsnavmesh.cpp:152
namespace f4m_1424b9390 {
void BSNavmesh_UpdatePrecutState(void* object, void* context, bool flag);

int lambda_91034c73_op_call(void** object, void* context)
{
    BSNavmesh_UpdatePrecutState(*object, context, true);
    return 1;
}
}   // namespace f4m_1424b9390

// @f4 0x1424b9470
// IntersectionCompareFunction   bsnavmesh.cpp:2894
namespace f4m_1424b9480 {
extern "C" bool SphereEdgeIntersection_op_greater(void* self, void* other);

extern "C" int IntersectionCompareFunction_f(void* self, void* other)
{
    void* rbx = other;
    void* rdi = self;
    if (SphereEdgeIntersection_op_greater(rdi, rbx)) {
        return 1;
    }
    bool result = SphereEdgeIntersection_op_greater(rbx, rdi);
    return result ? -1 : 0;
}
}   // namespace f4m_1424b9480

// @f4 0x1424b94e0
// <lambda_979a66ba3d582ad36347ae18f35144f5>::operator()   bsnavmesh.cpp:3361
namespace f4m_1424b94f0 {
uint64_t BSNavmeshObstacleCutter_CutNavmesh(uint64_t, uint64_t, uint64_t, uint8_t, uint8_t);

uint32_t lambda_979a66ba_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    BSNavmeshObstacleCutter_CutNavmesh(value2, value1, arg2, 1, 1);
    return 1;
}
}   // namespace f4m_1424b94f0

// @f4 0x1424b9520
// <lambda_aaba3fac521916d0e852aea3035b1b5c>::operator()   bsnavmesh.cpp:3963
namespace f4m_1424b9530 {
// <lambda_aaba3fac521916d0e852aea3035b1b5c>::operator() (inserts a remapped key into a ushort->ushort hash map)
namespace BSCRC32 { void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed); }

struct ScatterEntry_1424b9530;
struct NoOpPreviousValueFunctor_1424b9530 {};

class UShortMap_1424b9530
{
public:
    // BSTScatterTableKernel<...unsigned short,unsigned short...>::SetAt<NoOpPreviousValueFunctor>
    bool BSTScatterTableKernel_SetAt(ScatterEntry_1424b9530* apEntries, unsigned int auiHash, const unsigned short& arKey, const unsigned short& arValue, NoOpPreviousValueFunctor_1424b9530& arFunctor);
    void BSTScatterTableBase_Rehash(); // BSTScatterTableBase<...>::Rehash
    void Insert(unsigned short arKey, const unsigned short& arValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        unsigned int uiHash = uiCRC;
        NoOpPreviousValueFunctor_1424b9530 kFunctor;
        while (!BSTScatterTableKernel_SetAt(pEntries, uiHash, arKey, arValue, kFunctor))
            BSTScatterTableBase_Rehash();
    }
    char pad00[0x20];
    ScatterEntry_1424b9530* pEntries; // +0x20
};

class Owner_1424b9530
{
public:
    char pad[0xa8];
    UShortMap_1424b9530 kMap; // +0xa8
};

struct Lambda_1424b9530
{
    int lambda_aaba3fac_op_call(unsigned short ausFrom, unsigned short ausTo) const;
    Owner_1424b9530* pThis;
};

int Lambda_1424b9530::lambda_aaba3fac_op_call(unsigned short ausFrom, unsigned short ausTo) const
{
    unsigned short usKey = (unsigned short)(((ausFrom & 0xFFFE) * 2) | (ausFrom & 1));
    pThis->kMap.Insert(usKey, ausTo);
    return 1;
}
}   // namespace f4m_1424b9530

// @f4 0x1424b95e0
// BSPathingNumericIDVisitorHelper::ArrayFixupNumericID<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>   bspathingnumericidvisitorhelper.h:48
namespace f4m_1424b95f0 {
void BSNavmeshEdgeExtraInfo_FixupNumericID(uint64_t, uint64_t);

void BSPathingNumericIDVisitorHelper_ArrayFixupNumericID(uint64_t argument1,int64_t *argument2)

{
  int64_t value1;
  uint64_t value2;
  
  if (*(uint32_t *)(argument2 + 2) != 0) {
    value2 = (uint64_t)*(uint32_t *)(argument2 + 2);
    value1 = 0;
    do {
      BSNavmeshEdgeExtraInfo_FixupNumericID((uint64_t)(*argument2 + value1),(uint64_t)(argument1));
      value1 = value1 + 0xc;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace f4m_1424b95f0

// @f4 0x1424b9650
// BSPathingNumericIDVisitorHelper::ArrayFixupNumericID<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>   bspathingnumericidvisitorhelper.h:48
namespace f4m_1424b9660 {
void BSNavmeshTriangleDoorPortal_FixupNumericID(uint64_t, uint64_t);

void BSPathingNumericIDVisitorHelper_ArrayFixupNumericID_2(uint64_t argument1,int64_t *argument2)

{
  int64_t value1;
  uint64_t value2;
  
  if (*(uint32_t *)(argument2 + 2) != 0) {
    value2 = (uint64_t)*(uint32_t *)(argument2 + 2);
    value1 = 0;
    do {
      BSNavmeshTriangleDoorPortal_FixupNumericID((uint64_t)(*argument2 + value1),(uint64_t)(argument1));
      value1 = value1 + 0x10;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace f4m_1424b9660

// @f4 0x1424b96e0
// <lambda_7d0a68da300d4d27070de70867661be2>::operator()   bsnavmesh.cpp:4100
namespace f4m_1424b96f0 {
extern uint8_t DAT_142c49db8;

struct ScrapAllocator_1424b96f0
{
    uint64_t unk00;                          
    BSTArrayHeapAllocator heap;              
    BSTArrayBase ids;                        
};

struct Lambda_1424b96f0
{
    uint16_t* matchValue;                    
    ScrapAllocator_1424b96f0* allocator;     
};

struct TriangleArray_1424b96f0
{
    BSTArrayHeapAllocator heap;              
    BSTArrayBase items;                      
};

struct Functor_1424b96f0
{
    const void* vtable;                        
    ScrapAllocator_1424b96f0* allocator;       

    Functor_1424b96f0(ScrapAllocator_1424b96f0* a) : vtable(&DAT_142c49db8), allocator(a) {}
};

int lambda_7d0a68da_op_call(Lambda_1424b96f0* closure, uint32_t precutId, TriangleArray_1424b96f0* tris)
{
    uint16_t* match = closure->matchValue;
    uint32_t index = 0;
    uint32_t count;
    uint32_t found = UINT32_MAX;
    uint32_t id = precutId;
    for (count = (&tris->items.size)[0]; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (static_cast<uint16_t*>(tris->heap.data)[index] == *match)
            found = index;
    }
    if (found == UINT32_MAX)
        return 1;

    if (count == 1)
    {
        ScrapAllocator_1424b96f0* allocator = closure->allocator;
        uint32_t newIndex = allocator->ids.AddUninitialized(
            (BSTArrayBase::IAllocatorFunctor&)Functor_1424b96f0(allocator),
            (&allocator->heap.capacity)[0],
            sizeof(uint32_t));
        if (newIndex == UINT32_MAX)
            return 1;
        uint32_t* slot = static_cast<uint32_t*>(allocator->heap.data) + newIndex;
        if (slot == nullptr)
            return 1;
        *slot = id;
        return 1;
    }
    else
    {
        uint32_t remaining = count - found - 1;
        uint32_t moveCount = 1 > remaining ? remaining : 1;
        tris->items.MoveItems(tris->heap.data, found, count - moveCount, moveCount, sizeof(uint16_t));
        --tris->items.size;
    }
    return 1;
}
}   // namespace f4m_1424b96f0

// @f4 0x1424b9820
// <lambda_ea94318d597c4ae05197d5227d92acc8>::operator()   bsnavmesh.cpp:4131
namespace f4m_1424b9830 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424b9830Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray of precut ids.
class Unknown1424b9830Ids : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const uint32_t& id)
    {
        Unknown1424b9830Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(pBuffer) + index) uint32_t(id);
        }
    }
};

// A BSTArray of navmesh triangle indices on the heap allocator.
class Unknown1424b9830Tris : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint16_t& operator[](uint32_t index) const { return static_cast<uint16_t*>(data)[index]; }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(uint16_t));
        --size;
    }
};

// What a visit returns: whether to go on.
enum Unknown1424b9830Result {
    kUnknown1424b9830Stop = 0,
    kUnknown1424b9830Continue = 1
};

// The captures of a lambda that collects the precut ids whose triangles fall in a range.
// src: PC_PDB_2019 0x1424b9830 (a lambda in BSNavmesh.cpp)
class Unknown1424b9830 {
public:
    Unknown1424b9830Result lambda_ea94318d_op_call(uint32_t aPrecutID, Unknown1424b9830Tris* apTrisA) const;

    const uint16_t* pMinTri;
    const uint16_t* pMaxTri;
    Unknown1424b9830Ids* pIdsA;
};

// Drops each triangle in the range from the list; a precut whose last triangle is in it is collected.
Unknown1424b9830Result Unknown1424b9830::lambda_ea94318d_op_call(uint32_t aPrecutID, Unknown1424b9830Tris* apTrisA) const
{
    for (uint32_t i = 0; i < apTrisA->size; ++i) {
        uint16_t tri = (*apTrisA)[i];
        if (tri >= *pMinTri && tri <= *pMaxTri) {
            if (apTrisA->size == 1) {
                pIdsA->Add(aPrecutID);
            } else {
                apTrisA->RemoveFast(i);
                --i;
            }
        }
    }
    return kUnknown1424b9830Continue;
}
}   // namespace f4m_1424b9830

// @f4 0x1424b9a70
// BSTArray<int,BSScrapArrayAllocator>::Add<unsigned short>   bstarray.inl:629
namespace f4m_1424b9a80 {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned int u0;
};



unsigned int BSTArray_Add_2(Object* apThis, unsigned short auiArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 4);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned short)((unsigned short)auiArg1);
	}
	}
	return r0;
}
}   // namespace f4m_1424b9a80

// @f4 0x1424b9ad0
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::Add<BSNavmeshObstacleUndoData *>   bstarray.inl:629
namespace f4m_1424b9ae0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_3(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1424b9ae0

// @f4 0x1424b9b40
// AddUnique<unsigned short,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1424b9b50 {
struct ShortArray_FUN_1424b9b50 : BSTArrayHeapAllocator, BSTArrayBase
{
	uint32_t AddUnique_f(const uint16_t* value);
};

uint32_t ShortArray_FUN_1424b9b50::AddUnique_f(const uint16_t* value)
{
	uint32_t index = 0xFFFFFFFF;
	for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
	{
		if (static_cast<uint16_t*>(data)[i] == *value)
			index = i;
	}
	uint32_t result = index;
	if (index == 0xFFFFFFFF)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
		result = AddUninitialized(functor, capacity, sizeof(uint16_t));
		if (result != 0xFFFFFFFF)
		{
			uint16_t* slot = &static_cast<uint16_t*>(data)[result];
			if (slot)
				*slot = *value;
		}
	}
	return result;
}
}   // namespace f4m_1424b9b50

// @f4 0x1424b9bf0
// AddUnique<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1424b9c00 {
void BSTArray_Add_4(void*, void*);
uint32_t Find_f();

void AddUnique_2(void* object, void* object2)
{
    if (Find_f() == -1) {
        BSTArray_Add_4(object, object2);
    }
}
}   // namespace f4m_1424b9c00

// @f4 0x1424b9c20
// AllocateSufficient<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_1424b9c30 {
// The same machine code as AllocateSufficient<BGSHeadPart*,BSScrapArrayAllocator>(BSTArray<BGSHeadPart*,BSScrapArrayAllocator>&,uint) (0x140691190); the declarations below are named after that copy's types.

struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient_f(BGSHeadPartPtrArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        BSTArrayBase_SetAllocSize(array, allocator, array.capacity, needed, sizeof(BGSHeadPart*));
    }
}
}   // namespace f4m_1424b9c30

// @f4 0x1424b9c60
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>:   bstbtree.h:359
namespace f4m_1424b9c70 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x18);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1424b9c70

// @f4 0x1424b9cc0
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Ent   bstbtree.h:1145
namespace f4m_1424b9cd0 {
struct NodeBlock
{
    void* owner;
    void* firstKey;
    void* lastKey;
    NodeBlock* children[11];
    uint32_t count;
};

struct NodePool
{
    void* allocator;
    uint32_t blockCount;
    uint32_t nodeCapacity;
    uint32_t activeBlocks;
    NodeBlock* freeList;
};

struct TreeContext;
void BSTObjectArenaScrapAlloc_Deallocate(NodePool* pool, NodeBlock* block);

void BSTBTreePolicy_ClearNode(NodePool* pool, NodeBlock*& root, TreeContext* context, bool releaseStorage)
{
    NodeBlock* block = root;
    if (block)
    {
        uint32_t remaining = block->count;
        if (remaining)
        {
            NodeBlock** child = block->children;
            do
            {
                BSTBTreePolicy_ClearNode(pool, *child, context, releaseStorage);
                ++child;
            } while (--remaining);
            BSTBTreePolicy_ClearNode(pool, *child, context, releaseStorage);
        }

        if (releaseStorage)
        {
            BSTObjectArenaScrapAlloc_Deallocate(pool, block);
            pool->nodeCapacity -= 10;
        }
        else
        {
            block->children[0] = pool->freeList;
            block->count = 0;
            pool->freeList = block;
        }
    }
    root = 0;
}
}   // namespace f4m_1424b9cd0

// @f4 0x1424b9dc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:606
namespace f4m_1424b9dd0 {
struct ScatterTableEntry1424b9dd0
{
    uint16_t key;
    ScatterTableEntry1424b9dd0* next;
};

struct ScatterTable1424b9dd0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1424b9dd0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_1424b9dd0(ScatterTable1424b9dd0* table, ScatterTableEntry1424b9dd0* entries, uint32_t hash, const uint16_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1424b9dd0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1424b9dd0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1424b9dd0* next = entry->next;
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
}   // namespace f4m_1424b9dd0

// @f4 0x1424b9e80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:606
namespace f4m_1424b9e90 {
struct ScatterTableEntry1424b9e90
{
    uint16_t key;
    ScatterTableEntry1424b9e90* next;
};

struct ScatterTable1424b9e90
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1424b9e90* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_1424b9e90(ScatterTable1424b9e90* table, ScatterTableEntry1424b9e90* entries, uint32_t hash, const uint16_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1424b9e90* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1424b9e90* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1424b9e90* next = entry->next;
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
}   // namespace f4m_1424b9e90

// @f4 0x1424b9f40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:606
namespace f4m_1424b9f50 {
struct ScatterTableEntry1424b9f50
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry1424b9f50* next;
};

struct ScatterTable1424b9f50
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1424b9f50* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1424b9f50(ScatterTable1424b9f50* table, ScatterTableEntry1424b9f50* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1424b9f50* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1424b9f50* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1424b9f50* next = entry->next;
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
}   // namespace f4m_1424b9f50

// @f4 0x1424ba010
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1181
namespace f4m_1424ba020 {
extern "C" {
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct IterEntry {
    uint32_t key;
    uint32_t val;
    IterEntry* next;
};
struct IterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;
    // src: PC_PDB_2019 0x1424ba020
    void PruneByKeyOrVal(const uint32_t* target);
};
void IterTable::PruneByKeyOrVal(const uint32_t* target) {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) { go = false; } else { ++cur; }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        uint32_t k = cur->key;
        uint32_t t = *target;
        if (k == t || cur->val == t) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC(&h, k, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) { bucket = bucket->next; }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) { ++cur; }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) { go2 = false; } else { ++cur; }
            }
        } else {
            do { ++cur; } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_1424ba020

// @f4 0x1424ba160
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1181
namespace f4m_1424ba170 {
extern "C" {
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct IterEntry {
    uint32_t key;
    uint32_t val;
    IterEntry* next;
};
struct RangeArg {
    uint16_t lo;
    uint16_t hi;
};
struct IterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;
    // src: PC_PDB_2019 0x1424ba170
    void PruneByRange(const RangeArg* r);
};
void IterTable::PruneByRange(const RangeArg* r) {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) { go = false; } else { ++cur; }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        uint32_t k = cur->key;
        uint16_t lo = r->lo;
        uint32_t v = cur->val;
        uint16_t ks = static_cast<uint16_t>(k >> 2);
        if ((ks >= lo && ks <= r->hi) || (static_cast<uint16_t>(v >> 2) >= lo && static_cast<uint16_t>(v >> 2) <= r->hi)) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC(&h, k, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) { bucket = bucket->next; }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) { ++cur; }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) { go2 = false; } else { ++cur; }
            }
        } else {
            do { ++cur; } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_1424ba170

// @f4 0x1424ba370
// Find<BSNavmeshClosedDoorInfo,ArrayEqualFunctor<BSNavmeshClosedDoorInfo,BSNavmeshClosedDoorInfo>,BSTArrayHeapAllocator,BSNavmeshClosedDoorInfo>   bstarrayalg.h:197
namespace f4m_1424ba380 {
struct TypedObject
{
    virtual ~TypedObject();
    virtual void Unk08();
    virtual int GetType();
};

struct TypedKey
{
    TypedObject* object;
    uint16_t id;
};

// BSTArray of object and id pairs.
struct TypedKeyArray : BSTArrayHeapAllocator, BSTArrayBase
{
    int Find_2(const TypedKey& key, uint32_t start);
};

// Returns the index of the first entry at or after start whose object type and id equal the key's, or -1.
int TypedKeyArray::Find_2(const TypedKey& key, uint32_t start)
{
    int found = -1;
    uint32_t count = size;
    for (uint32_t i = start; i < count && found == -1; ++i)
    {
        TypedKey* entries = static_cast<TypedKey*>(data);
        TypedObject* object = entries[i].object;
        if (key.object->GetType() == object->GetType() && key.id == entries[i].id)
            found = i;
    }
    return found;
}
}   // namespace f4m_1424ba380

// @f4 0x1424ba420
// Find<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator,BSNavmeshClosedDoorInfo>   bstarrayalg.h:220
namespace f4m_1424ba430 {
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    virtual unsigned GetType() const;
    virtual unsigned GetNumericID() const;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
};
struct BSNavmeshClosedDoorInfo {
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;
    unsigned short iTriangleIndex;
    bool operator==(const BSNavmeshClosedDoorInfo& other) const {
        const BSPathingDoor* door = spDoor.get();
        const unsigned otherID = other.spDoor->GetNumericID();
        return door->GetNumericID() == otherID
            && iTriangleIndex == other.iTriangleIndex;
    }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
};

template<class T, class Allocator, class Key>
// src: PC_PDB_2019 0x1424ba430
unsigned Find(const BSTArray<T, Allocator>& arArray, const Key& arValue)
{
    unsigned found = ~0u;
    const unsigned count = arArray.size;
    for (unsigned i = 0; i < count && found == ~0u; ++i) {
        if (arValue == arArray[i])
            found = i;
    }
    return found;
}

template unsigned Find(const BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>&, const BSNavmeshClosedDoorInfo&);
}   // namespace f4m_1424ba430

// @f4 0x1424ba4e0
// BSTSetBase<BSTSetTraits<unsigned short,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<`anonymous namespace'::OrphanVertexArray>   bstset.h:95
namespace f4m_1424ba4f0 {
void BSTScatterTableBase_ForEachImpl_3(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_3((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1424ba4f0

// @f4 0x1424ba520
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_91034c7380eae62857d8e42fc945bdc9> >   bstset.h:102
namespace f4m_1424ba530 {
extern "C" void BSNavmesh_UpdatePrecutState(void* ctx, uint32_t key, bool flag);
struct _1424ba530_Entry {
    uint32_t key;
    uint32_t pad04;
    _1424ba530_Entry* next;
};

struct _1424ba530_Iter {
    _1424ba530_Entry* cur;
    _1424ba530_Entry* end;

    _1424ba530_Iter(_1424ba530_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _1424ba530_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1424ba530_Entry* entries;

    _1424ba530_Iter Begin() const {
        return _1424ba530_Iter(entries, cap);
    }

    _1424ba530_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x1424ba530
void _1424ba530_TraverseEntries(_1424ba530_Table* table, void** ctx) {
    _1424ba530_Iter it = table->Begin();
    _1424ba530_Entry* end = table->End();
    while (it.cur != end) {
        BSNavmesh_UpdatePrecutState(*ctx, it.cur->key, true);
        it.Advance();
    }
}
}   // namespace f4m_1424ba530

// @f4 0x1424ba5c0
// BSTObjectArena<NiPointer<BSNavmeshObstacleData>,BSTObjectArenaScrapAlloc,128>::ForEach<<lambda_979a66ba3d582ad36347ae18f35144f5> >   bstobjectarena.h:401
namespace f4m_1424ba5d0 {
extern "C" void BSNavmeshObstacleCutter_CutNavmesh(void* a, void* b, void* c, uint8_t d, uint8_t e);

struct Cls_1424ba5d0 {
    uint8_t unk00[8];
    uint8_t* unk08;
    uint8_t unk10[0x20];
    uint8_t* unk30;
    uint32_t unk38;
};

extern "C" int BSTObjectArena_ForEach(Cls_1424ba5d0* self, void* arg)
{
    uint8_t* rbx = self->unk08;
    uint32_t esi = self->unk38;
    uint8_t* rdi = self->unk30;
    uint8_t* rbp = rbx + 0x400;
    void* r14 = arg;
    if (esi != 0) {
        do {
            void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r14) + 8);
            void* rcx = *reinterpret_cast<void**>(r14);
            --esi;
            BSNavmeshObstacleCutter_CutNavmesh(rcx, rdx, rdi, 1, 1);
            rdi += 8;
            if (rdi >= rbp) {
                rbx = *reinterpret_cast<uint8_t**>(rbx + 0x400);
                if (rbx != nullptr) {
                    rdi = rbx;
                    rbp = rbx + 0x400;
                }
            }
        } while (esi != 0);
    }
    return 1;
}
}   // namespace f4m_1424ba5d0

// @f4 0x1424ba6b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1505
namespace f4m_1424ba6c0 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* manager, int32_t* state);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A heap-allocated BSTArray of plain elements.
struct OwnedArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
};

struct TableEntry
{
    void* key;
    OwnedArray* value;
    TableEntry* next;
};

struct EntryIterator
{
    TableEntry* current;
    TableEntry* limit;

    EntryIterator() : current(0), limit(0) {}

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < limit)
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
        {
            ++current;
        } while (current < limit && !current->next);
    }
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    EntryIterator Begin() const
    {
        EntryIterator begin;
        if (entries)
        {
            begin.current = entries;
            begin.limit = entries + capacity;
            begin.SkipEmpty();
        }
        return begin;
    }

    TableEntry* End() const
    {
        return entries ? entries + capacity : 0;
    }

    void BSTScatterTableBase_ForEachImpl_2();
};

// Frees every array value held in the table.
void EntryTable::BSTScatterTableBase_ForEachImpl_2()
{
    EntryIterator current = Begin();
    TableEntry* end = End();
    if (current.current != end)
    {
        do
        {
            OwnedArray* value = current.current->value;
            if (value)
                value->Destroy();
            current.Advance();
        } while (current.current != end);
    }
}
}   // namespace f4m_1424ba6c0

// @f4 0x1424ba7a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1505
namespace f4m_1424ba7b0 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int lambda_7d0a68da_op_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_4(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = lambda_7d0a68da_op_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_1424ba7b0

// @f4 0x1424ba840
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1505
namespace f4m_1424ba850 {
struct Context_1424ba850 {
    uint8_t pad00[0x38];
    uint32_t count;
};

struct Functor_1424ba850 {
    Context_1424ba850* ctx;
    bool* valid;
};

struct Entry_1424ba850 {
    uint32_t key;
    uint32_t val;
    Entry_1424ba850* next;
};

struct Iter_1424ba850 {
    Entry_1424ba850* cur;
    Entry_1424ba850* end;

    __forceinline Iter_1424ba850(Entry_1424ba850* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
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

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_1424ba850 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_1424ba850* entries;

    void ForEach(Functor_1424ba850* w);
};

void Table_1424ba850::ForEach(Functor_1424ba850* w) {
    Iter_1424ba850 it(entries, capacity);
    Entry_1424ba850* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        uint32_t k = it.cur->key;
        uint32_t v = it.cur->val;
        uint32_t limit = w->ctx->count;
        int32_t kType = static_cast<int32_t>(k & 3);
        uint16_t kIdx = static_cast<uint16_t>(k >> 2);
        bool ok = false;
        if (kIdx < limit && kType >= 0 && kType <= 2) {
            uint16_t vIdx = static_cast<uint16_t>(v >> 2);
            int32_t vType = static_cast<int32_t>(v & 3);
            if (vIdx == 0xFFFF || (vIdx < limit && vType >= 0 && vType <= 2)) {
                ok = true;
            }
        }
        if (ok) {
            cont = 1;
        } else {
            *w->valid = false;
            cont = 0;
        }
        it.Advance();
    }
}
}   // namespace f4m_1424ba850

// @f4 0x1424ba920
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1505
namespace f4m_1424ba930 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int lambda_a8f557d9_op_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_5(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = lambda_a8f557d9_op_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_1424ba930

// @f4 0x1424ba9c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1505
namespace f4m_1424ba9d0 {
struct Slot1424ba9d0 { uint16_t keyA; uint16_t keyB; uint32_t field_4; void* object; };
struct SlotOwner1424ba9d0 { uint32_t field_0; uint32_t count; uint64_t field_8; uint64_t field_10; uint64_t field_18; Slot1424ba9d0* slots; };
extern "C" { int lambda_aaba3fac_op_call(void* context, uint16_t keyA, uint16_t keyB); }
// src: reasoned name (iterates occupied slots and calls back).
int VisitOccupiedSlots(SlotOwner1424ba9d0* owner, void* context)
{
    Slot1424ba9d0* slots = owner->slots;
    Slot1424ba9d0* end2 = nullptr;
    Slot1424ba9d0* it = nullptr;
    Slot1424ba9d0* end1 = nullptr;
    if (slots != nullptr)
    {
        end1 = slots + owner->count;
        it = slots;
        bool done = false;
        while (!done && it < end1) { if (it->object != nullptr) { done = true; break; } ++it; }
    }
    if (owner->slots != nullptr)
    {
        end2 = slots + owner->count;
    }
    int result = 1;
    if (it != end2)
    {
        do
        {
            if (result != 1)
                break;
            result = lambda_aaba3fac_op_call(context, it->keyA, it->keyB);
            do { ++it; } while (it < end1 && it->object == nullptr);
        } while (it != end2);
    }
    return result;
}
}   // namespace f4m_1424ba9d0

// @f4 0x1424baa60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1505
namespace f4m_1424baa70 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(Key key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
    typedef Hash hash_type;
};

template <class Traits>
class BSTScatterTableKernel {
protected:
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;

    unsigned char tableState[4];
    unsigned int capacity;
    unsigned char kernelState[0x11];

public:
    struct NoOpPreviousValueFunctor {};
    unsigned int GetCapacity() const { return capacity; }

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key,
               const Value& value, PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>,
                            private Traits::allocator_type {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Value Value;
    typedef typename Kernel::Entry Entry;

    Entry* entries;

    void Rehash();

public:
    struct iterator {
        Entry* current;
        Entry* limit;

        iterator(Entry* entries, unsigned int capacity)
            : current(0), limit(0) {
            if (entries) {
                limit = entries + capacity;
                current = entries;
                bool done;
                do {
                    done = current >= limit || current->next;
                    if (!done)
                        ++current;
                } while (!done);
            }
        }

        explicit iterator(Entry* last) : current(last), limit(last) {}

        const Entry& operator*() const { return *current; }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }

        iterator& operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
    };

    iterator begin() const {
        return iterator(entries, this->capacity);
    }

    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;

    iterator end() const {
        Entry* last = entries ? entries + this->capacity : 0;
        return iterator(last);
    }

    void Insert(Key key, const Value& value) {
        const unsigned int hash = Traits::hash_type::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        if (this->SetAt(entries, hash, key, value, previousValue))
            return;
        do {
            Rehash();
        } while (!this->SetAt(entries, hash, key, value, previousValue));
    }
};


namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

typedef BSTScatterTableEntry<unsigned short, unsigned short, BSTScatterTableDefaultKVStorage> ShortEntry;
typedef BSTScatterTableTraits<unsigned short, unsigned short, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned short>,
                              BSTScatterTableHeapAllocator<ShortEntry>, 8> ShortTraits;
typedef BSTScatterTableBase<ShortTraits> ShortTable;

// 24-byte record looked up by index.
struct Record_1424baa70
{
    void* pUnk00;
    void* pUnk08;
    unsigned int uiFlags;
    unsigned int uiUnk14;
};

struct Owner_1424baa70
{
    unsigned char cData[0x28];
    Record_1424baa70* pRecords;
};

// a packed key: the record index above the two low bits, flag bit 1
inline void UnpackKey(unsigned short ausKey, unsigned short& arusIndex, unsigned int& aruiFlags)
{
    arusIndex = ausKey >> 2;
    aruiFlags = ausKey & 2;
}

struct lambda_1424baa70
{
    const unsigned short& usMatch;
    unsigned short& usIndex;
    unsigned int& uiFlags;
    Owner_1424baa70* pOwner;
    bool& bFound;

    BSContainer::ForEachResult operator()(const ShortEntry& arEntry) const
    {
        const unsigned short usKey = arEntry.key;
        if (arEntry.value == usMatch)
        {
            UnpackKey(usKey, usIndex, uiFlags);
            Record_1424baa70* pRecord = &pOwner->pRecords[usIndex];
            bFound = true;
            if (pRecord && !(bool)((pRecord->uiFlags >> 5) & 1))
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1424baa70
template <>
template <>
void ShortTable::ForEachImpl<lambda_1424baa70>(const lambda_1424baa70& aFunctor) const
{
    ShortTable::iterator it = begin();
    const ShortTable::iterator itEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        eResult = aFunctor(*it);
}
}   // namespace f4m_1424baa70

// @f4 0x1424bab50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1505
namespace f4m_1424bab60 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int lambda_ea94318d_op_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_6(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = lambda_ea94318d_op_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_1424bab60

// @f4 0x1424babf0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1505
namespace f4m_1424bac00 {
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
class BSNavmesh {
public:
    // BSNavmesh::UpdatePrecutState  // src: modding community (Buffout 4 PDB)
    void BSNavmesh_UpdatePrecutState(uint32_t triangle, bool precut);
};

// A hash table: a set.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class TriangleSet {
public:
    struct Entry {
        uint32_t key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<uint,BSTScatterTableDefaultHashPolicy,BSTScatterTableH  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_7(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_91034c7380eae62857d8e42fc945bdc9_>: marks each triangle precut (the lambda's type has no name in C++).
struct SetWork91034c73 {
    BSContainer::ForEachResult operator()(const uint32_t& key)
    {
        data->BSNavmesh_UpdatePrecutState(key, true);
        return BSContainer::kContinue;
    }

    BSNavmesh*& data;
};

// Calls the functor on each used entry until it says to stop.
template <>
void TriangleSet::BSTScatterTableBase_ForEachImpl_7<SetWork91034c73>(SetWork91034c73& functor)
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
}   // namespace f4m_1424bac00

// @f4 0x1424bac90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:1520
namespace f4m_1424baca0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown1424baca0ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424baca0Functor {
    const void* const* vtable;
    Unknown1424baca0ScrapAllocator* allocator;
};

// One entry of a BSTSet<unsigned short>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown1424baca0Entry {
    uint16_t value;
    Unknown1424baca0Entry* pNext;
};

namespace {
// The vertices of a navmesh that no triangle uses: a BSScrapArray<unsigned short>.  src: PC_PDB_2019 (OrphanVertexArray)
struct OrphanVertexArray : public Unknown1424baca0ScrapAllocator, public BSTArrayBase {
    void operator()(uint16_t ausVertex)
    {
        Unknown1424baca0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint16_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<uint16_t*>(data) + index) uint16_t(ausVertex);
        }
    }
};
}

// Hands each entry's value to the set's visitor.  src: PC_PDB_2019 (SetForEachShimFunctor)
struct Unknown1424baca0Shim {
    void operator()(const Unknown1424baca0Entry& arEntry) { func(arEntry.value); }

    OrphanVertexArray& func;
};
// A position in the set: the entry and the end of the table.
struct Unknown1424baca0Iterator {
    Unknown1424baca0Iterator(Unknown1424baca0Entry* entry, Unknown1424baca0Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->pNext; }

    Unknown1424baca0Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
        return *this;
    }
    bool operator!=(Unknown1424baca0Entry* other) const { return entry != other; }

    Unknown1424baca0Entry* entry;
    Unknown1424baca0Entry* last;
};

// A BSTSet<unsigned short>.  src: PC_PDB_2019 (BSTScatterTableBase layout)
class Unknown1424baca0Set {
public:
    Unknown1424baca0Iterator begin() const
    {
        Unknown1424baca0Iterator it(nullptr, nullptr);
        if (pTable) {
            it.entry = pTable;
            it.last = pTable + uiSize;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown1424baca0Entry* end() const
    {
        Unknown1424baca0Entry* last;
        if (pTable) {
            last = pTable + uiSize;
        } else {
            last = nullptr;
        }
        return last;
    }

protected:
    void BSTScatterTableBase_ForEachImpl_3(Unknown1424baca0Shim& aFunctor) const;

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Unknown1424baca0Entry* pTerminator;
    uint64_t unk18;
    Unknown1424baca0Entry* pTable;
};

// Visits every used entry of the set.  src: PC_PDB_2019 0x1424baca0
void Unknown1424baca0Set::BSTScatterTableBase_ForEachImpl_3(Unknown1424baca0Shim& aFunctor) const
{
    Unknown1424baca0Iterator it = begin();
    Unknown1424baca0Entry* last = end();
    while (it != last) {
        aFunctor(*it.entry);
        ++it;
    }
}
}   // namespace f4m_1424baca0

// @f4 0x1424bae60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:342
namespace f4m_1424bae70 {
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
}   // namespace f4m_1424bae70

// @f4 0x1424baed0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocato   bstscattertable.h:342
namespace f4m_1424baee0 {
struct Object_1424baee0 {
    virtual void unk00();
    virtual void unk08();

    uint32_t field08;
};

struct NameEntry_1424baee0 {
    uint16_t key;          
    uint16_t unk02;        
    uint32_t unk04;        
    Object_1424baee0* value; 
    NameEntry_1424baee0* next;       
};

struct NameTable_1424baee0 {
    uint32_t unk00;        
    uint32_t mask;         
    uint64_t field08;        
    NameEntry_1424baee0* end;        
    uint64_t unk18;        
    NameEntry_1424baee0* buckets;    
};

bool BSTScatterTableKernel_GetAt(NameTable_1424baee0* table, NameEntry_1424baee0* buckets, uint32_t hash, const uint16_t* key, Object_1424baee0** out)
{
    NameEntry_1424baee0* found = 0;

    if (buckets != 0)
    {
        NameEntry_1424baee0* entry = &buckets[hash & (table->mask - 1)];
        if (entry != 0 && entry->next != 0)
        {
            do
            {
                if (entry->key == *key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
    {
        Object_1424baee0* incoming = found->value;
        Object_1424baee0* current = *out;
        if (current != incoming)
        {
            if (incoming != 0)
                _InterlockedIncrement((long*)&incoming->field08);
            *out = incoming;
            if (current != 0 && _InterlockedDecrement((long*)&current->field08) == 0)
                current->unk08();
        }
    }

    return result;
}
}   // namespace f4m_1424baee0

// @f4 0x1424bc250
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::E   bstbtree.h:531
namespace f4m_1424bc260 {
struct Entry {
  unsigned short key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(unsigned short v) : key(v) {}
  operator unsigned short() const { return key; }
};
struct TreeNode {
  Entry keys[10];
  TreeNode *children[11];
  unsigned size;
  void BSTBTreePolicy_ShiftRight(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
// src: PDB specialization of BSTBTreePolicy::InsertEntry for
// BSTScrapSet<unsigned short>.
struct ScrapTree {
  TreeNode *BSTBTreePolicy_NewNode();
  bool BSTBTreePolicy_InsertEntry(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        BSTBTreePolicy_InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 10) {
    node->BSTBTreePolicy_ShiftRight(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = BSTBTreePolicy_NewNode();
  if (hi < 5) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, 4);
    unsigned n = 4 - hi;
    if (n) {
      size_t bytes = n * sizeof(unsigned short);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, 10, node->keys + 5, 10);
    memcpy_s(right->children + 1, 40, node->children + 6, 40);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 5;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, 5);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode(0, node, 6, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 5)
      right->BSTBTreePolicy_MoveToNode(dest, node, 5 + dest, 5 - dest);
  }
  node->size = 5;
  right->size = 5;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_1424bc260

// @f4 0x1424bc530
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::E   bstbtree.h:461
namespace f4m_1424bc540 {
struct BSTObjectArenaScrapAlloc {
    void* arena;
};
template <class Key> class BSTScrapSet {
public:
    struct Entry { Key key; Entry() {} Entry(const Entry& rhs) : key(rhs.key) {} };
};

extern bool BSTBTreePolicy_InsertEntry(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, unsigned short const &arKey, unsigned short const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false> UShortTree;
template <>
class BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef BSTScrapSet<unsigned short>::Entry Entry;
    struct Node {
        Entry keys[10];
        Node *children[11];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const unsigned short &arKey, const unsigned short &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x1424bc540
bool UShortTree::InsertEntry(Node *&arpNode, const unsigned short &arKey, const unsigned short &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    Node *oldRoot = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = BSTBTreePolicy_InsertEntry(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaScrapAlloc_Allocate(this, 128));
            uiAllocatedSize += 10;
        }
        root->size = 1;
        root->children[0] = oldRoot;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace f4m_1424bc540

// @f4 0x1424bc610
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned sho   bstbtree.h:507
namespace f4m_1424bc620 {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry_2(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode_1424bc620 {
    char pad_a[0x18];
    PoolNode_1424bc620 *next;
    char pad_b[0x50];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool_1424bc620 {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode_1424bc620 *slot;
    PoolNode_1424bc620 *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch_1424bc620(SlotPool_1424bc620 *pool, unsigned long long a2,
                             unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode_1424bc620 *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode_1424bc620 *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->node_count += 0xa;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry_2(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace f4m_1424bc620

// @f4 0x1424bc6b0
// IsInArray<unsigned short,ArrayEqualFunctor<unsigned short,unsigned short>,BSScrapArrayAllocator,unsigned short>   bstarrayalg.h:305
namespace f4m_1424bc6c0 {
struct SearchData
{
    uint8_t unknown000[0x8];
    uint16_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool IsInArray_f(SearchData* object, uint16_t* value)
{
    uint32_t count = object->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        uint64_t position = 0;
        do
        {
            if (found != -1)
                break;
            if (object->entries[position] == *value)
                found = (int)index;
            ++index;
            ++position;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_1424bc6c0

// @f4 0x1424bc710
// IsInArray<unsigned short,BSScrapArrayAllocator,unsigned short>   bstarrayalg.h:310
namespace f4m_1424bc720 {
struct SearchData
{
    uint8_t unknown000[0x8];
    uint16_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool IsInArray_2(SearchData* object, uint16_t* value)
{
    uint32_t count = object->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        uint64_t position = 0;
        do
        {
            if (found != -1)
                break;
            if (object->entries[position] == *value)
                found = (int)index;
            ++index;
            ++position;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_1424bc720

// @f4 0x1424bc770
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:962
namespace f4m_1424bc780 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1424bc780

// @f4 0x1424bc830
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:962
namespace f4m_1424bc840 {
struct ScatterEntry
{
    uint32_t key;    // 00
    uint32_t value;  // 04
    ScatterEntry* next;  // 08
};

struct ScatterTable
{
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    uint32_t freeOffset;     // 0C
    uint64_t unk10;          // 10
    void* allocator;         // 18
    ScatterEntry* entries;   // 20
};

typedef void (*ScatterEntryFunc)(ScatterEntry* entry, uint32_t* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_2(ScatterTable* table, ScatterEntryFunc func, bool release)
{
    ScatterEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count--) {
            if (entry->next) {
                func(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (release) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeOffset = table->capacity;
}
}   // namespace f4m_1424bc840

// @f4 0x1424bc8d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<   bstscattertable.h:962
namespace f4m_1424bc8e0 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_1424bc8e0()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject_1424bc8e0
{
public:
	virtual ~RefObject_1424bc8e0();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer_1424bc8e0
{
	RefObject_1424bc8e0* m_object;

	~RefPointer_1424bc8e0()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_1424bc8e0
{
	void* m_key;                        // 00
	RefPointer_1424bc8e0 m_value;       // 08
	HashMapEntry_1424bc8e0* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_1424bc8e0
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_1424bc8e0* m_entries;  // 20

	void BSTScatterTableBase_KillTable_3(void (*a_visit)(HashMapEntry_1424bc8e0*, RefPointer_1424bc8e0*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_1424bc8e0::BSTScatterTableBase_KillTable_3(void (*a_visit)(HashMapEntry_1424bc8e0*, RefPointer_1424bc8e0*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry_1424bc8e0* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject_1424bc8e0* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry_1424bc8e0* entries = m_entries;
			GetMemoryManager_1424bc8e0().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace f4m_1424bc8e0

// @f4 0x1424bc9d0
// BSPathingStreamRead::Read<BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator> >   bspathingstream.h:122
namespace f4m_1424bc9e0 {
extern "C" void BSTArray_SetSize(void* self, uint32_t count);
extern "C" void BSNavmeshTriangleDoorPortal_Read(void* item, void* src);

struct Cls_1424bc9e0 {
    void** vtable;
};

struct Arr_1424bc9e0 {
    void* data;
    uint32_t size;
};

extern "C" bool BSPathingStreamRead_Read(Cls_1424bc9e0* self, Arr_1424bc9e0* arr)
{
    uint32_t count;
    void (*fn)(Cls_1424bc9e0*, uint32_t*) = reinterpret_cast<void (*)(Cls_1424bc9e0*, uint32_t*)>(self->vtable[4]);
    fn(self, &count);
    BSTArray_SetSize(arr, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arr->data) + (static_cast<uint64_t>(i) << 4);
            BSNavmeshTriangleDoorPortal_Read(item, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_1424bc9e0

// @f4 0x1424bca50
// BSPathingStreamRead::Read<BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator> >   bspathingstream.h:122
namespace f4m_1424bca60 {
extern "C" void BSTArray_SetSize_2(void* self, uint32_t count);
extern "C" void BSNavmeshCoverEdge_Read(void* item, void* arg);

struct Cls_1424bca60 {
    void** vtable;
};

extern "C" bool BSPathingStreamRead_Read_2(Cls_1424bca60* self, void* list)
{
    uint32_t count;
    void** vtable = self->vtable;
    typedef void (*GetCountFn)(Cls_1424bca60*, uint32_t*);
    reinterpret_cast<GetCountFn>(vtable[4])(self, &count);
    BSTArray_SetSize_2(list, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = *reinterpret_cast<void***>(list);
            BSNavmeshCoverEdge_Read(data + i, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_1424bca60

// @f4 0x1424bcad0
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::Search<BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,   bstbtree.h:966
namespace f4m_1424bcae0 {

// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,
//   BSTObjectArenaScrapAlloc,128,0>::Search<NoOpFunctor>
// src: PC_PDB_2019 0x1424bcae0  (bscore/bstbtree.h)
//
// Stand-in for the policy class. Layout taken from the game's code:
// ushort keys at +0x00 (key[i] -> [node + i*2]), child pointers at +0x18
// (child[i] -> [node + i*8 + 0x18]), key count dword at +0x70.

struct BSTBTreePolicy_ush
{
	struct Node
	{
		unsigned short mKeys[12];       // 0x00
		Node *         mChildren[10];   // 0x18
		uint32_t       mFlags;          // 0x68
		uint8_t        pad0[4];         // 0x6c
		uint32_t       mCount;          // 0x70
		uint8_t        pad1[12];        // 0x74
	};

	struct NoOpFunctor
	{
		inline bool operator()(unsigned short &aKey, unsigned short &aData) { return true; }
	};

	static bool BSTBTreePolicy_Search(const Node *apNode, const unsigned short &arKey, NoOpFunctor &arFunctor);
};

bool BSTBTreePolicy_ush::BSTBTreePolicy_Search(const Node *apNode, const unsigned short &arKey, NoOpFunctor &arFunctor)
{
	for (;;)
	{
		uint32_t uiLow = 0;							// 973
		const uint32_t uiCount = apNode->mCount;	// 972
		uint32_t uiHigh = uiCount;					// 974
		while (apNode->mCount)						// 976
		{
			const uint32_t uiMid = (uiHigh + uiLow) >> 1;	// 978
			if (arKey <= apNode->mKeys[uiMid])				// 979
				uiHigh = uiMid;								// 981
			else
				uiLow = uiMid + 1;							// 985
			if (uiLow >= uiHigh)							// 976
				break;
		}
		const unsigned short usKey = arKey;
		if ((uiHigh < uiCount) && (apNode->mKeys[uiHigh] == usKey))	// 988
			return true;
		apNode = apNode->mChildren[uiHigh];					// 995
		if (apNode == nullptr)								// 997
			return false;									// 998
	}
}
}   // namespace f4m_1424bcae0

// @f4 0x1424bcb50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:438
namespace f4m_1424bcb60 {
struct ScatterEntry_1424bcb60 {
    uint16_t key;
    ScatterEntry_1424bcb60* next;
    ScatterEntry_1424bcb60(const uint16_t& newKey, ScatterEntry_1424bcb60* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1424bcb60;
extern ScatterEntry_1424bcb60* BSTScatterTableKernel_GetNewEntry(ScatterTable_1424bcb60* table, ScatterEntry_1424bcb60* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1424bcb60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1424bcb60* sentinel;
    bool SetAt(ScatterEntry_1424bcb60* entries, uint32_t hash, const uint16_t* key);
};

// src: PC_PDB_2019 0x1424bcb60
bool ScatterTable_1424bcb60::SetAt(ScatterEntry_1424bcb60* entries, uint32_t hash, const uint16_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_1424bcb60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1424bcb60(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1424bcb60* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1424bcb60* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1424bcb60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1424bcb60(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1424bcb60), entry, sizeof(ScatterEntry_1424bcb60));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1424bcb60(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1424bcb60

// @f4 0x1424bcc90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:438
namespace f4m_1424bcca0 {
struct ScatterEntry_1424bcca0 {
    uint16_t key;
    uint32_t value;
    ScatterEntry_1424bcca0* next;

    void Set(const uint16_t& newKey, const uint32_t& newValue, ScatterEntry_1424bcca0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1424bcca0;
extern ScatterEntry_1424bcca0* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_1424bcca0* table, ScatterEntry_1424bcca0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_1424bcca0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1424bcca0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1424bcca0* entries, uint32_t hash, const uint16_t* key, const uint32_t* value);
};

bool ScatterTable_1424bcca0::InsertEntry(ScatterEntry_1424bcca0* entries, uint32_t hash, const uint16_t* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1424bcca0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1424bcca0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1424bcca0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1424bcca0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1424bcca0), entry, sizeof(ScatterEntry_1424bcca0));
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
}   // namespace f4m_1424bcca0

// @f4 0x1424bce10
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Ent   bstbtree.h:251
namespace f4m_1424bce20 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_1424bce20

// @f4 0x1424bce30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:1058
namespace f4m_1424bce40 {
struct Table_1424bce40
{
    char pad0[0x20];
    void* entries;      // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(Table_1424bce40* table, void* entries, uint32_t hash, uint16_t* key, void* a, void* b);
void BSTScatterTableBase_Rehash_3(Table_1424bce40* table);

bool BSTScatterTableBase_SetAtImpl(Table_1424bce40* table, uint16_t* key, void* a, void* b)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC(&hashValue, *key, 0);
    uint32_t hash = hashValue;
    bool found = BSTScatterTableKernel_SetAt_3(table, table->entries, hash, key, a, b);
    while (!found)
    {
        BSTScatterTableBase_Rehash_3(table);
        found = BSTScatterTableKernel_SetAt_3(table, table->entries, hash, key, a, b);
    }
    return found;
}
}   // namespace f4m_1424bce40

// @f4 0x1424bcec0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:1058
namespace f4m_1424bced0 {
struct ShortKeyEntry
{
    uint16_t key;  // 00
    uint32_t value;  // 04
    ShortKeyEntry* next;  // 08
};

struct ShortKeyInsertHint
{
};

void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);

// A scatter table keyed by a 16-bit value, allocated from the scrap heap.
struct ShortKeyScrapScatterTable1424c0ad0
{
    uint32_t unk00;  // 00
    uint32_t capacity;  // 04
    uint32_t freeCount;  // 08
    uint32_t freeOffset;  // 0C
    ShortKeyEntry* sentinel;  // 10
    void* allocator;  // 18
    ShortKeyEntry* entries;  // 20

    bool BSTScatterTableKernel_SetAt_4(ShortKeyEntry* table, uint32_t hash, const uint16_t& key, const uint32_t& value, ShortKeyInsertHint& hint);
    void BSTScatterTableBase_SetAtImpl_2(const uint16_t& key, const uint32_t& value, ShortKeyInsertHint& hint);
};

void GrowShortKeyScrapScatterTable_1424c0ad0(ShortKeyScrapScatterTable1424c0ad0* table);

// Inserts (or replaces) the value for key, growing the table until the insert succeeds.
void ShortKeyScrapScatterTable1424c0ad0::BSTScatterTableBase_SetAtImpl_2(const uint16_t& key, const uint32_t& value, ShortKeyInsertHint& hint)
{
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, key, 0);
    uint32_t hash = crc;
    while (!BSTScatterTableKernel_SetAt_4(entries, hash, key, value, hint))
        GrowShortKeyScrapScatterTable_1424c0ad0(this);
}
}   // namespace f4m_1424bced0

// @f4 0x1424bcf50
// BSPathingStreamWrite::Write<BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_1424bcf60 {
extern "C" void BSNavmeshEdgeExtraInfo_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshEdgeExtraInfo_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 12;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424bcf60

// @f4 0x1424bcfb0
// BSPathingStreamWrite::Write<BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_1424bcfc0 {
extern "C" void BSNavmeshTriangle_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write_2(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshTriangle_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 24;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424bcfc0

// @f4 0x1424bd010
// BSPathingStreamWrite::Write<BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_1424bd020 {
extern "C" void BSNavmeshTriangleDoorPortal_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write_3(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshTriangleDoorPortal_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 16;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424bd020

// @f4 0x1424bd070
// BSPathingStreamWrite::Write<BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_1424bd080 {
// Source object whose fifth virtual method prepares a destination for the elements.
struct SourceObject {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void prepare(uint32_t count) = 0;
};

// Array of 12-byte elements: data pointer, capacity and element count.
struct ElementArray {
    void* data;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t count;
};

extern "C" void BSNavmeshVertex_Write(void* element, SourceObject* source);

// BSPathingStreamWrite_Write_4: prepares the source for count elements, then constructs each element.
bool BSPathingStreamWrite_Write_4(SourceObject* source, ElementArray* elements) {
    uint32_t count = elements->count;
    source->prepare(count);
    for (uint32_t i = 0; i < count; ++i) {
        BSNavmeshVertex_Write(static_cast<char*>(elements->data) + i * 12, source);
    }
    return true;
}
}   // namespace f4m_1424bd080

// @f4 0x1424bd0e0
// BSPathingStreamWrite::Write<BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_1424bd0f0 {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(uint32_t count) = 0;
};

struct ItemList
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BSNavmeshCoverEdge_Write(void** entry, Object* object);

bool BSPathingStreamWrite_Write_5(Object* object, ItemList* list)
{
    uint32_t count = list->count;
    object->unknown020(count);
    for (uint32_t i = 0; i < count; ++i)
        BSNavmeshCoverEdge_Write(&list->entries[i], object);
    return true;
}
}   // namespace f4m_1424bd0f0

// @f4 0x1424bd150
// BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>::BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424bd160 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1424bd160

// @f4 0x1424bd170
// BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424bd180 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424bd180

// @f4 0x1424bd190
// BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424bd1a0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424bd1a0

// @f4 0x1424bd1b0
// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424bd1c0 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

struct DynamicArray
{
    ArrayStorage storage;
    ArraySize size;

    DynamicArray* BSTArray_ctor_4();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);

DynamicArray* DynamicArray::BSTArray_ctor_4()
{
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&size);
    return this;
}
}   // namespace f4m_1424bd1c0

// @f4 0x1424bd1d0
// BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>::BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424bd1e0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_5: construct the array allocator and base, then return it.
void* BSTArray_ctor_5(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424bd1e0

// @f4 0x1424bd1f0
// BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>::BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424bd200 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_6: construct the array allocator and base, then return it.
void* BSTArray_ctor_6(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424bd200

// @f4 0x1424bd210
// BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>::BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424bd220 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_7: construct the array allocator and base, then return it.
void* BSTArray_ctor_7(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424bd220

// @f4 0x1424bd230
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424bd240 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_8: construct the array allocator and base, then return it.
void* BSTArray_ctor_8(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424bd240

// @f4 0x1424bd250
// BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator>::BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424bd260 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_9: construct the array allocator and base, then return it.
void* BSTArray_ctor_9(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424bd260

// @f4 0x1424bd270
// BSTBTree<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrap   bstbtree.h:1212
namespace f4m_1424bd280 {
// BSTObjectArenaScrapAllocBase_ctor: base subobject constructor (stores an allocator at offset 0).
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* self);

// BSTObjectArenaScrapAlloc_Allocate: allocates a block via the object's allocator (src: call graph).
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* self, uint32_t count);

struct AllocBlock {
    char pad00[0x18];
    void* field18;
    char pad20[0x50];
    uint32_t field70;
};

struct TargetObject {
    void* allocator;
    uint32_t field08;
    uint32_t field0C;
    AllocBlock* field10;
    void* field18;
};

// BSTBTree_ctor: constructor of an object owning an allocated block.
TargetObject* BSTBTree_ctor(TargetObject* self)
{
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->field0C = 10;
    self->field08 = 0;
    self->field10 = 0;
    self->field18 = 0;
    AllocBlock* block = (AllocBlock*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
    block->field70 = 0;
    block->field18 = 0;
    self->field10 = block;
    return self;
}
}   // namespace f4m_1424bd280

// @f4 0x1424bd2c0
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObje   bstbtree.h:212
namespace f4m_1424bd2d0 {
struct Heap;
struct ScratchBlock
{
    size_t capacity;
    void* begin;
    void* end;
    ScratchBlock* next;
    uint8_t storage[0x50];
    uint32_t used;
};

struct ScratchAllocator
{
    Heap* heap;
    uint32_t allocationCount;
    uint32_t growthLimit;
    ScratchBlock* first;
    ScratchBlock* last;
};

ScratchAllocator* BSTObjectArenaScrapAllocBase_ctor(ScratchAllocator* allocator);
ScratchBlock* BSTObjectArenaScrapAlloc_Allocate(ScratchAllocator* allocator, uint32_t size);

ScratchAllocator* BSTBTreePolicy_ctor(ScratchAllocator* allocator)
{
    BSTObjectArenaScrapAllocBase_ctor(allocator);
    allocator->growthLimit = 10;
    allocator->allocationCount = 0;
    allocator->first = 0;
    allocator->last = 0;
    ScratchBlock* block = BSTObjectArenaScrapAlloc_Allocate(allocator, 0x80);
    block->used = 0;
    block->next = 0;
    allocator->first = block;
    return allocator;
}
}   // namespace f4m_1424bd2d0

// @f4 0x1424bd370
// BSTDefaultScrapScatterTable<unsigned short,unsigned int>::BSTDefaultScrapScatterTable<unsigned short,unsigned int>   bstscraphashmap.h:63
namespace f4m_1424bd380 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScrapScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1424bd380

// @f4 0x1424bd410
// BSTHashMapBase<BSTHashMapTraits<unsigned short,unsigned short,BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<BSTHas   bsthashmap.h:151
namespace f4m_1424bd420 {
struct Result
{
    uint8_t unknown000[0x18];
    void* unknown018;
    uint8_t unknown020[0x50];
    uint32_t unknown070;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTHashMapBase_ctor(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 0xa;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown070 = 0;
    result->unknown018 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1424bd420

// @f4 0x1424bd460
// BSTHashMapBase<BSTHashMapTraits<unsigned short,unsigned int,BSTDefaultScrapScatterTable<unsigned short,unsigned int> > >::BSTHashMapBase<BSTHashMapTraits<unsigned short,unsigned int,BSTDefaultScrapSca   bsthashmap.h:153
namespace f4m_1424bd470 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor_2(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1424bd470

// @f4 0x1424bd4c0
// BSTObjectArena<NiPointer<BSNavmeshObstacleData>,BSTObjectArenaScrapAlloc,128>::BSTObjectArena<NiPointer<BSNavmeshObstacleData>,BSTObjectArenaScrapAlloc,128>   bstobjectarena.h:145
namespace f4m_1424bd4d0 {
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
}   // namespace f4m_1424bd4d0

// @f4 0x1424bd520
// BSTScatterTable<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<unsigned short,unsigned short,BSTSetKeyValuePolicy,   bstscattertable.h:1593
namespace f4m_1424bd530 {
void BSTScatterTableBase_ctor_2(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_1424bd530

// @f4 0x1424bd5a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:1012
namespace f4m_1424bd5b0 {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char DAT_1438a3a90;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor_2(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&DAT_1438a3a90);
    HashEntry* entries;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&DAT_1438cc980, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace f4m_1424bd5b0

// @f4 0x1424bd680
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:1012
namespace f4m_1424bd690 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438a3a8c;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_1424bd690 {
    uint64_t payload[1];
    ScrapEntry_1424bd690* next;
};

struct ScrapStorage_1424bd690 {
    ScrapHeap* heap;
    ScrapEntry_1424bd690* entries;

    ScrapStorage_1424bd690() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_1424bd690 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_1424bd690 storage;

    void ClearEntries() {
        ScrapEntry_1424bd690* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x10)
    ScrapTable_1424bd690(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_1424bd690(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_1424bd690::ScrapTable_1424bd690(uint32_t initialSize)
    : capacity(CalcPow2Cap_1424bd690(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438a3a8c),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_1424bd690*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_1424bd690), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_1424bd690

// @f4 0x1424bd930
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short,unsigned int,BSTSca   bstscraphashmap.h:32
namespace f4m_1424bd940 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1424bd940

// @f4 0x1424bd970
// BSTScrapHashMap<unsigned short,unsigned int>::BSTScrapHashMap<unsigned short,unsigned int>   bstscraphashmap.h:83
namespace f4m_1424bd980 {
void BSTScatterTableBase_ctor(void*);

void* BSTScrapHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1424bd980

// @f4 0x1424bd990
// BSTScrapSet<unsigned short>::BSTScrapSet<unsigned short>   bstscrapset.h:48
namespace f4m_1424bd9a0 {
struct Result
{
    uint8_t unknown000[0x18];
    void* unknown018;
    uint8_t unknown020[0x50];
    uint32_t unknown070;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTScrapSet_ctor(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 0xa;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown070 = 0;
    result->unknown018 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1424bd9a0

// @f4 0x1424bd9e0
// BSTSet<unsigned short,BSTScatterTableDefaultHashPolicy>::BSTSet<unsigned short,BSTScatterTableDefaultHashPolicy>   bstset.h:192
namespace f4m_1424bd9f0 {
void BSTScatterTableBase_ctor_2(void*);

void* BSTSet_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_1424bd9f0

// @f4 0x1424bda00
// BSTSetBase<BSTSetTraits<unsigned short,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::BSTSetBase<BSTSetTraits<unsigned short,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllo   bstset.h:60
namespace f4m_1424bda10 {
void BSTScatterTableBase_ctor_2(void*);

void* BSTSetBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_1424bda10

// @f4 0x1424bdb50
// `anonymous namespace'::OrphanVertexArray::OrphanVertexArray   bsnavmesh.cpp:4027
namespace f4m_1424bdb60 {
class Object_1424bdb60
{
public:
    void* data;
    uint32_t capacity;
};

struct Result_1424bdb60
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase base;
};

struct Source_1424bdb60
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t begin;
    uint32_t end;
};

extern uint8_t DAT_142c49db8;

void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* reserve, uint32_t capacity, uint32_t elementSize);
void BSTScatterTableBase_ForEachImpl_3(void*,void**);

Result_1424bdb60* OrphanVertexArray_ctor(Result_1424bdb60* result, Source_1424bdb60* source)
{
    Source_1424bdb60* range = (Source_1424bdb60*)((uint8_t*)source + 8);
    uint32_t count = source->end - range->begin;

    result->unk00 = 0;
    result->unk08 = 0;
    result->unk10 = 0;

    BSTArrayBase_ctor(&result->base);

    BSTArrayAllocatorFunctor<Object_1424bdb60> reserve((Object_1424bdb60*)result);
    *(void**)&reserve = &DAT_142c49db8;
    BSTArrayBase_InitialReserve(&result->base, &reserve, count, 2);

    Result_1424bdb60* temp = result;
    BSTScatterTableBase_ForEachImpl_3((void*)range, (void**)&temp);

    return result;
}
}   // namespace f4m_1424bdb60

// @f4 0x1424bdc40
// BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>::~BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424bdc50 {
// A reference-counted object that deletes itself on the last release; the class is not identified yet.
class Unknown1424bdc50Object
{
public:
    virtual ~Unknown1424bdc50Object();

    long refCount;
};

// The reference-count policy of BSTSmartPointer for objects that count their own references.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount
{
};

// A counted reference to an object, released through its policy.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    T* object;
};

// An element of the array; its fields are not identified yet.
struct BSNavmeshClosedDoorInfo
{
    BSTSmartPointer<Unknown1424bdc50Object> unk00;
    uint64_t unk08;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1424bdc50
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_1424bdc50

// @f4 0x1424bdcc0
// BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::~BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424bdcd0 {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshEdgeExtraInfoArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1424bdcd0

// @f4 0x1424bdd00
// BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::~BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424bdd10 {
struct BSNavmeshTriangle;  // BSNavmeshTriangle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshTriangleArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1424bdd10

// @f4 0x1424bdd40
// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::~BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424bdd50 {
// A reference-counted object that deletes itself on the last release; the class is not identified yet.
class Unknown1424bdd50Object
{
public:
    virtual ~Unknown1424bdd50Object();

    long refCount;
};

// The reference-count policy of BSTSmartPointer for objects that count their own references.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount
{
};

// A counted reference to an object, released through its policy.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    T* object;
};

// An element of the array; its fields are not identified yet.
struct BSNavmeshTriangleDoorPortal
{
    BSTSmartPointer<Unknown1424bdd50Object> unk00;
    uint64_t unk08;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1424bdd50
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_1424bdd50

// @f4 0x1424bddc0
// BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>::~BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424bddd0 {
struct BSNavmeshVertex;  // BSNavmeshVertex
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshVertexArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1424bddd0

// @f4 0x1424bde00
// BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>::~BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424bde10 {
struct BSNavmeshWaypoint;  // BSNavmeshWaypoint
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshWaypointArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1424bde10

// @f4 0x1424bde40
// BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>::~BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424bde50 {
struct BSNavmesh_DisabledLink;  // BSNavmesh::DisabledLink
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>
struct BSNavmesh_DisabledLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmesh_DisabledLinkArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1424bde50

// @f4 0x1424bde80
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424bde90 {
struct RefBase_1424bde90 {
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

struct Elem_1424bde90 { RefBase_1424bde90* obj; };

struct ScrapArr_1424bde90 {
    Elem_1424bde90* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_6();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1424bde90::BSTArray_dtor_6() {
    Elem_1424bde90* p = data;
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
}   // namespace f4m_1424bde90

// @f4 0x1424bdef0
// BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator>::~BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424bdf00 {
struct BSNavmeshCoverEdge;  // BSNavmeshCoverEdge
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>
struct BSNavmeshCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshCoverEdgeArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1424bdf00

// @f4 0x1424bdf40
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObj   bstbtree.h:237
namespace f4m_1424bdf50 {
struct Node_1424bdf50 {
    uint8_t unk00[0x18];
    union {
        void* children[11];
        Node_1424bdf50* next;
    };
    uint32_t count;
};

struct Tree_1424bdf50;
extern "C" void BSTBTreePolicy_ClearNode(Tree_1424bdf50* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_1424bdf50* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_1424bdf50* self);

struct Tree_1424bdf50 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1424bdf50* root;
    Node_1424bdf50* freeList;

    void BSTBTreePolicy_dtor();
};

void Tree_1424bdf50::BSTBTreePolicy_dtor() {
    Node_1424bdf50* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 10;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1424bdf50* cur = freeList; cur != nullptr; ) {
        Node_1424bdf50* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1424bdf50

// @f4 0x1424be0c0
// BSTObjectArena<NiPointer<BSNavmeshObstacleData>,BSTObjectArenaScrapAlloc,128>::~BSTObjectArena<NiPointer<BSNavmeshObstacleData>,BSTObjectArenaScrapAlloc,128>   bstobjectarena.h:149
namespace f4m_1424be0d0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct RefObj_1424be0d0 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr_1424be0d0 {
    RefObj_1424be0d0* ptr;
    ~SmartPtr_1424be0d0() {
        if (ptr) ptr->DecRef();
    }
};
struct Page_1424be0d0 { SmartPtr_1424be0d0 items[128]; Page_1424be0d0* next; };
struct ChunkQueue_1424be0d0 {
    uint64_t unk00; Page_1424be0d0* head; Page_1424be0d0** tailNext; Page_1424be0d0* tail;
    Page_1424be0d0* freeList; SmartPtr_1424be0d0* headPtr; SmartPtr_1424be0d0* curItem; uint32_t count;
    void PopFront() {
        Page_1424be0d0* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }
    ~ChunkQueue_1424be0d0();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1424be0d0::~ChunkQueue_1424be0d0() {
    while (count != 0) { curItem->~SmartPtr_1424be0d0(); ++curItem; if (curItem >= &head->items[128]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_1424be0d0* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1424be0d0

// @f4 0x1424be230
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1024
namespace f4m_1424be240 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_2(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 8)) {
                BSTScatterTableKernel_NoOpFunctor_2(entries, entries + 2);
                *reinterpret_cast<void**>(entries + 8) = nullptr;
            }
            entries += 16;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_1424be240

// @f4 0x1424be2f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:1024
namespace f4m_1424be300 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_2(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_3(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1424be300

// @f4 0x1424be3b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:1024
namespace f4m_1424be3c0 {
struct HashEntry
{
	uint32_t key;
	uint32_t value;
	HashEntry* next;
};

struct HashTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	HashEntry* sentinel;
	void* allocator;
	HashEntry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_4(HashEntry* entry, uint32_t* value);
void ScrapHeap_Deallocate(void* allocator, HashEntry* entries);

// Destroys every used entry, frees the entry block and resets the counts.
void BSTScatterTableBase_dtor_3(HashTable* table)
{
	HashEntry* entry = table->entries;
	if (entry)
	{
		uint32_t remaining = table->capacity;
		while (remaining)
		{
			--remaining;
			if (entry->next)
			{
				BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->value);
				entry->next = NULL;
			}
			++entry;
		}
		ScrapHeap_Deallocate(table->allocator, table->entries);
		table->capacity = 0;
		table->freeCount = 0;
		table->entries = NULL;
	}
	else
	{
		table->capacity = 0;
		table->freeCount = 0;
	}
	table->freeOffset = 0;
}
}   // namespace f4m_1424be3c0

// @f4 0x1424be450
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<   bstscattertable.h:1024
namespace f4m_1424be460 {
// Atomically decrements the count and returns the new value.
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

inline void Free_1424be460(void* block)
{
    GetMemoryManager().Deallocate(block, false);
}

class RefCounted_1424be460
{
public:
    virtual ~RefCounted_1424be460();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;         // 0x08
};

struct HashEntry_1424be460
{
    uint64_t key;                       // 0x00
    RefCounted_1424be460* value;        // 0x08
    HashEntry_1424be460* next;          // 0x10: null when the slot is empty
};

void BSTScatterTableKernel_NoOpFunctor_5(HashEntry_1424be460* entry, RefCounted_1424be460** value);

struct HashTable_1424be460
{
    void BSTScatterTableBase_dtor_4();   // clear

    uint32_t pad00;
    uint32_t capacity;                  // 0x04
    uint32_t free;                      // 0x08
    uint32_t lastFree;                  // 0x0c
    HashEntry_1424be460* sentinel;      // 0x10
    uint64_t pad18;
    HashEntry_1424be460* entries;       // 0x20
};

void HashTable_1424be460::BSTScatterTableBase_dtor_4()
{
    if (entries)
    {
        HashEntry_1424be460* entry = entries;
        uint32_t count = capacity;
        while (count)
        {
            --count;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_5(entry, &entry->value);
                RefCounted_1424be460* value = entry->value;
                entry->next = 0;
                if (value && AtomicDecrement(&value->refCount) == 0)
                    value->DeleteThis();
            }
            ++entry;
        }
        Free_1424be460(entries);
        capacity = 0;
        free = 0;
        entries = 0;
        lastFree = 0;
    }
    else
    {
        capacity = 0;
        free = 0;
        lastFree = 0;
    }
}
}   // namespace f4m_1424be460

// @f4 0x1424be520
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1024
namespace f4m_1424be530 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ScatterEntry;
void BSTScatterTableKernel_NoOpFunctor(ScatterEntry* entry, uint64_t* value);

struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* chain;

    void Clear()
    {
        if (chain)
        {
            BSTScatterTableKernel_NoOpFunctor(this, &value);
            chain = 0;
        }
    }
};

struct ScatterCounts
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct ScatterTable
{
    uint32_t allocatorState;
    ScatterCounts counts;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;

    void BSTScatterTableBase_dtor_5();
};

inline void ReleaseEntries(ScatterEntry* entries)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

void ScatterTable::BSTScatterTableBase_dtor_5()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = counts.capacity;
        while (remaining)
        {
            --remaining;
            entry->Clear();
            ++entry;
        }
        ReleaseEntries(entries);
        counts.capacity = counts.freeCount = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        counts.capacity = counts.freeCount = 0;
        freeHint = 0;
    }
}
}   // namespace f4m_1424be530

// @f4 0x1424be770
// `anonymous namespace'::OrphanVertexArray::~OrphanVertexArray
namespace f4m_1424be780 {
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

    void OrphanVertexArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::OrphanVertexArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424be780

// @f4 0x1424be870
// BSNavmeshClosedDoorInfo::operator==   bsnavmeshportal.h:302
namespace f4m_1424be880 {
// BSPathingDoor  // src: PDB 1.10.155
struct BSPathingDoor
{
    virtual ~BSPathingDoor();
    virtual uint32_t GetType();
    virtual uint32_t GetNumericID();
};

// BSNavmeshClosedDoorInfo  // src: PDB 1.10.155
struct BSNavmeshClosedDoorInfo
{
    BSPathingDoor* spDoor;
    uint16_t iTriangleIndex;

    // BSNavmeshClosedDoorInfo::operator==  // src: PDB 1.10.155
    bool BSNavmeshClosedDoorInfo_op_equals(const BSNavmeshClosedDoorInfo* arPortal) const;
};

bool BSNavmeshClosedDoorInfo::BSNavmeshClosedDoorInfo_op_equals(const BSNavmeshClosedDoorInfo* arPortal) const
{
    return arPortal->spDoor->GetNumericID() == spDoor->GetNumericID() &&
           arPortal->iTriangleIndex == iTriangleIndex;
}
}   // namespace f4m_1424be880

// @f4 0x1424bea30
// SphereEdgeIntersection::operator>   bsnavmesh.cpp:2882
namespace f4m_1424bea40 {
static inline float AbsFloat(float x)
{
    return (x < 0.0f) ? -x : x;
}

struct AngleSinCos
{
    float fCos;
    float fSin;

    bool IsNotEqual(const AngleSinCos& aOther, float afTolerance = 0.01f) const
    {
        return AbsFloat(fCos - aOther.fCos) > afTolerance ||
               AbsFloat(fSin - aOther.fSin) > afTolerance;
    }

    AngleSinCos operator-(const AngleSinCos& aOther) const
    {
        AngleSinCos kResult;
        kResult.fCos = fCos * aOther.fCos + fSin * aOther.fSin;
        kResult.fSin = fSin * aOther.fCos - fCos * aOther.fSin;
        return kResult;
    }

    int GetQuadrant() const
    {
        int iQuad = 0;
        if (!(fSin >= 0.0f))
            iQuad = 3;
        if (!(fCos >= 0.0f))
            iQuad ^= 1;
        return iQuad;
    }

    bool operator>(const AngleSinCos& aOther) const
    {
        int iQuad1 = GetQuadrant();
        int iQuad2 = aOther.GetQuadrant();
        return (iQuad1 > iQuad2) ||
               (iQuad1 == iQuad2 &&
                (((iQuad1 == 0 || iQuad1 == 3) && fSin > aOther.fSin) ||
                 ((iQuad1 == 1 || iQuad1 == 2) && !(fSin >= aOther.fSin))));
    }
};

enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_CW = 0,
    ANGLE_DIRECTION_CCW = 1
};

struct SphereEdgeIntersection
{
    int iEdgeIndex;
    AngleSinCos Angle;
    AngleSinCos StartAngle;
    ANGLE_DIRECTION Dir;

    bool operator>(const SphereEdgeIntersection& aIntersection) const;
};

// src: PC_PDB_2019 0x1424bea40
bool SphereEdgeIntersection::operator>(const SphereEdgeIntersection& aIntersection) const
{
    if (!Angle.IsNotEqual(StartAngle))
        return Dir == ANGLE_DIRECTION_CCW;
    if (!aIntersection.Angle.IsNotEqual(StartAngle))
        return Dir == ANGLE_DIRECTION_CW;

    return (Angle - StartAngle) > (aIntersection.Angle - StartAngle);
}
}   // namespace f4m_1424bea40

// @f4 0x1424beb60
// ArrayEqualFunctor<BSNavmeshClosedDoorInfo,BSNavmeshClosedDoorInfo>::operator()   bstarrayalg.h:184
namespace f4m_1424beb70 {
struct Object_1424beb70;
struct Object2_1424beb70;
struct Object3_1424beb70;
struct Object4_1424beb70;

struct Object_1424beb70
{
    Object3_1424beb70* m0; // +0x0
    unsigned short m8; // +0x8
};

struct Object2_1424beb70
{
    Object4_1424beb70* m0; // +0x0
    unsigned short m8; // +0x8
};

struct Object3_1424beb70
{
    virtual void unk0();
    virtual void unk8();
    virtual int unk10(Object2_1424beb70*, Object_1424beb70*);
};

struct Object4_1424beb70
{
    virtual void unk0();
    virtual void unk8();
    virtual int unk10();
};


unsigned char ArrayEqualFunctor_op_call(void* apArg1, Object2_1424beb70* apArg2, Object_1424beb70* apArg3)
{
    Object4_1424beb70* value = apArg2->m0;
    int result = apArg3->m0->unk10(apArg2, apArg3);
    int result2 = value->unk10();
    unsigned char value4;
    if (result == result2 && apArg3->m8 == apArg2->m8)
    {
        value4 = 1;
    }
    else
    {
        value4 = 0;
    }
    return value4;
}
}   // namespace f4m_1424beb70

// @f4 0x1424bebc0
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_91034c7380eae62857d8e42fc945bdc9> >::operator()   bstset.h:155
namespace f4m_1424bebd0 {
// Registers the value with the given owner.  src: reasoned name
void BSNavmesh_UpdatePrecutState(void* owner, uint32_t value, uint8_t mode);

// Holder forwarding a value to its owner.  src: reasoned name
struct Forwarder {
    void* owner;        // +0
};

// Forwards the value to the owner's owner.  src: reasoned name
int32_t BSTSetBase_SetForEachConstShimFunctor_op_call(Forwarder* self, uint32_t* value)
{
    void* owner = self->owner;
    uint32_t v = *value;
    BSNavmesh_UpdatePrecutState(*(void**)owner, v, 1);
    return 1;
}
}   // namespace f4m_1424bebd0

// @f4 0x1424bec40
// `anonymous namespace'::OrphanVertexArray::operator()   bsnavmesh.cpp:4028
namespace f4m_1424bec50 {
namespace BSContainer { enum ForEachResult : uint32_t { kContinue = 1, kStop = 0, kOther = 1 }; }
class BSScrapArrayAllocator {
public:
    void* unk00;
    uint16_t* data;
    uint32_t capacity;
    uint32_t unk14;
};
struct OrphanVertexArray : BSScrapArrayAllocator {
    BSTArrayBase array;
    BSContainer::ForEachResult OrphanVertexArray_op_call(unsigned short ausIndex);
};

BSContainer::ForEachResult OrphanVertexArray::OrphanVertexArray_op_call(unsigned short ausIndex) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = array.AddUninitialized(functor, capacity, sizeof(uint16_t));
    switch (index) { case 0xFFFFFFFFu: break; default: goto after; }
    return BSContainer::kContinue;
after:
    uint16_t* slot = data + index;
    if (!slot) return BSContainer::kContinue;
    *slot = ausIndex;
    return BSContainer::kContinue;
}
}   // namespace f4m_1424bec50

// @f4 0x1424becb0
// BSTHashMap<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTDefaultScatterTable>::`scalar deleting destructor'
namespace f4m_1424becc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_4(void*, int);

void* BSTHashMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_4((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1424becc0

// @f4 0x1424bed10
// BSTScatterTableEntry<unsigned short,unsigned short,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_1424bed20 {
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
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424bed20

// @f4 0x1424bed60
// BSTScatterTableEntry<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1424bed70 {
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
}   // namespace f4m_1424bed70

// @f4 0x1424bedb0
// BSTScatterTableEntry<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1424bedc0 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424bedc0

// @f4 0x1424bee20
// BSNavmesh::`scalar deleting destructor'
namespace f4m_1424bee30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSNavmesh_dtor(void*, int);

void* BSNavmesh_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSNavmesh_dtor(apArg1, apArg2);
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
}   // namespace f4m_1424bee30

// @f4 0x1424bee80
// BSTScrapSet<unsigned short>::Entry::`scalar deleting destructor'
namespace f4m_1424bee90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_1424bee90

// @f4 0x1424beed0
// BSTArray<unsigned short,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1424beee0 {
// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(uint16_t&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t UshortArray::Add(uint16_t&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint16_t));
    new (&static_cast<uint16_t*>(data)[index]) uint16_t(static_cast<uint16_t&&>(item));
    return index;
}
}   // namespace f4m_1424beee0

// @f4 0x1424bef30
// BSTArray<BSNavmeshEdge,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1424bef40 {
struct IndexArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;

    uint32_t BSTArray_Add_5(const uint32_t& value);
};

uint32_t IndexArray::BSTArray_Add_5(const uint32_t& value)
{
    const uint32_t capacity = storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&storage);
    const uint32_t index = count.AddUninitialized(functor, capacity, sizeof(uint32_t));
    if (index != uint32_t(-1)) {
        uint32_t* slot = static_cast<uint32_t*>(storage.data) + index;
        if (slot) {
            *slot = value;
        }
    }
    return index;
}
}   // namespace f4m_1424bef40

// @f4 0x1424bef90
// BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_1424befa0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_Add_6();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_Add_6()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 12);
}
}   // namespace f4m_1424befa0

// @f4 0x1424befd0
// BSTObjectArena<NiPointer<BSNavmeshObstacleData>,BSTObjectArenaScrapAlloc,128>::Add   bstobjectarena.h:176
namespace f4m_1424befe0 {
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

extern "C" ResultObject* BSTObjectArena_Reserve();

uint32_t BSTObjectArena_Add(TargetObject* object, SourceObject* source)
{
    ResultObject* result = BSTObjectArena_Reserve();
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
}   // namespace f4m_1424befe0

// @f4 0x1424bf030
// BSTArray<BSNavmeshEdge,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424bf040 {
struct BSNavmeshEdge;  // BSNavmeshEdge

// BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator>
struct BSNavmeshEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshEdgeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSNavmeshEdge) */);
}
}   // namespace f4m_1424bf040

// @f4 0x1424bf070
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_1424bf080 {
struct NameEntry_1424bf080
{
    uint64_t unk00;
    uint64_t value;
};

struct NameTable_1424bf080
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t entries[1];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(NameEntry_1424bf080* output, NameTable_1424bf080* table, uint32_t index)
{
    uint16_t* chars = (uint16_t*)table;
    memcpy_s(output, 2, &chars[index], 2);
    output->value = table->entries[index + 1];
}
}   // namespace f4m_1424bf080

// @f4 0x1424bf0c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short,unsigned short,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_1424bf0d0 {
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

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1424bf0d0

// @f4 0x1424bf280
// BSTObjectArena<NiPointer<BSNavmeshObstacleData>,BSTObjectArenaScrapAlloc,128>::Clear   bstobjectarena.h:367
namespace f4m_1424bf290 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObj_1424bf290 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item_1424bf290 {
    RefObj_1424bf290* ptr;

    ~Item_1424bf290() {
        RefObj_1424bf290* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1424bf290 {
    Item_1424bf290 items[128];
    Page_1424bf290* next;
};

struct ChunkQueue_1424bf290 {
    uint64_t unk00;
    Page_1424bf290* head;
    Page_1424bf290** tailNext;
    Page_1424bf290* tail;
    Page_1424bf290* freeList;
    Item_1424bf290* headPtr;
    Item_1424bf290* curItem;
    uint32_t count;

    void PopFrontPage(Page_1424bf290* cur, Page_1424bf290* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_1424bf290::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1424bf290();
        Page_1424bf290* cur = head;
        ++curItem;
        if (curItem >= &cur->items[128]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1424bf290* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1424bf290

// @f4 0x1424bf3e0
// BSTObjectArena<NiPointer<BSNavmeshObstacleData>,BSTObjectArenaScrapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_1424bf3f0 {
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

struct SmartPointerQueue_1424bf3f0;
void BSTObjectArena_RemoveHeadPage(SmartPointerQueue_1424bf3f0* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 128 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue_1424bf3f0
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
void SmartPointerQueue_1424bf3f0::BSTObjectArena_ClearFront(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 128)
		BSTObjectArena_RemoveHeadPage(this, a_flag);
	--m_count;
}
}   // namespace f4m_1424bf3f0

// @f4 0x1424bf440
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_1424bf450 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x18);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1424bf450

// @f4 0x1424bf500
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short,unsigned short,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_1424bf510 {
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
}   // namespace f4m_1424bf510

// @f4 0x1424bf550
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_1424bf560 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* self);

struct Cls_1424bf560 {
    uint8_t unk00[0xc];
    uint32_t count;
    uint8_t unk10[0x8];
    void* list;
};

struct Node_1424bf560 {
    uint8_t unk00[0x18];
    void* next;
    uint8_t unk20[0x50];
    uint32_t field70;
};

extern "C" void BSTBTreePolicy_DeleteNode(Cls_1424bf560* self, Node_1424bf560* node, bool flag)
{
    if (flag) {
        BSTObjectArenaScrapAlloc_Deallocate(self);
        self->count -= 0xa;
        return;
    }
    void* head = self->list;
    node->field70 = 0;
    node->next = head;
    self->list = node;
}
}   // namespace f4m_1424bf560

// @f4 0x1424bf770
// BSTHashMapBase<BSTHashMapTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTDefaultScatterTable<unsigned short,NiPointer<BSNavmeshObstacleData> > > >::GetAt   bsthashmap.h:211
namespace f4m_1424bf780 {
extern "C" void BSCRC32_GenerateCRC(void* out, uint32_t value, uint32_t zero);
extern "C" void BSTScatterTableKernel_GetAt(void* self, void* a, uint32_t b, void* c, void* d);

struct Cls_1424bf780 {
    uint8_t unk00[8];
    uint8_t unk08[0x20];
    void* ptr28;
};

extern "C" void BSTHashMapBase_GetAt(Cls_1424bf780* self, void* arg2, void* arg3)
{
    uint32_t local;
    uint8_t* rsi = reinterpret_cast<uint8_t*>(self) + 8;
    BSCRC32_GenerateCRC(&local, *reinterpret_cast<uint16_t*>(arg2), 0);
    BSTScatterTableKernel_GetAt(rsi, *reinterpret_cast<void**>(rsi + 0x20), local, arg2, arg3);
}
}   // namespace f4m_1424bf780

// @f4 0x1424bf880
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocato   bstscattertable.h:301
namespace f4m_1424bf890 {
// src: PC_PDB_2019 0x1424bf890
// BSTScatterTableKernel<unsigned short, NiPointer<BSNavmeshObstacleData>, ...>::GetAt (BSPathfinding/BSNavmesh.cpp):
// walks the chain starting at the key's home slot and returns the entry holding the key, or null.

class BSNavmeshObstacleData;

// src: PC_PDB_2019 (NiPointer, reduced)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>>)
struct NavmeshObstacleTableEntry
{
    unsigned short key;
    NiPointer<BSNavmeshObstacleData> value;
    NavmeshObstacleTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ...>)
struct NavmeshObstacleTableTraits
{
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<unsigned short>)
struct UShortHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableKernel<unsigned short, NiPointer<BSNavmeshObstacleData>, ...>)
class NavmeshObstacleTableKernel : public NavmeshObstacleTableTraits, public UShortHashPolicy
{
public:
    const NavmeshObstacleTableEntry* GetAt(const NavmeshObstacleTableEntry* apTable, unsigned int aHashValue,
                                           const unsigned short& aKey) const;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    NavmeshObstacleTableEntry* pTerminator;
};

const NavmeshObstacleTableEntry* NavmeshObstacleTableKernel::GetAt(const NavmeshObstacleTableEntry* apTable,
                                                                   unsigned int aHashValue,
                                                                   const unsigned short& aKey) const
{
    const NavmeshObstacleTableEntry* pResult = 0;
    if (apTable)
    {
        const NavmeshObstacleTableEntry* pEntry = &apTable[aHashValue & (uiSize - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pTerminator);
        }
    }
    return pResult;
}
}   // namespace f4m_1424bf890

// @f4 0x1424bf8e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:301
namespace f4m_1424bf8f0 {
// One entry of the hash map: key, value, chain link.
struct Entry1424bf8f0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry1424bf8f0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable1424bf8f0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry1424bf8f0* sentinel;   // 10 (end of chain)

    Entry1424bf8f0* BSTScatterTableKernel_GetAt_3(Entry1424bf8f0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry1424bf8f0* ScatterTable1424bf8f0::BSTScatterTableKernel_GetAt_3(Entry1424bf8f0* entries, uint32_t hash, const uint32_t& key)
{
    Entry1424bf8f0* result = NULL;
    if (entries != NULL)
    {
        Entry1424bf8f0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1424bf8f0

// @f4 0x1424bf960
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1133
namespace f4m_1424bf970 {
// One bucket of the table: a 16-bit key, a 16-bit value, and the next entry of
// the bucket's collision chain.  src: reasoned from the target listing
struct HashEntry
{
    uint16_t key;
    uint16_t value;
    uint32_t unk04;
    HashEntry* next;
};

// The lookup side of the table.  src: reasoned from the target listing
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, uint16_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint16_t* key, uint16_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* result = 0;
    HashEntry* entry = 0;
    if (table->entries != 0)
        entry = &table->entries[hash & (table->capacity - 1)];

    if (entry != 0 && entry->next != 0) {
        do {
            if (entry->key == *key) {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry != 0 && entry != table->sentinel);
    }

    bool found = result != 0;
    if (found)
        *out = result->value;
    return found;
}
}   // namespace f4m_1424bf970

// @f4 0x1424bfa10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:1133
namespace f4m_1424bfa20 {
struct Uint16Bucket_1424bfa20
{
    uint16_t key;       
    uint16_t unk02;     
    uint32_t unk04;     
    Uint16Bucket_1424bfa20* next; 
};

struct Uint16HashTable_1424bfa20
{
    uint32_t unk00;        
    uint32_t mask;         
    uint64_t unk08;        
    Uint16Bucket_1424bfa20* end;     
    uint64_t unk18;        
    Uint16Bucket_1424bfa20* buckets; 
};
void BSCRC32_GenerateCRC(uint32_t*,uint32_t,uint32_t);

bool BSTScatterTableBase_GetAtImpl_2(Uint16HashTable_1424bfa20* table, const uint16_t* key, uint32_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    Uint16Bucket_1424bfa20* found = nullptr;
    if (table->buckets != nullptr)
    {
        Uint16Bucket_1424bfa20* bucket = &table->buckets[hash & (table->mask - 1)];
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
        *out = found->unk04;
    return any;
}
}   // namespace f4m_1424bfa20

// @f4 0x1424bfaa0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<   bstscattertable.h:1133
namespace f4m_1424bfab0 {
extern "C" void BSCRC32_GenerateCRC(void* self, uint32_t a, uint32_t b);
extern "C" void BSTScatterTableKernel_GetAt(void* self, void* a, uint32_t b, void* c, void* d);

extern "C" void BSTScatterTableBase_GetAtImpl_3(void* self, void* a, void* b)
{
    uint32_t local;
    BSCRC32_GenerateCRC(&local, *reinterpret_cast<uint16_t*>(a), 0);
    BSTScatterTableKernel_GetAt(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), local, a, b);
}
}   // namespace f4m_1424bfab0

// @f4 0x1424bfb00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1133
namespace f4m_1424bfb10 {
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
bool BSTScatterTableBase_GetAtImpl_4(HashTable* table, const uint32_t* key, uint64_t* out)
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
}   // namespace f4m_1424bfb10

// @f4 0x1424bfd30
// BSNavmeshGrid::GetGridSize   bsnavmeshgrid.h:79
namespace f4m_1424bfd40 {
// Reports the handle stored at the address the interface slot is given.
int BSNavmeshGrid_GetGridSize(const int* value)
{
    return *value;
}
}   // namespace f4m_1424bfd40

// @f4 0x1424bfd40
// BSTScrapSet<unsigned short>::GetIsElement   bstscrapset.h:56
namespace f4m_1424bfd50 {
void BSTBTreePolicy_QContainsKeyImpl();

void BSTScrapSet_GetIsElement(void)
{
    BSTBTreePolicy_QContainsKeyImpl();
    return;
}
}   // namespace f4m_1424bfd50

// @f4 0x1424bfd50
// BSNavmeshGrid::GetMeshBounds   bsnavmeshgrid.h:176
namespace f4m_1424bfd60 {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0xc];
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



void BSNavmeshGrid_GetMeshBounds(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->u0 = apThis->uc;
	apArg1->u4 = apThis->u10;
	apArg1->u8 = apThis->u14;
	apArg2->u0 = apThis->u18;
	apArg2->u4 = apThis->u1c;
	unsigned int v0 = apThis->u20;
	apArg2->u8 = v0;
}
}   // namespace f4m_1424bfd60

// @f4 0x1424bfd80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:236
namespace f4m_1424bfd90 {
struct HashEntry_1424bfd90
{
    uint64_t value;     // 00
    HashEntry_1424bfd90* next;    // 08
};

struct HashTable_1424bfd90
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1424bfd90* BSTScatterTableKernel_GetNewEntry(HashTable_1424bfd90* table, HashEntry_1424bfd90* entries)
{
    HashEntry_1424bfd90* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1424bfd90* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1424bfd90

// @f4 0x1424bfdd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:236
namespace f4m_1424bfde0 {
struct HashEntry_1424bfde0
{
    uint64_t value;     // 00
    HashEntry_1424bfde0* next;    // 08
};

struct HashTable_1424bfde0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1424bfde0* BSTScatterTableKernel_GetNewEntry_2(HashTable_1424bfde0* table, HashEntry_1424bfde0* entries)
{
    HashEntry_1424bfde0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1424bfde0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1424bfde0

// @f4 0x1424bfe20
// BSNavmeshTriangle::GetObjectCount   bsnavmeshtriangle.h:443
namespace f4m_1424bfe30 {
// An object with packed flags at +0x10.  src: reasoned name
struct Flags {
    char unknown000[0x10];
    uint32_t bits;

    uint32_t BSNavmeshTriangle_GetObjectCount() const;
};

// The 3-bit field at bit 13.
uint32_t Flags::BSNavmeshTriangle_GetObjectCount() const
{
    return (bits >> 13) & 7;
}
}   // namespace f4m_1424bfe30

// @f4 0x1424bfe30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:171
namespace f4m_1424bfe40 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1424bfe40 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1424bfe40(const Entry_1424bfe40* a_it, const Entry_1424bfe40* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1424bfe40* BSTScatterTableKernel_GetOccupied(Entry_1424bfe40* a_begin, Entry_1424bfe40* a_end)
{
    while (IsEmpty_1424bfe40(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1424bfe40

// @f4 0x1424bfe50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:171
namespace f4m_1424bfe60 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1424bfe60 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1424bfe60(const Entry_1424bfe60* a_it, const Entry_1424bfe60* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1424bfe60* BSTScatterTableKernel_GetOccupied_2(Entry_1424bfe60* a_begin, Entry_1424bfe60* a_end)
{
    while (IsEmpty_1424bfe60(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1424bfe60

// @f4 0x1424bfe70
// BSNavmeshTriangle::GetPrecutCount   bsnavmeshtriangle.h:466
namespace f4m_1424bfe80 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned int NAVMESH_TRIANGLE_PRECUT_MASK;

unsigned int BSNavmeshTriangle_GetPrecutCount(Object* apThis)
{

	return (apThis->u10 >> 0x14) & (NAVMESH_TRIANGLE_PRECUT_MASK >> 0x14);
}
}   // namespace f4m_1424bfe80

// @f4 0x1424bfe90
// BSNavmeshGrid::GetTriangleArray   bsnavmeshgrid.h:197
namespace f4m_1424bfea0 {
struct Array2D_1424bfea0 {
    uint32_t rowSize;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    void** data;
};

void* BSNavmeshGrid_GetTriangleArray(Array2D_1424bfea0* self, uint32_t col, uint32_t row) {
    uint64_t index = (uint64_t)(self->rowSize * row + col) * 3;
    return &self->data[index];
}
}   // namespace f4m_1424bfea0

// @f4 0x1424bfeb0
// BSNavmeshGrid::GetTriangleArray   bsnavmeshgrid.h:162
namespace f4m_1424bfec0 {
struct FUN_1424bfec0_Cell
{
    uint8_t data[0x18];
};

// Reasoned: a square grid (side at 0x00, cells at 0x28); the cell at a flat index, or NULL.
struct FUN_1424bfec0_Grid
{
    FUN_1424bfec0_Cell* BSNavmeshGrid_GetTriangleArray_2(uint32_t index);

    uint32_t            side;  // 0x00
    uint8_t             unk04[0x24];
    FUN_1424bfec0_Cell* cells; // 0x28
};

FUN_1424bfec0_Cell* FUN_1424bfec0_Grid::BSNavmeshGrid_GetTriangleArray_2(uint32_t index)
{
    if (index >= side * side)
        return NULL;
    return &cells[index];
}
}   // namespace f4m_1424bfec0

// @f4 0x1424bfed0
// BSNavmeshGrid::GetTriangleArray   bsnavmeshgrid.h:148
namespace f4m_1424bfee0 {
struct Array2D {
    uint32_t rowSize;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    void** data;
};

void* BSNavmeshGrid_GetTriangleArray_3(Array2D* self, uint32_t col, uint32_t row) {
    uint64_t index = (uint64_t)(self->rowSize * row + col) * 3;
    return &self->data[index];
}
}   // namespace f4m_1424bfee0

// @f4 0x1424bfef0
// BSNavmeshTriangle::GetTriangleFlags   bsnavmeshtriangle.h:362
namespace f4m_1424bff00 {
struct Record_1424bff00
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int BSNavmeshTriangle_GetTriangleFlags(const Record_1424bff00* record)
{
    return record->unk10;
}
}   // namespace f4m_1424bff00

// @f4 0x1424bff00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:215
namespace f4m_1424bff10 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1424bff10

// @f4 0x1424bff20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:217
namespace f4m_1424bff30 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1424bff30

// @f4 0x1424bff40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:217
namespace f4m_1424bff50 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_3(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1424bff50

// @f4 0x1424bff60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:215
namespace f4m_1424bff70 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_4(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1424bff70

// @f4 0x1424bff80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocato   bstscattertable.h:215
namespace f4m_1424bff90 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_5(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1424bff90

// @f4 0x1424bffa0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:215
namespace f4m_1424bffb0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_6(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1424bffb0

// @f4 0x1424bffc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:213
namespace f4m_1424bffd0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1424bffd0

// @f4 0x1424bffd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:213
namespace f4m_1424bffe0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1424bffe0

// @f4 0x1424bffe0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:701
namespace f4m_1424bfff0 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_1424bfff0(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_1424bfff0

// @f4 0x1424c0000
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:701
namespace f4m_1424c0010 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_1424c0010(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_1424c0010

// @f4 0x1424c0020
// BSNavmeshGrid::IsTriangleInGridCell   bsnavmeshgrid.h:71
namespace f4m_1424c0030 {
void BSNavmeshGrid_IsTriangleInGridCell(const unsigned int* grid, void* context, unsigned int index);

// Converts a column/row pair into a cell index with the grid's width (its first field) and hands it to BSNavmeshGrid_IsTriangleInGridCell.
void BSNavmeshGrid_IsTriangleInGridCell_2(const unsigned int* grid, void* context, unsigned int column, unsigned int row)
{
    BSNavmeshGrid_IsTriangleInGridCell(grid, context, *grid * row + column);
}
}   // namespace f4m_1424c0030

// @f4 0x1424c0060
// BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1424c0070 {
struct BSNavmeshClosedDoorInfo;  // BSNavmeshClosedDoorInfo

// BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>
struct BSNavmeshClosedDoorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshClosedDoorInfoArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSNavmeshClosedDoorInfo) */);
}
}   // namespace f4m_1424c0070

// @f4 0x1424c0090
// BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1424c00a0 {
struct BSNavmeshVertex;  // BSNavmeshVertex

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshVertexArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 12  /* sizeof(BSNavmeshVertex) */);
}
}   // namespace f4m_1424c00a0

// @f4 0x1424c00c0
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1424c00d0 {
struct NiPointerBSNavmeshObstacleUndoData;  // NiPointer<BSNavmeshObstacleUndoData>

// BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>
struct NiPointerBSNavmeshObstacleUndoDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSNavmeshObstacleUndoDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSNavmeshObstacleUndoData>) */);
}
}   // namespace f4m_1424c00d0

// @f4 0x1424c00f0
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_1424c0100 {
void BSTBTreePolicy_MoveToNode(int64_t argument1,uint32_t argument2,int64_t argument3,uint64_t argument4,uint32_t argument5)



{

  if (argument5 != 0) {

    memcpy_s((void*)(argument1 + (uint64_t)argument2 * 2), (size_t)((uint64_t)argument5 * 2), (const void*)(argument3 + (argument4 & 0xffffffff) * 2), (size_t)((uint64_t)argument5 * 2));

    memcpy_s((void*)(argument1 + ((uint64_t)argument2 + 4) * 8), (size_t)((uint64_t)argument5 * 8), (const void*)(argument3 + ((argument4 & 0xffffffff) + 4) * 8), (size_t)((uint64_t)argument5 * 8));

  }

  return;

}
}   // namespace f4m_1424c0100

// @f4 0x1424c0180
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_1424c0190 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x18);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 10;
    }
    *reinterpret_cast<void**>(node + 0x18) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x70) = 0;
    return node;
}
}   // namespace f4m_1424c0190

// @f4 0x1424c01d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:148
namespace f4m_1424c01e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_1424c01e0

// @f4 0x1424c01e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:148
namespace f4m_1424c01f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_1424c01f0

// @f4 0x1424c01f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocato   bstscattertable.h:148
namespace f4m_1424c0200 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_1424c0200

// @f4 0x1424c0200
// BSTObjectArena<NiPointer<BSNavmeshObstacleData>,BSTObjectArenaScrapAlloc,128>::PageEnd   bstobjectarena.h:66
namespace f4m_1424c0210 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1424c0210

// @f4 0x1424c0210
// BSTObjectArena<NiPointer<BSNavmeshObstacleData>,BSTObjectArenaScrapAlloc,128>::PageEndT   bstobjectarena.h:68
namespace f4m_1424c0220 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1424c0220

// @f4 0x1424c0220
// BSTHashMapBase<BSTHashMapTraits<unsigned short,unsigned short,BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::QContainsKey   bsthashmap.h:216
namespace f4m_1424c0230 {
void BSTBTreePolicy_QContainsKeyImpl();

void BSTHashMapBase_QContainsKey(void)
{
    BSTBTreePolicy_QContainsKeyImpl();
    return;
}
}   // namespace f4m_1424c0230

// @f4 0x1424c0230
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::QContainsKeyImpl   bstbtree.h:347
namespace f4m_1424c0240 {
struct BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019 (BSTBTreePolicy<Key, Value, Entry, Allocator, NODE_SIZE, FLAGS>, 32 bytes: a B-tree of entries)
template <class Key, class Value, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
class BSTBTreePolicy
{
public:
    enum
    {
        kMaxEntries = 10,   // entries per node (the image's 128-byte nodes of 2-byte keys)
    };

    // src: PC_PDB_2019 (one node: its sorted entries, the children between them, the entry count)
    struct Node
    {
        Entry Entries[kMaxEntries];             // 0x00
        Node* pChildren[kMaxEntries + 1];
        unsigned int uiCount;
    };

    // Does nothing with the entry found.
    struct NoOpFunctor
    {
        void operator()(const Entry&) const {}
    };

    bool QContainsKeyImpl(const Key& arKey) const;

private:
    template <class F>
    static bool Search(const Node* apNode, const Key& arKey, F& arFunctor);

    char cData00[0x08];
    unsigned int uiActiveEntry;     // 0x08
    unsigned int uiAllocatedSize;   // 0x0c
    Node* pRoot;                    // 0x10
    Node* pAvailNodes;              // 0x18
};

// src: PC_PDB_2019 (BSTScrapSet<T>: a set of values in a scrap-heap B-tree)
template <class T>
class BSTScrapSet
{
public:
    // src: PC_PDB_2019 (BSTScrapSet<T>::Entry: the value)
    struct Entry
    {
        bool operator<(const T& arKey) const { return kKey < arKey; }
        bool operator==(const T& arKey) const { return kKey == arKey; }

        T kKey;
    };
};

// Looks the key up from a node down; the functor gets the entry found.
template <class Key, class Value, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
template <class F>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, NODE_SIZE, FLAGS>::Search(const Node* apNode, const Key& arKey, F& arFunctor)
{
    bool bFound = false;
    do
    {
        const unsigned int uiCount = apNode->uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        while (uiLow < uiHigh)
        {
            const unsigned int uiMiddle = (uiLow + uiHigh) >> 1;
            if (arKey <= apNode->Entries[uiMiddle].kKey)
                uiHigh = uiMiddle;
            else
                uiLow = uiMiddle + 1;
        }
        if (uiHigh < uiCount && apNode->Entries[uiHigh] == arKey)
        {
            arFunctor(apNode->Entries[uiHigh]);
            bFound = true;
            break;
        }
        apNode = apNode->pChildren[uiHigh];
    } while (apNode);
    return bFound;
}

// Whether the key is in the tree.
// src: PC_PDB_2019 0x1424c0240
template <class Key, class Value, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, NODE_SIZE, FLAGS>::QContainsKeyImpl(const Key& arKey) const
{
    if (pRoot)
    {
        NoOpFunctor kFunctor;
        return Search(pRoot, arKey, kFunctor);
    }
    return false;
}

template bool BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(const unsigned short& arKey) const;
}   // namespace f4m_1424c0240

// @f4 0x1424c0430
// BSPathingStream::Trait<BSNavmeshEdgeExtraInfo>::Read   bspathingstream.h:69
namespace f4m_1424c0440 {
// src: reasoned name

void BSNavmeshEdgeExtraInfo_Read(void*, void*);

bool BSPathingStream_Trait_Read(char* rcx, char* rdx)
{
    BSNavmeshEdgeExtraInfo_Read(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c0440

// @f4 0x1424c0450
// BSPathingStream::Trait<BSNavmeshTriangle>::Read   bspathingstream.h:69
namespace f4m_1424c0460 {
// src: reasoned name

void BSNavmeshTriangle_Read(void*, void*);

bool BSPathingStream_Trait_Read_2(char* rcx, char* rdx)
{
    BSNavmeshTriangle_Read(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c0460

// @f4 0x1424c0470
// BSPathingStream::Trait<BSNavmeshTriangleDoorPortal>::Read   bspathingstream.h:69
namespace f4m_1424c0480 {
// src: reasoned name

void BSNavmeshTriangleDoorPortal_Read(void*, void*);

bool BSPathingStream_Trait_Read_3(char* rcx, char* rdx)
{
    BSNavmeshTriangleDoorPortal_Read(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c0480

// @f4 0x1424c0490
// BSPathingStream::Trait<BSNavmeshVertex>::Read   bspathingstream.h:69
namespace f4m_1424c04a0 {
// src: reasoned name

void BSNavmeshVertex_Read(void*, void*);

bool BSPathingStream_Trait_Read_4(char* rcx, char* rdx)
{
    BSNavmeshVertex_Read(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c04a0

// @f4 0x1424c04b0
// BSPathingStream::Trait<BSNavmeshWaypoint>::Read   bspathingstream.h:69
namespace f4m_1424c04c0 {
class DispatchInterface1424c04c0_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1424c04c0_20 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424c04c0_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424c04c0_3a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424c04c0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t BSPathingStream_Trait_Read_5(uint64_t arg1, uint64_t arg2)
{
    reinterpret_cast<DispatchInterface1424c04c0_13*>(arg1)->Invoke();
    reinterpret_cast<DispatchInterface1424c04c0_20*>(arg1)->Invoke(arg2 + 0x4);
    reinterpret_cast<DispatchInterface1424c04c0_2d*>(arg1)->Invoke(arg2 + 0x8);
    reinterpret_cast<DispatchInterface1424c04c0_3a*>(arg1)->Invoke(arg2 + 0xc);
    reinterpret_cast<DispatchInterface1424c04c0_47*>(arg1)->Invoke(arg2 + 0x10);
    return 1;
}
}   // namespace f4m_1424c04c0

// @f4 0x1424c0510
// BSPathingStream::Trait<BSTArray<unsigned short,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_1424c0520 {
extern "C" void BSTArray_SetSize_3(void* self, uint32_t count);

struct FUN_1424c0520_Struct {
    void** vtable;
};

extern "C" bool BSPathingStream_Trait_Read_6(FUN_1424c0520_Struct* self, void* param_rdx)
{
    uint32_t count;
    void** vtable = self->vtable;
    typedef void (*FUN_VTABLE_FUNC)(void*, uint32_t*);
    FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(vtable[4]);
    func(self, &count);

    BSTArray_SetSize_3(param_rdx, count);

    uint32_t i = 0;
    if (count > 0) {
        do {
            uint16_t* data = *reinterpret_cast<uint16_t**>(param_rdx);
            void** vt = self->vtable;
            typedef void (*FUN_VTABLE_FUNC2)(void*, uint16_t*);
            FUN_VTABLE_FUNC2 func2 = reinterpret_cast<FUN_VTABLE_FUNC2>(vt[6]);
            func2(self, data + i);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_1424c0520

// @f4 0x1424c0580
// BSPathingStream::Trait<BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_1424c0590 {
// A 12-byte element of the target array.
struct Item4c0590
{
	uint32_t unk00;  // 00
	uint32_t unk04;  // 04
	uint32_t unk08;  // 08
};

// The array filled in: data at +0.
struct ItemArray4c0590
{
	Item4c0590* m_data;  // 00
};

struct Source4c0590;

// Sizes the array for a_count elements.
void BSTArray_SetSize_4(ItemArray4c0590* a_array, uint32_t a_count);
// Fills one element from the source.
void BSNavmeshEdgeExtraInfo_Read(Item4c0590* a_item, Source4c0590* a_source);

// A source of elements: its fifth virtual reports how many there are.
struct Source4c0590
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void GetCount(uint32_t* a_count);

	bool BSPathingStream_Trait_Read_7(ItemArray4c0590* a_array);
};

// Sizes the array for this source's element count and fills every element from the source; always true.
bool Source4c0590::BSPathingStream_Trait_Read_7(ItemArray4c0590* a_array)
{
	uint32_t count;
	GetCount(&count);
	BSTArray_SetSize_4(a_array, count);
	for (uint32_t i = 0; i < count; ++i) {
		BSNavmeshEdgeExtraInfo_Read(&a_array->m_data[i], this);
	}
	return true;
}
}   // namespace f4m_1424c0590

// @f4 0x1424c05f0
// BSPathingStream::Trait<BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_1424c0600 {
// A 24-byte element of the target array.
struct Item4c0600
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* unk10;  // 10
};

// The array filled in: data at +0.
struct ItemArray4c0600
{
	Item4c0600* m_data;  // 00
};

struct Source4c0600;

// Sizes the array for a_count elements.
void BSTArray_SetSize_5(ItemArray4c0600* a_array, uint32_t a_count);
// Fills one element from the source.
void BSNavmeshTriangle_Read(Item4c0600* a_item, Source4c0600* a_source);

// A source of elements: its fifth virtual reports how many there are.
struct Source4c0600
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void GetCount(uint32_t* a_count);

	bool BSPathingStream_Trait_Read_8(ItemArray4c0600* a_array);
};

// Sizes the array for this source's element count and fills every element from the source; always true.
bool Source4c0600::BSPathingStream_Trait_Read_8(ItemArray4c0600* a_array)
{
	uint32_t count;
	GetCount(&count);
	BSTArray_SetSize_5(a_array, count);
	for (uint32_t i = 0; i < count; ++i) {
		BSNavmeshTriangle_Read(&a_array->m_data[i], this);
	}
	return true;
}
}   // namespace f4m_1424c0600

// @f4 0x1424c0660
// BSPathingStream::Trait<BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_1424c0670 {
extern "C" void BSTArray_SetSize(void* self, uint32_t count);
extern "C" void BSNavmeshTriangleDoorPortal_Read(void* item, void* src);

struct Cls_1424bc9e0 {
    void** vtable;
};

struct Arr_1424bc9e0 {
    void* data;
    uint32_t size;
};

extern "C" bool BSPathingStream_Trait_Read_9(Cls_1424bc9e0* self, Arr_1424bc9e0* arr)
{
    uint32_t count;
    void (*fn)(Cls_1424bc9e0*, uint32_t*) = reinterpret_cast<void (*)(Cls_1424bc9e0*, uint32_t*)>(self->vtable[4]);
    fn(self, &count);
    BSTArray_SetSize(arr, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arr->data) + (static_cast<uint64_t>(i) << 4);
            BSNavmeshTriangleDoorPortal_Read(item, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_1424c0670

// @f4 0x1424c06c0
// BSPathingStream::Trait<BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_1424c06d0 {
// src: reasoned (a 12-byte element)
struct Element_1424c06d0
{
    uint32_t data[3];
};

// src: reasoned
struct ElementArray_1424c06d0
{
    Element_1424c06d0* data; // 0x00
};

void BSTArray_SetSize_6(ElementArray_1424c06d0* array, uint32_t count); // resizes the array

// src: reasoned (a source with a count query in slot 4)
class Source_1424c06d0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void GetCount(uint32_t* count); // slot 4

    bool BSPathingStream_Trait_Read_10(ElementArray_1424c06d0* out);
};

void BSNavmeshVertex_Read(Element_1424c06d0* element, Source_1424c06d0* source); // fills one element

// Sizes the array to the source's count and fills every element from the source. Always succeeds.
bool Source_1424c06d0::BSPathingStream_Trait_Read_10(ElementArray_1424c06d0* out)
{
    uint32_t count;
    GetCount(&count);
    BSTArray_SetSize_6(out, count);
    for (uint32_t i = 0; i < count; ++i)
    {
        BSNavmeshVertex_Read(&out->data[i], this);
    }
    return true;
}
}   // namespace f4m_1424c06d0

// @f4 0x1424c0730
// BSPathingStream::Trait<BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_1424c0740 {
extern "C" bool BSTArray_SetSize_7(void* self, uint32_t size);

struct Vtbl_1424c0740 {
    void* fn00;
    void* fn08;
    void* fn10;
    void* fn18;
    void* fn20;
    void* fn28;
    void* fn30;
};

struct Src_1424c0740 {
    Vtbl_1424c0740* vtbl;
};

struct Waypoint_1424c0740 {
    uint32_t u00;
    uint32_t u04;
    uint32_t u08;
    uint32_t u0c;
    uint32_t u10;
};

struct Dst_1424c0740 {
    Waypoint_1424c0740* data;
};

extern "C" bool BSPathingStream_Trait_Read_11(Src_1424c0740* self, Dst_1424c0740* dst)
{
    uint32_t count;
    reinterpret_cast<void(*)(Src_1424c0740*, uint32_t*)>(self->vtbl->fn20)(self, &count);
    BSTArray_SetSize_7(dst, count);
    for (uint32_t i = 0; i < count; ++i) {
        Waypoint_1424c0740* wp = &dst->data[i];
        reinterpret_cast<void(*)(Src_1424c0740*, uint32_t*)>(self->vtbl->fn08)(self, &wp->u00);
        reinterpret_cast<void(*)(Src_1424c0740*, uint32_t*)>(self->vtbl->fn08)(self, &wp->u04);
        reinterpret_cast<void(*)(Src_1424c0740*, uint32_t*)>(self->vtbl->fn08)(self, &wp->u08);
        reinterpret_cast<void(*)(Src_1424c0740*, uint32_t*)>(self->vtbl->fn30)(self, &wp->u0c);
        reinterpret_cast<void(*)(Src_1424c0740*, uint32_t*)>(self->vtbl->fn20)(self, &wp->u10);
    }
    return true;
}
}   // namespace f4m_1424c0740

// @f4 0x1424c07e0
// BSPathingStream::Trait<BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_1424c07f0 {
extern "C" void BSTArray_SetSize_2(void* self, uint32_t count);
extern "C" void BSNavmeshCoverEdge_Read(void* item, void* arg);

struct Cls_1424bca60 {
    void** vtable;
};

extern "C" bool BSPathingStream_Trait_Read_12(Cls_1424bca60* self, void* list)
{
    uint32_t count;
    void** vtable = self->vtable;
    typedef void (*GetCountFn)(Cls_1424bca60*, uint32_t*);
    reinterpret_cast<GetCountFn>(vtable[4])(self, &count);
    BSTArray_SetSize_2(list, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = *reinterpret_cast<void***>(list);
            BSNavmeshCoverEdge_Read(data + i, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_1424c07f0

// @f4 0x1424c0850
// BSPathingStream::Trait<BSTHashMap<unsigned short,unsigned short,BSTDefaultScatterTable> >::Read   bspathingstreamhelper.h:289
namespace f4m_1424c0860 {
struct MapEntry
{
    uint16_t mKey;
    uint16_t mVal;
    uint32_t mPad4;
    MapEntry* mNext;
};

struct ScatterTable
{
    uint32_t mPad0;
    uint32_t mCapacity;
    uint32_t mFreeCount;
    uint32_t mFreeIdx;
    uint64_t mPad10;
    uint64_t mPad18;
    MapEntry* mEntries;
};

struct HashMap
{
    uint64_t mPad0;
    ScatterTable mTable;
};

struct StreamRead
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void ReadUInt32(uint32_t& aOut); // +0x20
    virtual void vf5();
    virtual void ReadUInt16(uint16_t& aOut); // +0x30
};

void BSTScatterTableKernel_NoOpFunctor_2(uint16_t*, uint16_t*);
void BSCRC32_GenerateCRC(uint32_t*, uint16_t, uint32_t);
bool BSTScatterTableKernel_SetAt(ScatterTable*, MapEntry*, uint32_t, uint16_t*, uint16_t*, bool*);
void BSTScatterTableBase_Rehash(ScatterTable*);

static inline uint32_t CalcHash(uint16_t aKey)
{
    uint32_t h;
    BSCRC32_GenerateCRC(&h, aKey, 0);
    return h;
}

bool BSPathingStream_Trait_Read_13(StreamRead& aStream, HashMap& aMap)
{
    ScatterTable* tbl = &aMap.mTable;
    MapEntry* cur = tbl->mEntries;
    if (cur != 0)
    {
        uint32_t cap = tbl->mCapacity;
        if (cap != 0)
        {
            do
            {
                --cap;
                if (cur->mNext != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor_2(&cur->mKey, &cur->mVal);
                    cur->mNext = 0;
                }
                ++cur;
            } while (cap != 0);
        }
    }
    else
    {
        tbl->mCapacity = 0;
    }
    tbl->mFreeCount = tbl->mCapacity;
    tbl->mFreeIdx = tbl->mCapacity;

    uint32_t count;
    aStream.ReadUInt32(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        uint16_t key;
        uint16_t val;
        aStream.ReadUInt16(key);
        aStream.ReadUInt16(val);
        uint32_t hash = CalcHash(key);
        bool inserted;
        while (!BSTScatterTableKernel_SetAt(tbl, tbl->mEntries, hash, &key, &val, &inserted))
        {
            BSTScatterTableBase_Rehash(tbl);
        }
    }
    return true;
}
}   // namespace f4m_1424c0860

// @f4 0x1424c0990
// BSPathingStream::Trait<BSNavmeshCoverEdge>::Read   bspathingstream.h:69
namespace f4m_1424c09a0 {
// src: reasoned name

void BSNavmeshCoverEdge_Read(void*, void*);

bool BSPathingStream_Trait_Read_14(char* rcx, char* rdx)
{
    BSNavmeshCoverEdge_Read(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c09a0

// @f4 0x1424c09b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:916
namespace f4m_1424c09c0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_1424c09c0
{
    unsigned short key;
    unsigned short pad02;
    unsigned int pad04;
    Entry_FUN_1424c09c0* next;
};

struct Table_FUN_1424c09c0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1424c09c0* entries;
};

void BSTScatterTableKernel_SetAt_5(Table_FUN_1424c09c0* table, Entry_FUN_1424c09c0* entries, unsigned int hash, Entry_FUN_1424c09c0* source);

void BSTScatterTableBase_Rehash_3(Table_FUN_1424c09c0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1424c09c0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1424c09c0* entries = (Entry_FUN_1424c09c0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1424c09c0), 0, false);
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
        Entry_FUN_1424c09c0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_5(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1424c09c0

// @f4 0x1424c0ac0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:916
namespace f4m_1424c0ad0 {
class ScrapHeap;

struct ShortKeyScatterBucket1424c0ad0 {
    uint16_t key;
    uint16_t unknown02;
    uint32_t value;
    ShortKeyScatterBucket1424c0ad0* next;
};

struct ShortKeyScrapScatterTable1424c0ad0 {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ShortKeyScatterBucket1424c0ad0* chainEnd;
    ScrapHeap* heap;
    ShortKeyScatterBucket1424c0ad0* buckets;
};

void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, size_t alignment);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* storage);
void BSCRC32_GenerateCRC(uint32_t* hash, uint16_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_6(ShortKeyScrapScatterTable1424c0ad0* table, ShortKeyScatterBucket1424c0ad0* buckets,
                   uint32_t hash, const ShortKeyScatterBucket1424c0ad0* entry);

// src: reasoned name from doubling the bucket capacity and reinserting occupied short-key entries.
void GrowShortKeyScrapScatterTable_1424c0ad0(ShortKeyScrapScatterTable1424c0ad0* table)
{
    const uint32_t oldCapacity = table->capacity;
    ShortKeyScatterBucket1424c0ad0* oldBuckets = table->buckets;
    const uint32_t capacity = oldCapacity != 0 ? 2 * oldCapacity : 8;

    ShortKeyScatterBucket1424c0ad0* buckets = static_cast<ShortKeyScatterBucket1424c0ad0*>(
        ScrapHeap_Allocate(table->heap, size_t(capacity) * sizeof(ShortKeyScatterBucket1424c0ad0), 16));
    table->capacity = capacity;
    table->freeCount = capacity;
    table->buckets = buckets;
    table->nextFree = capacity;

    if (buckets) {
        for (uint32_t remaining = capacity; remaining != 0; --remaining, ++buckets) {
            buckets->next = nullptr;
        }
    }

    if (oldBuckets) {
        ShortKeyScatterBucket1424c0ad0* entry = oldBuckets;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_6(table, table->buckets, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->heap, oldBuckets);
    }
}
}   // namespace f4m_1424c0ad0

// @f4 0x1424c0b90
// BSTHashMapBase<BSTHashMapTraits<unsigned short,unsigned short,BSTDefaultScatterTable<unsigned short,unsigned short> > >::Remove   bsthashmap.h:238
namespace f4m_1424c0ba0 {
struct Inner_1424c0ba0
{
    char pad00[0x20];
    void* field20;                  // 0x20
};

struct Owner_1424c0ba0
{
    void BSTHashMapBase_Remove(uint16_t* message);

    char pad00[8];
    Inner_1424c0ba0 inner;          // 0x08
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t value, int flag);
void BSTScatterTableKernel_ConditionalRemoveAt(Inner_1424c0ba0* inner, void* field, uint32_t value, uint16_t* message, bool* extra);

void Owner_1424c0ba0::BSTHashMapBase_Remove(uint16_t* message)
{
    Inner_1424c0ba0* target = &inner;
    uint32_t value;
    bool extra;
    BSCRC32_GenerateCRC(&value, *message, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(target, target->field20, value, message, &extra);
}
}   // namespace f4m_1424c0ba0

// @f4 0x1424c0be0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *> > >::Remove   bsthashmap.h:238
namespace f4m_1424c0bf0 {
struct UnkMap_1424c0bf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1424c0bf0
{
    uint64_t unk00;
    UnkMap_1424c0bf0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_1424c0bf0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_2(UnkOwner_1424c0bf0* a_this, const uint32_t* a_key)
{
    UnkMap_1424c0bf0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1424c0bf0

// @f4 0x1424c0c30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:691
namespace f4m_1424c0c40 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1424c0c40

// @f4 0x1424c0c50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:691
namespace f4m_1424c0c60 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, a, b, c, scratch);
}
}   // namespace f4m_1424c0c60

// @f4 0x1424c0c70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:691
namespace f4m_1424c0c80 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_3(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_1424c0c80

// @f4 0x1424c0c90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1442
namespace f4m_1424c0ca0 {
struct ScatterEntry {
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;
};

struct ScatterRange {
    ScatterEntry* current;
    ScatterEntry* end;
};

struct ScatterTable {
    uint32_t field_00;
    uint32_t hashSize;
    uint32_t count;
    uint32_t field_0c;
    ScatterEntry* sentinel;
    uint64_t field_18;
    ScatterEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

static bool IsEmptyEntry(const ScatterEntry* entry, const ScatterEntry* end) {
    return entry < end && entry->next == 0;
}

// Removes the current entry from its chain (or moves a later entry into its place), then advances the range
// past empty slots.
ScatterRange* BSTScatterTableBase_RemoveAtImpl(ScatterTable* table, ScatterRange* __restrict result, ScatterRange* __restrict in) {
    ScatterEntry* current = in->current;
    if (current != 0) {
        ScatterEntry* next = current->next;
        if (next != 0) {
            ScatterEntry* vacated;
            if (next == table->sentinel) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, current->key, 0);
                ScatterEntry* bucket = &table->entries[(table->hashSize - 1) & hash];
                if (bucket != current) {
                    ScatterEntry* previous = bucket;
                    while (previous->next != current) {
                        previous = previous->next;
                    }
                    previous->next = table->sentinel;
                }
                vacated = current;
                ++current;
            } else {
                current->key = next->key;
                current->value = next->value;
                current->next = next->next;
                if (next < current) {
                    ++current;
                }
                vacated = next;
            }
            vacated->next = 0;
            ++table->count;
        }
        while (IsEmptyEntry(current, in->end)) {
            ++current;
        }
    }
    result->current = current;
    result->end = in->end;
    return result;
}
}   // namespace f4m_1424c0ca0

// @f4 0x1424c0d80
// BSTSetBase<BSTSetTraits<unsigned short,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_1424c0d90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned short m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void BSCRC32_GenerateCRC(void*, int, int);
void BSTScatterTableKernel_ConditionalRemoveAt_3(Object3*, void*, int32_t, void*, void*);

void BSTSetBase_RemoveElement(Object2* apArg1, Object* apArg2)
{
    int tmp;
    char tmp2;
    Object3* sub = (Object3*)&apArg1->m8;
    BSCRC32_GenerateCRC(&tmp, apArg2->m0, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_3(sub, sub->m20, tmp, apArg2, &tmp2);
}
}   // namespace f4m_1424c0d90

// @f4 0x1424c0dd0
// BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1424c0de0 {
struct SharedObject
{
    virtual ~SharedObject();
    volatile long references;
};

struct ResourceEntry
{
    SharedObject* resource;
    uint64_t key;

    void Release()
    {
        SharedObject* current = resource;
        if (current && !_InterlockedDecrement(&current->references))
        {
            delete current;
        }
    }
};

struct ResourceArray
{
    ResourceEntry* entries;
    uint64_t allocationState;
    uint32_t size;
};

void BSTArrayBase_MoveItems(uint32_t* size, ResourceEntry* entries,
    uint32_t index, uint32_t end, uint32_t moveCount, uint32_t elementSize);

void BSTArray_RemoveFast(ResourceArray* array, uint32_t index, uint32_t count)
{
    const uint32_t trailing = array->size - index - count;
    const uint32_t moveCount = trailing < count ? trailing : count;
    ResourceEntry* entry = array->entries + index;
    if (count)
    {
        size_t remaining = count;
        do
        {
            entry->Release();
            ++entry;
        }
        while (--remaining);
    }

    BSTArrayBase_MoveItems(&array->size, array->entries, index,
        array->size - moveCount, moveCount, sizeof(ResourceEntry));
    array->size -= count;
}
}   // namespace f4m_1424c0de0

// @f4 0x1424c0e90
// BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1424c0ea0 {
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
                              moved, 12);
    array->elements.size -= count;
}
}   // namespace f4m_1424c0ea0

// @f4 0x1424c0ef0
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1424c0f00 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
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

// A BSTArray of counted pointers.
struct PointerArray_1424c0f00 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_RemoveFast_3(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_1424c0f00::BSTArray_RemoveFast_3(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_1424c0f00

// @f4 0x1424c0f90
// BSTObjectArena<NiPointer<BSNavmeshObstacleData>,BSTObjectArenaScrapAlloc,128>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1424c0fa0 {
struct QueueBlock
{
    void* entries[128];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BlockQueue
{
    QueueBlockPool* pool;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* recycled;
    QueueBlock* writeBlock;
    QueueBlock* readBlock;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);

void BSTObjectArena_RemoveHeadPage(BlockQueue* queue, bool releaseBlock)
{
    QueueBlock*& head = queue->head;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->tail)
    {
        queue->tailLink = &head;
        queue->writeBlock = 0;
        queue->readBlock = 0;
        queue->tail = 0;
    }
    else
    {
        queue->readBlock = next;
    }

    if (releaseBlock)
    {
        BSTObjectArenaScrapAlloc_Deallocate(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->recycled;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->recycled = removed;
    }
}
}   // namespace f4m_1424c0fa0

// @f4 0x1424c1010
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1159
namespace f4m_1424c1020 {
// The scatter table and its entries.  src: reasoned (the table is only used through
// these two calls here, so the shared headers do not define it yet).
struct ScatterTableEntry {
    uint16_t id;
};

struct ScatterTable {
    uint8_t unk_00[0x20];
    void* entries;
};

struct ScatterTableKey {
    unsigned int hash;
};

void BSCRC32_GenerateCRC(ScatterTableKey* out, uint16_t id, unsigned int flags);
bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable* table, void* entries, unsigned int hash, ScatterTableEntry* entry, void* removed);

// Removes one entry from a scatter table; the key is built from the entry's id.
bool BSTScatterTableBase_RemoveImpl(ScatterTable* table, ScatterTableEntry* entry)
{
    ScatterTableKey key;
    uint8_t removed;

    BSCRC32_GenerateCRC(&key, entry->id, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, key.hash, entry, &removed);
}
}   // namespace f4m_1424c1020

// @f4 0x1424c1060
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:1159
namespace f4m_1424c1070 {
// The scatter table and its entries.  src: reasoned (the table is only used through
// these two calls here, so the shared headers do not define it yet).
struct ScatterTableEntry {
    uint16_t id;
};

struct ScatterTable {
    uint8_t unk_00[0x20];
    void* entries;
};

struct ScatterTableKey {
    unsigned int hash;
};

void BSCRC32_GenerateCRC(ScatterTableKey* out, uint16_t id, unsigned int flags);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(ScatterTable* table, void* entries, unsigned int hash, ScatterTableEntry* entry, void* removed);

// Removes one entry from a scatter table; the key is built from the entry's id.
bool BSTScatterTableBase_RemoveImpl_2(ScatterTable* table, ScatterTableEntry* entry)
{
    ScatterTableKey key;
    uint8_t removed;

    BSCRC32_GenerateCRC(&key, entry->id, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_3(table, table->entries, key.hash, entry, &removed);
}
}   // namespace f4m_1424c1070

// @f4 0x1424c10b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1159
namespace f4m_1424c10c0 {
struct UnkMap_1424c10c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_1424c10c0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_3(UnkMap_1424c10c0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1424c10c0

// @f4 0x1424c1100
// BSTObjectArena<NiPointer<BSNavmeshObstacleData>,BSTObjectArenaScrapAlloc,128>::Reserve   bstobjectarena.h:72
namespace f4m_1424c1110 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1424c1110

// @f4 0x1424c1220
// BSTArray<int,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1424c1230 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 4);
}
}   // namespace f4m_1424c1230

// @f4 0x1424c1280
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:370
namespace f4m_1424c1290 {
struct SetEntry
{
    uint16_t key;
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
bool BSTScatterTableKernel_SetAt_5(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_1424c1290

// @f4 0x1424c1420
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:370
namespace f4m_1424c1430 {
struct SetEntry
{
    uint16_t key;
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
bool BSTScatterTableKernel_SetAt_6(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_1424c1430

// @f4 0x1424c15c0
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_1424c15d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8;
    int mc;
    void* m10;
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
    uint8_t pad20[0x50];
    int m70;
};

struct Object4
{
    unsigned short m0;
    uint8_t pad2[0x16];
    void* m18;
    void* m20;
    uint8_t pad28[0x48];
    int m70;
};

struct StackObj40
{
    unsigned short m0;
    uint8_t pad2[0x6];
    void* m8;
};

struct StackObj50
{
    void* m0;
    int m8;
};

void* BSTObjectArenaScrapAlloc_Allocate(void*, int);
unsigned char BSTBTreePolicy_InsertEntry(void*, void*, void*, void*, void*, void*, void*, unsigned char);

int BSTBTreePolicy_SetAtImpl_2(Object* apArg1, void* apArg2, void* apArg3)
{
    char tmp;
    StackObj50 tmp2;
    StackObj40 tmp3;
    int tmp4;
    if (apArg1->m10 == 0)
    {
        Object3* value4;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m18;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x80);
            apArg1->mc += 0xa;
            value4 = (Object3*)result;
        }
        value4->m70 = 0;
        apArg1->m10 = value4;
        value4->m18 = 0;
    }
    void* value5 = apArg1->m10;
    tmp2.m0 = &tmp;
    tmp3.m8 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry(apArg1, value5, &tmp4, &tmp3, apArg2, apArg3, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (apArg1->m18 != 0)
        {
            void* value7 = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m18;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x80);
            apArg1->mc += 0xa;
            value9 = (Object4*)result3;
        }
        value9->m70 = 1;
        value9->m18 = value5;
        value9->m0 = tmp3.m0;
        value9->m20 = tmp3.m8;
        apArg1->m10 = value9;
    }
    apArg1->m8 += tmp2.m8;
    return result2;
}
}   // namespace f4m_1424c15d0

// @f4 0x1424c16e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:1077
namespace f4m_1424c16f0 {
void BSCRC32_GenerateCRC(unsigned int* a_hash, unsigned short a_key, unsigned int a_seed);

struct HashTable_140748940_1424c16f0
{
    void* unk00;    // 0x00
    void* unk08;    // 0x08
    void* unk10;    // 0x10
    void* unk18;    // 0x18
    void* entries;  // 0x20

    bool BSTScatterTableKernel_SetAt_3(void* a_entries, unsigned int a_hash, const unsigned short* a_key, void* a_value, bool* a_existed);
    void BSTScatterTableBase_Rehash_3();

    static unsigned int HashKey(unsigned short a_key)
    {
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, a_key, 0);
        return crc;
    }

    void BSTScatterTableBase_SetAtImpl_3(const unsigned short* a_key, void* a_value);
};

void HashTable_140748940_1424c16f0::BSTScatterTableBase_SetAtImpl_3(const unsigned short* a_key, void* a_value)
{
    const unsigned int hash = HashKey(*a_key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(entries, hash, a_key, a_value, &existed)) {
        BSTScatterTableBase_Rehash_3();
    }
}
}   // namespace f4m_1424c16f0

// @f4 0x1424c1770
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:1077
namespace f4m_1424c1780 {
struct Entry;
struct Value;

struct IndexTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    void BSTScatterTableBase_SetAtImpl_4(const uint16_t& key, const Value& value);
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(IndexTable* table, Entry* entries, uint32_t hash, const uint16_t& key, const Value& value, bool* inserted);
void BSTScatterTableBase_Rehash_4(IndexTable* table);

void IndexTable::BSTScatterTableBase_SetAtImpl_4(const uint16_t& key, const Value& value)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC(&hashOutput, key, 0);
    const uint32_t hash = hashOutput;

    bool inserted;
    while (!BSTScatterTableKernel_SetAt_4(this, entries, hash, key, value, &inserted))
        BSTScatterTableBase_Rehash_4(this);
}
}   // namespace f4m_1424c1780

// @f4 0x1424c18a0
// BSTArray<int,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_1424c18b0 {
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

// BSTArray<int, BSScrapArrayAllocator>
struct IntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool IntArrayScrap::SetSize(uint32_t newSize)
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
            result = BSScrapArrayAllocator_Allocate(this, newSize, 4  /* sizeof(int) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 4  /* sizeof(int) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1424c18b0

// @f4 0x1424c1960
// BSNavmeshGrid::SetTriangleData   bsnavmeshgrid.h:184
namespace f4m_1424c1970 {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Appends a copy of the item; nothing happens when the array cannot grow.
    void Add(const T& aItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1) {
            new (&static_cast<T*>(this->data)[uiIndex]) T(aItem);
        }
    }
};

// The cell grid of a navmesh: each cell lists the triangles that touch it.
class BSNavmeshGrid {
public:
    void SetTriangleData(uint16_t aTriangle, uint32_t auiColumn, uint32_t auiRow);

    uint32_t uiGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 kGridBoundsMin;
    NiPoint3 kGridBoundsMax;
    BSTArray<uint16_t>* pGridData;
};

// Adds a triangle to the list of the cell at the given column and row.
// src: PC_PDB_2019 0x1424c1970
void BSNavmeshGrid::SetTriangleData(uint16_t aTriangle, uint32_t auiColumn, uint32_t auiRow) {
    pGridData[uiGridSize * auiRow + auiColumn].Add(aTriangle);
}
}   // namespace f4m_1424c1970

// @f4 0x1424c1a40
// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_1424c1a50 {
struct ShiftArrays1424c1a50_1424c1a50
{
    uint16_t unk00[16];  
    uint64_t unk20[1];   
};

void BSTBTreePolicy_ShiftRight(ShiftArrays1424c1a50_1424c1a50* array, uint32_t index, uint32_t count)
{
    uint32_t shift = count - index;
    if (shift == 0)
        return;

    memmove_s(array->unk00 + index + 1, shift * sizeof(uint16_t),
              array->unk00 + index, shift * sizeof(uint16_t));
    memmove_s(array->unk20 + index + 1, shift * sizeof(uint64_t),
              array->unk20 + index, shift * sizeof(uint64_t));
}
}   // namespace f4m_1424c1a50

// @f4 0x1424c1ab0
// BSPathingStream::Trait<BSNavmeshEdgeExtraInfo>::Write   bspathingstream.h:64
namespace f4m_1424c1ac0 {
// src: reasoned name

void BSNavmeshEdgeExtraInfo_Write(void*, void*);

bool BSPathingStream_Trait_Write(char* rcx, char* rdx)
{
    BSNavmeshEdgeExtraInfo_Write(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c1ac0

// @f4 0x1424c1ad0
// BSPathingStream::Trait<BSNavmeshTriangle>::Write   bspathingstream.h:64
namespace f4m_1424c1ae0 {
// src: reasoned name

void BSNavmeshTriangle_Write(void*, void*);

bool BSPathingStream_Trait_Write_2(char* rcx, char* rdx)
{
    BSNavmeshTriangle_Write(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c1ae0

// @f4 0x1424c1af0
// BSPathingStream::Trait<BSNavmeshTriangleDoorPortal>::Write   bspathingstream.h:64
namespace f4m_1424c1b00 {
// src: reasoned name

void BSNavmeshTriangleDoorPortal_Write(void*, void*);

bool BSPathingStream_Trait_Write_3(char* rcx, char* rdx)
{
    BSNavmeshTriangleDoorPortal_Write(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c1b00

// @f4 0x1424c1b10
// BSPathingStream::Trait<BSNavmeshVertex>::Write   bspathingstream.h:64
namespace f4m_1424c1b20 {
// src: reasoned name

void BSNavmeshVertex_Write(void*, void*);

bool BSPathingStream_Trait_Write_4(char* rcx, char* rdx)
{
    BSNavmeshVertex_Write(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c1b20

// @f4 0x1424c1b30
// BSPathingStream::Trait<BSNavmeshWaypoint>::Write   bspathingstream.h:64
namespace f4m_1424c1b40 {
class DispatchInterface1424c1b40_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1424c1b40_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1424c1b40_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1424c1b40_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1424c1b40_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint8_t BSPathingStream_Trait_Write_5(uint64_t arg1, uint64_t arg2)
{
    const float value2 = *reinterpret_cast<const float*>(arg2);
    reinterpret_cast<DispatchInterface1424c1b40_17*>(arg1)->Invoke(value2);
    const float value5 = *reinterpret_cast<const float*>(arg2 + 0x4);
    reinterpret_cast<DispatchInterface1424c1b40_25*>(arg1)->Invoke(value5);
    const float value8 = *reinterpret_cast<const float*>(arg2 + 0x8);
    reinterpret_cast<DispatchInterface1424c1b40_33*>(arg1)->Invoke(value8);
    const uint16_t value11 = *reinterpret_cast<const uint16_t*>(arg2 + 0xc);
    reinterpret_cast<DispatchInterface1424c1b40_40*>(arg1)->Invoke(static_cast<uint32_t>(value11));
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    reinterpret_cast<DispatchInterface1424c1b40_4c*>(arg1)->Invoke(value14);
    return 1;
}
}   // namespace f4m_1424c1b40

// @f4 0x1424c1b90
// BSPathingStream::Trait<BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_1424c1ba0 {
extern "C" void BSNavmeshEdgeExtraInfo_Write(void* elem, void* dst);

uint8_t BSPathingStream_Trait_Write_6(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshEdgeExtraInfo_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 12;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424c1ba0

// @f4 0x1424c1bf0
// BSPathingStream::Trait<BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_1424c1c00 {
extern "C" void BSNavmeshTriangle_Write(void* elem, void* dst);

uint8_t BSPathingStream_Trait_Write_7(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshTriangle_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 24;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424c1c00

// @f4 0x1424c1c50
// BSPathingStream::Trait<BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_1424c1c60 {
// A container that can reserve space for a set of incoming items and then
// adopts each of them through a per-item helper.
struct ItemContainer {
    virtual void first() = 0;
    virtual void second() = 0;
    virtual void third() = 0;
    virtual void fourth() = 0;
    virtual void reserve(uint32_t count) = 0;
};

struct AdoptableItem {
    uint8_t bytes[16];
};

struct ItemSource {
    AdoptableItem* items;
    uint8_t pad[8];
    uint32_t count;
};

void BSNavmeshTriangleDoorPortal_Write(AdoptableItem* item, ItemContainer* container);

bool BSPathingStream_Trait_Write_8(ItemContainer* container, ItemSource* source) {
    uint32_t count = source->count;
    container->reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        BSNavmeshTriangleDoorPortal_Write(&source->items[i], container);
    }
    return true;
}
}   // namespace f4m_1424c1c60

// @f4 0x1424c1cb0
// BSPathingStream::Trait<BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_1424c1cc0 {
extern "C" void BSNavmeshVertex_Write(void* elem, void* dst);

uint8_t BSPathingStream_Trait_Write_9(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshVertex_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 12;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424c1cc0

// @f4 0x1424c1d10
// BSPathingStream::Trait<BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_1424c1d20 {
struct Vertex_1424c1d20
{
    float x;                
    float y;                
    float z;                
    uint16_t unk0c;         
    uint16_t unk0e;         
    uint32_t unk10;         
};

struct Geometry_1424c1d20
{
    Vertex_1424c1d20* vertices;  
    uint64_t unk08;              
    uint32_t count;              
};

struct Writer_1424c1d20
{
    virtual void unk00() = 0;
    virtual void unk08(float value) = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(uint32_t value) = 0;
    virtual void unk28() = 0;
    virtual void unk30(uint32_t value) = 0;
};

bool BSPathingStream_Trait_Write_10(Writer_1424c1d20* writer, Geometry_1424c1d20* geometry)
{
    uint32_t count = geometry->count;
    writer->unk20(count);

    for (uint32_t i = 0; i < count; i++)
    {
        Vertex_1424c1d20* vertex = &geometry->vertices[i];
        writer->unk08(vertex->x);
        writer->unk08(vertex->y);
        writer->unk08(vertex->z);
        writer->unk30(vertex->unk0c);
        writer->unk20(vertex->unk10);
    }

    return true;
}
}   // namespace f4m_1424c1d20

// @f4 0x1424c1dc0
// BSPathingStream::Trait<BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_1424c1dd0 {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(uint32_t count) = 0;
};

struct ItemList
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BSNavmeshCoverEdge_Write(void** entry, Object* object);

bool BSPathingStream_Trait_Write_11(Object* object, ItemList* list)
{
    uint32_t count = list->count;
    object->unknown020(count);
    for (uint32_t i = 0; i < count; ++i)
        BSNavmeshCoverEdge_Write(&list->entries[i], object);
    return true;
}
}   // namespace f4m_1424c1dd0

// @f4 0x1424c1e20
// BSPathingStream::Trait<BSTHashMap<unsigned short,unsigned short,BSTDefaultScatterTable> >::Write   bspathingstreamhelper.h:272
namespace f4m_1424c1e30 {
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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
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

// src: reasoned names (slot 4 writes 32 bits, slot 6 writes 16 bits)
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void FUN_vslot01();
    virtual void FUN_vslot02();
    virtual void FUN_vslot03();
    virtual void WriteUInt32(unsigned int auiValue);
    virtual void FUN_vslot05();
    virtual void WriteUInt16(unsigned short ausValue);
};

namespace BSPathingStream
{
    template <class T>
    struct Trait
    {
        static bool Write(BSPathingStreamWrite& arStream, const T& arVal);
    };

    typedef BSTHashMap<unsigned short, unsigned short, BSTDefaultScatterTable> ShortMap;

    // src: PC_PDB_2019 0x1424c1e30
    template <>
    bool Trait<ShortMap>::Write(BSPathingStreamWrite& arStream, const ShortMap& arVal)
    {
        arStream.WriteUInt32(arVal.QSize());
        for (ShortMap::const_iterator it = arVal.begin(); it != arVal.end(); ++it)
        {
            unsigned short usKey = 0;
            unsigned short usValue = 0;
            if (it.operator->())
            {
                usKey = it->kKey;
                usValue = it->kValue;
            }
            arStream.WriteUInt16(usKey);
            arStream.WriteUInt16(usValue);
        }
        return true;
    }
}
}   // namespace f4m_1424c1e30

// @f4 0x1424c1f00
// BSPathingStream::Trait<BSNavmeshCoverEdge>::Write   bspathingstream.h:64
namespace f4m_1424c1f10 {
// src: reasoned name

void BSNavmeshCoverEdge_Write(void*, void*);

bool BSPathingStream_Trait_Write_12(char* rcx, char* rdx)
{
    BSNavmeshCoverEdge_Write(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c1f10

// @f4 0x142b38f60
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b38f70 {
extern float DAT_142c48d60;
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC()
{
	fBS2HkScaleSC_f = DAT_142c48d60 / fHk2BSScaleSC;
}
}   // namespace f4m_142b38f70

// @f4 0x142b38f80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142b38f90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146593df4;
extern float DAT_146593df8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146593df4 = fBS2HkScaleSC_f;
	DAT_146593df8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142b38f90

// @f4 0x142b38fb0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142b38fc0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_146593de4;
extern float DAT_146593de8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_146593de4 = fHk2BSScaleSC;
	DAT_146593de8 = fHk2BSScaleSC;
}
}   // namespace f4m_142b38fc0
