#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "BSTArray.h"
#include "Setting.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include <string.h>

// @f4 0x1424aca10
// BSNavmesh::~BSNavmesh   bsnavmesh.cpp:97
namespace f4m_1424aca20 {
extern __declspec(thread) unsigned etMemContextS;

class BSNavmeshGrid;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

extern void BSNavmeshGrid_Clear(BSNavmeshGrid *self);
extern void BSTScatterTableKernel_NoOpFunctor(unsigned short const &arg0, unsigned short const &arg1);
extern void BSTScatterTableKernel_NoOpFunctor_2(unsigned int const &arg0, unsigned int const &arg1);
extern void BSNavmesh_ClearPrecuts(class BSNavmesh *self);
extern void BSTScatterTableBase_dtor(void *table);
extern void MemoryManager_UpdateInitState(MemoryManager *instance, unsigned *fence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *mem, bool aligned);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self);
extern void BSTScatterTableBase_dtor_2(void *table);
extern void BSTScatterTableBase_dtor_3(void *table);
extern void BSTScatterTableBase_dtor_4(void *table);
extern void BSTArray_dtor(void *array);
extern void BSTScatterTableBase_dtor_5(void *table);
extern void BSTArray_dtor_2(void *array);
extern void BSTArray_dtor_3(void *array);

struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext() : previous(etMemContextS) { etMemContextS = 0x48; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
};

class DoorObject {
public:
    virtual ~DoorObject();
    long refCount;
};
class PathingCell {
public:
    virtual ~PathingCell();
    long refCount;
};

struct DoorPortal {
    DoorObject *ptr;
    unsigned data[2];
    ~DoorPortal() {
        DoorObject *object = ptr;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    }
};
struct CellPtr {
    PathingCell *ptr;
    ~CellPtr() {
        PathingCell *object = ptr;
        if (object) {
            unsigned count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                delete object;
        }
    }
};

struct ShortEntry { unsigned short key, value; ShortEntry *next;
    static __forceinline void Visit(ShortEntry *e) { BSTScatterTableKernel_NoOpFunctor(e->key, e->value); }
    static void Destroy(void *table) { BSTScatterTableBase_dtor_5(table); } };
struct IntEntry { unsigned key, value; IntEntry *next;
    static void Destroy(void *table) { BSTScatterTableBase_dtor_2(table); } };
struct SetEntry { unsigned key; unsigned pad; SetEntry *next;
    static __forceinline void Visit(SetEntry *e) { BSTScatterTableKernel_NoOpFunctor_2(e->key, e->key); }
    static void Destroy(void *table) { BSTScatterTableBase_dtor_3(table); } };
struct PrecutEntry { unsigned key; unsigned pad; PrecutEntry *next;
    static void Destroy(void *table) { BSTScatterTableBase_dtor_4(table); } };

template <class E> struct ScatterBase {
    unsigned pad08, capacity, freeList, freeCount;
    void *sentinel, *allocator;
    E *entries;
    ~ScatterBase() { E::Destroy(this); }
    __forceinline void Clear() {
        if (entries) {
            E *entry = entries;
            unsigned n = capacity; if (n) do { --n; if (entry->next) { E::Visit(entry); entry->next = 0; } ++entry; } while (n);
        } else {
            capacity = 0;
        }
        freeList = capacity;
        freeCount = capacity;
    }
};
template <class E> struct ScatterTable {
    void *pad00;
    ScatterBase<E> table;
};

struct ObstacleEntry { unsigned short key; ObstacleEntry *next;
    static void Destroy(void *table) { BSTScatterTableBase_dtor(table); } };
struct ObstacleMap {
    void *pad00;
    ScatterBase<ObstacleEntry> table;
    static void operator delete(void *mem) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, mem, false);
    }
};

struct ArrayData : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
template <class T> struct NavArray : ArrayData {
    ~NavArray() {
        this->Clear();
        BSTArrayBase_dtor(static_cast<BSTArrayBase *>(this));
        BSTArrayHeapAllocator_dtor(static_cast<BSTArrayHeapAllocator *>(this));
    }
};
struct DoorPortalArray : ArrayData {
    __forceinline void Clear() {
        if (this->data) {
            DoorPortal *item = static_cast<DoorPortal *>(this->data);
            unsigned n = this->size; for (unsigned i = 0; i < n; ++i, ++item) item->~DoorPortal();
            this->Deallocate();
            this->size = 0;
        }
    }
    ~DoorPortalArray() { BSTArray_dtor_3(this); }
};
struct ClosedDoorArray : ArrayData { ~ClosedDoorArray() { BSTArray_dtor_2(this); } };
struct ObstacleArray : ArrayData { ~ObstacleArray() { BSTArray_dtor(this); } };

struct NavVertex;
struct NavTriangle;
struct NavEdge;
struct NavCover;
struct NavLink;
struct NavWaypoint;
struct NavPOV;
struct NavGrid { char data[48]; };

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    long refCount;
    NavArray<NavVertex> Vertices;
    NavArray<NavTriangle> Triangles;
    NavArray<NavEdge> ExtraEdgeInfo;
    DoorPortalArray DoorPortals;
    ClosedDoorArray ClosedDoors;
    NavArray<NavCover> CoverArray;
    ScatterTable<ShortEntry> CoverMap;
    NavGrid MeshGrid;
    ObstacleArray Obstacles;
    ObstacleMap *pTriangleToObstacleMap;
    NavArray<NavPOV> ObstaclePOVs;
    ScatterTable<PrecutEntry> Precuts;
    ScatterTable<SetEntry> ActivePrecutsA;
    ScatterTable<IntEntry> PortalSwapsA;
    NavArray<NavLink> DisabledLinksA;
    CellPtr spParentCell;
    void *pNavmeshInfo;
    NavArray<NavWaypoint> WaypointsA;
};

// src: PC_PDB_2019 0x1424aca20
BSNavmesh::~BSNavmesh() {
    ScopedMemoryContext context;
    Vertices.Clear();
    Triangles.Clear();
    ExtraEdgeInfo.Clear();
    DoorPortals.Clear();
    CoverArray.Clear();
    CoverMap.table.Clear();
    BSNavmeshGrid_Clear(reinterpret_cast<BSNavmeshGrid *>(&MeshGrid));
    if (pTriangleToObstacleMap)
        delete pTriangleToObstacleMap;
    ActivePrecutsA.table.Clear();
    DisabledLinksA.Clear();
    BSNavmesh_ClearPrecuts(this);
}
}   // namespace f4m_1424aca20

