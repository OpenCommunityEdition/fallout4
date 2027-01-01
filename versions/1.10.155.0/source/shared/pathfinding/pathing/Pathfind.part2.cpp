#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <math.h>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <float.h>
#include <new>
#include "Setting.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x140768500
// Pathing::GetSelectedDebugRef   pathfind.cpp:2284
namespace f4m_140768510 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 0x08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESForm
{
public:
    virtual ~TESForm();
    uint32_t GetFormID() const { return formID; }

    char pad08[0x0C];
    uint32_t formID;                // 0x14
    char pad18[0x08];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Main_hDebugTextReference;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

class Pathing
{
public:
    virtual unsigned int GetSelectedDebugRef() const;
};

// src: PC_PDB_2019 0x140768510
unsigned int Pathing::GetSelectedDebugRef() const
{
    unsigned int result = 0;
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Main_hDebugTextReference, spRef);
    if (spRef && spRef != TESObjectREFR_pPlayerRefr)
        result = spRef->GetFormID();
    return result;
}
}   // namespace f4m_140768510

// @f4 0x140768b40
// Pathing::FindClosestPointOnNavmesh   pathfind.cpp:954
namespace f4m_140768b50 {
struct NiPoint3 {
    __forceinline NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);

    __forceinline void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis(1);
        }
    }

    volatile long refCount;
};

template<class T> struct NiPointer {
    __forceinline ~NiPointer() {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

struct PathQuery {
    NiPoint3 point;
    uint8_t unk0c[0x24];
};

void BSPathingLocation_ctor(PathQuery* query, void* start, void* end);
bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle(PathQuery* query, void* filter);
bool BSPathingLocation_GetNavMeshAndTriangle(PathQuery* query, NiRefObject** result, uint32_t* extra);
void BSPathingLocation_dtor(PathQuery* query);

struct PathFinder {
    bool Pathing_FindClosestPointOnNavmesh(void* end, void* start, void* filter, NiPoint3* point);
};

// Finds a point on the path between start and end.
bool PathFinder::Pathing_FindClosestPointOnNavmesh(void* end, void* start, void* filter, NiPoint3* point) {
    bool found = false;
    PathQuery query;
    BSPathingLocation_ctor(&query, start, end);
    if (BSPathingLocation_ResolveToClosestNavmeshAndTriangle(&query, filter)) {
        uint32_t extra;
        NiPointer<NiRefObject> result;
        result.object = 0;
        if (BSPathingLocation_GetNavMeshAndTriangle(&query, &result.object, &extra)) {
            *point = query.point;
            found = true;
        }
    }
    BSPathingLocation_dtor(&query);
    return found;
}
}   // namespace f4m_140768b50

// @f4 0x140768f50
// Pathing::FindClosePointViaNavMesh   pathfind.cpp:141
namespace f4m_140768f60 {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingRequest;

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() throw() {}
  NiPoint3(float ax, float ay, float az) throw() : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &o) throw() : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) throw() {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &o) const throw() {
    return NiPoint3(x - o.x, y - o.y, z - o.z);
  }
  NiPoint3 operator+(const NiPoint3 &o) const throw() {
    return NiPoint3(x + o.x, y + o.y, z + o.z);
  }
  NiPoint3 operator*(float s) const throw() {
    return NiPoint3(x * s, y * s, z * s);
  }
  NiPoint3 &operator+=(const NiPoint3 &o) throw() {
    x += o.x;
    y += o.y;
    z += o.z;
    return *this;
  }
  NiPoint3 &operator*=(float s) throw() {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  float SqrLength() const throw() { return x * x + y * y + z * z; }
  float Length() const throw() { return sqrtf(x * x + y * y + z * z); }
  __forceinline float Unitize() throw() {
    float length = Length();
    if (length > 1e-6f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
      length = 0.0f;
    }
    return length;
  }
};

extern BSNavmeshInfo *BSNavmesh_QNavmeshInfo(const class BSNavmesh *) throw();

class BSNavmesh {
public:
  virtual ~BSNavmesh() throw();
  void DeleteThis() throw() { delete this; }
  BSNavmeshInfo *QNavmeshInfo() const throw() { return BSNavmesh_QNavmeshInfo(this); }
  volatile long refCount;
  NiPoint3 *vertices;
  char pad[0x10];
  struct Triangle {
    uint16_t vertex[3];
    char rest[18];
  } *triangles;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() throw() : ptr(0) {}
  BSTSmartPointer(T *p) throw() : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~BSTSmartPointer() throw() {
    T *p = ptr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      p->DeleteThis();
  }
  T *operator->() const throw() { return ptr; }
  T &operator*() const throw() { return *ptr; }
  operator T *() const throw() { return ptr; }
};

struct BSFastNavmeshTriHandle {
  BSNavmesh *navmesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &rhs)
      : navmesh(rhs.navmesh), triangle(rhs.triangle) {}
  BSFastNavmeshTriHandle(BSNavmesh *m, unsigned short t)
      : navmesh(m), triangle(t) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 center;
  BSFastNavmeshTriLocation(BSNavmesh *p, unsigned short t, const NiPoint3 &pos)
      : BSFastNavmeshTriHandle(p, t), center(pos) {}
  BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation &o)
      : BSFastNavmeshTriHandle(o), center(o.center) {}
};
static_assert(sizeof(BSFastNavmeshTriLocation) == 32, "node stride");
struct BSFastNavmeshEdgeHandle {
  char edgeData[24];
};
struct FindTriangleForLocationFilter {
  virtual bool Accept() throw();
  ~FindTriangleForLocationFilter() throw() {}
  float distance;
  float height;
};

struct FindTriangleForLocationTraversableFilter;
extern void FindTriangleForLocationTraversableFilter_ctor(FindTriangleForLocationTraversableFilter *,
                          unsigned char, float, float) throw();

struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilter {
  FindTriangleForLocationTraversableFilter(unsigned char traversal, float a,
                                           float b) throw();
  unsigned char flags;
};

class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh;
  void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;

  BSPathingLocation &operator=(const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
extern bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle(BSPathingLocation *,
                          FindTriangleForLocationFilter &) throw();
extern bool BSPathingLocation_GetNavMeshAndTriangle(const BSPathingLocation *,
                          BSTSmartPointer<BSNavmesh> &,
                          unsigned short &) throw();
class BSPathingRequest {
public:
  virtual ~BSPathingRequest() throw();
  long refCount;
  unsigned alignment;
  BSPathingLocation Start;
  char startSettings[24];
  BSPathingLocation Goal;
  char pathSettings[0xdc - 0x88];
  unsigned char traversal;
  char searchParameters[0x140 - 0xdd];
  void DeleteThis() throw() { delete this; }
};
class PathingRequestClosePoint : public BSPathingRequest {
public:
  char parameters[0x42];
  bool bUseGoal;
};
class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate();
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned);
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned reserve) {
    BSTArrayBase_ctor(this);
    size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);
    BSTArrayBase_InitialReserve(this, f, reserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &back() { return static_cast<T *>(data)[size - 1]; }
};
class NavMeshSearchClosePoint;
extern void NavMeshSearchClosePoint_ctor(NavMeshSearchClosePoint *);
extern void NavMeshSearchClosePoint_dtor(NavMeshSearchClosePoint *);
class NavMeshSearchClosePoint {
public:
  void *searchState[58];
  NavMeshSearchClosePoint() { NavMeshSearchClosePoint_ctor(this); }
  ~NavMeshSearchClosePoint() { NavMeshSearchClosePoint_dtor(this); }
  bool BuildNodePath(const BSTSmartPointer<PathingRequestClosePoint> &,
                     const BSFastNavmeshTriLocation &,
                     BSScrapArray<BSFastNavmeshTriLocation> &,
                     BSScrapArray<BSFastNavmeshEdgeHandle> &);
};
extern void BSNavmeshMath_RandomPointOnTriangle(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          NiPoint3 &);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};
class Pathing {
public:
  bool
  FindClosePointViaNavMesh(const BSTSmartPointer<PathingRequestClosePoint> &,
                           NiPoint3 *);
};
// src: PC_PDB_2019 0x140768f60
bool Pathing::FindClosePointViaNavMesh(
    const BSTSmartPointer<PathingRequestClosePoint> &aspRequest,
    NiPoint3 *apRetPt) {
  MemoryContext ctx(71);
  FindTriangleForLocationTraversableFilter filter(aspRequest->traversal, 0.0f,
                                                  64.0f);
  if (!BSPathingLocation_ResolveToClosestNavmeshAndTriangle(&aspRequest->Start, filter))
    return false;
  BSTSmartPointer<BSNavmesh> spNavMesh;
  unsigned short stri = 0xffff;
  if (!BSPathingLocation_GetNavMeshAndTriangle(&aspRequest->Start, spNavMesh, stri))
    return false;
  BSFastNavmeshTriLocation startNode(spNavMesh.ptr, stri,
                                     aspRequest->Start.Location);
  NavMeshSearchClosePoint closePointSearch;
  BSScrapArray<BSFastNavmeshTriLocation> nodes(32);
  BSScrapArray<BSFastNavmeshEdgeHandle> links(32);
  if (!closePointSearch.BuildNodePath(aspRequest, startNode, nodes, links))
    return false;
  if (aspRequest->bUseGoal) {
    if ((aspRequest->Goal.uiFlags & 2u) <= 0)
      *apRetPt = aspRequest->Goal.Location;
  } else {
    BSFastNavmeshTriLocation endNode = nodes.back();
    BSNavmesh::Triangle &tri = endNode.navmesh->triangles[endNode.triangle];
    NiPoint3 verts[3] = {endNode.navmesh->vertices[tri.vertex[0]],
                         endNode.navmesh->vertices[tri.vertex[1]],
                         endNode.navmesh->vertices[tri.vertex[2]]};
    BSNavmeshMath_RandomPointOnTriangle(verts[0], verts[1], verts[2], *apRetPt);
  }
  return true;
}
}   // namespace f4m_140768f60

// @f4 0x14076ab50
// Pathing::BuildTeleportDoorPath   pathfind.cpp:382
namespace f4m_14076ab60 {
class BSPathingLocation {
public:
    NiPoint3 position;
};

namespace BSPathing {
enum TELEPORT_DOOR_PATH_RESTRICTION : int;
enum DOOR_LOCK_DISPOSITION : int;
}
class BSPathingLockData;

enum MEM_CONTEXT { kPathingContext = 0x4a };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }
private:
    MEM_CONTEXT previous;
};

// BSTArrayBase::SetAllocSize is not yet declared by the shared header.
extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase&, const BSTArrayBase::IAllocatorFunctor&, unsigned, unsigned, unsigned);

template <class T> class BSTArray {
public:
    bool SetAllocSize(unsigned count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        return BSTArrayBase_SetAllocSize(array, functor, allocator.capacity, count, sizeof(T));
    }

private:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

class TESObjectREFR;
struct TeleportLink {
    TESObjectREFR* door;
    NiPoint3 position;
};

class TeleportPath {
public:
    void Clear();
    BSTArray<TeleportLink> departures;
    BSTArray<TeleportLink> arrivals;
    NiPoint3 start;
    NiPoint3 goal;
};

class TeleportDoorSearch {
public:
    TeleportDoorSearch();
    virtual ~TeleportDoorSearch();
    bool BuildNodePath(const BSPathingLocation&, const BSPathingLocation&, TeleportPath*,
                       BSPathing::TELEPORT_DOOR_PATH_RESTRICTION, float, BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION);
private:
    unsigned char searchState[0x1c8];
};

class Pathing {
public:
    bool BuildTeleportDoorPath(const BSPathingLocation&, const BSPathingLocation&, TeleportPath*,
                               BSPathing::TELEPORT_DOOR_PATH_RESTRICTION, float, BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION);
};

// src: PC_PDB_2019 0x14076ab60
bool Pathing::BuildTeleportDoorPath(const BSPathingLocation& start, const BSPathingLocation& goal, TeleportPath* path,
                                    BSPathing::TELEPORT_DOOR_PATH_RESTRICTION restriction, float maxDistance,
                                    BSPathingLockData* locks, BSPathing::DOOR_LOCK_DISPOSITION lockDisposition) {
    AutoMemContext context(kPathingContext);
    TeleportDoorSearch search;
    path->Clear();
    path->departures.SetAllocSize(10);
    path->arrivals.SetAllocSize(10);
    if (search.BuildNodePath(start, goal, path, restriction, maxDistance, locks, lockDisposition)) {
        path->start = start.position;
        path->goal = goal.position;
        return true;
    }
    return false;
}
}   // namespace f4m_14076ab60

// @f4 0x14076ae90
// Pathing::BuildLowPath   pathfind.cpp:556
namespace f4m_14076aea0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    void Delete() throw() { DeleteThis(); }
    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            Delete();
    }
};

class NiAVObject;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) { handle = o.handle; }
    bool operator==(const BSPointerHandle& o) const { return handle == o.handle; }
};

class TESForm { public: virtual ~TESForm(); char record[0x18]; };
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() throw() : ptr(0) {}
    NiPointer(const NiPointer& o) throw() : ptr(o.ptr)
    {
        if (ptr)
            ptr->IncRefCount();
    }
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    void Set(T* value) throw()
    {
        T* old = ptr;
        if (old != value) {
            if (value)
                value->IncRefCount();
            ptr = value;
            if (old)
                old->DecRefCount();
        }
    }
};

// One slot of the handle manager's table.
struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
    {
        unsigned value = aHandle.handle;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.ptr != 0;
    }
};

