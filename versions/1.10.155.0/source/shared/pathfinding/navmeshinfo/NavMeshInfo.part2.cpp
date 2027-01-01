#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <algorithm>

// @f4 0x14074c1e0
// NavMeshInfo::CopyTo   navmeshinfo.cpp:241
namespace f4m_14074c1f0 {
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
  void Deallocate(void *, bool);
  void MemoryManager_UpdateInitState(unsigned *);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  return DAT_1438cc980;
}
inline void *operator new[](size_t size) {
  return GetMemoryManager().Allocate(size, 0, false);
}
inline void operator delete[](void *p) {
  GetMemoryManager().Deallocate(p, false);
}

struct BSIntrusiveRefCounted {
  volatile long refCount;
  long DecRef() { return _InterlockedDecrement(&refCount); }
  void IncRef() { _InterlockedIncrement(&refCount); }
};
struct BSPathingDoor : BSIntrusiveRefCounted {
  virtual ~BSPathingDoor();
};
struct BSPathingCell : BSIntrusiveRefCounted {
  virtual ~BSPathingCell();
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  static void Release(T *p) {
    if (p && !p->DecRef())
      delete p;
  }
  ~BSTSmartPointer() { Release(ptr); }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (rhs.ptr != ptr) {
      T *old = ptr;
      T *value = rhs.ptr;
      if (value)
        value->IncRef();
      ptr = value;
      Release(old);
    }
    return *this;
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &pt) {
    x = pt.x;
    y = pt.y;
    z = pt.z;
    return *this;
  }
};
class BSCompressedNavmeshBounds {
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  void *pTriangles;
  void *pVertices;
  unsigned char uiNumTriangles, uiNumVertices;

public:
  BSCompressedNavmeshBounds *BSCompressedNavmeshBounds_ctor();
  void BSCompressedNavmeshBounds_dtor();
  void BSCompressedNavmeshBounds_CopyTo(BSCompressedNavmeshBounds *) const;
  ~BSCompressedNavmeshBounds() { BSCompressedNavmeshBounds_dtor(); }
  static void *operator new(size_t n) {
    return GetMemoryManager().Allocate(n, 0, false);
  }
  static void operator delete(void *p) {
    GetMemoryManager().Deallocate(p, false);
  }
};
class BSNavmesh;
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
struct BSNavmeshInfo {
  unsigned NavMeshID;
  NiPoint3 ApproxLocation;
  BSTSmartPointer<BSPathingDoor> *pConnectedDoorsA;
  unsigned *pAdjacentMeshesA;
  BSTArray<unsigned> AdjacentDynamicMeshesA;
  unsigned short usConnectedDoorCount, usAdjacentMeshCount;
  float fPreferredPercent;
  BSNavmesh *pNavMesh;
  BSCompressedNavmeshBounds *pBounds;
  BSTSmartPointer<BSPathingCell> spCell;
  unsigned short usPreferredStartIndex;
  unsigned char uiFlags;
};
class NavMeshInfo : public BSNavmeshInfo {
public:
  void CopyTo(NavMeshInfo *apDestInfo) const;
};
// src: PC_PDB_2019 0x14074c1f0
void NavMeshInfo::CopyTo(NavMeshInfo *apDestInfo) const {
  apDestInfo->NavMeshID = NavMeshID;
  apDestInfo->spCell = spCell;
  apDestInfo->uiFlags = uiFlags;
  apDestInfo->ApproxLocation = ApproxLocation;
  apDestInfo->pNavMesh = pNavMesh;
  delete[] apDestInfo->pAdjacentMeshesA;
  apDestInfo->pAdjacentMeshesA = 0;
  delete[] apDestInfo->pConnectedDoorsA;
  apDestInfo->pConnectedDoorsA = 0;
  apDestInfo->usAdjacentMeshCount = usAdjacentMeshCount;
  apDestInfo->usConnectedDoorCount = usConnectedDoorCount;
  if (apDestInfo->usAdjacentMeshCount) {
    apDestInfo->pAdjacentMeshesA =
        new unsigned[apDestInfo->usAdjacentMeshCount];
    size_t bytes = apDestInfo->usAdjacentMeshCount * sizeof(unsigned);
    memcpy_s(apDestInfo->pAdjacentMeshesA, bytes, pAdjacentMeshesA, bytes);
  }
  if (apDestInfo->usConnectedDoorCount) {
    apDestInfo->pConnectedDoorsA =
        new BSTSmartPointer<BSPathingDoor>[apDestInfo->usConnectedDoorCount];
    for (unsigned short i = 0; i < apDestInfo->usConnectedDoorCount; ++i)
      apDestInfo->pConnectedDoorsA[i] = pConnectedDoorsA[i];
  }
  apDestInfo->usPreferredStartIndex = usPreferredStartIndex;
  if (pBounds) {
    if (!apDestInfo->pBounds) {
      BSCompressedNavmeshBounds *bounds = new BSCompressedNavmeshBounds;
      apDestInfo->pBounds = bounds ? bounds->BSCompressedNavmeshBounds_ctor() : 0;
    }
    pBounds->BSCompressedNavmeshBounds_CopyTo(apDestInfo->pBounds);
  } else {
    delete apDestInfo->pBounds;
    apDestInfo->pBounds = 0;
  }
}
}   // namespace f4m_14074c1f0