// @f4 0x1424acdf0
// BSNavmesh::DoClearNavMesh   bsnavmesh.cpp:629
namespace f4m_1424ace00 {
extern __declspec(thread) unsigned etMemContextS;

class BSNavmesh;
class BSNavmeshGrid;

extern void BSNavmeshGrid_Clear(BSNavmeshGrid *self);
extern void BSTScatterTableKernel_NoOpFunctor(unsigned short const &arg0, unsigned short const &arg1);
extern void BSTScatterTableKernel_NoOpFunctor_3(unsigned int const &arg0, unsigned int const &arg1);
extern void BSTScatterTableKernel_NoOpFunctor_2(unsigned int const &arg0, unsigned int const &arg1);
extern void BSNavmesh_ClearPrecuts(BSNavmesh *self);

struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext() : previous(etMemContextS) { etMemContextS = 0x48; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

class DoorObject {
public:
    virtual ~DoorObject();
    long refCount;
};

struct ObstaclePtr {
    NiRefObject *ptr;
    ~ObstaclePtr() {
        NiRefObject *object = ptr;
        if (object) {
            unsigned count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                object->DeleteThis();
        }
    }
};
struct DoorPortal {
    DoorObject *ptr;
    unsigned data[2];
    ~DoorPortal() {
        DoorObject *object = ptr;
        if (object) {
            unsigned count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                delete object;
        }
    }
};

struct ShortEntry { unsigned short key, value; ShortEntry *next;
    static __forceinline void Visit(ShortEntry *e) { BSTScatterTableKernel_NoOpFunctor(e->key, e->value); } };
struct IntEntry { unsigned key, value; IntEntry *next;
    static __forceinline void Visit(IntEntry *e) { BSTScatterTableKernel_NoOpFunctor_3(e->key, e->value); } };
struct SetEntry { unsigned key; unsigned pad; SetEntry *next;
    static __forceinline void Visit(SetEntry *e) { BSTScatterTableKernel_NoOpFunctor_2(e->key, e->key); } };

template <class E> struct ScatterTable {
    void *pad00;
    unsigned pad08, capacity, freeList, freeCount;
    void *sentinel, *allocator;
    E *entries;
    __forceinline void Clear() {
        if (entries) {
            E *entry = entries;
            unsigned n = capacity; if (n) do { --n; if (entry->next) { E::Visit(entry); entry->next = 0; } ++entry; } while (n);
        } else {
            capacity = 0;
        }
        freeList = capacity;
        freeCount = capacity;
    }
};
typedef ScatterTable<ShortEntry> ShortMap;
typedef ScatterTable<IntEntry> IntMap;
typedef ScatterTable<SetEntry> IntSet;

template <class T> struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
template <class T> struct NavRefArray : NavArray<T> {
    __forceinline void Clear() {
        if (this->data) {
            T *item = static_cast<T *>(this->data);
            unsigned n = this->size; for (unsigned i = 0; i < n; ++i, ++item) item->~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

struct NavVertex;
struct NavTriangle;
struct NavEdge;
struct NavCover;
struct NavLink;
struct NavWaypoint;
struct NavGrid { char data[48]; };

class BSNavmesh {
public:
    void DoClearNavMesh();
    void *vtable;
    long refCount;
    NavArray<NavVertex> Vertices;
    NavArray<NavTriangle> Triangles;
    NavArray<NavEdge> ExtraEdgeInfo;
    NavRefArray<DoorPortal> DoorPortals;
    char ClosedDoors[24];
    NavArray<NavCover> CoverArray;
    ShortMap CoverMap;
    NavGrid MeshGrid;
    NavRefArray<ObstaclePtr> Obstacles;
    void *pTriangleToObstacleMap;
    char ObstaclePOVs[24];
    char Precuts[48];
    IntSet ActivePrecutsA;
    IntMap PortalSwapsA;
    NavArray<NavLink> DisabledLinksA;
    void *spParentCell;
    void *pNavmeshInfo;
    NavArray<NavWaypoint> WaypointsA;
};

// src: PC_PDB_2019 0x1424ace00
void BSNavmesh::DoClearNavMesh() {
    ScopedMemoryContext context;
    Vertices.Clear();
    Triangles.Clear();
    ExtraEdgeInfo.Clear();
    BSNavmeshGrid_Clear(reinterpret_cast<BSNavmeshGrid *>(&MeshGrid));
    CoverArray.Clear();
    CoverMap.Clear();
    Obstacles.Clear();
    DoorPortals.Clear();
    PortalSwapsA.Clear();
    WaypointsA.Clear();
    ActivePrecutsA.Clear();
    DisabledLinksA.Clear();
    BSNavmesh_ClearPrecuts(this);
}
}   // namespace f4m_1424ace00

// @f4 0x1424ad100
// BSNavmesh::DeleteVertex   bsnavmesh.cpp:650
namespace f4m_1424ad110 {
struct Vertex_1424ad110 {
    float x;
    float y;
    float z;
};

struct Triangle_1424ad110 {
    uint16_t vertices[3];
    uint16_t unk06;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
};

template <class T>
struct HeapArray_1424ad110 {
    BSTArrayHeapAllocator allocator;
    T* Data() const { return static_cast<T*>(allocator.data); }

    // Fills the slot with the last element and drops the last element.
    void RemoveFast(uint32_t index)
    {
        const uint32_t size = base.size;
        const uint32_t following = size - index - 1;
        const uint32_t count = following < 1 ? following : 1;
        base.MoveItems(allocator.data, index, size - count, count, sizeof(T));
        --base.size;
    }
    BSTArrayBase base;
};

struct Mesh_1424ad110 {
    void* vtable;
    uint64_t unk08;
    HeapArray_1424ad110<Vertex_1424ad110> vertices;
    HeapArray_1424ad110<Triangle_1424ad110> triangles;

    void RemoveVertex(uint16_t index);
};

// Sets the thread's memory context for the life of the object.
struct ContextScope_1424ad110 {
    ContextScope_1424ad110(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope_1424ad110() { etMemContextS = saved; }
    uint32_t saved;
};

// Removes a vertex by moving the last vertex into its slot, then points the triangles that used the last vertex at
// the slot.
void Mesh_1424ad110::RemoveVertex(uint16_t index)
{
    ContextScope_1424ad110 context(72);
    vertices.RemoveFast(index);
    const uint32_t last = vertices.base.size;
    const uint32_t triangleCount = triangles.base.size;
    for (uint32_t i = 0; i < triangleCount; ++i) {
        if (triangles.Data()[i].vertices[0] == last) {
            triangles.Data()[i].vertices[0] = index;
        }
        if (triangles.Data()[i].vertices[1] == last) {
            triangles.Data()[i].vertices[1] = index;
        }
        if (triangles.Data()[i].vertices[2] == last) {
            triangles.Data()[i].vertices[2] = index;
        }
    }
}
}   // namespace f4m_1424ad110

// @f4 0x1424ad340
// BSNavmesh::CreatePortal   bsnavmesh.cpp:3834
namespace f4m_1424ad350 {
struct BSNavmeshVertex;

class BSIntrusiveRefCounted {
protected:
    long refCount;
};

class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

struct BSNavmeshTriangleEdgePortal {
    uint32_t meshID;
    uint16_t triangleIndex;
    uint8_t edgeIndex;
};

struct BSNavmeshEdgeExtraInfo {
    uint32_t flags;
    BSNavmeshTriangleEdgePortal portal;

    BSNavmeshEdgeExtraInfo(uint32_t meshID, uint16_t triangleIndex, uint8_t edgeIndex)
    {
        flags = 0;
        portal.meshID = meshID;
        portal.triangleIndex = triangleIndex;
        portal.edgeIndex = edgeIndex;
    }

    BSNavmeshEdgeExtraInfo(const BSNavmeshEdgeExtraInfo& other)
    {
        flags = other.flags;
        portal.meshID = other.portal.meshID;
        portal.triangleIndex = other.portal.triangleIndex;
        portal.edgeIndex = other.portal.edgeIndex;
    }
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;

    void SetPortal(int edgeIndex, uint16_t extraEdgeIndex)
    {
        edgeFlags |= 1u << edgeIndex;
        edges[edgeIndex] = extraEdgeIndex;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    uint32_t Add(const T& element)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t index = BSTArrayBase::AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (&(*this)[index]) T(element);
        return index;
    }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const = 0;

    void CreatePortal(uint16_t sourceTriangleIndex, uint32_t sourceEdgeIndex, BSNavmesh* destNavmesh,
        uint16_t destTriangleIndex, uint32_t destEdgeIndex);

private:
    uint32_t AddPortal(const BSNavmeshEdgeExtraInfo& extraInfo)
    {
        const uint32_t navmeshMemoryContext = 0x48;
        AutoMemContext context(navmeshMemoryContext);
        return ExtraEdgeInfo.Add(extraInfo);
    }

    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
};

// src: PC_PDB_2019 0x1424ad350
void BSNavmesh::CreatePortal(uint16_t sourceTriangleIndex, uint32_t sourceEdgeIndex, BSNavmesh* destNavmesh,
    uint16_t destTriangleIndex, uint32_t destEdgeIndex)
{
    if (!destNavmesh || destNavmesh == this)
        return;

    const BSNavmeshEdgeExtraInfo destPortal(destNavmesh->GetNavmeshID(), destTriangleIndex, static_cast<uint8_t>(destEdgeIndex));
    const uint32_t sourcePortalIndex = AddPortal(destPortal);
    Triangles[sourceTriangleIndex].SetPortal(sourceEdgeIndex, static_cast<uint16_t>(sourcePortalIndex));

    const BSNavmeshEdgeExtraInfo sourcePortal(GetNavmeshID(), sourceTriangleIndex, static_cast<uint8_t>(sourceEdgeIndex));
    const uint32_t destPortalIndex = destNavmesh->AddPortal(sourcePortal);
    destNavmesh->Triangles[destTriangleIndex].SetPortal(destEdgeIndex, static_cast<uint16_t>(destPortalIndex));
}
}   // namespace f4m_1424ad350

// @f4 0x1424ad580
// BSNavmesh::AddTriangle   bsnavmesh.cpp:745
namespace f4m_1424ad590 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSNavmeshTriangle;

// src: RTTI
template <class T, class Allocator>
class BSTArray;

// The heap block of a BSTArray.  src: RTTI (class key)
class BSTArrayHeapAllocator;

template <>
class BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> {
public:
    // BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::Add(BSNavmeshTriangle&)  // src: modding community (Buffout 4 PDB)
    void BSTArray_Add(BSNavmeshTriangle& value);
};

// src: RTTI (class key)
class BSNavmesh {
public:
    void AddTriangle(BSNavmeshTriangle& value);

    uint8_t pad00[0x28];
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> items;
};

// Forwards to the items in memory context 72.  src: modding community (Buffout 4 PDB)
void BSNavmesh::AddTriangle(BSNavmeshTriangle& value)
{
    MemoryContextScope context(72);
    items.BSTArray_Add(value);
}
}   // namespace f4m_1424ad590

// @f4 0x1424ad5d0
// BSNavmesh::AddExtraEdgeInfo   bsnavmesh.cpp:756
namespace f4m_1424ad5e0 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSNavmeshEdgeExtraInfo;

// src: RTTI
template <class T, class Allocator>
class BSTArray;

// The heap block of a BSTArray.  src: RTTI (class key)
class BSTArrayHeapAllocator;

template <>
class BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> {
public:
    // BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::Add(BSNavmeshEdgeExtraInfo&)  // src: modding community (Buffout 4 PDB)
    void BSTArray_Add_2(BSNavmeshEdgeExtraInfo& value);
};

// src: RTTI (class key)
class BSNavmesh {
public:
    void AddExtraEdgeInfo(BSNavmeshEdgeExtraInfo& value);

    uint8_t pad00[0x40];
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> items;
};

// Forwards to the items in memory context 72.  src: modding community (Buffout 4 PDB)
void BSNavmesh::AddExtraEdgeInfo(BSNavmeshEdgeExtraInfo& value)
{
    MemoryContextScope context(72);
    items.BSTArray_Add_2(value);
}
}   // namespace f4m_1424ad5e0

// @f4 0x1424ad620
// BSNavmesh::AddDoorPortal   bsnavmesh.cpp:766
namespace f4m_1424ad630 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSNavmeshTriangleDoorPortal;

// src: RTTI
template <class T, class Allocator>
class BSTArray;

// The heap block of a BSTArray.  src: RTTI (class key)
class BSTArrayHeapAllocator;

template <>
class BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> {
public:
    // BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::Add(BSNavmeshTriangleDoorPortal&)  // src: modding community (Buffout 4 PDB)
    void BSTArray_Add_3(BSNavmeshTriangleDoorPortal& value);
};

// src: RTTI (class key)
class BSNavmesh {
public:
    void AddDoorPortal(BSNavmeshTriangleDoorPortal& value);

    uint8_t pad00[0x58];
    BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> items;
};

// Forwards to the items in memory context 72.  src: modding community (Buffout 4 PDB)
void BSNavmesh::AddDoorPortal(BSNavmeshTriangleDoorPortal& value)
{
    MemoryContextScope context(72);
    items.BSTArray_Add_3(value);
}
}   // namespace f4m_1424ad630

// @f4 0x1424ad670
// BSNavmesh::GetOrCreateVertexAt   bsnavmesh.cpp:716
namespace f4m_1424ad680 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x, y, z;
};

struct BSNavmeshVertex {
    explicit BSNavmeshVertex(const NiPoint3& point) : position(point) {}
    NiPoint3 position;
};

enum MEM_CONTEXT { kNavmesh = 0x48 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }

