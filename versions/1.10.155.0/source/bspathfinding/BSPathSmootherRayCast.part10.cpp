#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <atomic>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <xmmintrin.h>

// @f4 0x14252a0d0
// IPathSmootherRayCast::~IPathSmootherRayCast   bspathsmootherraycast.cpp:21
namespace f4m_14252a0e0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302df80[];
}

void IPathSmootherRayCast_dtor(void* self)
{
    *(void**)self = DAT_14302df80;
}
}   // namespace f4m_14252a0e0

// @f4 0x14252a0f0
// PathSmootherRayCastUsePreferredTris::PathSmootherRayCastUsePreferredTris   bspathsmootherraycast.cpp:335
namespace f4m_14252a100 {
struct RefCounted
{
    uint8_t unknown000[8];
    long unknown008;
};

struct Source
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    RefCounted* unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
};

struct PathSmootherRayCastUsePreferredTris
{
    virtual void unknown000();
    uint32_t unknown008;
    uint8_t unknown00c[4];
    RefCounted* unknown010;
    uint8_t unknown018;
    uint8_t unknown019;

    PathSmootherRayCastUsePreferredTris(const Source* source)
    {
        unknown008 = source->unknown000;
        unknown010 = source->unknown008;
        if (source->unknown008 != nullptr)
            _InterlockedIncrement(&source->unknown008->unknown008);
        unknown018 = source->unknown010;
        unknown019 = source->unknown011;
    }
};

PathSmootherRayCastUsePreferredTris* PathSmootherRayCastUsePreferredTris_ctor(PathSmootherRayCastUsePreferredTris* object, const Source* source)
{
    __assume(object != nullptr);
    return new (object) PathSmootherRayCastUsePreferredTris(source);
}
}   // namespace f4m_14252a100

// @f4 0x14252a130
// PathSmootherRayCastUsePreferredTris::~PathSmootherRayCastUsePreferredTris   bspathsmootherraycast.cpp:341
namespace f4m_14252a140 {
extern "C" void* DAT_1430322b8;
extern "C" void* DAT_14302df80;

struct RefCounted_14252a140 {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct PathSmootherRayCastUsePreferredTris_14252a140 {
    void* vtable;
    uint64_t unk08;
    RefCounted_14252a140* ref;
};

extern "C" void PathSmootherRayCastUsePreferredTris_dtor(PathSmootherRayCastUsePreferredTris_14252a140* self)
{
    self->vtable = &DAT_1430322b8;
    RefCounted_14252a140* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->Release(1);
        }
    }
    self->vtable = &DAT_14302df80;
}
}   // namespace f4m_14252a140

// @f4 0x14252a180
// PathSmootherRayCastUsePreferredTris::CheckSegmentAgainstNavMesh   bspathsmootherraycast.cpp:352
namespace f4m_14252a190 {
struct PathSmootherRayCastUsePreferredTris;

bool CheckSegmentAgainstNavMesh_f(void* start, void* end, void* path, void* triangles, uint32_t* hit, void* options);

// src: RTTI (slot 1 of PathSmootherRayCastUsePreferredTris's vtable); the function's name is not known. Casts the ray
// with CheckSegmentAgainstNavMesh_f against the preferred triangles at +0x8, into a scratch hit value.
bool PathSmootherRayCastUsePreferredTris_CheckSegmentAgainstNavMesh(PathSmootherRayCastUsePreferredTris* object, void* start, void* end, void* path, void* options)
{
    uint32_t hit;
    return CheckSegmentAgainstNavMesh_f(start, end, path, reinterpret_cast<char*>(object) + 8, &hit, options);
}
}   // namespace f4m_14252a190