// @f4 0x14074c530
// NavMeshInfo::CreateFromNavMesh   navmeshinfo.cpp:54
namespace f4m_14074c540 {
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
  void Deallocate(void *, bool);
  void MemoryManager_UpdateInitState(unsigned *);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  return DAT_1438cc980;
}
inline void *operator new[](size_t size) {
  return GetMemoryManager().Allocate(size, 0, false);
}
inline void operator delete[](void *p) {
  GetMemoryManager().Deallocate(p, false);
}

extern const void *DAT_142c49db8[]; // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern const void *DAT_142c496c8[]; // BSTArrayBase::IAllocatorFunctor vtable

struct BSIntrusiveRefCounted {
  volatile long refCount;
  long DecRef() { return _InterlockedDecrement(&refCount); }
  void IncRef() { _InterlockedIncrement(&refCount); }
};
struct BSPathingDoor : BSIntrusiveRefCounted {
  virtual ~BSPathingDoor();
};
struct BSPathingCell : BSIntrusiveRefCounted {
  virtual ~BSPathingCell();
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
    if (rhs.ptr)
      rhs.ptr->IncRef();
  }
  static void Release(T *p) {
    if (p && !p->DecRef())
      delete p;
  }
  ~BSTSmartPointer() { Release(ptr); }
  bool operator==(const BSTSmartPointer &rhs) const { return ptr == rhs.ptr; }
  BSTSmartPointer &operator=(T *value) {
    if (value != ptr) {
      T *old = ptr;
      if (value)
        value->IncRef();
      ptr = value;
      Release(old);
    }
    return *this;
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (rhs.ptr != ptr) {
      T *old = ptr;
      T *value = rhs.ptr;
      if (value)
        value->IncRef();
      ptr = value;
      Release(old);
    }
    return *this;
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &pt) {
    x = pt.x;
    y = pt.y;
    z = pt.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &pt) {
    x += pt.x;
    y += pt.y;
    z += pt.z;
    return *this;
  }
  NiPoint3 &operator/=(float f) {
    float inv = 1.0f / f;
    x *= inv;
    y *= inv;
    z *= inv;
    return *this;
  }
};
extern NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

class BSCompressedNavmeshBounds {
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  void *pTriangles;
  void *pVertices;
  unsigned char uiNumTriangles, uiNumVertices;

public:
  void BSCompressedNavmeshBounds_dtor();
  ~BSCompressedNavmeshBounds() { BSCompressedNavmeshBounds_dtor(); }
  static void operator delete(void *p) {
    GetMemoryManager().Deallocate(p, false);
  }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  const T &operator[](unsigned i) const { return static_cast<const T *>(data)[i]; }
};

struct ScrapFunctor {
  const void *const *vtable;
  void *allocator;
};
class BSScrapArrayAllocator {
public:
  void Deallocate();
  void *allocator;
  void *data;
  uint32_t capacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase *self, void *arFunctor, void *apBuffer, unsigned auiAllocSize, unsigned auiIndex, unsigned auiElemSize);