    unsigned int Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int index = this->AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != static_cast<unsigned int>(-1))
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

class BSNavmeshVertexArray : public BSTArray<BSNavmeshVertex> {};
struct BSIntrusiveRefCounted { long refCount; };

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    uint16_t GetOrCreateVertexAt(const NiPoint3& position, float tolerance);

    uint16_t AddVertex(const BSNavmeshVertex& vertex)
    {
        AutoMemContext context(kNavmesh);
        return static_cast<uint16_t>(vertices.Add(vertex));
    }
private:
    BSNavmeshVertexArray vertices;
};

// src: PC_PDB_2019 0x1424ad680
uint16_t BSNavmesh::GetOrCreateVertexAt(const NiPoint3& position, float tolerance)
{
    AutoMemContext context(kNavmesh);
    uint16_t index = 0xffff;
    if (tolerance > 0.0f) {
        const int count = static_cast<uint16_t>(vertices.size);
        const float squaredTolerance = tolerance * tolerance;
        for (uint16_t i = 0; i < count; ++i) {
            const NiPoint3& vertex = vertices[i].position;
            const float x = vertex.x - position.x;
            const float y = vertex.y - position.y;
            const float z = vertex.z - position.z;
            if (y * y + x * x + z * z <= squaredTolerance)
                index = i;
        }
        if (index != 0xffff)
            return index;
    }
    return AddVertex(BSNavmeshVertex(position));
}
}   // namespace f4m_1424ad680