// @f4 0x14252a1d0
// PathSmootherRayCastUseTrianglePath::PathSmootherRayCastUseTrianglePath   bspathsmootherraycast.cpp:372
namespace f4m_14252a1e0 {
struct NavTriangle;
extern void BSCRC32_GenerateCRC(unsigned *, NavTriangle *, unsigned);
template <class T> struct TriangleMap {
  void BSTScatterTableBase_ctor(unsigned);
  explicit TriangleMap(unsigned count) { BSTScatterTableBase_ctor(count); }
  struct Entry {
    NavTriangle *key;
    T value;
    Entry *next;
    Entry(NavTriangle *source, T data, Entry *link)
        : key(source), value(data), next(link) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, NavTriangle *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};

struct NavTriangle {
  unsigned short vertices[3], neighbors[3];
  float height;
  unsigned flags;
  signed char traversalFlags;
};
struct NavPoint {
  float x, y, z;
};
struct NavMesh {
  char meshState[0x28];
  NavTriangle *triangles;
};
struct PathStep {
  NavMesh *mesh;
  unsigned short index;
  __declspec(align(8)) NavPoint point;
};
struct TrianglePath {
  void *state;
  PathStep *steps;
  unsigned capacity, allocation, count;
};
struct PathFilter {
  virtual ~PathFilter();
  volatile long references;
};
struct RayOptions {
  float weight;
  PathFilter *filter;
  unsigned char mode, policy;
  RayOptions(const RayOptions &other)
      : weight(other.weight), filter(other.filter) {
    if (other.filter)
      _InterlockedIncrement(&other.filter->references);
    mode = other.mode;
    policy = other.policy;
  }
};

extern void BSTScatterTableBase_Rehash(TriangleMap<unsigned> *);
struct NavLocation;
class PathSmootherRayCastUseTrianglePath {
  virtual ~PathSmootherRayCastUseTrianglePath();
  virtual bool PathSmootherRayCastUseTrianglePath_CheckSegmentAgainstNavMesh(const NavLocation &, const NavPoint &,
                             NavLocation &, float &);
  TrianglePath *path;
  void *indexOwner;
  TriangleMap<unsigned> table;
  RayOptions options;

public:
  PathSmootherRayCastUseTrianglePath(TrianglePath *, const RayOptions &);
};
// src: RTTI PathSmootherRayCastUseTrianglePath and its triangle index.
PathSmootherRayCastUseTrianglePath::PathSmootherRayCastUseTrianglePath(
    TrianglePath *source, const RayOptions &settings)
    : path(source), table(source->count * 2), options(settings) {
  for (unsigned value = 0; value < path->count; ++value) {
    NavTriangle *key =
        path->steps[value].mesh->triangles + path->steps[value].index;
    if (!key)
      continue;
    TriangleMap<unsigned> &map = table;
    unsigned firstHash;
    BSCRC32_GenerateCRC(&firstHash, key, 0);
    const unsigned hash = firstHash;
    typedef TriangleMap<unsigned>::Entry Entry;
    for (;;) {
      Entry *cells = map.entries;
      if (cells) {
        const unsigned mask = map.capacity - 1;
        Entry *entry = cells + (size_t(hash) & mask);
        if (!entry->next) {
          new (entry) Entry(key, value, map.sentinel);
          --map.freeCount;
          break;
        }
        if (map.updateExisting(entry, key, value))
          break;
        Entry *slot = map.getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32_GenerateCRC(&homeHash, entry->key, 0);
          Entry *home = cells + (size_t(homeHash) & (map.capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            entry->next = map.sentinel;
            entry->key = key;
            entry->value = value;
          }

          break;
        }
      }
      BSTScatterTableBase_Rehash(&map);
    }
  }
}
}   // namespace f4m_14252a1e0

// @f4 0x14252a400
// PathSmootherRayCastUseTrianglePath::~PathSmootherRayCastUseTrianglePath   bspathsmootherraycast.cpp:385
namespace f4m_14252a410 {
uint64_t BSTScatterTableBase_dtor(uint64_t);
class DispatchInterface14252a410_2a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_1430322d0[];
extern unsigned char DAT_14302df80[];

uint64_t PathSmootherRayCastUseTrianglePath_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_1430322d0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (value2 == 0) {
        const uint64_t callResult1 = BSTScatterTableBase_dtor(arg1 + 0x18);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14302df80);
        return reinterpret_cast<uintptr_t>(DAT_14302df80);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        const uint64_t callResult1 = BSTScatterTableBase_dtor(arg1 + 0x18);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14302df80);
        return reinterpret_cast<uintptr_t>(DAT_14302df80);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14252a410_2a*>(value2)->Invoke(1);
    BSTScatterTableBase_dtor(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14302df80);
    return reinterpret_cast<uintptr_t>(DAT_14302df80);
}
}   // namespace f4m_14252a410