template <class T>
struct BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  __forceinline BSScrapArray() {
    allocator = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  __forceinline ~BSScrapArray() {
    if (data) {
      DestroyRange(static_cast<T *>(data), size);
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  static __forceinline void DestroyRange(T *p, unsigned n) {
    for (unsigned i = 0; i < n; ++i)
      p[i].~T();
  }
  __forceinline unsigned Find(const T &value) const {
    unsigned index = 0xffffffff;
    for (int i = 0; static_cast<unsigned>(i) < size && index == 0xffffffff; ++i) {
      if (static_cast<const T *>(data)[i] == value)
        index = i;
    }
    return index;
  }
  static void Swap(T &a, T &b) {
    T temp = b;
    b = a;
    a = temp;
  }
  __forceinline void Add(const T &value) {
    ScrapFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = static_cast<BSScrapArrayAllocator *>(this);
    uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff)
      new (&static_cast<T *>(data)[index]) T(value);
  }
  __forceinline void Insert(unsigned index, const T &value) {
    ScrapFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = static_cast<BSScrapArrayAllocator *>(this);
    bool ok = BSTArrayBase_InsertUninitialized(this, &functor, data, capacity, index, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (ok)
      new (&static_cast<T *>(data)[index]) T(value);
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

class TESObjectCELL;
struct TESForm {
  virtual ~TESForm();
  void *pad08;
  unsigned formFlags;
  unsigned formID;
  char pad18[8];
  bool IsDeleted() const { return (formFlags >> 5) & 1; }
};
struct TESChildCell {
  virtual TESObjectCELL *GetSaveParentCell() const;
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char bFlag0 : 1;
  unsigned char bPreferred : 1;
};
struct BSNavmeshTriangleEdgePortal {
  unsigned OtherMeshID;
  unsigned short Triangle;
  char EdgeIndex;
};
struct BSNavmeshEdgeExtraInfo {
  int Type;
  BSNavmeshTriangleEdgePortal Portal;
};
struct BSNavmeshTriangleDoorPortal {
  BSTSmartPointer<BSPathingDoor> spDoor;
};
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  BSTArray<NiPoint3> Vertices;
  BSTArray<BSNavmeshTriangle> Triangles;
  BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
  BSTArray<BSNavmeshTriangleDoorPortal> DoorPortals;

  const NiPoint3 &GetVertex(unsigned short i) const { return Vertices[i]; }
  const BSNavmeshTriangle &GetTriangle(unsigned short i) const { return Triangles[i]; }
  const BSNavmeshEdgeExtraInfo *GetEdgeExtraInfo(const BSNavmeshTriangle &tri, int edge) const {
    if (tri.TriangleFlags & (1 << edge))
      return &ExtraEdgeInfo[tri.Triangles[edge]];
    return 0;
  }
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};

extern TESObjectCELL *NavMesh_GetParentCell(const NavMesh *self);
class Pathing;
extern bool Pathing_GetPathingCell(Pathing *self, TESObjectCELL *apCell, void *aspRetCell);
extern Pathing *DAT_1458cd038;
extern bool BSNavmeshTriangleEdgePortal_IsValid(const BSNavmeshTriangleEdgePortal *self);
extern const BSNavmeshTriangleDoorPortal *BSNavmesh_GetDoorPortalFromArray(const BSNavmesh *self, unsigned short aiDoorPortalIndex);
class TESDataHandler;
extern bool TESDataHandler_IsFormIDCreated(TESDataHandler *self, unsigned aiFormID);
extern TESDataHandler *DAT_1458cf080;

struct BSNavmeshInfo {
  unsigned NavMeshID;
  NiPoint3 ApproxLocation;
  BSTSmartPointer<BSPathingDoor> *pConnectedDoorsA;
  unsigned *pAdjacentMeshesA;
  BSTArray<unsigned> AdjacentDynamicMeshesA;
  unsigned short usConnectedDoorCount, usAdjacentMeshCount;
  float fPreferredPercent;
  BSNavmesh *pNavMesh;
  BSCompressedNavmeshBounds *pBounds;
  BSTSmartPointer<BSPathingCell> spCell;
  unsigned short usPreferredStartIndex;
  unsigned char uiFlags;
  void SetFlag(unsigned char flag, bool set) {
    if (set)
      uiFlags |= flag;
    else
      uiFlags &= ~flag;
  }
};
class BSNavmeshInfoMap {
public:
  virtual void Unknown00();
  virtual void Unknown01();
  virtual BSNavmeshInfo *GetNavMeshInfo(unsigned id);
};
extern BSNavmeshInfoMap *DAT_145a05f90;

class NavMeshInfo : public BSNavmeshInfo {
public:
  void CreateFromNavMesh(const NavMesh &arNavmesh);
};
// src: PC_PDB_2019 0x14074c540
void NavMeshInfo::CreateFromNavMesh(const NavMesh &arNavmesh) {
  NavMeshID = arNavmesh.formID;
  Pathing *pathing = DAT_1458cd038;
  Pathing_GetPathingCell(pathing, NavMesh_GetParentCell(&arNavmesh), &spCell);
  if (!spCell.ptr)
    return;
  delete[] pAdjacentMeshesA;
  pAdjacentMeshesA = 0;
  delete[] pConnectedDoorsA;
  pConnectedDoorsA = 0;
  usConnectedDoorCount = 0;
  usAdjacentMeshCount = 0;
  usPreferredStartIndex = 0;
  BSScrapArray<unsigned> adjacentMeshes;
  uiFlags = 0;
  if (pBounds) {
    delete pBounds;
    pBounds = 0;
  }
  unsigned triangleCount = arNavmesh.Triangles.size;
  for (unsigned i = 0; i < triangleCount; ++i) {
    const BSNavmeshTriangle &triangle = arNavmesh.GetTriangle(i);
    if (triangle.TriangleFlags & 7) {
      bool preferred = triangle.bPreferred;
      for (int edge = 0; edge < 3; ++edge) {
        const BSNavmeshEdgeExtraInfo *info = arNavmesh.GetEdgeExtraInfo(triangle, edge);
        if (info && info->Type != 1) {
          const BSNavmeshTriangleEdgePortal *portal = &info->Portal;
          if (BSNavmeshTriangleEdgePortal_IsValid(portal) && portal->OtherMeshID != NavMeshID) {
            BSTSmartPointer<NavMesh> spOtherMesh;
            BSNavmeshInfo *otherInfo = DAT_145a05f90->GetNavMeshInfo(portal->OtherMeshID);
            if (otherInfo) {
              spOtherMesh = static_cast<NavMesh *>(otherInfo->pNavMesh);
              if (otherInfo->pNavMesh && !spOtherMesh.ptr->IsDeleted()) {
                unsigned index = adjacentMeshes.Find(portal->OtherMeshID);
                bool notFound = index == 0xffffffff;
                if (preferred && index != 0xffffffff && index < usPreferredStartIndex) {
                  unsigned last = usPreferredStartIndex - 1;
                  if (index < last) {
                    adjacentMeshes.Swap(adjacentMeshes[index], adjacentMeshes[last]);
                  }
                  --usPreferredStartIndex;
                }
                if (notFound) {
                  if (preferred) {
                    adjacentMeshes.Add(portal->OtherMeshID);
                  } else {
                    adjacentMeshes.Insert(0, portal->OtherMeshID);
                    ++usPreferredStartIndex;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  SetFlag(8, triangleCount == 0);
  unsigned doorCount = arNavmesh.DoorPortals.size;
  BSScrapArray<BSTSmartPointer<BSPathingDoor> > newConnectedDoorsA;
  for (unsigned i = 0; i < doorCount; ++i) {
    const BSNavmeshTriangleDoorPortal *doorPortal = BSNavmesh_GetDoorPortalFromArray(&arNavmesh, i);
    if (doorPortal && doorPortal->spDoor.ptr) {
      if (newConnectedDoorsA.Find(doorPortal->spDoor) == 0xffffffff)
        newConnectedDoorsA.Add(doorPortal->spDoor);
    }
  }
  usConnectedDoorCount = newConnectedDoorsA.size;
  if (usConnectedDoorCount) {
    pConnectedDoorsA = new BSTSmartPointer<BSPathingDoor>[usConnectedDoorCount];
    for (unsigned i = 0; i < usConnectedDoorCount; ++i)
      pConnectedDoorsA[i] = newConnectedDoorsA[i];
  }
  usAdjacentMeshCount = adjacentMeshes.size;
  if (adjacentMeshes.size) {
    pAdjacentMeshesA = new unsigned[usAdjacentMeshCount];
    memcpy_s(pAdjacentMeshesA, usAdjacentMeshCount * sizeof(unsigned), adjacentMeshes.data, adjacentMeshes.size * sizeof(unsigned));
  }
  ApproxLocation = NiPoint3_ZERO;
  unsigned vertexCount = arNavmesh.Vertices.size;
  if (vertexCount) {
    for (unsigned i = 0; i < vertexCount; ++i)
      ApproxLocation += arNavmesh.GetVertex(i);
    ApproxLocation /= (float)vertexCount;
  }
  unsigned count = arNavmesh.Triangles.size;
  unsigned preferredCount = 0;
  for (unsigned i = 0; i < count; ++i) {
    if (arNavmesh.GetTriangle(i).bPreferred)
      ++preferredCount;
  }
  if (count)
    fPreferredPercent = (float)preferredCount / (float)count;
  SetFlag(0x80, TESDataHandler_IsFormIDCreated(DAT_1458cf080, NavMeshID));
}
}   // namespace f4m_14074c540

// @f4 0x14074cd70
// NavMeshInfo::RemoveDuplicateConnections   navmeshinfo.cpp:318
namespace f4m_14074cd80 {
// src: PDB 1.10.155 (base, IncRef and DecRef; a private copy of the flag-only header with the inline count changes)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release): the count is the object's reference-counted base, which a pointer to a
// const object also counts
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (BSTSmartPointer<T, RefCountPolicy>: one pointer)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    // src: reasoned (the conversion to a pointer to const, as IsEqual's parameter needs)
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCountPolicy>& arspOther) : pPtr(arspOther.pPtr)
    {
        RefCountPolicy<T>::Acquire(arspOther.pPtr);
    }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* apOldPtr = pPtr;
        if (apRhs != apOldPtr)
        {
            RefCountPolicy<T>::Acquire(apRhs);
            pPtr = apRhs;
            RefCountPolicy<T>::Release(apOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSPathingLocation;

// src: RTTI and the shared map (BSPathingDoor's virtual table: all slots pure; names and signatures from PathingDoor's
// overrides in the map; slots 2, 4, 5 and 12 have no map name and slot 1 is folded with a non-virtual GetType)
class BSPathingDoor : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingDoor();
    virtual unsigned int GetType() = 0;
    virtual void Unknown02() = 0;
    virtual void Save(void* apStream) = 0;
    virtual void Unknown04() = 0;
    virtual void Unknown05() = 0;
    virtual bool IsOpen() const = 0;
    virtual bool IsClosed() const = 0;
    virtual bool IsOpening() const = 0;
    virtual bool IsClosing() const = 0;
    virtual bool GetThisSideDoorLoc(BSPathingLocation& arLocation) const = 0;
    virtual bool GetOtherSideDoorLoc(BSPathingLocation& arLocation) const = 0;
    virtual void Unknown12() = 0;
    virtual bool GetOtherSideHeading(float& arfHeading) const = 0;
    virtual float GetApproachDistance() const = 0;
    virtual float GetAdditionalPathingCost() const = 0;
    virtual bool GetOtherSideDoor(BSTSmartPointer<BSPathingDoor>& arspDoor) const = 0;
    virtual bool IsEqual(const BSTSmartPointer<const BSPathingDoor>& arspDoor) const = 0;
    virtual void PrintDebugText(char* apBuffer, int aiBufferSize) const = 0;
};

class BSNavmesh;
class BSCompressedNavmeshBounds;
class BSPathingCell;

// src: PC_PDB_2019 (BSNavmeshInfo, 96 bytes)
class BSNavmeshInfo
{
public:
    void PrintDebugText(char* apBuffer, unsigned int auiBufferSize) const;

    unsigned int NavMeshID;                                  // 00
    NiPoint3 ApproxLocation;                                 // 04
    BSTSmartPointer<BSPathingDoor>* pConnectedDoorsA;        // 10
    unsigned int* pAdjacentMeshesA;                          // 18
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;   // 20
    unsigned short usConnectedDoorCount;                     // 38
    unsigned short usAdjacentMeshCount;                      // 3A
    float fPreferredPercent;                                 // 3C
    BSNavmesh* pNavMesh;                                     // 40
    BSCompressedNavmeshBounds* pBounds;                      // 48
    BSTSmartPointer<BSPathingCell> spCell;                   // 50
    unsigned short usPreferredStartIndex;                    // 58
    unsigned char uiFlags;                                   // 5A
};

// src: PC_PDB_2019 (NavMeshInfo)
class NavMeshInfo : public BSNavmeshInfo
{
public:
    bool RemoveDuplicateConnections();
};

// src: PC_PDB_2019 0x14074cd80
bool NavMeshInfo::RemoveDuplicateConnections()
{
    bool bAdjacentChanged = false;
    for (unsigned short i = 0; i < usAdjacentMeshCount; ++i)
    {
        const unsigned int uiMeshID = pAdjacentMeshesA[i];
        bool bFound = false;
        for (unsigned short j = 0; j < i && !bFound; ++j)
            bFound = pAdjacentMeshesA[j] == uiMeshID;
        if (bFound)
        {
            bAdjacentChanged = true;
            if (i < usAdjacentMeshCount - 1)
            {
                const unsigned short usBytes = (usAdjacentMeshCount - i - 1) * sizeof(unsigned int);
                // Q14: source as the element pointer plus one (an indexed &pAdjacentMeshesA[i + 1] adds the index first)
                memmove_s(pAdjacentMeshesA + i, usBytes, pAdjacentMeshesA + i + 1, usBytes);
            }
            // Q14: the freed slot is filled byte by byte (memset with a literal size stores an immediate instead of the
            // game's hoisted 0xCE pattern register)
            std::fill_n(reinterpret_cast<unsigned char*>(&pAdjacentMeshesA[usAdjacentMeshCount - 1]), sizeof(unsigned int),
                        static_cast<unsigned char>(0xCE));
            if (i < usPreferredStartIndex)
                --usPreferredStartIndex;
            --usAdjacentMeshCount;
            --i;
        }
    }

    bool bDoorsChanged = false;
    for (unsigned short i = 0; i < usConnectedDoorCount; ++i)
    {
        BSTSmartPointer<BSPathingDoor> spDoor(pConnectedDoorsA[i]);
        bool bFound = false;
        for (unsigned short j = 0; j < i && !bFound; ++j)
            bFound = pConnectedDoorsA[j]->IsEqual(spDoor);
        if (bFound)
        {
            bDoorsChanged = true;
            pConnectedDoorsA[i] = 0;
            if (i < usConnectedDoorCount - 1)
            {
                const unsigned short usBytes = (usConnectedDoorCount - i - 1) * sizeof(BSTSmartPointer<BSPathingDoor>);
                memmove_s(pConnectedDoorsA + i, usBytes, pConnectedDoorsA + i + 1, usBytes);
            }
            std::fill_n(reinterpret_cast<unsigned char*>(&pConnectedDoorsA[usConnectedDoorCount - 1]),
                        sizeof(BSTSmartPointer<BSPathingDoor>), static_cast<unsigned char>(0xCE));
            --usConnectedDoorCount;
            --i;
        }
    }

    if (bAdjacentChanged || bDoorsChanged)
    {
        char infoBuffer[260];
        PrintDebugText(infoBuffer, sizeof(infoBuffer));
        return true;
    }
    return false;
}
}   // namespace f4m_14074cd80

// @f4 0x14074d5e0
// BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>::`vector deleting destructor'
namespace f4m_14074d5f0 {
// src: PC_PDB_2019 0x14074d5f0

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

class MemoryManager {
public:
    static MemoryManager* GetSingleton() throw() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apPtr, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

class BSPathingDoor {
public:
    virtual ~BSPathingDoor() throw();
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    static void Release(BSPathingDoor* apPtr) throw() {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() {
        RefCount::Release(pPtr);
    }

    static void operator delete(void* apPtr) throw() {
        MemoryManager::GetSingleton()->Deallocate(apPtr, false);
    }

    static void operator delete[](void* apPtr) throw() {
        MemoryManager::GetSingleton()->Deallocate(apPtr, false);
    }

    T* pPtr;
};

template <int Dummy>
void DestroyPathingDoor(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* apArray) {
    delete[] apArray;
}

template void DestroyPathingDoor<0>(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>*);
}   // namespace f4m_14074d5f0