// @f4 0x1424af370
// BSNavmesh::GetMatchingEdge   bsnavmesh.cpp:390
namespace f4m_1424af380 {
// src: PC_PDB_2019 0x1424af380

class BSNavmeshInfo;
class BSNavmesh;
struct BSTSmartPointerIntrusiveRefCount;
struct BSNavmeshTriHandle;
struct BSNavmeshEdgeHandle;

template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}

    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            if (_InterlockedDecrement(&pObject->m_refCount) == 0)
                delete pObject;
        }
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    long m_refCount;                 // 0x08
    char m_reserved[0x1dc];          // 0x0c
    BSNavmeshInfo* pNavmeshInfo;     // 0x1e8

    bool GetMatchingEdge(unsigned short usTriangle, int iEdgeIndex, BSNavmesh*& pOtherMesh,
        unsigned short& usOtherTriangle, int& iOtherEdge);

    static bool GetMatchingEdge(const BSNavmeshEdgeHandle& aThisEdge,
        BSNavmeshEdgeHandle& aRetOtherEdge);
};

class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& spNavmesh) const;
};

struct BSNavmeshTriHandle
{
    BSNavmeshInfo* pNavmeshInfo;     // 0x00
    unsigned short usTriangle;       // 0x08
    char m_reserved[6];              // 0x0a
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle
{
    int iEdgeIndex;                  // 0x10
};

bool BSNavmesh::GetMatchingEdge(const BSNavmeshEdgeHandle& aThisEdge,
    BSNavmeshEdgeHandle& aRetOtherEdge)
{
    bool bResult = false;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spthisMesh;
    if (aThisEdge.pNavmeshInfo->GetNavMesh(spthisMesh))
    {
        BSNavmesh* potherMesh = 0;
        unsigned short usotherTriangle = 0xFFFF;
        int iotherEdge = -1;
        if (spthisMesh->GetMatchingEdge(aThisEdge.usTriangle, aThisEdge.iEdgeIndex,
                potherMesh, usotherTriangle, iotherEdge))
        {
            bResult = true;
            aRetOtherEdge.pNavmeshInfo = potherMesh->pNavmeshInfo;
            aRetOtherEdge.usTriangle = usotherTriangle;
            aRetOtherEdge.iEdgeIndex = iotherEdge;
        }
    }
    return bResult;
}
}   // namespace f4m_1424af380

// @f4 0x1424b43f0
// BSNavmesh::ClearPortal   bsnavmesh.cpp:2246
namespace f4m_1424b4400 {
enum MEM_CONTEXT
{
    MC_NM_DATA = 0x48
};

struct BSNavmeshVertex;
struct BSNavmeshEdgeExtraInfo;

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];      // 0x00
    unsigned short Triangles[3];     // 0x06
    float fHeight;                   // 0x0c
    unsigned int TriangleFlags;      // 0x10
    unsigned char ucTraversalFlags;  // 0x14
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
    }

    static void Release(T* apObj)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)) == 0)
        {
            delete apObj;
        }
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    ~BSTSmartPointer()
    {
        if (pPtr)
        {
            RefCountPolicy<T>::Release(pPtr);
        }
    }

    BSTSmartPointer& operator=(T* const& apPtr)
    {
        if (apPtr != pPtr)
        {
            if (apPtr)
            {
                RefCountPolicy<T>::Acquire(apPtr);
            }
            if (pPtr)
            {
                RefCountPolicy<T>::Release(pPtr);
            }
            pPtr = apPtr;
        }
        return *this;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT aContext)
        : uiOldContext(etMemContextS)
    {
        etMemContextS = static_cast<uint32_t>(aContext);
    }

    ~AutoMemContext()
    {
        etMemContextS = uiOldContext;
    }