// @f4 0x14252a450
// PathSmootherRayCastUseTrianglePath::CheckSegmentAgainstNavMesh   bspathsmootherraycast.cpp:396
namespace f4m_14252a460 {
// The record the array element describes.  src: reasoned name
struct ElementRecord {
    void* first;    // +0x00
    void* second;   // +0x08
    uint32_t index; // +0x10
    uint32_t pad14;
};

// The owner of the element and the shared array.  src: reasoned name
struct ElementOwner {
    char pad00[8];
    void* second;   // +0x08
    void* first;    // +0x10
    char pad18[0x28];
    void* array;    // +0x40
};

// Adds the record to the shared list.  src: reasoned name
extern "C" void CheckSegmentAgainstNavMesh_2(void* first, void* second, void* third, void* array,
                              ElementRecord* record, void* last);

// Adds an element built from the owner's two values.  src: reasoned name
void PathSmootherRayCastUseTrianglePath_CheckSegmentAgainstNavMesh(ElementOwner* self, void* first, void* second, void* third,
                   void* last)
{
    ElementRecord record;
    record.first = reinterpret_cast<void*>(&self->first);
    record.second = self->second;
    record.index = 0xFFFFFFFF;

    CheckSegmentAgainstNavMesh_2(first, second, third, &self->array, &record, last);
}
}   // namespace f4m_14252a460

// @f4 0x14252a4b0
// PathSmootherActorWidthCast::CheckArcAgainstNavMesh   bspathsmootherraycast.cpp:410
namespace f4m_14252a4c0 {
void CheckArcAgainstNavMesh_f(void** object, void* first, void* second, void* third, void* fourth);

// Calls CheckArcAgainstNavMesh_f with the address of a local copy of the object pointer, passing the other four arguments through.
void PathSmootherActorWidthCast_CheckArcAgainstNavMesh(void* object, void* first, void* second, void* third, void* fourth)
{
    void* target = object;
    CheckArcAgainstNavMesh_f(&target, first, second, third, fourth);
}
}   // namespace f4m_14252a4c0

// @f4 0x14252af10
// PathSmootherActorWidthCast::CheckSegmentAgainstNavMesh   bspathsmootherraycast.cpp:605
namespace f4m_14252af20 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~NiPointer() throw()
    {
        T* old = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }

    T* object;
};

struct SharedObjectFlags {
    SharedObjectFlags(const NiPointer<NiRefObject>& a_object, uint8_t a_flagA, uint8_t a_flagB)
        : object(a_object), flagA(a_flagA), flagB(a_flagB)
    {
    }

    NiPointer<NiRefObject> object;
    uint8_t flagA;
    uint8_t flagB;
};

struct SearchRange {
    void* first;
    void* second;
};

class SharedObjectQuery
{
public:
    bool PathSmootherActorWidthCast_CheckSegmentAgainstNavMesh(void* first, void* second);

    void* vtable;
    SharedObjectFlags shared;
};

bool BSNavmeshRaycast_Cast(SearchRange* range, void* result, SharedObjectFlags* shared) throw();

// src: reasoned name
bool SharedObjectQuery::PathSmootherActorWidthCast_CheckSegmentAgainstNavMesh(void* first, void* second)
{
    SearchRange range = {first, second};
    SharedObjectFlags copy(shared.object, shared.flagA, shared.flagB);
    void* result;
    return BSNavmeshRaycast_Cast(&range, &result, &copy);
}
}   // namespace f4m_14252af20

// @f4 0x14252b020
// BSPathSmootherRayCast::SimpleCheckArcAgainstNavMesh   bspathsmootherraycast.cpp:669
namespace f4m_14252b030 {
typedef int (*ElementCallback)(void* context, void* element);

int BSPathSmootherRayCast_SimpleStraightLineRayCast(void* context, void* element);
int CheckArcAgainstNavMesh_2(ElementCallback callback, void* first, void* second, void* third, void* fourth);

// Runs the walk with the default element callback.
int BSPathSmootherRayCast_SimpleCheckArcAgainstNavMesh(void* first, void* second, void* third, void* fourth)
{
    return CheckArcAgainstNavMesh_2(BSPathSmootherRayCast_SimpleStraightLineRayCast, first, second, third, fourth);
}
}   // namespace f4m_14252b030

// @f4 0x14252b050
// BSPathSmootherRayCast::SimpleStraightLineRayCast   bspathsmootherraycast.cpp:655
namespace f4m_14252b060 {
struct Object;
struct Arg;
struct Extra;

// src: reasoned name
struct Pack {
    Object* object;
    Arg* arg;
};

struct Scratch {
    void* unknown000;
};

void BSNavmeshRaycast_Cast_2(Pack* pack, Scratch* first, Scratch* second, Extra* extra);

// Runs the worker on the pair with one scratch slot.
void BSPathSmootherRayCast_SimpleStraightLineRayCast(Object* object, Arg* arg, Extra* extra)
{
    Pack pack = { object, arg };
    Scratch scratch;
    BSNavmeshRaycast_Cast_2(&pack, &scratch, &scratch, extra);
}
}   // namespace f4m_14252b060