class DoorPointer : public NiPointer<TESObjectREFR> {
public:
    DoorPointer(const RefHandle& door) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(door, *this);
    }
};
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& location) : x(location.x), y(location.y), z(location.z) {}
};
class TESWorldSpace;
class TESObjectCELL;
class BSPathingCell {};
class PathingCell : public BSPathingCell {
public:
    TESWorldSpace* GetWorldSpace() const;
    TESObjectCELL* GetInteriorCell() const;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> CellPtr;
class BSNavmeshInfo {
public:
    char connectivity[0x50];
    CellPtr spCell;
};
struct FindTriangleForLocationFilter {
    void* table;
    float minDelta, maxDelta;
};
extern char DAT_142c49170[], DAT_142c49158[];
class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    CellPtr spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation(const NiPoint3&, const CellPtr&);
    ~BSPathingLocation();
    const BSNavmeshInfo* GetNavmesh() const { return pNavMesh; }
    const CellPtr& GetCell() const;
    bool ResolveNavMeshInfo();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter&);
    const BSNavmeshInfo* GetBestNavMeshInfo() const;
    void SetNavMeshInfo(const BSNavmeshInfo*);
    void SetTriangleIndex(unsigned short);
};
class PathingDoor {
public:
    RefHandle QDoor() const;
};
class DoorTeleportData;
extern DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR*);
extern const NiPoint3& DoorTeleportData_GetTeleportPosition(DoorTeleportData*);
struct ParentSpaceNode {
    bool bIsWorldSpace;
    TESWorldSpace* pWorldSpace;
    TESObjectCELL* pCell;
    ParentSpaceNode(bool worldSpace, TESObjectCELL* cell, TESWorldSpace* world)
        : bIsWorldSpace(worldSpace), pWorldSpace(world), pCell(cell) {}
};
struct TeleportLink {
    TESObjectREFR* pPathNodeDoor;
    NiPoint3 m_kDestinationPosition;
    TeleportLink(TESObjectREFR* door, const NiPoint3& position)
        : pPathNodeDoor(door), m_kDestinationPosition(position) {}
};
extern char DAT_142c4a948[], DAT_142c496c8[];
template <class T> class PathArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    __forceinline void append(const T& value) {
        struct Functor { void* table; BSTArrayHeapAllocator* heap; };
        Functor functor = {DAT_142c4a948, this};
        unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.table = DAT_142c496c8;
        if (index != ~0u)
            new (static_cast<T*>(data) + index) T(value);
    }
};
class TeleportPath {
public:
    PathArray<ParentSpaceNode> Spaces;
    PathArray<TeleportLink> Doors;
    NiPoint3 Start, End;
    bool bWorldMapOnly;
};
template <class T> struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    T& operator[](unsigned i) const { return static_cast<T*>(data)[i]; }
};
extern void BSTArray_dtor(ScrapArray<PathingDoor*>*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
struct BSScrapNavmeshInfoPath {
    ScrapArray<const BSNavmeshInfo*> meshes;
    ScrapArray<PathingDoor*> doors;
    BSScrapNavmeshInfoPath();
    ~BSScrapNavmeshInfoPath() {
        BSTArray_dtor(&doors);
        if (meshes.data) {
            meshes.Deallocate();
            meshes.size = 0;
        }
        BSTArrayBase_dtor(&meshes);
    }
};
class BSPathingLockData;
class BSPathing {
public:
    enum DOOR_LOCK_DISPOSITION { kDefaultLockDisposition };
    bool BuildNavmeshInfoPathUsingPrecomputedPaths(BSPathingLockData* apActorLockData, const NiPoint3& arStartLocation,
    const BSNavmeshInfo* apStartMesh, const NiPoint3& arGoalLocation, const BSNavmeshInfo* apGoalMesh,
    BSScrapNavmeshInfoPath& arOutNavmeshInfoPath, BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition);
};

class TeleportDoorSearch {
public:
    unsigned __int64 searchState[(0x1d0-8)/8];
    TeleportDoorSearch();
    virtual ~TeleportDoorSearch();
};
extern bool TeleportDoorSearch_BuildNodePath(TeleportDoorSearch*, const BSPathingLocation&, const BSPathingLocation&,
    TeleportPath*, int, float, BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION);
class Pathing : public BSPathing {
public:
    bool BuildLowPath(BSPathingLocation& aOrigin, BSPathingLocation& aDestination, TeleportPath* apRetPath,
        BSPathingLockData* apActorLockData, DOOR_LOCK_DISPOSITION aeDoorLockDisp, bool abRunTeleportSearchIfNoNavmeshPath);
};

// src: PC_PDB_2019 0x14076aea0
bool Pathing::BuildLowPath(BSPathingLocation& aOrigin, BSPathingLocation& aDestination, TeleportPath* apRetPath,
    BSPathingLockData* apActorLockData, DOOR_LOCK_DISPOSITION aeDoorLockDisp, bool abRunTeleportSearchIfNoNavmeshPath) {
    bool found = false;
    if (aOrigin.ResolveNavMeshInfo() && aDestination.ResolveNavMeshInfo()) {
        if (aDestination.usTriangle == 0xffff) {
            BSPathingLocation scraplocation(aDestination.Location, aDestination.GetCell());
            FindTriangleForLocationFilter filter = {DAT_142c49170, FLT_MAX, FLT_MAX};
            if (scraplocation.ResolveToClosestNavmeshAndTriangle(filter)) {
                aDestination.SetNavMeshInfo(scraplocation.GetBestNavMeshInfo());
                aDestination.SetTriangleIndex(scraplocation.usTriangle);
                aDestination.Location.x = scraplocation.Location.x;
                aDestination.Location.y = scraplocation.Location.y;
                aDestination.Location.z = scraplocation.Location.z;
            }
            filter.table = DAT_142c49158;
        }
        BSScrapNavmeshInfoPath infoPath;
        found = BuildNavmeshInfoPathUsingPrecomputedPaths(apActorLockData, aOrigin.Location, aOrigin.GetNavmesh(),
            aDestination.Location, aDestination.GetNavmesh(), infoPath, aeDoorLockDisp);
        if (found) {
            PathingCell* cell = static_cast<PathingCell*>(infoPath.meshes[0]->spCell.ptr);
            ParentSpaceNode space(cell->GetWorldSpace() != 0, cell->GetInteriorCell(), cell->GetWorldSpace());
            apRetPath->Spaces.append(space);
            for (unsigned i = 0; i < infoPath.doors.size; ++i) {
                if (infoPath.doors[i]) {
                    DoorPointer spdoor(infoPath.doors[i]->QDoor());
                    TeleportLink link(spdoor.ptr, DoorTeleportData_GetTeleportPosition(TESObjectREFR_GetTeleport(spdoor.ptr)));
                    apRetPath->Doors.append(link);
                    PathingCell* cell = static_cast<PathingCell*>(infoPath.meshes[i + 1]->spCell.ptr);
                    ParentSpaceNode nextSpace(cell->GetWorldSpace() != 0, cell->GetInteriorCell(), cell->GetWorldSpace());
                    apRetPath->Spaces.append(nextSpace);
                }
            }
            apRetPath->Start = aOrigin.Location;
            apRetPath->End = aDestination.Location;
        }
    }
    if (!found && abRunTeleportSearchIfNoNavmeshPath) {
        TeleportDoorSearch teleSearch;
        found = TeleportDoorSearch_BuildNodePath(&teleSearch, aOrigin, aDestination, apRetPath, 0, 0.0f, apActorLockData, aeDoorLockDisp);
    }
    return found;
}
}   // namespace f4m_14076aea0

// @f4 0x14076b7d0
// Pathing::ComputeLowPathDistance   pathfind.cpp:639
namespace f4m_14076b7e0 {
class BSPathingLocation;
class BSPathingLockData;

namespace BSPathing {
	enum DOOR_LOCK_DISPOSITION { DOOR_LOCK_DISPOSITION_0, DOOR_LOCK_DISPOSITION_1 };
}

class TeleportPath {
public:
	TeleportPath() throw();
	~TeleportPath() throw();
	float ComputeLength() throw();
	char data[0x50];
};

class Pathing {
public:
	bool BuildLowPath(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation, TeleportPath* apPath, BSPathingLockData* apLockData, BSPathing::DOOR_LOCK_DISPOSITION aeDisposition, bool abFlag);
	bool ComputeLowPathDistance(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation, float* apReturnDistance);
};

// src: PC_PDB_2019 0x14076b7e0
bool Pathing::ComputeLowPathDistance(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation, float* apReturnDistance)
{
	TeleportPath tp;
	bool result;
	if (BuildLowPath(aStartLocation, aGoalLocation, &tp, 0, BSPathing::DOOR_LOCK_DISPOSITION_1, true)) {
		*apReturnDistance = tp.ComputeLength();
		result = true;
	} else {
		*apReturnDistance = 0.0f;
		result = false;
	}
	return result;
}
}   // namespace f4m_14076b7e0

// @f4 0x14076bfc0
// Pathing::GetPathingCell   pathfind.cpp:1884
namespace f4m_14076bfd0 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSPathingCell {
public:
    unsigned char unknown0[0x10];
    unsigned int uiWorldSpaceID;   // 0x10: 0 for an interior
    int iCellKey;                  // 0x14
};

// Which pathing cell: the worldspace and the cell's key in it.
struct PathingCellInfo {
    unsigned int uiWorldSpaceID;
    int iCellKey;
};

class TESWorldSpace {
public:
    static int GetKeyForWorldCoord(const NiPoint3& aCoord);
};

class BSPathing {
public:
    virtual ~BSPathing();

    unsigned char unknown8[0x30];
};

class BSPathingCellManager {
public:
    virtual bool GetPathingCell(const NiPoint3& aLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspHintCell,
                                BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) = 0;
};

class Pathing : public BSPathing, public BSPathingCellManager {
public:
    virtual bool GetPathingCell(const NiPoint3& aLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspHintCell,
                                BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
    bool GetPathingCell(const PathingCellInfo& aCellInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
};

// src: PC_PDB_2019 0x14076bfd0
// The pathing cell at aLocation, in the hint cell's worldspace (or the hint cell itself for an interior), under memory
// context 71.
bool Pathing::GetPathingCell(const NiPoint3& aLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspHintCell,
                             BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
    MemoryContextScope kContext(71);
    BSPathingCell* pHintCell = aspHintCell.pPtr;
    if (pHintCell)
    {
        PathingCellInfo newCellInfo = {};
        newCellInfo.uiWorldSpaceID = aspHintCell.pPtr->uiWorldSpaceID;
        newCellInfo.iCellKey = aspHintCell.pPtr->uiWorldSpaceID ? TESWorldSpace::GetKeyForWorldCoord(aLocation) : aspHintCell.pPtr->iCellKey;
        return GetPathingCell(newCellInfo, aspRetCell);
    }
    return false;
}
}   // namespace f4m_14076bfd0

// @f4 0x14076c3a0
// Pathing::GetPathingCell   pathfind.cpp:2095
namespace f4m_14076c3b0 {
// src: PC_PDB_2019 0x14076c3b0

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class TESObjectCELL : public TESForm {};

class TESWorldSpace : public TESForm {
public:
    static int GetKeyForWorldCoord(const NiPoint3& arCoord);
};

class BGSWorldLocation {
public:
    bool GetCellOrWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorldSpace) const;

    NiPoint3 Point;  // 0x00
    TESForm* pSpace; // 0x10
};

// Key of a pathing cell: an exterior is its worldspace's form ID and the cell key of the coordinate, an interior
// cell is its own form ID (field names are descriptive).
struct PathingCellInfo {
    PathingCellInfo() : uiWorldSpaceID(0), uiCellID(0) {}

    uint32_t uiWorldSpaceID;  // 0x00
    uint32_t uiCellID;        // 0x04
};

class BSPathingCell;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

class Pathing {
public:
    bool GetPathingCell(const BGSWorldLocation& arWorldLocation, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
    bool GetPathingCell(const PathingCellInfo& arCellInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
};

bool Pathing::GetPathingCell(const BGSWorldLocation& arWorldLocation, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) {
    ScopedMemoryContext kContext(0x47);
    PathingCellInfo newCellInfo;
    TESWorldSpace* pworldSpace = nullptr;
    TESObjectCELL* pcell = nullptr;
    arWorldLocation.GetCellOrWorld(pcell, pworldSpace);
    if (pworldSpace) {
        newCellInfo.uiWorldSpaceID = pworldSpace->iFormID;
        newCellInfo.uiCellID = TESWorldSpace::GetKeyForWorldCoord(arWorldLocation.Point);
    } else {
        newCellInfo.uiCellID = pcell->iFormID;
    }
    return GetPathingCell(newCellInfo, aspRetCell);
}
}   // namespace f4m_14076c3b0

// @f4 0x14076c460
// Pathing::GetPathingCell   pathfind.cpp:2155
namespace f4m_14076c470 {
// Memory contexts.  src: PDB 1.10.155
enum MEM_CONTEXT
{
    MC_NM_SYSTEM = 0x47,
};

// The thread's current memory context.  src: PDB 1.10.155
extern "C" __declspec(thread) MEM_CONTEXT etMemContextS;

// The last timer tick, stamped on cache entries.  src: reasoned
extern unsigned __int64 DAT_145b5b6d8;

// Switches the thread's memory context for its scope.  src: PDB 1.10.155
struct AutoMemContext
{
    explicit AutoMemContext(MEM_CONTEXT aeContext) : iOldMemContext(etMemContextS) { etMemContextS = aeContext; }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

namespace BSCRC32
{
    // src: PC_PDB_2019
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// A cell's identity: its worldspace and cell.  src: PDB 1.10.155
struct PathingCellInfo
{
    unsigned int WorldSpaceID; // 0x0
    int iCellKey;              // 0x4
};

// The form in which a cell info reaches the cell constructor.  src: PC_PDB_2019
struct Position : PathingCellInfo
{
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell(); // slot 0

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedExchangeAdd(&uiRefCount, -1) - 1; }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    long uiRefCount; // 0x8
};

class PathingCell : public BSPathingCell
{
public:
    PathingCell(const Position* apPosition); // src: PC_PDB_2019