private:
    uint32_t uiOldContext;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();                                         // vftable slot 0
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;    // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles; // 0x28

    // Q14: GetMatchingEdge is defined earlier in BSNavmesh.cpp; noalias reflects intra-TU alias analysis that its out-params do not escape
    __declspec(noalias) bool GetMatchingEdge(unsigned short aTriangle, int aEdgeIndex, BSNavmesh*& arpOtherMesh, unsigned short& arOtherTriangle, int& arOtherEdgeIndex);

    BSNavmeshEdgeExtraInfo* SetEmptyEdgeExtraInfo(unsigned short aTriangle, int aEdgeIndex);
    void DeleteExtraEdgeInfo(unsigned short aEdgeInfoIndex);
    void ClearPortal(unsigned short aTriangle, int aEdgeIndex);
};

// src: PC_PDB_2019 0x1424b4400
void BSNavmesh::ClearPortal(unsigned short aTriangle, int aEdgeIndex)
{
    AutoMemContext memContext(MC_NM_DATA);
    BSTSmartPointer<BSNavmesh> spOtherMesh;
    unsigned short usotherTri = 0xFFFF;
    int iotherEdge = -1;

    BSNavmesh* pOtherMesh = nullptr;
    if (GetMatchingEdge(aTriangle, aEdgeIndex, pOtherMesh, usotherTri, iotherEdge))
    {
        spOtherMesh = pOtherMesh;
        spOtherMesh->SetEmptyEdgeExtraInfo(usotherTri, iotherEdge);
        BSNavmeshTriangle* pOtherTriangles = static_cast<BSNavmeshTriangle*>(spOtherMesh->Triangles.data);
        spOtherMesh->DeleteExtraEdgeInfo(pOtherTriangles[usotherTri].Triangles[iotherEdge]);
    }

    SetEmptyEdgeExtraInfo(aTriangle, aEdgeIndex);
    BSNavmeshTriangle* pTriangles = static_cast<BSNavmeshTriangle*>(Triangles.data);
    DeleteExtraEdgeInfo(pTriangles[aTriangle].Triangles[aEdgeIndex]);
}
}   // namespace f4m_1424b4400

// @f4 0x1424b55a0
// BSNavmesh::RemoveObstacle   bsnavmesh.cpp:3268
namespace f4m_1424b55b0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_1424b55b0
{
    explicit ScopedMemoryContext_1424b55b0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1424b55b0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class BSNavmeshObstacleData;

class BSNavmeshObstacleUndoData
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    char pad08[0x18 - 0x8];
    BSNavmeshObstacleData* pObstacleData;   // 0x18
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class BSNavmesh
{
public:
    // src: PC_PDB_2019 0x1424b55b0
    bool RemoveObstacle(const NiPointer<BSNavmeshObstacleData>& apObstacle, bool abUpdateState);
    bool RemoveObstacle(uint32_t auiIndex, bool abUpdateState);

    char pad00[0x100];
    BSNavmeshObstacleUndoData** obstacleData;   // 0x100
    uint32_t obstacleCap;                       // 0x108
    uint32_t pad10c;
    uint32_t obstacleSize;                      // 0x110
};

bool BSNavmesh::RemoveObstacle(const NiPointer<BSNavmeshObstacleData>& apObstacle, bool abUpdateState)
{
    ScopedMemoryContext_1424b55b0 scope(0x48);
    for (uint32_t i = 0; i < obstacleSize; i++)
    {
        if (obstacleData[i]->pObstacleData == apObstacle.m_pObject)
        {
            if (i == 0xFFFFFFFF)
                return false;
            return RemoveObstacle(i, abUpdateState);
        }
    }
    return false;
}
}   // namespace f4m_1424b55b0

// @f4 0x1424b5640
// BSNavmesh::RemoveObstacle   bsnavmesh.cpp:3283
namespace f4m_1424b5650 {
extern __declspec(thread) unsigned etMemContextS;
class NavMemoryScope {
  unsigned previous;

public:
  NavMemoryScope() : previous(etMemContextS) { etMemContextS = 72; }
  ~NavMemoryScope() { etMemContextS = previous; }
};
class BSNavmeshObstacleData {
public:
  void *vtable;
  long references;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
    T *p = rhs.ptr;
    if (p)
      _InterlockedIncrement(&p->references);
    ptr = p;
  }
};
class BSNavmeshObstacleUndoData {
public:
  char objectState[16];
  int eState;
  NiPointer<BSNavmeshObstacleData> spObstacle;
};
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  void *Allocate(unsigned) const;
};
class ChunkQueue_1424be0d0 : private BSTObjectArenaScrapAlloc {
public:
  typedef NiPointer<BSNavmeshObstacleData> Value;
  struct Page {
    Value entries[128];
    Page *next;
  };
  Page *head, **tailLink, *tail, *freePages;
  Value *endPos, *beginPos;
  unsigned size;
  ChunkQueue_1424be0d0()
      : head(0), tailLink(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~ChunkQueue_1424be0d0();
  Value *allocateSlot() {
    if (!tail || endPos == tail->entries + 128) {
      Page *page = freePages;
      if (page)
        freePages = page->next;
      else
        page = (Page *)Allocate(sizeof(Page));
      if (page) {
        page->next = 0;
        *tailLink = page;
        tailLink = &page->next;
        tail = page;
      } else
        tail = 0;
      endPos = (Value *)tail;
      beginPos = beginPos ? beginPos : endPos;
    }
    ++size;
    return endPos++;
  }
  void push(const Value &v) {
    Value *slot = allocateSlot();
    new (slot) Value(v);
  }
};
class BSNavmesh;
class BSNavmeshObstacleCutter {
public:
  void *spObstacle, *pUndoData;
  char OverlappedTriangles[24];
  BSNavmeshObstacleCutter();
  ~BSNavmeshObstacleCutter();
  bool UndoNavmeshCut(BSNavmesh &, BSNavmeshObstacleUndoData &, bool);
  bool ResetNavmesh(BSNavmesh &, BSNavmeshObstacleUndoData &, bool);
  bool CutNavmesh(BSNavmesh &, const NiPointer<BSNavmeshObstacleData> &, bool,
                  bool);
};
class BSNavmesh {
  char geometry[256];
  struct {
    BSNavmeshObstacleUndoData **data;
    unsigned capacity;
    unsigned state;
    unsigned size;
  } Obstacles;

public:
  void RemoveObstacleUndoData(unsigned);
  bool RemoveObstacle(unsigned, bool);
};
// src: PC_PDB_2019 0x1424b5650
bool BSNavmesh::RemoveObstacle(unsigned aiUndoDataIndex, bool abUpdateState) {
  NavMemoryScope context;
  BSNavmeshObstacleUndoData *undo = Obstacles.data[aiUndoDataIndex];
  if (aiUndoDataIndex == Obstacles.size - 1) {
    BSNavmeshObstacleCutter cutter;
    switch (undo->eState) {
    case 1:
      cutter.UndoNavmeshCut(*this, *undo, abUpdateState);
    case 2:
      cutter.ResetNavmesh(*this, *undo, abUpdateState);
    case 3:
      RemoveObstacleUndoData(aiUndoDataIndex);
    }
    return true;
  }
  ChunkQueue_1424be0d0 obstaclesToReAdd;
  BSNavmeshObstacleCutter cutter;
  unsigned i = Obstacles.size - 1;
  for (; i != aiUndoDataIndex - 1; --i) {
    switch (Obstacles.data[i]->eState) {
    case 1:
      cutter.UndoNavmeshCut(*this, *Obstacles.data[i], abUpdateState);
      if (i > aiUndoDataIndex) {
        const NiPointer<BSNavmeshObstacleData> &obstacle =
            Obstacles.data[i]->spObstacle;
        obstaclesToReAdd.push(obstacle);
      }
    case 2:
      cutter.ResetNavmesh(*this, *Obstacles.data[i], abUpdateState);
    case 3:
      RemoveObstacleUndoData(i);
    }
  }
  for (; i != ~0u && Obstacles.data[i]->eState == 2; --i) {
    cutter.ResetNavmesh(*this, *Obstacles.data[i], abUpdateState);
    RemoveObstacleUndoData(i);
  }
  ChunkQueue_1424be0d0::Page *page = obstaclesToReAdd.head;
  ChunkQueue_1424be0d0::Value *p = obstaclesToReAdd.beginPos,
                              *end = page->entries + 128;
  unsigned remaining = obstaclesToReAdd.size;
  while (remaining--) {
    cutter.CutNavmesh(*this, *p, true, true);
    if (++p >= end && (page = page->next) != 0) {
      p = page->entries;
      end = p + 128;
    }
  }
  return true;
}
}   // namespace f4m_1424b5650