// @f4 0x14252bb60
// BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles,EdgeFilterFunctor>   bsnavmeshraycast.h:78
namespace f4m_14252bb70 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int BSNavmesh_FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE BSNavmesh_GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool BSNavmesh_GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool BSNavmeshMath_LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::BSNavmesh_GetMatchingEdge(edge, matchingEdge);
    }
};

// Decides edge by edge whether a path may cross.  src: modding community (Buffout 4 PDB)
struct EdgeFilterFunctor {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return EdgeFilterFunctor_op_call(from, to, edgeType);
    }

    // EdgeFilterFunctor::operator()  // src: modding community (Buffout 4 PDB)
    bool EdgeFilterFunctor_op_call(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType);
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->BSNavmesh_FindExitEdge(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::BSNavmesh_GetEdgeType(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->BSNavmesh_GetEdgeVertices(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::BSNavmeshMath_LineSegmentToLine2DIntersection(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->BSNavmesh_ComputeTriangleZForLocation(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, EdgeFilterFunctor>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, EdgeFilterFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace f4m_14252bb70

// @f4 0x14252d260
// `anonymous namespace'::PathSmootherCountPreferredPercentFunctor<`anonymous namespace'::PathTriangleArePreferredFunctor,EdgeFilterFunctor>::PathSmootherCountPreferredPercentFunctor<`anonymous namespace   bspathsmootherraycast.cpp:122
namespace f4m_14252d270 {
struct NiPoint3
{
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
    float x, y, z;
};

struct BSNavmeshTriangle { char data[0x18]; };

struct BSNavmesh_14252d270
{
    char pad00[0x28];
    BSNavmeshTriangle* pTriangles;  // 0x28
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh_14252d270* pNavmesh;  // 0x00
    uint16_t usTriangle;            // 0x08
    char pad0a[6];

    const BSNavmeshTriangle* GetTriangle() const { return &pNavmesh->pTriangles[usTriangle]; }
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;              // 0x10
};

class EdgeFilterFunctor;

struct PathTriangleArePreferredFunctor_14252dd20
{
    bool PathTriangleArePreferredFunctor_IsPreferred(const BSFastNavmeshTriHandle& arTri, const BSNavmeshTriangle* apTriangle);
};

struct PathSmootherCountPreferredPercentFunctor_14252d270
{
    PathSmootherCountPreferredPercentFunctor_14252d270(EdgeFilterFunctor& arBaseFunctor, const BSFastNavmeshTriLocation& arStartTri, PathTriangleArePreferredFunctor_14252dd20& arDetectionFunctor, float afPreferredCostFactor);

    EdgeFilterFunctor& rBaseFunctor;                        // 0x00
    PathTriangleArePreferredFunctor_14252dd20& rDetection;  // 0x08
    NiPoint3 LastLocation;                                  // 0x10
    uint32_t uiCount;                                       // 0x1c
    float fPreferredCostFactor;                             // 0x20
    bool bLastPreferred;                                    // 0x24
};

// src: PC_PDB_2019 0x14252d270
PathSmootherCountPreferredPercentFunctor_14252d270::PathSmootherCountPreferredPercentFunctor_14252d270(EdgeFilterFunctor& arBaseFunctor, const BSFastNavmeshTriLocation& arStartTri, PathTriangleArePreferredFunctor_14252dd20& arDetectionFunctor, float afPreferredCostFactor)
    : rBaseFunctor(arBaseFunctor), rDetection(arDetectionFunctor), LastLocation(arStartTri.Location), uiCount(0), fPreferredCostFactor(afPreferredCostFactor), bLastPreferred(false)
{
    const BSNavmeshTriangle* pTri = arStartTri.GetTriangle();
    if (pTri)
        bLastPreferred = rDetection.PathTriangleArePreferredFunctor_IsPreferred(arStartTri, pTri);
    else
        bLastPreferred = false;
}
}   // namespace f4m_14252d270

// @f4 0x14252d6a0
// EdgeFilterFunctor::operator()   bspathsmootherraycast.h:140
namespace f4m_14252d6b0 {
struct BSNavmeshVertex;
struct BSFastNavmeshEdgeLocation;
class BSPathingLockData;
enum EDGE_EXTRA_INFO_TYPE : int
{
    kUnknown1 = 1  // meaning unknown
};

template<> class BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingLockData* pPtr;
};

// Layout from the PC PDB for the navmesh triangle.
struct BSNavmeshTriangle
{
    unsigned short Vertices[3];   // Vertex indices.
    unsigned short Triangles[3];  // Adjacent triangle indices.
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// Field names follow BSPathingLocation (pNavMesh, usTriangle) in the PC PDB.
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
};

class EdgeFilterFunctor
{
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arSource,
                    const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);

    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;
    unsigned char ucTraversalFlags;
    bool IgnoreLocks;
};

namespace BSPathingLockDataUtils
{
    bool CanActorOpenClosedDoorsOnNavmeshTriangle(
        BSNavmesh& navmesh, unsigned short triangle,
        const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>& lockData,
        float& cost);
}

// src: PC_PDB_2019 0x14252d6b0
bool EdgeFilterFunctor::operator()(const BSFastNavmeshEdgeLocation& arSource,
                                   const BSFastNavmeshEdgeHandle& arDest,
                                   EDGE_EXTRA_INFO_TYPE aEdgeType)
{
    BSNavmesh* navmesh = arDest.pNavMesh;
    const BSNavmeshTriangle* triangle = navmesh
        ? &static_cast<const BSNavmeshTriangle*>(navmesh->Triangles.data)[arDest.usTriangle]
        : nullptr;
    bool allowed = false;  // Q14: Keep a common result for both outcomes of the triangle lookup.
    if (triangle)
    {
        const unsigned char triangleFlags = triangle->ucTraversalFlags;
        const unsigned char traversalFlags = ucTraversalFlags;

        const bool triangleBit2 = (triangleFlags >> 2) & 1;
        const bool triangleBit0 = triangleFlags & 1;
        const bool triangleBits2And4Clear = (triangleFlags & 0x14) == 0;
        const bool triangleBit4 = (triangleFlags >> 4) & 1;

        const bool traversalBit4Clear = !((traversalFlags >> 4) & 1);
        const bool traversalBit1Or3 = (traversalFlags & 2) || (traversalFlags & 8);
        const bool traversalBit0 = traversalFlags & 1;
        const bool traversalBit3 = (traversalFlags >> 3) & 1;

        float fcost;
        allowed = aEdgeType != kUnknown1
            && (traversalBit4Clear || !triangleBit0)
            && (traversalBit1Or3 || !triangleBit2)
            && (traversalBit0 || !triangleBits2And4Clear)
            && (traversalBit3 || !triangleBit4)
            && (!(triangleFlags & 8)
                || BSPathingLockDataUtils::CanActorOpenClosedDoorsOnNavmeshTriangle(
                    *navmesh, arDest.usTriangle, spActorLockData, fcost)
                || IgnoreLocks);
    }
    return allowed;
}
}   // namespace f4m_14252d6b0

// @f4 0x14252d810
// PathSmootherRayCastUsePreferredTris::`scalar deleting destructor'
namespace f4m_14252d820 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_14302df80[];
extern unsigned char DAT_1430322b8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PathSmootherRayCastUsePreferredTris_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_1430322b8;
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = DAT_14302df80;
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
}   // namespace f4m_14252d820

// @f4 0x14252d890
// PathSmootherRayCastUseTrianglePath::`scalar deleting destructor'
namespace f4m_14252d8a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x2f];
    Object2* m48; // +0x48
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_14302df80[];
extern unsigned char DAT_1430322d0[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTScatterTableBase_dtor(void*);

void* PathSmootherRayCastUseTrianglePath_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_1430322d0;
    if (apArg1->m48 != 0)
    {
        Object2* value = apArg1->m48;
        if (_InterlockedDecrement((long*)&apArg1->m48->m8) == 0)
        {
            value->vf0(1);
        }
    }
    BSTScatterTableBase_dtor(&apArg1->m18);
    apArg1->m0 = DAT_14302df80;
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
}   // namespace f4m_14252d8a0

// @f4 0x14252dd10
// `anonymous namespace'::PathTriangleArePreferredFunctor::IsPreferred   bspathsmootherraycast.cpp:73
namespace f4m_14252dd20 {
struct BSNavmeshTriangle;
class BSNavmesh;

// src: PC_PDB_2019 (the scatter table templates behind BSTHashMap)
template <class K, class V>
struct BSTScatterTableDefaultKVStorage;

template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class K>
struct BSTScatterTableDefaultHashPolicy;

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class K, class V, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
};

template <class Traits>
class BSTScatterTableBase
{
protected:
    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const;
};

// src: PC_PDB_2019 (BSTHashMap over the default scatter table)
template <class K, class V>
class BSTHashMap : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    bool GetAt(const K& arKey, V& arValue) const { return this->GetAtImpl(arKey, arValue); }

    char cData[0x30];
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle, 16 bytes: a navmesh and a triangle in it)
struct BSFastNavmeshTriHandle
{
    bool operator==(const BSFastNavmeshTriHandle& arOther) const { return pNavMesh == arOther.pNavMesh && usTriangle == arOther.usTriangle; }