    PathingCellInfo Info; // 0x10
};

// Refcount release through BSIntrusiveRefCounted.  src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { apObject->IncRef(); }
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            pObject->DecRefCount();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& aOther)
    {
        T* old = pPtr;
        T* next = aOther.pPtr;
        if (next == old) return *this;
        if (next)
            RefManager<T>::Acquire(next);
        pPtr = next;
        if (old)
            RefManager<T>::Release(old);
        return *this;
    }
    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U, RefManager>& aOther)
    {
        T* old = pPtr;
        T* next = aOther.pPtr;
        if (next)
            RefManager<T>::Acquire(next);
        pPtr = next;
        if (old)
            RefManager<T>::Release(old);
        return *this;
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            T* old = pPtr;
            if (apPtr)
                RefManager<T>::Acquire(apPtr);
            pPtr = apPtr;
            if (old)
                RefManager<T>::Release(old);
        }
        return *this;
    }

    T* pPtr; // 0x0
};

// A key/value pair.  src: PDB 1.10.155
template <class T0, class T1>
struct BSTTuple
{
    T0 first;  // 0x0
    T1 second; // 0x8
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class T0, class T1>
    unsigned int Add(T0 aaFirst, T1 aaSecond); // src: PC_PDB_2019
};

// One loaded-cell table entry.  src: PDB 1.10.155
struct LoadedCellEntry
{
    PathingCellInfo Key;                                                  // 0x0
    BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> Value; // 0x8
    LoadedCellEntry* pNext;                                               // 0x10
};

// The loaded-cells hash table.  src: PDB 1.10.155
struct LoadedCellsTable
{
    char pad0[0xC];
    unsigned int uiSize;               // 0xC
    unsigned int uiFree;               // 0x10
    unsigned int uiLastFree;           // 0x14
    LoadedCellEntry* pTerminator;      // 0x18
    char pad20[8];
    LoadedCellEntry* pTable;           // 0x28
};

class Pathing
{
public:
    // src: PC_PDB_2019 0x14076c470
    bool GetPathingCell(const PathingCellInfo& arCellInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);

    char pad0[0x88];
    BSSpinLock CellCacheLock; // 0x88
    LoadedCellsTable LoadedCells; // 0x90
    BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> >, BSTArrayHeapAllocator> RecentCells; // 0xC0
};

// Finds the pathing cell for a cell info, creating and caching it on a miss.  src: PC_PDB_2019 0x14076c470
static_assert(sizeof(PathingCellInfo)==8,"cell key");
static_assert(offsetof(PathingCell,Info)==0x10,"cell info");
static_assert(sizeof(PathingCell)==0x18,"cell allocation");
static_assert(sizeof(LoadedCellEntry)==0x18,"bucket stride");
static_assert(offsetof(LoadedCellEntry,Value)==8,"cell");
static_assert(offsetof(LoadedCellEntry,pNext)==0x10,"chain");
static_assert(offsetof(Pathing,CellCacheLock)==0x88,"lock");
static_assert(offsetof(Pathing,LoadedCells)+offsetof(LoadedCellsTable,uiSize)==0x9c,"size");
static_assert(offsetof(Pathing,LoadedCells)+offsetof(LoadedCellsTable,pTerminator)==0xa8,"end");
static_assert(offsetof(Pathing,LoadedCells)+offsetof(LoadedCellsTable,pTable)==0xb8,"buckets");
static_assert(offsetof(Pathing,RecentCells)==0xc0,"recent");
bool Pathing::GetPathingCell(const PathingCellInfo& arCellInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
    AutoMemContext memContext(MC_NM_SYSTEM);
    BSAutoLock<BSSpinLock> cellCacheLock(CellCacheLock);
    BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> spCell;

    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&arCellInfo), 0);

    LoadedCellEntry* pFoundEntry = nullptr;
    LoadedCellEntry* pTable = LoadedCells.pTable;
    if (pTable != nullptr)
    {
        LoadedCellEntry* pEntry = &pTable[uiCRC & (LoadedCells.uiSize - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr)
        {
            do
            {
                if (pEntry->Key.WorldSpaceID == arCellInfo.WorldSpaceID && pEntry->Key.iCellKey == arCellInfo.iCellKey)
                {
                    pFoundEntry = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != LoadedCells.pTerminator);
        }
    }

    bool found = pFoundEntry != nullptr;

    if (found)
    {
        if (pFoundEntry->Value.pPtr)
            spCell = pFoundEntry->Value;
    }
    if (!found)
    {
        typedef BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> > RecentEntry;

        unsigned __int64 uiOldestTime = -1;
        auto& recent = RecentCells;
        unsigned int uiOldestIndex = -1;
        unsigned int uiFoundIndex = -1;

        unsigned int uiSize = recent.size;
        for (unsigned int uiIndex = 0; uiIndex < uiSize; ++uiIndex)
        {
            if (uiFoundIndex != -1)
                break;
            RecentEntry& arEntry = static_cast<RecentEntry*>(recent.data)[uiIndex];
            PathingCell* pCell = arEntry.second.pPtr;
            if (pCell->Info.WorldSpaceID == arCellInfo.WorldSpaceID && pCell->Info.iCellKey == arCellInfo.iCellKey)
            {
                uiFoundIndex = uiIndex;
                uiOldestIndex = -1;
            }
            else if (arEntry.first < uiOldestTime)
            {
                uiOldestTime = arEntry.first;
                uiOldestIndex = uiIndex;
            }
        }

        unsigned __int64 uiLastTime = DAT_145b5b6d8;
        if (uiFoundIndex != -1)
        {
            static_cast<RecentEntry*>(recent.data)[uiFoundIndex].first = uiLastTime;
            if (static_cast<RecentEntry*>(recent.data)[uiFoundIndex].second.pPtr)
                spCell = static_cast<RecentEntry*>(recent.data)[uiFoundIndex].second;
        }
        else
        {
            void* pMemory = MemoryManager::Instance().Allocate(0x18, 0, false);
            if (pMemory != nullptr)
            {
                PathingCell* pNewCell = new (pMemory) PathingCell(static_cast<const Position*>(&arCellInfo));
                if (pNewCell != nullptr)
                    spCell = pNewCell;
            }

            if (RecentCells.size >= 0x20)
            {
                static_cast<RecentEntry*>(recent.data)[uiOldestIndex].first = uiLastTime;
                static_cast<RecentEntry*>(recent.data)[uiOldestIndex].second = spCell;
            }
            else
            {
                recent.Add(uiLastTime, spCell);
            }
        }
    }

    aspRetCell = spCell;
    return aspRetCell.pPtr != nullptr;
}
}   // namespace f4m_14076c470

// @f4 0x14076c9d0
// Pathing::GetPathingDoorRefrAngle   pathfind.cpp:2320
namespace f4m_14076c9e0 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&refCount); }
protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    uint8_t notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { protected: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

class NiPoint3A {
    __m128 value;
public:
    const NiPoint3A& operator=(const NiPoint3A& rhs) {
        value = rhs.value;
        return *this;
    }
};

class TESBoundObject : public TESForm {};
class TESObjectCELL;
class NiAVObject;
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

// The base offsets are present in RTTI. The reference constructor at
// 0x1403eb590 initializes the event source before pParentCell and data.
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pPtr;
public:
    T* get() const { return pPtr; }
};

template <class T> class NiPointer {
    T* pPtr;
public:
    NiPointer() : pPtr(0) {}
    ~NiPointer() { if (pPtr) pPtr->DecRefCount(); }
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    NiPointer(const NiPointer& other) : pPtr(other.pPtr) {
        if (pPtr)
            pPtr->IncRefCount();
    }
private:
    NiPointer& operator=(const NiPointer&);
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t bits;
public:
    BSUntypedPointerHandle() : bits(0) {}
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
public:
    NiPointer<T> get() const;
};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

template <class T, class Handle>
NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}

struct BSIntrusiveRefCounted { long refCount; };
class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};
class PathingDoor : public BSPathingDoor {
public:
    BSPointerHandle<TESObjectREFR> QDoor() const;
};

class Pathing {
public:
    virtual bool GetPathingDoorRefrAngle(const BSTSmartPointer<BSPathingDoor>& door, NiPoint3A& angle);
};

// src: PC_PDB_2019 0x14076c9e0
bool Pathing::GetPathingDoorRefrAngle(const BSTSmartPointer<BSPathingDoor>& door, NiPoint3A& angle)
{
    bool found = false;
    NiPointer<TESObjectREFR> reference = static_cast<PathingDoor*>(door.get())->QDoor().get();
    if (reference.get()) {
        angle = reference->data.angle;
        found = true;
    }
    return found;
}
}   // namespace f4m_14076c9e0

// @f4 0x14076d880
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Add<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount> >   bstobjectarena.h:195
namespace f4m_14076d890 {
class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();

    BSIntrusiveRefCounted refCount;     // 0x08
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->refCount.uiRefCount); }

    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->refCount.uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }

    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }

    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            RefManager::Release(object);
    }

    T* pPtr;
};

struct BSTObjectArenaScrapAlloc {
    void* pAllocator;
};

template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator {
public:
    struct Page;

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    void* Reserve();

public:
    Page* pHead;            // 0x08
    Page** ppTail;          // 0x10
    Page* pCurr;            // 0x18
    Page* pAvail;           // 0x20
    char* pCurrAddPos;      // 0x28
    char* pCurrHeadPos;     // 0x30
    unsigned int Size;      // 0x38
};

// src: PC_PDB_2019 0x14076d890
template <>
template <>
unsigned int BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32>::Add<BSTSmartPointer<NavMesh> >(BSTSmartPointer<NavMesh> aP0)
{
    void* memory = Reserve();
    if (memory)
        new (memory) BSTSmartPointer<BSNavmesh>(aP0);
    return Size - 1;
}
}   // namespace f4m_14076d890

// @f4 0x14076def0
// BSTArray<PathingCoverLocation,BSScrapArrayAllocator>::ConstructItems<PathingCoverLocation const &>   bstarray.inl:1352
namespace f4m_14076df00 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

class BSNavmeshInfo;
class BSPathingCell;
template <class T, class A> class BSTArray;

class BSPathingLocation {
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    BSPathingLocation(const BSPathingLocation&);
};

class PathingCoverLocation : public BSPathingLocation {
public:
    virtual ~PathingCoverLocation();
    NiPoint3 LeftVertex, RightVertex, EdgeDirection;
    unsigned char cCoverHeight;
    bool bStandCover, bHigherThanCrouch, bLeftEdgeOpen, bRightEdgeOpen;
    unsigned char cEdge, cState;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned capacity;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x14076df00
void BSTArray<PathingCoverLocation, BSScrapArrayAllocator>::ConstructItems<const PathingCoverLocation&>(unsigned aiStartIndex, unsigned aiCount, const PathingCoverLocation& aP0)
{
    PathingCoverLocation* next = static_cast<PathingCoverLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) PathingCoverLocation(aP0);
}
}   // namespace f4m_14076df00

// @f4 0x14076e5a0
// `anonymous namespace'::FindNavmeshesForLocation<BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> > >   pathfind.cpp:1196
namespace f4m_14076e5b0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESWorldSpace;
class BSNavmeshInfo;

// Reference counting of the pointee itself.  src: PC_PDB_2019 (class key)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject)
    {
        apObject->IncRef();
    }
};

// A reference-counting pointer.  src: PC_PDB_2019 (class key)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (apObject)
            RefCount::Acquire(apObject);
    }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pObject(aRhs.pObject)
    {
        if (T* object = aRhs.pObject)
            RefCount::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && object->DecRef() == 0)
            delete object;
    }
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// An iterator over a BSTArray's items.  src: PC_PDB_2019 (class key)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pItem != aRhs.pItem; }

    T* pItem;
};

// A dynamic array.  src: RTTI (class key)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiInitialReserve) { InitialReserve(auiInitialReserve); }
    ~BSTArray()
    {
        if (Allocator::QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }

    T* GetData() { return static_cast<T*>(Allocator::QBuffer()); }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }
    uint32_t QSize() const { return size; }

    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&GetData()[uiIndex]) T(aItem);
        return uiIndex;
    }
    uint32_t Add(T&& aItem)
    {
        uint32_t uiIndex = AddUninitialized();
        new (&GetData()[uiIndex]) T(static_cast<T&&>(aItem));
        return uiIndex;
    }
    template <class U>
    uint32_t Add(U aItem);

    uint32_t GetIndex(const T& aItem)
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i) {
            if (GetData()[i] == aItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size ? GetData() : nullptr); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size ? GetData() + size : nullptr); }

private:
    uint32_t AddUninitialized() { return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T)); }
    bool InitialReserve(uint32_t auiCount) { return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T)); }
};

// A dynamic array on the thread's scrap heap.  src: PC_PDB_2019 (class key)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t auiInitialReserve) : BSTArray<T, BSScrapArrayAllocator>(auiInitialReserve) {}
};

// The engine's reader/writer lock.  src: PC_PDB_2019 (class key, members)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile long uiLock;
};

// A navigation mesh, reference counted.  src: PC_PDB_2019 (class key, GetBounds)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }
    bool GetBounds(NiPoint3& arMin, NiPoint3& arMax) const;

    volatile long uiRefCount;   // 0x08
};