// @f4 0x1424b6280
// BSNavmesh::AddObstacleUndoData   bsnavmesh.cpp:3386
namespace f4m_1424b6290 {
extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

// Sets the thread's allocation context for a scope.
struct Unknown1424b6290ContextScope {
    explicit Unknown1424b6290ContextScope(int32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~Unknown1424b6290ContextScope() { etMemContextS = previous; }

    int32_t previous;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1424b6290Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A reference-counted object.  src: PC_PDB_2019 NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    uint32_t m_uiRefCount;
};

// What an obstacle changed in a navmesh, to undo it.  src: PC_PDB_2019 BSNavmeshObstacleUndoData
class BSNavmeshObstacleUndoData : public NiRefObject {
};

// Holds a reference to a BSNavmeshObstacleUndoData.  src: PC_PDB_2019 NiPointer<BSNavmeshObstacleUndoData>
class Unknown1424b6290UndoPtr {
public:
    Unknown1424b6290UndoPtr(BSNavmeshObstacleUndoData* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    BSNavmeshObstacleUndoData* m_pObject;
};

// A BSTArray on the heap allocator whose items this function never reaches.
struct Unknown1424b6290HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<NiPointer<BSNavmeshObstacleUndoData> > on the heap allocator.
class Unknown1424b6290UndoArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A hash map whose entries this function never reaches.  src: PC_PDB_2019 BSTHashMap (layout)
struct Unknown1424b6290HashMap {
    uint64_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiAllocSize;
    void* pEntries;
};

// src: PC_PDB_2019 BSNavmeshGrid
struct BSNavmeshGrid {
    uint32_t iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    void* GridData;
};

// A navmesh, up to its obstacles.  src: PC_PDB_2019 BSNavmesh (layout)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    // src: PC_PDB_2019 0x1424b6290
    uint32_t AddObstacleUndoData(BSNavmeshObstacleUndoData* apUndoData);

    uint32_t uiRefCount;
    Unknown1424b6290HeapArray Vertices;
    Unknown1424b6290HeapArray Triangles;
    Unknown1424b6290HeapArray ExtraEdgeInfo;
    Unknown1424b6290HeapArray DoorPortals;
    Unknown1424b6290HeapArray ClosedDoors;
    Unknown1424b6290HeapArray CoverArray;
    Unknown1424b6290HashMap CoverMap;
    BSNavmeshGrid MeshGrid;
    Unknown1424b6290UndoArray Obstacles;
};

static_assert(offsetof(BSNavmesh, Obstacles) == 0x100, "Obstacles");

// Adds the undo data of an obstacle and returns its index.
uint32_t BSNavmesh::AddObstacleUndoData(BSNavmeshObstacleUndoData* apUndoData)
{
    Unknown1424b6290ContextScope kContext(0x48);
    Unknown1424b6290UndoArray& kArray = Obstacles;
    Unknown1424b6290Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &kArray;
    uint32_t index = kArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), kArray.capacity, sizeof(Unknown1424b6290UndoPtr));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown1424b6290UndoPtr*>(kArray.data) + index) Unknown1424b6290UndoPtr(apUndoData);
    }
    return index;
}
}   // namespace f4m_1424b6290

// @f4 0x1424b6340
// BSNavmesh::RemoveObstacleUndoData   bsnavmesh.cpp:3396
namespace f4m_1424b6350 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_1424b6350
{
    explicit ScopedMemoryContext_1424b6350(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1424b6350() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiRefObject_1424b6350
{
public:
    virtual void Unknown00() throw();
    virtual void DeleteThis() throw();   // 0x08

    volatile long refCount;      // 0x08
};

class Owner_1424b6350
{
public:
    void BSNavmesh_RemoveObstacleUndoData(uint32_t index);

    char pad00[0x100];
    NiRefObject_1424b6350** data;   // 0x100
    uint32_t capacity;              // 0x108
    uint32_t pad10C;
    BSTArrayBase base;              // 0x110
};

void Owner_1424b6350::BSNavmesh_RemoveObstacleUndoData(uint32_t index)
{
    ScopedMemoryContext_1424b6350 context(0x48);
    uint32_t remaining = base.size - index - 1;
    uint32_t count = remaining < 1 ? remaining : 1;
    NiRefObject_1424b6350* object = data[index];
    if (object && AtomicDecrement(&object->refCount) == 0)
        object->DeleteThis();
    base.MoveItems(data, index, base.size - count, count, sizeof(NiRefObject_1424b6350*));
    --base.size;
}
}   // namespace f4m_1424b6350

// @f4 0x1424b7f80
// BSNavmesh::UpdatePrecutState   bsnavmesh.cpp:4200
namespace f4m_1424b7f90 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData,
                 unsigned int aInitialValue);
}