    BSNavmesh* pNavMesh;   // 0x00
    unsigned short usTriangle;       // 0x08
};

// src: PC_PDB_2019 (a path node: its triangle first, 32 bytes)
struct PathTriangleNode
{
    BSFastNavmeshTriHandle kTriangle;   // 0x00
    char cData10[0x10];
};

// src: PC_PDB_2019 (the path: its nodes at 0x08)
struct PathTriangles
{
    char cData00[0x8];
    PathTriangleNode* pNodes;   // 0x08
    char cData10[0x8];
    unsigned int uiNodeCount;   // 0x18
};

// src: PC_PDB_2019 (the preferred triangles: a map at 0x08 from triangle to path index)
struct PreferredTriangles
{
    char cData00[0x8];
    BSTHashMap<const BSNavmeshTriangle*, unsigned int> kIndexMap;   // 0x08
};

namespace
{
    // Prefers the triangles of a path, following it one triangle at a time.
    // src: PC_PDB_2019 (PathTriangleArePreferredFunctor; member names assumed)
    class PathTriangleArePreferredFunctor
    {
    public:
        bool IsPreferred(const BSFastNavmeshTriHandle& arTriHandle, const BSNavmeshTriangle& arTriangle);

        const PreferredTriangles* pPreferred;   // 0x00
        const PathTriangles* pPath;             // 0x08
        unsigned int uiIndex;                   // 0x10 (0xffffffff: not on the path)
    };