// src: PC_PDB_2019 (class key)
class TESChildCell {
public:
    virtual ~TESChildCell();
};

// The navmesh form.  src: PC_PDB_2019 (class key, bases)
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};

// src: PC_PDB_2019 (class key)
class TESFullName : public BaseFormComponent {
public:
    BSFixedString strFullName;
};

// The lock policy of a scoped read lock: BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy>.  src: PC_PDB_2019 (class key, Unlock)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

// The navmeshes of a cell, read under one shared lock.  src: PC_PDB_2019 (class key)
class NavMeshArray : public BSTArray<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> > {
public:
    // The navmesh at the index, or none.  src: PC_PDB_2019 (kept copy 0x1403db070, same code)
    BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> GetNavMeshByIndex(uint32_t auiIndex)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(NavMeshArray_ArrayAccessLock);
        if (auiIndex >= size)
            return BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>();
        return (*this)[auiIndex];
    }
    // Q14: the same lookup with the result built from the raw pointer, as the game's second lookup in the cells loop is
    // (the parameter of the pointer constructor gives its register); the first lookup uses the copy above
    BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> GetNavMeshPtrByIndex(uint32_t auiIndex)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(NavMeshArray_ArrayAccessLock);
        if (auiIndex >= size)
            return BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>();
        return (*this)[auiIndex].get();
    }
};

// src: PC_PDB_2019 (layout)
class TESObjectCELL : public TESForm, public TESFullName {
public:
    TESWorldSpace* GetWorldSpace() const;
    void GetDataXandY(int& ariX, int& ariY) const;
    NavMeshArray* GetNavMeshArray();
    bool IsInterior() const { return (sCellFlags & 1) != 0; }

    uint64_t GrassCreateLock;   // 0x30
    uint64_t GrassTaskLock;   // 0x38
    unsigned short sCellFlags;   // 0x40
    unsigned short sCellGameFlags;   // 0x42
    unsigned char cCellState;   // 0x44
    bool bAutoWaterLoaded;   // 0x45
    bool bCellDetached;   // 0x46
    void* spExtraList;   // 0x48
    void* pCellData;   // 0x50
    void* pCellLand;   // 0x58
    float fWaterHeight;   // 0x60
    NavMeshArray* pNavMeshes;   // 0x68
    BSTArray<void*> ReferencesA;   // 0x70
    void* spAutoWater;   // 0x88
    void* unresolved_90;
    void* unresolved_98;
    void* unresolved_a0;
    void* unresolved_a8;
    void* unresolved_b0;
    void* unresolved_b8;
    uint64_t kSpinLock;   // 0xc0
    TESWorldSpace* pWorldSpace;   // 0xc8
};

// src: PC_PDB_2019 (class key, GetCellFromKey)
class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(uint32_t auiKey) const;
    // The cell at the grid coordinates.
    TESObjectCELL* GetCellFromCoordinates(int16_t asX, int16_t asY) const { return GetCellFromKey((asX << 16) | static_cast<uint16_t>(asY)); }
};

// src: PC_PDB_2019 (class key)
class BSPathingCell {
public:
    virtual ~BSPathingCell();
};

// src: PC_PDB_2019 (class key, GetCell)
class PathingCell : public BSPathingCell {
public:
    TESObjectCELL* GetCell() const;
};

class BSNavmeshInfo;

// src: PC_PDB_2019 (layout, members)
class BSPathingLocation {
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;
    bool ResolveNavMeshInfo();
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavMesh) const;

    NiPoint3 Location;   // 0x00
    const BSNavmeshInfo* pNavMesh;   // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;   // 0x18
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
};

// The navmesh info: the links to other navmeshes.  src: PC_PDB_2019 (class key, GetNavMesh); field names reasoned
class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavMesh) const;

    // The id of the navmesh the link leads to, or 0.
    uint32_t GetLinkedNavmeshID(uint16_t ausLink) const
    {
        uint32_t uiID = 0;
        if (ausLink < usConnectionCount) {
            if (pConnections)
                uiID = pConnections[ausLink];
        } else {
            uint16_t usOverlap = ausLink - usConnectionCount;
            if (usOverlap < Overlaps.size)
                uiID = static_cast<const uint32_t*>(Overlaps.QBuffer())[usOverlap];
        }
        return uiID;
    }
    uint16_t GetLinkCount() const { return usConnectionCount + static_cast<uint16_t>(Overlaps.size); }

    uint32_t uiNavmeshID;   // 0x00
    uint32_t unresolved_04;
    void* unresolved_08;
    void* unresolved_10;
    const uint32_t* pConnections;   // 0x18
    BSTArray<uint32_t> Overlaps;   // 0x20
    uint16_t unresolved_38;
    uint16_t usConnectionCount;   // 0x3a
};

// The map of every navmesh info.  src: PC_PDB_2019 (class key); slot names reasoned
class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(uint32_t auiID) = 0;
    virtual BSNavmeshInfo* GetNavmeshInfo(uint32_t auiID) = 0;
};

// src: PC_PDB_2019 (class key, DoAABBsOverlap)
class BSPathing {
public:
    bool DoAABBsOverlap(const NiPoint3& arMin1, const NiPoint3& arMax1, const NiPoint3& arMin2, const NiPoint3& arMax2) const;
};

extern BSPathing* DAT_1458ceb18;
extern BSNavmeshInfoMap* DAT_145a05f90;

// BSTSingletonExplicit<BSNavmeshInfoMap>::QInstance
inline BSNavmeshInfoMap* GetNavmeshInfoMap()
{
    return DAT_145a05f90;
}
extern float CELL_WIDTH_FLOAT;

// BSNavmesh::QNavmeshInfo
const BSNavmeshInfo* BSNavmesh_QNavmeshInfo(const BSNavmesh* apNavmesh);
// the navmesh's parent cell
const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& BSNavmesh_QParentCell(const BSNavmesh* apNavmesh);

namespace {

// src: PC_PDB_2019 0x14076e5b0
template <class T>
bool FindNavmeshesForLocation(BSPathingLocation& aLocation, float afRadius, T& arRetNavMeshes, bool abConnected)
{
    // Q14: a named reference to the location, declared before the cell lookup, gives the game's frame (spill and save slots)
    const NiPoint3& rLocation = aLocation.Location;
    TESObjectCELL* pCell = static_cast<const PathingCell*>(aLocation.GetCell().get())->GetCell();
    bool bResult = pCell != nullptr;
    if (bResult) {
        NiPoint3 searchAABBMin;
        searchAABBMin.x = rLocation.x - afRadius;
        searchAABBMin.y = rLocation.y - afRadius;
        searchAABBMin.z = -FLT_MAX;
        NiPoint3 searchAABBMax;
        searchAABBMax.x = rLocation.x + afRadius;
        searchAABBMax.y = rLocation.y + afRadius;
        searchAABBMax.z = FLT_MAX;

        bool bFound;
        if (!abConnected) {
            BSScrapArray<TESObjectCELL*> cells(25);
            if (!pCell->IsInterior()) {
                int icellx;
                int icelly;
                pCell->GetDataXandY(icellx, icelly);
                for (int x = icellx - 1; x < icellx + 2; ++x) {
                    for (int y = icelly - 1; y < icelly + 2; ++y) {
                        NiPoint3 cellmin;
                        cellmin.x = static_cast<float>(x << 12);
                        cellmin.y = static_cast<float>(y << 12);
                        cellmin.z = -FLT_MAX;
                        NiPoint3 cellmax;
                        cellmax.x = CELL_WIDTH_FLOAT + cellmin.x;
                        cellmax.y = CELL_WIDTH_FLOAT + cellmin.y;
                        cellmax.z = FLT_MAX;
                        if (DAT_1458ceb18->DoAABBsOverlap(cellmin, cellmax, searchAABBMin, searchAABBMax))
                            cells.Add(pCell->GetWorldSpace()->GetCellFromCoordinates(static_cast<int16_t>(x), static_cast<int16_t>(y)));
                    }
                }
            } else {
                cells.Add(static_cast<const PathingCell*>(aLocation.GetCell().get())->GetCell());
            }

            bFound = cells.QSize() != 0;
            if (bFound) {
                for (uint32_t i = 0; i < cells.QSize(); ++i) {
                    TESObjectCELL* pNavCell = cells[i];
                    if (pNavCell && pNavCell->GetNavMeshArray()) {
                        for (uint32_t j = 0; j < pNavCell->GetNavMeshArray()->QSize(); ++j) {
                            if (!pNavCell->GetNavMeshArray()->GetNavMeshByIndex(j)->IsDeleted())
                                arRetNavMeshes.Add(pNavCell->GetNavMeshArray()->GetNavMeshPtrByIndex(j));
                        }
                    }
                }
            }
        } else {
            BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
            bFound = aLocation.ResolveNavMeshInfo() && aLocation.GetNavMesh(spmesh) && BSNavmesh_QNavmeshInfo(spmesh.get())
                && arRetNavMeshes.Add(spmesh) != 0xFFFFFFFF;
        }

        bResult = bFound && arRetNavMeshes.QSize() != 0;
        if (bResult) {
            BSTArrayIterator<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > end = arRetNavMeshes.end();
            // Q14: a one-element array keeps the iterator in memory, where the game keeps it
            BSTArrayIterator<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > it[1] = { arRetNavMeshes.begin() };
            for (; it[0] != end; ++it[0]) {
                BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh(*it[0]);
                uint32_t uiLinks = BSNavmesh_QNavmeshInfo(spmesh.get())->GetLinkCount();
                for (uint16_t k = 0; k < uiLinks; ++k) {
                    BSNavmeshInfoMap* pInfoMap = GetNavmeshInfoMap();
                    BSNavmeshInfo* pOtherInfo = pInfoMap->GetNavmeshInfo(BSNavmesh_QNavmeshInfo(spmesh.get())->GetLinkedNavmeshID(k));
                    if (pOtherInfo) {
                        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spotherMesh;
                        if (pOtherInfo->GetNavMesh(spotherMesh) && arRetNavMeshes.GetIndex(spotherMesh) == 0xFFFFFFFF) {
                            TESObjectCELL* pOtherCell = static_cast<const PathingCell*>(BSNavmesh_QParentCell(spotherMesh.get()).get())->GetCell();
                            if (pOtherCell) {
                                if ((pCell->IsInterior() && pOtherCell == pCell)
                                    || (!pCell->IsInterior() && pCell->GetWorldSpace() == (pOtherCell->IsInterior() ? nullptr : pOtherCell->pWorldSpace))) {
                                    NiPoint3 boundsMin;
                                    NiPoint3 boundsMax;
                                    if (spotherMesh->GetBounds(boundsMin, boundsMax)
                                        && DAT_1458ceb18->DoAABBsOverlap(boundsMin, boundsMax, searchAABBMin, searchAABBMax))
                                        arRetNavMeshes.Add(spotherMesh);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return bResult;
}

template bool FindNavmeshesForLocation<BSScrapArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > >(
    BSPathingLocation& aLocation, float afRadius, BSScrapArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> >& arRetNavMeshes,
    bool abConnected);

}
}   // namespace f4m_14076e5b0

// @f4 0x14076ed20
// `anonymous namespace'::FindNavmeshesForLocation<BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> >   pathfind.cpp:1196
namespace f4m_14076ed30 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESWorldSpace;
class BSNavmeshInfo;

// Reference counting of the pointee itself.  src: PC_PDB_2019 (class key)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject)
    {
        apObject->IncRef();
    }
};

// A reference-counting pointer.  src: PC_PDB_2019 (class key)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (apObject)
            RefCount::Acquire(apObject);
    }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pObject(aRhs.pObject)
    {
        if (T* object = aRhs.pObject)
            RefCount::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && object->DecRef() == 0)
            delete object;
    }
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// An iterator over a BSTArray's items.  src: PC_PDB_2019 (class key)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pItem != aRhs.pItem; }

    T* pItem;
};

// A dynamic array.  src: RTTI (class key)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiInitialReserve) { InitialReserve(auiInitialReserve); }
    ~BSTArray()
    {
        if (Allocator::QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }

    T* GetData() { return static_cast<T*>(Allocator::QBuffer()); }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }
    uint32_t QSize() const { return size; }

    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&GetData()[uiIndex]) T(aItem);
        return uiIndex;
    }
    uint32_t Add(T&& aItem)
    {
        uint32_t uiIndex = AddUninitialized();
        new (&GetData()[uiIndex]) T(static_cast<T&&>(aItem));
        return uiIndex;
    }
    template <class U>
    uint32_t Add(U aItem);

    uint32_t GetIndex(const T& aItem)
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i) {
            if (GetData()[i] == aItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size ? GetData() : nullptr); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size ? GetData() + size : nullptr); }

private:
    uint32_t AddUninitialized() { return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T)); }
    bool InitialReserve(uint32_t auiCount) { return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T)); }
};

// A dynamic array on the thread's scrap heap.  src: PC_PDB_2019 (class key)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t auiInitialReserve) : BSTArray<T, BSScrapArrayAllocator>(auiInitialReserve) {}
};

// The engine's reader/writer lock.  src: PC_PDB_2019 (class key, members)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile long uiLock;
};

// A navigation mesh, reference counted.  src: PC_PDB_2019 (class key, GetBounds)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }
    bool GetBounds(NiPoint3& arMin, NiPoint3& arMax) const;

    volatile long uiRefCount;   // 0x08
};

// src: PC_PDB_2019 (class key)
class TESChildCell {
public:
    virtual ~TESChildCell();
};

// The navmesh form.  src: PC_PDB_2019 (class key, bases)
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};