struct ScopedMemoryContext {
  unsigned int uiPrevious;
  explicit ScopedMemoryContext(unsigned int auiContext)
      : uiPrevious(etMemContextS) {
    etMemContextS = auiContext;
  }
  ~ScopedMemoryContext() { etMemContextS = uiPrevious; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned int auiIndex) {
    return static_cast<T *>(data)[auiIndex];
  }
  unsigned int QSize() const { return size; }
  T *begin() { return !size ? 0 : static_cast<T *>(data); }
  T *end() { return !size ? 0 : static_cast<T *>(data) + size; }
  unsigned int Add();
  struct iterator {
    T *pItem;
    iterator(T *apItem) : pItem(apItem) {}
    T &operator*() const { return *pItem; }
    bool operator!=(const iterator &aRhs) const { return pItem != aRhs.pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
  };
};

struct BSTScatterTableDefaultKVStorage {};
struct BSTSetKeyValuePolicy {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  void SetKeyValue(const K &aKey, const V &aValue) {
    key = aKey;
    value = aValue;
  }
};
template <class K, class V>
struct BSTScatterTableEntry<K, V, BSTSetKeyValuePolicy> {
  K key;
  BSTScatterTableEntry *next;
  void SetKeyValue(const K &aKey, const V &) { key = aKey; }
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Key K;
  typedef typename Traits::Value V;
  typedef typename Traits::Entry Entry;
  struct NoOpPreviousValueFunctor {};
  unsigned int traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned int Hash(const K &key) {
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  Entry *GetNewEntry(Entry *apTable);
  template <class Previous>
  bool SetAt(Entry *apTable, unsigned int auiHashValue, const K &aKey,
             const V &aValue, Previous &arPreviousValueHandler) {
    if (apTable) {
      Entry *pHome =
          apTable + (static_cast<size_t>(auiHashValue) & (capacity - 1));
      if (!pHome->next) {
        pHome->SetKeyValue(aKey, aValue);
        pHome->next = sentinel;
        --freeCount;
        return true;
      }
      Entry *pEntry = pHome;
      do {
        if (pEntry->key == aKey) {
          pEntry->SetKeyValue(aKey, aValue);
          return true;
        }
        pEntry = pEntry->next;
      } while (pEntry != sentinel);
      Entry *pNew = GetNewEntry(apTable);
      if (pNew) {
        Entry *pPrevious = apTable + (static_cast<size_t>(Hash(pHome->key)) &
                                      (capacity - 1));
        if (pHome == pPrevious) {
          pNew->SetKeyValue(aKey, aValue);
          pNew->next = pHome->next;
          pHome->next = pNew;
        } else {
          while (pPrevious->next != pHome)
            pPrevious = pPrevious->next;
          memcpy_s(pNew, sizeof(Entry), pHome, sizeof(Entry));
          pPrevious->next = pNew;
          pHome->SetKeyValue(aKey, aValue);
          pHome->next = sentinel;
        }
        return true;
      }
    }
    return false;
  }
  __forceinline bool find(const K &key, Entry *&found) const {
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
  __forceinline bool GetAt(const K &key, V &value) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      value = entry->value;
    return found;
  }
  __forceinline bool RemoveAt(const K &key) {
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
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
  typedef BSTScatterTableKernel<Traits> Kernel;
  __forceinline void Insert(const typename Traits::Key &key,
                            const typename Traits::Value &value) {
    unsigned int hash = Kernel::Hash(key);
    typename Kernel::NoOpPreviousValueFunctor previous;
    while (!Kernel::SetAt(this->entries, hash, key, value, previous))
      Rehash();
  }

private:
  void Rehash();
};

template <class K, class V> class BSTHashMap {
public:
  unsigned __int64 uiPad;
  BSTScatterTableBase<BSTScatterTableTraits<
      K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
      BSTScatterTableHeapAllocator<
          BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage>>,
      8>>
      Table;
};

template <class K, template <class> class Hash, template <class> class Alloc>
struct BSTSetTraits {
  typedef K key_type;
  typedef BSTScatterTableTraits<
      K, K, BSTSetKeyValuePolicy, Hash<K>,
      Alloc<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy>>, 8>
      TableTraits;
};
template <class Traits> class BSTSetBase {
public:
  typedef typename Traits::key_type key_type;
  typedef BSTScatterTableBase<typename Traits::TableTraits> TableType;
  bool GetIsElement(const key_type &arElem) const {
    typename TableType::Entry *pEntry;
    return Table.find(arElem, pEntry);
  }
  __forceinline void Insert(const key_type &arElem) {
    Table.Insert(arElem, arElem);
  }
  __forceinline void Remove(const key_type &arElem) { Table.RemoveAt(arElem); }

  unsigned __int64 uiPad;
  TableType Table;
};

static unsigned int NAVMESH_TRIANGLE_PRECUT_MASK = 0x00f00000;

static const unsigned short BSNAVMESH_INVALID_TRIANGLE = 0xffff;

struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned int uiTriangleFlags;
  char cTraversalFlags[4];

  unsigned char GetPrecutCount() const {
    return static_cast<unsigned char>((uiTriangleFlags & NAVMESH_TRIANGLE_PRECUT_MASK) >> 20);
  }
  void SetPrecutCount(unsigned char aucCount) {
    uiTriangleFlags = (uiTriangleFlags & ~NAVMESH_TRIANGLE_PRECUT_MASK) |
                      ((static_cast<unsigned int>(aucCount) << 20) &
                       NAVMESH_TRIANGLE_PRECUT_MASK);
  }
  void SetDeleted(bool abDeleted) {
    if (abDeleted)
      uiTriangleFlags |= 0x20;
    else
      uiTriangleFlags &= ~0x20;
  }
  bool GetEdgeHasExtraInfo(unsigned int auiEdge) const {
    return (uiTriangleFlags & (1 << auiEdge)) != 0;
  }
  void ClearEdge(int aiEdge) {
    uiTriangleFlags &= ~(1 << aiEdge);
    Triangles[aiEdge] = BSNAVMESH_INVALID_TRIANGLE;
  }
  void SetEdgeTriangle(unsigned int auiEdge, unsigned short ausTriangle) {
    uiTriangleFlags &= ~(1 << auiEdge);
    Triangles[auiEdge] = ausTriangle;
  }
  void SetTriangle(unsigned int auiEdge, unsigned short ausTriangle) {
    Triangles[auiEdge] = ausTriangle;
  }
};

class BSNavmesh {
public:
  struct DisabledLink {
    unsigned short TriangleA;
    unsigned short TriangleB;
    int EdgeA;
    int EdgeB;
  };