    // Whether the triangle is preferred: the next one on the path when following it, otherwise any triangle of the path.
    // src: PC_PDB_2019 0x14252dd20
    bool PathTriangleArePreferredFunctor::IsPreferred(const BSFastNavmeshTriHandle& arTriHandle, const BSNavmeshTriangle& arTriangle)
    {
        unsigned int& ruiIndex = uiIndex;
        unsigned int uiCurrent = ruiIndex;
        if (uiCurrent != 0xffffffff)
        {
            bool bPreferred;
            if (uiCurrent < pPath->uiNodeCount - 1 && arTriHandle == pPath->pNodes[uiCurrent + 1].kTriangle)
            {
                ++uiCurrent;
                bPreferred = true;
            }
            else
            {
                bPreferred = false;
                uiCurrent = 0xffffffff;
            }
            ruiIndex = uiCurrent;
            return bPreferred;
        }
        return pPreferred->kIndexMap.GetAt(&arTriangle, ruiIndex);
    }
}
}   // namespace f4m_14252dd20

// @f4 0x142b3bb80
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3bb90 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3bb90

// @f4 0x142b3bba0
// `anonymous namespace'::`dynamic initializer for 'fArccastAngleIncC''   bspathsmootherraycast.cpp:31
namespace f4m_142b3bbb0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float fArccastAngleIncC_f;

void init_fArccastAngleIncC()
{
	fArccastAngleIncC_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3bbb0

// @f4 0x142b3bbc0
// `anonymous namespace'::`dynamic initializer for 'uiArccastAngleCountC''   bspathsmootherraycast.cpp:34
namespace f4m_142b3bbd0 {
extern float TWOPI;
extern float fArccastAngleIncC_f;
extern unsigned int uiArccastAngleCountC_f;

void init_uiArccastAngleCountC()
{
	unsigned __int64 v0 = (__int64)(TWOPI / fArccastAngleIncC_f);
	float v1 = TWOPI / fArccastAngleIncC_f;
	uiArccastAngleCountC_f = (unsigned int)(v0);
}
}   // namespace f4m_142b3bbd0