// src: PC_PDB_2019 (class key)
class TESFullName : public BaseFormComponent {
public:
    BSFixedString strFullName;
};

// The lock policy of a scoped read lock: BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy>.  src: PC_PDB_2019 (class key, Unlock)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

// The navmeshes of a cell, read under one shared lock.  src: PC_PDB_2019 (class key)
class NavMeshArray : public BSTArray<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> > {
public:
    // The navmesh at the index, or none.  src: PC_PDB_2019 (kept copy 0x1403db070, same code)
    BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> GetNavMeshByIndex(uint32_t auiIndex)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(NavMeshArray_ArrayAccessLock);
        if (auiIndex >= size)
            return BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>();
        return (*this)[auiIndex];
    }
    // Q14: the same lookup with the result built from the raw pointer, as the game's second lookup in the cells loop is
    // (the parameter of the pointer constructor gives its register); the first lookup uses the copy above
    BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> GetNavMeshPtrByIndex(uint32_t auiIndex)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(NavMeshArray_ArrayAccessLock);
        if (auiIndex >= size)
            return BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>();
        return (*this)[auiIndex].get();
    }
};

// src: PC_PDB_2019 (layout)
class TESObjectCELL : public TESForm, public TESFullName {
public:
    TESWorldSpace* GetWorldSpace() const;
    void GetDataXandY(int& ariX, int& ariY) const;
    NavMeshArray* GetNavMeshArray();
    bool IsInterior() const { return (sCellFlags & 1) != 0; }

    uint64_t GrassCreateLock;   // 0x30
    uint64_t GrassTaskLock;   // 0x38
    unsigned short sCellFlags;   // 0x40
    unsigned short sCellGameFlags;   // 0x42
    unsigned char cCellState;   // 0x44
    bool bAutoWaterLoaded;   // 0x45
    bool bCellDetached;   // 0x46
    void* spExtraList;   // 0x48
    void* pCellData;   // 0x50
    void* pCellLand;   // 0x58
    float fWaterHeight;   // 0x60
    NavMeshArray* pNavMeshes;   // 0x68
    BSTArray<void*> ReferencesA;   // 0x70
    void* spAutoWater;   // 0x88
    void* unresolved_90;
    void* unresolved_98;
    void* unresolved_a0;
    void* unresolved_a8;
    void* unresolved_b0;
    void* unresolved_b8;
    uint64_t kSpinLock;   // 0xc0
    TESWorldSpace* pWorldSpace;   // 0xc8
};

// src: PC_PDB_2019 (class key, GetCellFromKey)
class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(uint32_t auiKey) const;
    // The cell at the grid coordinates.
    TESObjectCELL* GetCellFromCoordinates(int16_t asX, int16_t asY) const { return GetCellFromKey((asX << 16) | static_cast<uint16_t>(asY)); }
};

// src: PC_PDB_2019 (class key)
class BSPathingCell {
public:
    virtual ~BSPathingCell();
};

// src: PC_PDB_2019 (class key, GetCell)
class PathingCell : public BSPathingCell {
public:
    TESObjectCELL* GetCell() const;
};

class BSNavmeshInfo;

// src: PC_PDB_2019 (layout, members)
class BSPathingLocation {
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;
    bool ResolveNavMeshInfo();
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavMesh) const;

    NiPoint3 Location;   // 0x00
    const BSNavmeshInfo* pNavMesh;   // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;   // 0x18
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
};

// The navmesh info: the links to other navmeshes.  src: PC_PDB_2019 (class key, GetNavMesh); field names reasoned
class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavMesh) const;

    // The id of the navmesh the link leads to, or 0.
    uint32_t GetLinkedNavmeshID(uint16_t ausLink) const
    {
        uint32_t uiID = 0;
        if (ausLink < usConnectionCount) {
            if (pConnections)
                uiID = pConnections[ausLink];
        } else {
            uint16_t usOverlap = ausLink - usConnectionCount;
            if (usOverlap < Overlaps.size)
                uiID = static_cast<const uint32_t*>(Overlaps.QBuffer())[usOverlap];
        }
        return uiID;
    }
    uint16_t GetLinkCount() const { return usConnectionCount + static_cast<uint16_t>(Overlaps.size); }

    uint32_t uiNavmeshID;   // 0x00
    uint32_t unresolved_04;
    void* unresolved_08;
    void* unresolved_10;
    const uint32_t* pConnections;   // 0x18
    BSTArray<uint32_t> Overlaps;   // 0x20
    uint16_t unresolved_38;
    uint16_t usConnectionCount;   // 0x3a
};

// The map of every navmesh info.  src: PC_PDB_2019 (class key); slot names reasoned
class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(uint32_t auiID) = 0;
    virtual BSNavmeshInfo* GetNavmeshInfo(uint32_t auiID) = 0;
};

// src: PC_PDB_2019 (class key, DoAABBsOverlap)
class BSPathing {
public:
    bool DoAABBsOverlap(const NiPoint3& arMin1, const NiPoint3& arMax1, const NiPoint3& arMin2, const NiPoint3& arMax2) const;
};

extern BSPathing* DAT_1458ceb18;
extern BSNavmeshInfoMap* DAT_145a05f90;

// BSTSingletonExplicit<BSNavmeshInfoMap>::QInstance
inline BSNavmeshInfoMap* GetNavmeshInfoMap()
{
    return DAT_145a05f90;
}
extern float CELL_WIDTH_FLOAT;

// BSNavmesh::QNavmeshInfo
const BSNavmeshInfo* BSNavmesh_QNavmeshInfo(const BSNavmesh* apNavmesh);
// the navmesh's parent cell
const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& BSNavmesh_QParentCell(const BSNavmesh* apNavmesh);