  virtual ~BSNavmesh();
  void UpdatePrecutState(unsigned int aPrecutID, bool aEnablePrecut);
  void SetPortalSwap(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex,
                     unsigned short aNewTriIndex, int aNewEdgeIndex);
  void ReenablePortal(unsigned short aTriangleIndex, int aEdgeIndex);

  unsigned int uiRefCount;
  char Vertices[0x18];
  BSTArray<BSNavmeshTriangle> Triangles;
  char EdgeDoorCoverGridObstacleData[0x138 - 0x40];
  BSTHashMap<unsigned int, BSTArray<unsigned short> *> Precuts;
  BSTSetBase<BSTSetTraits<unsigned int, BSTScatterTableDefaultHashPolicy,
                          BSTScatterTableHeapAllocator>>
      ActivePrecutsA;
  BSTHashMap<unsigned int, unsigned int> PortalSwapsA;
  BSTArray<DisabledLink> DisabledLinksA;
};

// src: PC_PDB_2019 0x1424b7f90
void BSNavmesh::UpdatePrecutState(unsigned int aPrecutID, bool aEnablePrecut) {
  ScopedMemoryContext context(0x48);
  BSTArray<unsigned short> *pPrecutTriangles;
  if (!Precuts.Table.GetAt(aPrecutID, pPrecutTriangles) || !pPrecutTriangles)
    return;
  if (ActivePrecutsA.GetIsElement(aPrecutID) == aEnablePrecut)
    return;
  if (aEnablePrecut)
    ActivePrecutsA.Insert(aPrecutID);
  else
    ActivePrecutsA.Remove(aPrecutID);
  for (BSTArray<unsigned short>::iterator it = pPrecutTriangles->begin(),
                                         itEnd = pPrecutTriangles->end();
       it != itEnd; ++it) {
    unsigned short usTriangle = *it;
    if (usTriangle >= Triangles.QSize())
      continue;
    BSNavmeshTriangle &rTriangle = Triangles[usTriangle];
    unsigned char ucPrecutCount = rTriangle.GetPrecutCount();
    bool bChanged;
    if (aEnablePrecut) {
      bChanged = ucPrecutCount == 0;
      if (ucPrecutCount < 15)
        rTriangle.SetPrecutCount(ucPrecutCount + 1);
    } else {
      bChanged = ucPrecutCount == 1;
      if (ucPrecutCount != 0)
        rTriangle.SetPrecutCount(ucPrecutCount - 1);
    }
    if (!bChanged)
      continue;
    rTriangle.SetDeleted(aEnablePrecut);
    for (unsigned int uiEdge = 0; uiEdge < 3; ++uiEdge) {
      if (!rTriangle.GetEdgeHasExtraInfo(uiEdge)) {
      unsigned short usAdjacent = rTriangle.Triangles[uiEdge];
      bool bFound = false;
      if (usAdjacent < Triangles.QSize()) {
        BSNavmeshTriangle &rAdjacent = Triangles[usAdjacent];
        for (unsigned int uiAdjacentEdge = 0; uiAdjacentEdge < 3 && !bFound;
             ++uiAdjacentEdge) {
          if (!rAdjacent.GetEdgeHasExtraInfo(uiAdjacentEdge) &&
              rAdjacent.Triangles[uiAdjacentEdge] == usTriangle) {
            if (aEnablePrecut) {
              bool bExists = false;
              for (DisabledLink *pLink = DisabledLinksA.begin(),
                                *pLinkEnd = DisabledLinksA.end();
                   pLink != pLinkEnd; ++pLink) {
                if (pLink->TriangleA == usTriangle && pLink->EdgeA == uiEdge)
                  bExists = true;
                else if (pLink->TriangleB == usTriangle &&
                         pLink->EdgeB == uiEdge)
                  bExists = true;
              }
              if (!bExists) {
                DisabledLink &rLink = DisabledLinksA[DisabledLinksA.Add()];
                rLink.TriangleB = usAdjacent;
                rLink.TriangleA = usTriangle;
                rLink.EdgeA = uiEdge;
                rLink.EdgeB = uiAdjacentEdge;
              }
              rAdjacent.ClearEdge(uiAdjacentEdge);
            } else {
              rAdjacent.SetEdgeTriangle(uiAdjacentEdge, usTriangle);
            }
            bFound = true;
          }
        }
      }
      if (!bFound) {
        int iOtherEdge = -1;
        bool bLinked = false;
        unsigned short usOther = BSNAVMESH_INVALID_TRIANGLE;
        for (DisabledLink *pLink = DisabledLinksA.begin(),
                          *pLinkEnd = DisabledLinksA.end();
             pLink != pLinkEnd; ++pLink) {
          if (pLink->TriangleA == usTriangle && pLink->EdgeA == uiEdge) {
            usOther = pLink->TriangleB;
            iOtherEdge = pLink->EdgeB;
            bLinked = true;
          } else if (pLink->TriangleB == usTriangle &&
                     pLink->EdgeB == uiEdge) {
            iOtherEdge = pLink->EdgeA;
            usOther = pLink->TriangleA;
            bLinked = true;
          }
        }
        if (bLinked) {
          BSNavmeshTriangle &rOther = Triangles[usOther];
          rOther.ClearEdge(iOtherEdge);
          rOther.SetTriangle(iOtherEdge, aEnablePrecut ? BSNAVMESH_INVALID_TRIANGLE
                                                       : usTriangle);
        }
      }
      } else if (aEnablePrecut) {
        SetPortalSwap(usTriangle, uiEdge, BSNAVMESH_INVALID_TRIANGLE, 0);
      } else {
        ReenablePortal(usTriangle, uiEdge);
      }
    }
  }
}
}   // namespace f4m_1424b7f90