namespace {

// src: PC_PDB_2019 0x14076ed30 (the BSTArray instance of 0x14076e5b0)
template <class T>
bool FindNavmeshesForLocation(BSPathingLocation& aLocation, float afRadius, T& arRetNavMeshes, bool abConnected)
{
    // Q14: a named reference to the location, declared before the cell lookup, gives the game's frame (spill and save slots)
    const NiPoint3& rLocation = aLocation.Location;
    TESObjectCELL* pCell = static_cast<const PathingCell*>(aLocation.GetCell().get())->GetCell();
    bool bResult = pCell != nullptr;
    if (bResult) {
        NiPoint3 searchAABBMin;
        searchAABBMin.x = rLocation.x - afRadius;
        searchAABBMin.y = rLocation.y - afRadius;
        searchAABBMin.z = -FLT_MAX;
        NiPoint3 searchAABBMax;
        searchAABBMax.x = rLocation.x + afRadius;
        searchAABBMax.y = rLocation.y + afRadius;
        searchAABBMax.z = FLT_MAX;

        bool bFound;
        if (!abConnected) {
            BSScrapArray<TESObjectCELL*> cells(25);
            if (!pCell->IsInterior()) {
                int icellx;
                int icelly;
                pCell->GetDataXandY(icellx, icelly);
                for (int x = icellx - 1; x < icellx + 2; ++x) {
                    for (int y = icelly - 1; y < icelly + 2; ++y) {
                        NiPoint3 cellmin;
                        cellmin.x = static_cast<float>(x << 12);
                        cellmin.y = static_cast<float>(y << 12);
                        cellmin.z = -FLT_MAX;
                        NiPoint3 cellmax;
                        cellmax.x = CELL_WIDTH_FLOAT + cellmin.x;
                        cellmax.y = CELL_WIDTH_FLOAT + cellmin.y;
                        cellmax.z = FLT_MAX;
                        if (DAT_1458ceb18->DoAABBsOverlap(cellmin, cellmax, searchAABBMin, searchAABBMax))
                            cells.Add(pCell->GetWorldSpace()->GetCellFromCoordinates(static_cast<int16_t>(x), static_cast<int16_t>(y)));
                    }
                }
            } else {
                cells.Add(static_cast<const PathingCell*>(aLocation.GetCell().get())->GetCell());
            }

            bFound = cells.QSize() != 0;
            if (bFound) {
                for (uint32_t i = 0; i < cells.QSize(); ++i) {
                    TESObjectCELL* pNavCell = cells[i];
                    if (pNavCell && pNavCell->GetNavMeshArray()) {
                        for (uint32_t j = 0; j < pNavCell->GetNavMeshArray()->QSize(); ++j) {
                            if (!pNavCell->GetNavMeshArray()->GetNavMeshByIndex(j)->IsDeleted())
                                arRetNavMeshes.Add(pNavCell->GetNavMeshArray()->GetNavMeshPtrByIndex(j));
                        }
                    }
                }
            }
        } else {
            BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
            bFound = aLocation.ResolveNavMeshInfo() && aLocation.GetNavMesh(spmesh) && BSNavmesh_QNavmeshInfo(spmesh.get())
                && arRetNavMeshes.Add(spmesh) != 0xFFFFFFFF;
        }

        bResult = bFound && arRetNavMeshes.QSize() != 0;
        if (bResult) {
            BSTArrayIterator<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > end = arRetNavMeshes.end();
            // Q14: a one-element array keeps the iterator in memory, where the game keeps it
            BSTArrayIterator<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > it[1] = { arRetNavMeshes.begin() };
            for (; it[0] != end; ++it[0]) {
                BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh(*it[0]);
                uint32_t uiLinks = BSNavmesh_QNavmeshInfo(spmesh.get())->GetLinkCount();
                for (uint16_t k = 0; k < uiLinks; ++k) {
                    BSNavmeshInfoMap* pInfoMap = GetNavmeshInfoMap();
                    BSNavmeshInfo* pOtherInfo = pInfoMap->GetNavmeshInfo(BSNavmesh_QNavmeshInfo(spmesh.get())->GetLinkedNavmeshID(k));
                    if (pOtherInfo) {
                        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spotherMesh;
                        if (pOtherInfo->GetNavMesh(spotherMesh) && arRetNavMeshes.GetIndex(spotherMesh) == 0xFFFFFFFF) {
                            TESObjectCELL* pOtherCell = static_cast<const PathingCell*>(BSNavmesh_QParentCell(spotherMesh.get()).get())->GetCell();
                            if (pOtherCell) {
                                if ((pCell->IsInterior() && pOtherCell == pCell)
                                    || (!pCell->IsInterior() && pCell->GetWorldSpace() == (pOtherCell->IsInterior() ? nullptr : pOtherCell->pWorldSpace))) {
                                    NiPoint3 boundsMin;
                                    NiPoint3 boundsMax;
                                    if (spotherMesh->GetBounds(boundsMin, boundsMax)
                                        && DAT_1458ceb18->DoAABBsOverlap(boundsMin, boundsMax, searchAABBMin, searchAABBMax))
                                        arRetNavMeshes.Add(spotherMesh);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return bResult;
}

template bool FindNavmeshesForLocation<BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> >(
    BSPathingLocation& aLocation, float afRadius, BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& arRetNavMeshes,
    bool abConnected);

}
}   // namespace f4m_14076ed30

// @f4 0x140770760
// `anonymous namespace'::ForEachConnectedNavmeshWithinRadiusRecursive<`anonymous namespace'::FetchConnectedNavmeshPtrFunctor<BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArray   pathfind.cpp:1116
namespace f4m_140770770 {
class NiPoint3_140770770 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh_140770770 {
    virtual ~BSNavmesh_140770770();
    volatile long refCount;
};

struct BSNavmeshBounds_140770770 {
    NiPoint3_140770770 minPt;
    NiPoint3_140770770 maxPt;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds_140770770();
    ~BSNavmeshBounds_140770770();
};

struct BSNavmeshInfo_140770770 {
    uint32_t NavMeshID;
    NiPoint3_140770770 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap_140770770 {
    virtual void vf0();
    virtual void vf1();
    virtual const BSNavmeshInfo_140770770* GetNavmeshInfo(uint32_t id);
};

struct BSPathing_140770770;
struct Functor_140770770;

extern "C" {
extern BSNavmeshInfoMap_140770770* DAT_145a05f90;
extern BSPathing_140770770* DAT_1458ceb18;

int FetchConnectedNavmeshPtrFunctor_op_call(Functor_140770770* functor, const BSNavmeshInfo_140770770* info);
void BSNavmeshBounds_ctor(BSNavmeshBounds_140770770* bounds);
void BSNavmeshBounds_dtor(BSNavmeshBounds_140770770* bounds);
bool BSNavmeshInfo_GetBounds(const BSNavmeshInfo_140770770* info, BSNavmeshBounds_140770770* bounds);
bool BSNavmeshInfo_GetNavMesh(const BSNavmeshInfo_140770770* info, BSNavmesh_140770770** outMesh);
bool BSNavmesh_GetBounds(const BSNavmesh_140770770* mesh, NiPoint3_140770770* outMin, NiPoint3_140770770* outMax);
bool BSPathing_DoAABBsOverlap(BSPathing_140770770* pathing, const NiPoint3_140770770* minA, const NiPoint3_140770770* maxA, const NiPoint3_140770770* minB, const NiPoint3_140770770* maxB);
}

inline BSNavmeshBounds_140770770::BSNavmeshBounds_140770770() {
    BSNavmeshBounds_ctor(this);
}

inline BSNavmeshBounds_140770770::~BSNavmeshBounds_140770770() {
    BSNavmeshBounds_dtor(this);
}

struct NavmeshSmartPtr_140770770 {
    BSNavmesh_140770770* ptr;

    NavmeshSmartPtr_140770770() : ptr(0) {}
    ~NavmeshSmartPtr_140770770() {
        BSNavmesh_140770770* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x140770770
bool ForEachConnectedNavmeshWithinRadiusRecursive_140770770(
    const BSNavmeshInfo_140770770* apNavmeshInfo,
    const NiPoint3_140770770& arAABBMin,
    const NiPoint3_140770770& arAABBMax,
    Functor_140770770& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FetchConnectedNavmeshPtrFunctor_op_call(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap_140770770* pMap = DAT_145a05f90;
            const BSNavmeshInfo_140770770* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds_140770770 bounds;
                if (BSNavmeshInfo_GetBounds(pAdj, &bounds)) {
                    if (BSPathing_DoAABBsOverlap(DAT_1458ceb18, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_140770770(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr_140770770 spmesh;
                    if (BSNavmeshInfo_GetNavMesh(pAdj, &spmesh.ptr)) {
                        NiPoint3_140770770 boundsMin;
                        NiPoint3_140770770 boundsMax;
                        if (BSNavmesh_GetBounds(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (BSPathing_DoAABBsOverlap(DAT_1458ceb18, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_140770770(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace f4m_140770770

// @f4 0x1407709b0
// `anonymous namespace'::ForEachConnectedNavmeshWithinRadiusRecursive<`anonymous namespace'::FetchConnectedNavmeshPtrFunctor<BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BS   pathfind.cpp:1116
namespace f4m_1407709c0 {
class NiPoint3_1407709c0 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh_1407709c0 {
    virtual ~BSNavmesh_1407709c0();
    volatile long refCount;
};

struct BSNavmeshBounds_1407709c0 {
    NiPoint3_1407709c0 minPt;
    NiPoint3_1407709c0 maxPt;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds_1407709c0();
    ~BSNavmeshBounds_1407709c0();
};

struct BSNavmeshInfo_1407709c0 {
    uint32_t NavMeshID;
    NiPoint3_1407709c0 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap_1407709c0 {
    virtual void vf0();
    virtual void vf1();
    virtual const BSNavmeshInfo_1407709c0* GetNavmeshInfo(uint32_t id);
};

struct BSPathing_1407709c0;
struct Functor_1407709c0;

extern "C" {
extern BSNavmeshInfoMap_1407709c0* DAT_145a05f90;
extern BSPathing_1407709c0* DAT_1458ceb18;

int FetchConnectedNavmeshPtrFunctor_op_call_2(Functor_1407709c0* functor, const BSNavmeshInfo_1407709c0* info);
void BSNavmeshBounds_ctor(BSNavmeshBounds_1407709c0* bounds);
void BSNavmeshBounds_dtor(BSNavmeshBounds_1407709c0* bounds);
bool BSNavmeshInfo_GetBounds(const BSNavmeshInfo_1407709c0* info, BSNavmeshBounds_1407709c0* bounds);
bool BSNavmeshInfo_GetNavMesh(const BSNavmeshInfo_1407709c0* info, BSNavmesh_1407709c0** outMesh);
bool BSNavmesh_GetBounds(const BSNavmesh_1407709c0* mesh, NiPoint3_1407709c0* outMin, NiPoint3_1407709c0* outMax);
bool BSPathing_DoAABBsOverlap(BSPathing_1407709c0* pathing, const NiPoint3_1407709c0* minA, const NiPoint3_1407709c0* maxA, const NiPoint3_1407709c0* minB, const NiPoint3_1407709c0* maxB);
}

inline BSNavmeshBounds_1407709c0::BSNavmeshBounds_1407709c0() {
    BSNavmeshBounds_ctor(this);
}

inline BSNavmeshBounds_1407709c0::~BSNavmeshBounds_1407709c0() {
    BSNavmeshBounds_dtor(this);
}

struct NavmeshSmartPtr_1407709c0 {
    BSNavmesh_1407709c0* ptr;

    NavmeshSmartPtr_1407709c0() : ptr(0) {}
    ~NavmeshSmartPtr_1407709c0() {
        BSNavmesh_1407709c0* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x1407709c0
bool ForEachConnectedNavmeshWithinRadiusRecursive_1407709c0(
    const BSNavmeshInfo_1407709c0* apNavmeshInfo,
    const NiPoint3_1407709c0& arAABBMin,
    const NiPoint3_1407709c0& arAABBMax,
    Functor_1407709c0& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FetchConnectedNavmeshPtrFunctor_op_call_2(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap_1407709c0* pMap = DAT_145a05f90;
            const BSNavmeshInfo_1407709c0* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds_1407709c0 bounds;
                if (BSNavmeshInfo_GetBounds(pAdj, &bounds)) {
                    if (BSPathing_DoAABBsOverlap(DAT_1458ceb18, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_1407709c0(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr_1407709c0 spmesh;
                    if (BSNavmeshInfo_GetNavMesh(pAdj, &spmesh.ptr)) {
                        NiPoint3_1407709c0 boundsMin;
                        NiPoint3_1407709c0 boundsMax;
                        if (BSNavmesh_GetBounds(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (BSPathing_DoAABBsOverlap(DAT_1458ceb18, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_1407709c0(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace f4m_1407709c0

// @f4 0x140770c00
// `anonymous namespace'::ForEachConnectedNavmeshWithinRadiusRecursive<`anonymous namespace'::FetchConnectedNavmeshinfoFunctor<BSScrapArrayAllocator> >   pathfind.cpp:1116
namespace f4m_140770c10 {
class NiPoint3_140770c10 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh_140770c10 {
    virtual ~BSNavmesh_140770c10();
    volatile long refCount;
};

struct BSNavmeshBounds_140770c10 {
    NiPoint3_140770c10 minPt;
    NiPoint3_140770c10 maxPt;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds_140770c10();
    ~BSNavmeshBounds_140770c10();
};

struct BSNavmeshInfo_140770c10 {
    uint32_t NavMeshID;
    NiPoint3_140770c10 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap_140770c10 {
    virtual void vf0();
    virtual void vf1();
    virtual const BSNavmeshInfo_140770c10* GetNavmeshInfo(uint32_t id);
};

struct BSPathing_140770c10;
struct Functor_140770c10;

extern "C" {
extern BSNavmeshInfoMap_140770c10* DAT_145a05f90;
extern BSPathing_140770c10* DAT_1458ceb18;

int FetchConnectedNavmeshinfoFunctor_op_call(Functor_140770c10* functor, const BSNavmeshInfo_140770c10* info);
void BSNavmeshBounds_ctor(BSNavmeshBounds_140770c10* bounds);
void BSNavmeshBounds_dtor(BSNavmeshBounds_140770c10* bounds);
bool BSNavmeshInfo_GetBounds(const BSNavmeshInfo_140770c10* info, BSNavmeshBounds_140770c10* bounds);
bool BSNavmeshInfo_GetNavMesh(const BSNavmeshInfo_140770c10* info, BSNavmesh_140770c10** outMesh);
bool BSNavmesh_GetBounds(const BSNavmesh_140770c10* mesh, NiPoint3_140770c10* outMin, NiPoint3_140770c10* outMax);
bool BSPathing_DoAABBsOverlap(BSPathing_140770c10* pathing, const NiPoint3_140770c10* minA, const NiPoint3_140770c10* maxA, const NiPoint3_140770c10* minB, const NiPoint3_140770c10* maxB);
}

inline BSNavmeshBounds_140770c10::BSNavmeshBounds_140770c10() {
    BSNavmeshBounds_ctor(this);
}

inline BSNavmeshBounds_140770c10::~BSNavmeshBounds_140770c10() {
    BSNavmeshBounds_dtor(this);
}

struct NavmeshSmartPtr_140770c10 {
    BSNavmesh_140770c10* ptr;

    NavmeshSmartPtr_140770c10() : ptr(0) {}
    ~NavmeshSmartPtr_140770c10() {
        BSNavmesh_140770c10* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x140770c10
bool ForEachConnectedNavmeshWithinRadiusRecursive_140770c10(
    const BSNavmeshInfo_140770c10* apNavmeshInfo,
    const NiPoint3_140770c10& arAABBMin,
    const NiPoint3_140770c10& arAABBMax,
    Functor_140770c10& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FetchConnectedNavmeshinfoFunctor_op_call(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap_140770c10* pMap = DAT_145a05f90;
            const BSNavmeshInfo_140770c10* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds_140770c10 bounds;
                if (BSNavmeshInfo_GetBounds(pAdj, &bounds)) {
                    if (BSPathing_DoAABBsOverlap(DAT_1458ceb18, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_140770c10(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr_140770c10 spmesh;
                    if (BSNavmeshInfo_GetNavMesh(pAdj, &spmesh.ptr)) {
                        NiPoint3_140770c10 boundsMin;
                        NiPoint3_140770c10 boundsMax;
                        if (BSNavmesh_GetBounds(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (BSPathing_DoAABBsOverlap(DAT_1458ceb18, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_140770c10(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace f4m_140770c10

// @f4 0x140770e50
// `anonymous namespace'::ForEachConnectedNavmeshWithinRadiusRecursive<`anonymous namespace'::FetchConnectedNavmeshinfoFunctor<BSTArrayHeapAllocator> >   pathfind.cpp:1116
namespace f4m_140770e60 {
class NiPoint3_140770e60 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh_140770e60 {
    virtual ~BSNavmesh_140770e60();
    volatile long refCount;
};

struct BSNavmeshBounds_140770e60 {
    NiPoint3_140770e60 minPt;
    NiPoint3_140770e60 maxPt;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds_140770e60();
    ~BSNavmeshBounds_140770e60();
};

struct BSNavmeshInfo_140770e60 {
    uint32_t NavMeshID;
    NiPoint3_140770e60 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap_140770e60 {
    virtual void vf0();
    virtual void vf1();
    virtual const BSNavmeshInfo_140770e60* GetNavmeshInfo(uint32_t id);
};

struct BSPathing_140770e60;
struct Functor_140770e60;

extern "C" {
extern BSNavmeshInfoMap_140770e60* DAT_145a05f90;
extern BSPathing_140770e60* DAT_1458ceb18;

int FetchConnectedNavmeshinfoFunctor_op_call_2(Functor_140770e60* functor, const BSNavmeshInfo_140770e60* info);
void BSNavmeshBounds_ctor(BSNavmeshBounds_140770e60* bounds);
void BSNavmeshBounds_dtor(BSNavmeshBounds_140770e60* bounds);
bool BSNavmeshInfo_GetBounds(const BSNavmeshInfo_140770e60* info, BSNavmeshBounds_140770e60* bounds);
bool BSNavmeshInfo_GetNavMesh(const BSNavmeshInfo_140770e60* info, BSNavmesh_140770e60** outMesh);
bool BSNavmesh_GetBounds(const BSNavmesh_140770e60* mesh, NiPoint3_140770e60* outMin, NiPoint3_140770e60* outMax);
bool BSPathing_DoAABBsOverlap(BSPathing_140770e60* pathing, const NiPoint3_140770e60* minA, const NiPoint3_140770e60* maxA, const NiPoint3_140770e60* minB, const NiPoint3_140770e60* maxB);
}

inline BSNavmeshBounds_140770e60::BSNavmeshBounds_140770e60() {
    BSNavmeshBounds_ctor(this);
}

inline BSNavmeshBounds_140770e60::~BSNavmeshBounds_140770e60() {
    BSNavmeshBounds_dtor(this);
}

struct NavmeshSmartPtr_140770e60 {
    BSNavmesh_140770e60* ptr;

    NavmeshSmartPtr_140770e60() : ptr(0) {}
    ~NavmeshSmartPtr_140770e60() {
        BSNavmesh_140770e60* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x140770e60
bool ForEachConnectedNavmeshWithinRadiusRecursive_140770e60(
    const BSNavmeshInfo_140770e60* apNavmeshInfo,
    const NiPoint3_140770e60& arAABBMin,
    const NiPoint3_140770e60& arAABBMax,
    Functor_140770e60& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FetchConnectedNavmeshinfoFunctor_op_call_2(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap_140770e60* pMap = DAT_145a05f90;
            const BSNavmeshInfo_140770e60* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds_140770e60 bounds;
                if (BSNavmeshInfo_GetBounds(pAdj, &bounds)) {
                    if (BSPathing_DoAABBsOverlap(DAT_1458ceb18, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_140770e60(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr_140770e60 spmesh;
                    if (BSNavmeshInfo_GetNavMesh(pAdj, &spmesh.ptr)) {
                        NiPoint3_140770e60 boundsMin;
                        NiPoint3_140770e60 boundsMax;
                        if (BSNavmesh_GetBounds(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (BSPathing_DoAABBsOverlap(DAT_1458ceb18, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_140770e60(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace f4m_140770e60

// @f4 0x140771410
// NavMeshArray::ForEachNonDeleted<`anonymous namespace'::FetchNavmeshInfo<BSScrapArrayAllocator> >   navmesharray.h:149
namespace f4m_140771420 {
// The engine's reader/writer lock.  src: f4decomp_symbols.json (BSReadWriteLock::LockForRead, UnlockRead)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

// NavMeshArray::ArrayAccessLock.  src: PC_PDB_2019 (NavMeshArray static member)
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class BSNavmeshInfo;
class BSNavmesh;

// BSNavmesh::QNavmeshInfo.  src: PC_PDB_2019 0x1424acdf0
BSNavmeshInfo* BSNavmesh_QNavmeshInfo(const BSNavmesh* navmesh);

// The shared navmesh base: vtable, then the intrusive reference count.  src: PC_PDB_2019 0x1424acdf0
class BSNavmesh {
public:
    virtual ~BSNavmesh();


    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRef()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&refCount))) {
            delete this;
        }
    }

    uint32_t refCount;
};

// A navmesh form: the form header, then the BSNavmesh at 0x28.
class Unknown140771420Form {
public:
    virtual ~Unknown140771420Form();

    void* unk08;
    uint32_t formFlags;
    uint32_t unk14;
    void* unk18;
    void* unk20;
};

class NavMesh : public Unknown140771420Form, public BSNavmesh {
public:
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};

// A smart pointer on the navmesh's intrusive count.
template <class T>
class Unknown140771420Ptr {
public:
    template <class U>
    Unknown140771420Ptr(const Unknown140771420Ptr<U>& other) : object(other.object)
    {
        if (other.object) {
            other.object->IncRef();
        }
    }
    ~Unknown140771420Ptr()
    {
        T* held = object;
        if (held) {
            held->DecRef();
        }
    }
    T* operator->() const { return object; }

    T* object;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140771420Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<BSNavmeshInfo*>.
class Unknown140771420InfoArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(BSNavmeshInfo* info)
    {
        Unknown140771420Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSNavmeshInfo*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSNavmeshInfo**>(data) + index) BSNavmeshInfo*(info);
        }
    }
};

// Collects the navmesh info of every navmesh it is given.
struct Unknown140771420Fetch {
    void operator()(const Unknown140771420Ptr<BSNavmesh>& navmesh) { infos->Add(BSNavmesh_QNavmeshInfo(navmesh.object)); }

    Unknown140771420InfoArray* infos;
};

// A position in the array.
template <class T>
class Unknown140771420Iterator {
public:
    explicit Unknown140771420Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140771420Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140771420Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of smart pointers to navmeshes on the heap allocator.
class Unknown140771420Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140771420Ptr<NavMesh> Item;

    Unknown140771420Iterator<Item> begin()
    {
        Item* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Item*>(data);
        }
        return Unknown140771420Iterator<Item>(first);
    }
    Unknown140771420Iterator<Item> end()
    {
        Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Item*>(data) + size;
        }
        return Unknown140771420Iterator<Item>(last);
    }
};

// Every navmesh form, under a reader/writer lock.  src: PC_PDB_2019 0x140771420
class NavMeshArray {
public:
    void NavMeshArray_ForEachNonDeleted(Unknown140771420Fetch& arFunctor);

    Unknown140771420Array NavMeshes;
};

// Hands every navmesh that is not deleted to the functor, holding the array lock for reading.
// src: PC_PDB_2019 0x140771420
void NavMeshArray::NavMeshArray_ForEachNonDeleted(Unknown140771420Fetch& arFunctor)
{
    NavMeshArray_ArrayAccessLock.LockForRead();
    for (auto& navmesh : NavMeshes) {
        if (!navmesh->IsDeleted()) {
            arFunctor(navmesh);
        }
    }
    NavMeshArray_ArrayAccessLock.UnlockRead();
}
}   // namespace f4m_140771420

// @f4 0x140771560
// NavMeshArray::ForEachNonDeleted<`anonymous namespace'::FetchNavmeshInfo<BSTArrayHeapAllocator> >   navmesharray.h:149
namespace f4m_140771570 {
// The engine's reader/writer lock.  src: f4decomp_symbols.json (BSReadWriteLock::LockForRead, UnlockRead)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

// NavMeshArray::ArrayAccessLock.  src: PC_PDB_2019 (NavMeshArray static member)
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class BSNavmeshInfo;
class BSNavmesh;

// BSNavmesh::QNavmeshInfo.  src: PC_PDB_2019 0x1424acdf0
BSNavmeshInfo* BSNavmesh_QNavmeshInfo(const BSNavmesh* navmesh);

// The shared navmesh base: vtable, then the intrusive reference count.  src: PC_PDB_2019 0x1424acdf0
class BSNavmesh {
public:
    virtual ~BSNavmesh();


    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRef()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&refCount))) {
            delete this;
        }
    }

    uint32_t refCount;
};

// A navmesh form: the form header, then the BSNavmesh at 0x28.
class Unknown140771570Form {
public:
    virtual ~Unknown140771570Form();

    void* unk08;
    uint32_t formFlags;
    uint32_t unk14;
    void* unk18;
    void* unk20;
};

class NavMesh : public Unknown140771570Form, public BSNavmesh {
public:
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};

// A smart pointer on the navmesh's intrusive count.
template <class T>
class Unknown140771570Ptr {
public:
    template <class U>
    Unknown140771570Ptr(const Unknown140771570Ptr<U>& other) : object(other.object)
    {
        if (other.object) {
            other.object->IncRef();
        }
    }
    ~Unknown140771570Ptr()
    {
        T* held = object;
        if (held) {
            held->DecRef();
        }
    }
    T* operator->() const { return object; }

    T* object;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140771570Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BSNavmeshInfo*>.
class Unknown140771570InfoArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(BSNavmeshInfo* info)
    {
        Unknown140771570Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSNavmeshInfo*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSNavmeshInfo**>(data) + index) BSNavmeshInfo*(info);
        }
    }
};

// Collects the navmesh info of every navmesh it is given.
struct Unknown140771570Fetch {
    void operator()(const Unknown140771570Ptr<BSNavmesh>& navmesh) { infos->Add(BSNavmesh_QNavmeshInfo(navmesh.object)); }

    Unknown140771570InfoArray* infos;
};

// A position in the array.
template <class T>
class Unknown140771570Iterator {
public:
    explicit Unknown140771570Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140771570Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140771570Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of smart pointers to navmeshes on the heap allocator.
class Unknown140771570Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140771570Ptr<NavMesh> Item;

    Unknown140771570Iterator<Item> begin()
    {
        Item* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Item*>(data);
        }
        return Unknown140771570Iterator<Item>(first);
    }
    Unknown140771570Iterator<Item> end()
    {
        Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Item*>(data) + size;
        }
        return Unknown140771570Iterator<Item>(last);
    }
};

// Every navmesh form, under a reader/writer lock.  src: PC_PDB_2019 0x140771570
class NavMeshArray {
public:
    void NavMeshArray_ForEachNonDeleted_2(Unknown140771570Fetch& arFunctor);

    Unknown140771570Array NavMeshes;
};

// Hands every navmesh that is not deleted to the functor, holding the array lock for reading.
// src: PC_PDB_2019 0x140771570
void NavMeshArray::NavMeshArray_ForEachNonDeleted_2(Unknown140771570Fetch& arFunctor)
{
    NavMeshArray_ArrayAccessLock.LockForRead();
    for (auto& navmesh : NavMeshes) {
        if (!navmesh->IsDeleted()) {
            arFunctor(navmesh);
        }
    }
    NavMeshArray_ArrayAccessLock.UnlockRead();
}
}   // namespace f4m_140771570

// @f4 0x1407716b0
// NavMeshArray::ForEachNonDeleted<`anonymous namespace'::FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> > >   navmesharray.h:149
namespace f4m_1407716c0 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}

// The lock that guards the loaded navmeshes.
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount)); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager<U>::Acquire(arOther.pPtr);
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSNavmesh: virtual destructor, then the intrusive count at 0x08)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
};

// src: PC_PDB_2019 (TESChildCell)
class TESChildCell
{
public:
    virtual ~TESChildCell();
};

// src: PC_PDB_2019 (NavMesh: TESForm, TESChildCell at 0x20, BSNavmesh at 0x28)
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

typedef BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator> NavMeshPtrArray;
typedef BSTArray<BSTSmartPointer<BSNavmesh>, BSTArrayHeapAllocator> BSNavmeshPtrArray;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapAllocatorFunctor
{
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArray::Add for an array of smart pointers.
template <class T>
inline uint32_t AddItem(BSTArray<T, BSTArrayHeapAllocator>& arArray, const T& arItem)
{
    HeapAllocatorFunctor kFunctor;
    kFunctor.vtable = DAT_142c4a948;
    kFunctor.allocator = &arArray;
    uint32_t uiCapacity = arArray.capacity;
    uint32_t uiIndex = arArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), uiCapacity, sizeof(T));
    kFunctor.vtable = DAT_142c496c8;
    if (uiIndex != 0xffffffff)
        ::new (&static_cast<T*>(arArray.data)[uiIndex]) T(arItem);
    return uiIndex;
}

// src: PC_PDB_2019 (BSTArrayConstIterator<T>)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    const T* pCurrent;
};

// src: PC_PDB_2019 (BSTArrayIterator<T>)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

template <class T>
inline BSTArrayIterator<T> BeginOf(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data));
}

template <class T>
inline BSTArrayIterator<T> EndOf(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data) + arArray.size);
}

// BSTArray::ForEach.
template <class T, class F>
inline BSContainer::ForEachResult ForEachItem(BSTArray<T, BSTArrayHeapAllocator>& arArray, F& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::CONTINUE;
    for (BSTArrayIterator<T> kIter = BeginOf(arArray), kEnd = EndOf(arArray); kIter != kEnd; ++kIter)
    {
        eResult = arFunctor(*kIter);
        if (eResult != BSContainer::CONTINUE)
            break;
    }
    return eResult;
}

// Collects the navmeshes into an array of smart pointers.
template <class Array>
struct FetchNavmeshPtr
{
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh>& aspNavmesh)
    {
        AddItem(rArray, aspNavmesh);
        return BSContainer::CONTINUE;
    }

    Array& rArray;
};

class NavMeshArray
{
public:
    // Passes each navmesh that is not deleted on to the functor.
    template <class F>
    struct NonDeletedWrapper
    {
        NonDeletedWrapper(F& arFunctor) : rFunctor(arFunctor) {}
        BSContainer::ForEachResult operator()(BSTSmartPointer<NavMesh>& aspNavMesh)
        {
            if (!aspNavMesh->IsDeleted())
                return rFunctor(aspNavMesh);
            return BSContainer::CONTINUE;
        }

        F& rFunctor;
    };

    void NavMeshArray_ForEachNonDeleted_3(FetchNavmeshPtr<BSNavmeshPtrArray>& arFunctor);

    NavMeshPtrArray NavMeshes;   // 0x00
};

// NavMeshArray::ForEachNonDeleted<FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh>>>>  // src: PC_PDB_2019 0x1407716c0
void NavMeshArray::NavMeshArray_ForEachNonDeleted_3(FetchNavmeshPtr<BSNavmeshPtrArray>& arFunctor)
{
    NavMeshArray_ArrayAccessLock.LockForRead();
    NonDeletedWrapper<FetchNavmeshPtr<BSNavmeshPtrArray> > kWrapper(arFunctor);
    ForEachItem(NavMeshes, kWrapper);
    NavMeshArray_ArrayAccessLock.UnlockRead();
}
}   // namespace f4m_1407716c0

// @f4 0x140773340
// `anonymous namespace'::FetchConnectedNavmeshPtrFunctor<BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> > >::operator()   pathfind.cpp:1068
namespace f4m_140773350 {
class ScrapHeap;
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BSNavmesh:public BSIntrusiveRefCounted {public:virtual ~BSNavmesh();};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy>class BSTSmartPointer {
public:T* pPtr;
 BSTSmartPointer():pPtr(0){}
 BSTSmartPointer(const BSTSmartPointer& other):pPtr(other.pPtr){if(other.pPtr)_InterlockedIncrement(reinterpret_cast<long*>(&other.pPtr->uiRefCount));}
 ~BSTSmartPointer(){T* object=pPtr;if(object&&_InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount))==0)delete object;}
 bool operator==(const BSTSmartPointer& other)const{return pPtr==other.pPtr;}
};
template<class T,class Allocator>class BSTArray:public Allocator,public BSTArrayBase {
public:
 T& operator[](unsigned int index)const{return static_cast<T*>(this->data)[index];}
 unsigned int Find(const T& value)const {
  unsigned int found=~0u;
  for(unsigned int index=0;index<this->size&&found==~0u;++index)if((*this)[index]==value)found=index;
  return found;
 }
 unsigned int Add(const T& value) {
  BSTArrayAllocatorFunctor<Allocator> allocator(this);
  unsigned int index=AddUninitialized(allocator,this->capacity,sizeof(T));
  if(index!=~0u)new(static_cast<T*>(this->data)+index)T(value);
  return index;
 }
};
template<class T>class BSScrapArray:public BSTArray<T,BSScrapArrayAllocator> {};
class BSPathingDoor;class BSPathingCell;class BSCompressedNavmeshBounds;
class BSNavmeshInfo {
public:
 unsigned int NavMeshID;NiPoint3 ApproxLocation;
 BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
 unsigned int* pAdjacentMeshesA;
 BSTArray<unsigned int,BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
 unsigned short usConnectedDoorCount,usAdjacentMeshCount;float fPreferredPercent;
 BSNavmesh* pNavMesh;BSCompressedNavmeshBounds* pBounds;
 BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount> spCell;
 unsigned short usPreferredStartIndex;unsigned char uiFlags;
 bool GetNavMesh(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>&)const;
};
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
namespace {
 template<class Array>struct FetchConnectedNavmeshPtrFunctor {Array& rArray;BSContainer::ForEachResult operator()(const BSNavmeshInfo& arInfo);};
 typedef BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> > NavmeshArray;
 // src: PC_PDB_2019 0x140773350
 template<>BSContainer::ForEachResult FetchConnectedNavmeshPtrFunctor<NavmeshArray>::operator()(const BSNavmeshInfo& arInfo) {
  BSContainer::ForEachResult result=BSContainer::kStop;
  BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> spmesh;
  if(arInfo.GetNavMesh(spmesh)&&rArray.Find(spmesh)==~0u) {
   rArray.Add(spmesh);
   result=BSContainer::kContinue;
  }
  return result;
 }
}
}   // namespace f4m_140773350

// @f4 0x140773440
// `anonymous namespace'::FetchConnectedNavmeshPtrFunctor<BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> >::operator()   pathfind.cpp:1068
namespace f4m_140773450 {
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BSNavmesh:public BSIntrusiveRefCounted {public:virtual ~BSNavmesh();};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy>class BSTSmartPointer {
public:T* pPtr;
 BSTSmartPointer():pPtr(0){}
 BSTSmartPointer(const BSTSmartPointer& other):pPtr(other.pPtr){if(other.pPtr)_InterlockedIncrement(reinterpret_cast<long*>(&other.pPtr->uiRefCount));}
 ~BSTSmartPointer(){T* object=pPtr;if(object&&_InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount))==0)delete object;}
 bool operator==(const BSTSmartPointer& other)const{return pPtr==other.pPtr;}
};
template<class T,class Allocator>class BSTArray:public Allocator,public BSTArrayBase {
public:
 T& operator[](unsigned int index)const{return static_cast<T*>(this->data)[index];}
 unsigned int Find(const T& value)const {
  unsigned int found=~0u;
  for(unsigned int index=0;index<this->size&&found==~0u;++index)if((*this)[index]==value)found=index;
  return found;
 }
 unsigned int Add(const T& value) {
  BSTArrayAllocatorFunctor<Allocator> allocator(this);
  unsigned int index=AddUninitialized(allocator,this->capacity,sizeof(T));
  if(index!=~0u)new(static_cast<T*>(this->data)+index)T(value);
  return index;
 }
};
class BSPathingDoor;class BSPathingCell;class BSCompressedNavmeshBounds;
class BSNavmeshInfo {
public:
 unsigned int NavMeshID;NiPoint3 ApproxLocation;
 BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
 unsigned int* pAdjacentMeshesA;
 BSTArray<unsigned int,BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
 unsigned short usConnectedDoorCount,usAdjacentMeshCount;float fPreferredPercent;
 BSNavmesh* pNavMesh;BSCompressedNavmeshBounds* pBounds;
 BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount> spCell;
 unsigned short usPreferredStartIndex;unsigned char uiFlags;
 bool GetNavMesh(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>&)const;
};
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
namespace {
 template<class Array>struct FetchConnectedNavmeshPtrFunctor {Array& rArray;BSContainer::ForEachResult operator()(const BSNavmeshInfo& arInfo);};
 typedef BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> NavmeshArray;
 // src: PC_PDB_2019 0x140773450
 template<>BSContainer::ForEachResult FetchConnectedNavmeshPtrFunctor<NavmeshArray>::operator()(const BSNavmeshInfo& arInfo) {
  BSContainer::ForEachResult result=BSContainer::kStop;
  BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> spmesh;
  if(arInfo.GetNavMesh(spmesh)&&rArray.Find(spmesh)==~0u) {
   rArray.Add(spmesh);
   result=BSContainer::kContinue;
  }
  return result;
 }
}
}   // namespace f4m_140773450

// @f4 0x140773530
// `anonymous namespace'::FetchConnectedNavmeshPtrFunctor<BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32> >::operator()   pathfind.cpp:1068
namespace f4m_140773540 {
namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            Manager::Acquire(other.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }

    T* pPtr;
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;
};

class BSPathingDoor;
class BSPathingCell;
class BSCompressedNavmeshBounds;

template <class T, class Allocator>
class BSTArray;
class BSTArrayHeapAllocator;

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavMesh) const;

    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    uint64_t AdjacentDynamicMeshesA[3];
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};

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

    void Add(const T& arValue)
    {
        void* pMem = Reserve();
        if (pMem)
            new (pMem) T(arValue);
    }

private:
    void* Reserve();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

template <class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T& arLeft, const U& arRight) const { return arLeft.pPtr == arRight.pPtr; }
};

template <class T, class Functor, class Alloc, class U, int N>
unsigned int Find(const BSTObjectArena<T, Alloc, N>& arArena, const U& arItem, const Functor& arFunctor)
{
    unsigned int index = 0;
    for (typename BSTObjectArena<T, Alloc, N>::const_iterator it = arArena.begin(), itEnd = arArena.end(); it != itEnd; ++it) {
        if (arFunctor(*it, arItem))
            return index;
        ++index;
    }
    return 0xffffffff;
}

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;

namespace {
template <class Collection>
struct FetchConnectedNavmeshPtrFunctor {
    BSContainer::ForEachResult operator()(const BSNavmeshInfo& arInfo);

    Collection& rCollection;
};
}

// src: PC_PDB_2019 0x140773540
template <>
BSContainer::ForEachResult FetchConnectedNavmeshPtrFunctor<NavmeshArena>::operator()(const BSNavmeshInfo& arInfo)
{
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
    BSContainer::ForEachResult result = BSContainer::kStop;
    if (arInfo.GetNavMesh(spmesh) && Find(rCollection, spmesh, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>()) == 0xffffffff) {
        rCollection.Add(spmesh);
        result = BSContainer::kContinue;
    }
    return result;
}
}   // namespace f4m_140773540

// @f4 0x140773a40
// NavMeshArray::NonDeletedWrapper<`anonymous namespace'::FetchNavmeshInfo<BSTArrayHeapAllocator> >::operator()   navmesharray.h:127
namespace f4m_140773a50 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = static_cast<T*>(this->data) + uiIndex;
            if (pSlot)
                new (pSlot) T(aItem);
        }
        return uiIndex;
    }
};

struct BSNavmeshInfo;
class BSNavmesh;
BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh* pNavmesh);

class BSIntrusiveRefCounted {
public:
    long uiRefCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }
};

class TESForm {
public:
    virtual ~TESForm();
    uint64_t uiUnknown08;      // meaning unknown
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint64_t uiUnknown18;      // meaning unknown

    bool IsDeleted() const { return (uiFormFlags >> 5) & 1; }
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            aOther.pPtr->IncRefCount();
    }
    T* operator->() const { return pPtr; }
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRefCount();
    }
    T* pPtr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace {
template <class Allocator>
struct FetchNavmeshInfo {
    BSTArray<BSNavmeshInfo*, Allocator>& rInfos;
};
}

namespace NavMeshArray {
template <class Functor>
struct NonDeletedWrapper {
    BSContainer::ForEachResult operator()(BSTSmartPointer<NavMesh>& aspNavmesh);
    Functor& rFunctor;
};
}

// src: PC_PDB_2019 0x140773a50
template <>
BSContainer::ForEachResult NavMeshArray::NonDeletedWrapper<FetchNavmeshInfo<BSTArrayHeapAllocator> >::operator()(BSTSmartPointer<NavMesh>& aspNavmesh)
{
    if (!aspNavmesh.pPtr->IsDeleted()) {
        BSTSmartPointer<BSNavmesh> spNavmesh(aspNavmesh);
        FetchNavmeshInfo<BSTArrayHeapAllocator>& rInfo = rFunctor;
        BSNavmeshInfo* pInfo = BSNavmesh_QNavmeshInfo(spNavmesh.pPtr);
        rInfo.rInfos.Add(pInfo);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140773a50

// @f4 0x140773b10
// NavMeshArray::NonDeletedWrapper<`anonymous namespace'::FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> > >::operator()   navmesharray.h:127
namespace f4m_140773b20 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140773b20Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSContainer::ForEachResult
enum Unknown140773b20Result {
    kStop = 0,
    kContinue = 1
};

// The base of every game form.  src: PC_PDB_2019 TESForm (layout)
class Unknown140773b20Form {
public:
    virtual ~Unknown140773b20Form();

    bool GetDeleted() const { return (iFormFlags >> 5) & 1; }

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// TESChildCell.  src: PC_PDB_2019 NavMesh (bases)
class Unknown140773b20ChildCell {
public:
    virtual ~Unknown140773b20ChildCell();
};

// BSNavmesh, reference-counted with its count at 0x08.  src: PC_PDB_2019 NavMesh (bases)
class Unknown140773b20Navmesh {
public:
    virtual ~Unknown140773b20Navmesh();

    uint32_t refCount;
};

// NavMesh.  src: PC_PDB_2019 NavMesh (layout)
class Unknown140773b20NavMesh : public Unknown140773b20Form, public Unknown140773b20ChildCell, public Unknown140773b20Navmesh {
};

class Unknown140773b20NavMeshPtr;

// BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>.
class Unknown140773b20NavmeshPtr {
public:
    explicit Unknown140773b20NavmeshPtr(const Unknown140773b20NavMeshPtr& other);
    Unknown140773b20NavmeshPtr(const Unknown140773b20NavmeshPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    ~Unknown140773b20NavmeshPtr()
    {
        if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
            delete object;
        }
    }

    Unknown140773b20Navmesh* object;
};

// BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>.
class Unknown140773b20NavMeshPtr {
public:
    Unknown140773b20NavMesh* get() const { return object; }

    Unknown140773b20NavMesh* object;
};

inline Unknown140773b20NavmeshPtr::Unknown140773b20NavmeshPtr(const Unknown140773b20NavMeshPtr& other) : object(other.get())
{
    if (other.get()) {
        _InterlockedIncrement(reinterpret_cast<long*>(&other.get()->refCount));
    }
}

// A BSTArray<BSTSmartPointer<BSNavmesh>, BSTArrayHeapAllocator>.
class Unknown140773b20Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown140773b20NavmeshPtr& item)
    {
        Unknown140773b20Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140773b20NavmeshPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140773b20NavmeshPtr*>(data) + index) Unknown140773b20NavmeshPtr(item);
        }
    }
};

// `anonymous namespace'::FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh> > >: the array the navmeshes go to.
struct Unknown140773b20Fetch {

    Unknown140773b20Array* array;
};

// NavMeshArray::NonDeletedWrapper<FetchNavmeshPtr<...> >.  src: PC_PDB_2019 0x140773b20
struct Unknown140773b20Wrapper {
    // NonDeletedWrapper::operator()  src: PC_PDB_2019 0x140773b20
    Unknown140773b20Result NavMeshArray_NonDeletedWrapper_op_call(Unknown140773b20NavMeshPtr& aspNavmesh);

    const Unknown140773b20Fetch& functor;
};

// Adds the navmesh to the fetch functor's array unless it is deleted.
Unknown140773b20Result Unknown140773b20Wrapper::NavMeshArray_NonDeletedWrapper_op_call(Unknown140773b20NavMeshPtr& aspNavmesh)
{
    if (!aspNavmesh.get()->GetDeleted()) {
        Unknown140773b20NavmeshPtr item(aspNavmesh);
        functor.array->Add(item);
    }
    return kContinue;
}
}   // namespace f4m_140773b20

// @f4 0x140773be0
// NavMeshArray::NonDeletedWrapper<`anonymous namespace'::FetchNavmeshPtr<BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32> > >::operator()   navmesharray.h:127
namespace f4m_140773bf0 {
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class Y>
    BSTSmartPointer(Y* const& apObject) : pObject(apObject)
    {
        if (apObject) {
            RefManager<Y>::Acquire(apObject);
        }
    }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pObject(arPointer.pObject)
    {
        if (pObject) {
            RefManager<T>::Acquire(pObject);
        }
    }
    ~BSTSmartPointer()
    {
        if (pObject) {
            RefManager<T>::Release(pObject);
        }
    }

    T* pObject;
};

struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, uint32_t PAGE_SIZE>
class BSTObjectArena
{
public:
    void Add(const T& aItem) { new (Reserve()) T(aItem); }

private:
    void* Reserve();
};

class TESForm
{
public:
    virtual ~TESForm();

    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;  // 10
    uint32_t formID;     // 14
    char pad18[0x8];
};

class TESChildCell
{
public:
    virtual ~TESChildCell();
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
};

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;

struct NavmeshCollector
{
    NavmeshArena*& arena;
};

int NavMeshArray_NonDeletedWrapper_op_call_2(NavmeshCollector& collector, NavMesh* const& navmesh)
{
    if (!navmesh->IsDeleted()) {
        collector.arena->Add(BSTSmartPointer<BSNavmesh>(navmesh));
    }
    return 1;
}
}   // namespace f4m_140773bf0

// @f4 0x140773c60
// NavMeshArray::NonDeletedWrapper<`anonymous namespace'::FetchNavmeshPtrIntoScrapMap>::operator()   navmesharray.h:127
namespace f4m_140773c70 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRefCount(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRefCount() == 0)
            delete apObject;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            RefCountPolicy::Acquire(pPtr);
    }
    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y, RefCountPolicy>& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            RefCountPolicy::Acquire(other.pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCountPolicy::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                RefCountPolicy::Acquire(object);
            pPtr = object;
            if (previous)
                RefCountPolicy::Release(previous);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual unsigned int GetID() const;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        new (&entry.second) V(value);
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
class BSTScatterTableScrapAllocator {
public:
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

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140771a60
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

    __forceinline void SetAt(typename Kernel::Key key, const typename Kernel::Value& value)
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
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMap<K, V, BSTDefaultScatterTable> {
public:
    void SetAt(K key, const V& value) { this->table.SetAt(key, value); }
};

namespace {
struct FetchNavmeshPtrIntoScrapMap {
    __forceinline BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh>& aspNavmesh)
    {
        rMap.SetAt(aspNavmesh->GetID(), aspNavmesh);
        return BSContainer::kContinue;
    }

    BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& rMap;
};
}

class NavMeshArray {
public:
    template <class Functor>
    struct NonDeletedWrapper {
        BSContainer::ForEachResult operator()(BSTSmartPointer<NavMesh>& aspNavmesh);

        Functor& rFunctor;
    };
};

// src: PC_PDB_2019 0x140773c70
template <>
BSContainer::ForEachResult NavMeshArray::NonDeletedWrapper<FetchNavmeshPtrIntoScrapMap>::operator()(BSTSmartPointer<NavMesh>& aspNavmesh)
{
    if (!aspNavmesh->IsDeleted())
        rFunctor(aspNavmesh);
    return BSContainer::kContinue;
}
}   // namespace f4m_140773c70
