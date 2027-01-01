#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <math.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSPathingLocation.h"
#include <type_traits>
#include <cstdint>

// @f4 0x141092430
// CombatTargetLocation::GetObjectType   combattargetmap.cpp:41
namespace f4m_141092440 {
extern uint32_t DAT_145ad8654, DAT_145ad8650;
extern const char DAT_142d64148[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocation; caches the registered type ID.
uint32_t CombatTargetLocation_GetObjectType() {
    if (!(DAT_145ad8654 & 1)) {
        DAT_145ad8654 |= 1;
        return DAT_145ad8650 = CombatObjectBase_GenerateClassType(DAT_142d64148);
    }
    return DAT_145ad8650;
}
}   // namespace f4m_141092440

// @f4 0x1410925e0
// CombatTargetLocationSearch::FindGoal   combattargetmap.cpp:324
namespace f4m_1410925f0 {
class CombatPathBuilder;
class CombatTargetLocationSearchResult;
class ScrapHeap;

// src: RTTI for BSTArrayBase::IAllocatorFunctor
extern const void* const DAT_142c496c8;

// src: reasoned from the two navmesh virtual slots
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t QNavmeshID() const;
};

// src: reasoned from the triangle key calculation
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// src: PC_PDB_2019 0x1410925f0
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// src: reasoned from the path node's location and parent link
struct CombatNavmeshSearchNode {
    BSFastNavmeshTriLocation TriangleLocation;
    NiPoint3 EntryLocation;
    uint32_t uiFlags;
};

// src: reasoned from the navmesh triangle and edge indices
struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t usEdge;
};

// src: PC_PDB_2019 0x1411e6a60
template <class Node, class Edge>
struct AStarNode {
    uint64_t uiKey;
    Node Data;
    Edge Link;
    float fCost;
    float fHeuristic;
    const AStarNode* pParent;
};

// src: reasoned from the allocator and size subobjects
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: reasoned from the search's node arena and map
template <class Node, class Edge, unsigned int Links>
class AStarSearch {
protected:
    typedef AStarNode<Node, Edge> PathNode;

    virtual ~AStarSearch();

    struct NodeArena {
        void* pActiveBlock;
        void* pFreeBlock;
        uint32_t uiBlockCount;
        uint32_t uiFreeCount;
    };

    struct NodeMap {
        void* pRoot;
        void* pFirstLeaf;
        NodeArena BranchArena;
        NodeArena LeafArena;
        uint32_t uiSize;
        uint32_t uiHeight;
    };

    NodeArena SearchNodes;
    NodeMap SearchNodeMap;
    BSTArray<const PathNode*> OpenListArray;
    BSTArray<const PathNode*> ClosedListArray;
    BSTArray<const PathNode*> GoalListArray;
    Node StartNode;
    Node GoalNode;
    const PathNode* pCurrentNode;
    const PathNode* pLastSearchedNode;
    const PathNode* pBestNode;
    const PathNode* pGoalNode;
    uint32_t uiExpandedNodeCount;
    uint32_t uiSearchLimit;
    const PathNode* pStartNode;
    const PathNode* pNextNode;
    BSTArray<Edge> LinkArray;
    float fBestCost;
    float fSearchCost;
};

// src: reasoned from the reference count and request start position
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    uint32_t uiRefCount;
    uint32_t uiFlags;
    NiPoint3 Start;
};

// src: PC_PDB_2019 0x1410925f0
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    const PathNode* GetLastSearchedNode() const { return pLastSearchedNode; }

    CombatPathBuilder* pBuilder;
    const CombatPathingRequest* spRequest;
    BSTArray<CombatNavmeshSearchNode> NodeArray;
    BSTArray<BSFastNavmeshEdgeHandle> LinkArray;
    BSTArray<CombatNavmeshSearchNode> WaypointArray;
    const PathNode* pAlternateGoalNode;
    uint32_t eState;
};

// src: reasoned from the cached triangle key and point
struct CombatTargetLocationData {
    uint32_t uiTriangleKey;
    NiPoint3 TargetLocation;
    float fRadius;
    NiPoint3 Location;
};

// src: reasoned from the polymorphic, reference-counted combat object
class CombatObject {
protected:
    virtual ~CombatObject();
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 0x1410925f0
class CombatTargetLocationSearch : public CombatObject {
public:
    enum STATE { kSearching };

    bool FindGoal(const BSFastNavmeshTriLocation& arTriangleLocation, const CombatNavmeshSearch* apSearch);
    bool ReserveGoalLocation(uint32_t index);

    CombatTargetLocationSearchResult* pTargetLocationSearchResult;
    BSTArray<uint32_t> GoalTriangleKeyArray;
    BSTArray<CombatTargetLocationData> GoalLocationArray;
    uint32_t hActor;
    uint32_t hTarget;
    uint32_t uiTargetID;
    NiPoint3 TargetLocation;
    float fDistance;
    float fActorSize;
    STATE eState;
    uint32_t uiGoalLocationIndex;
    BSSpinLock ResultLock;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                  uint32_t itemSize);
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                  uint32_t capacity, uint32_t index, uint32_t itemSize);

// src: PC_PDB_2019 0x141b114b0
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pHeap(nullptr), pData(nullptr), uiCapacity(0) {}
    void Deallocate();

    ScrapHeap* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

// src: PC_PDB_2019 0x141097d80
template <class First, class Second>
struct BSTTuple {
    BSTTuple(First first, Second second) : first(first), second(second) {}

    First first;
    Second second;
};

typedef BSTTuple<float, uint32_t> LocationIndexDistance;

// src: reasoned from the distance-sorted scratch array
class LocationDistanceArray : private BSScrapArrayAllocator, private BSTArrayBase {
public:
    explicit LocationDistanceArray(uint32_t count) {
        BSTArrayBase_ctor(this);
        BSTArrayBase_InitialReserve(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count,
                      sizeof(LocationIndexDistance));
    }

    void Clear() {
        if (pData) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    uint32_t GetSize() const { return size; }

    LocationIndexDistance& operator[](uint32_t index) {
        return static_cast<LocationIndexDistance*>(pData)[index];
    }

    void Insert(uint32_t index, float distance, uint32_t locationIndex) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        const bool inserted = BSTArrayBase_InsertUninitialized(this, functor, pData, uiCapacity, index,
                                             sizeof(LocationIndexDistance));
        // Restore the base dispatch table when the allocator functor leaves scope.
        // The shared functor declaration has a trivial destructor.
        const void* baseVtable = &DAT_142c496c8;
        memcpy(&functor, &baseVtable, sizeof(baseVtable));
        if (inserted) {
            LocationIndexDistance* slot = static_cast<LocationIndexDistance*>(pData) + index;
            if (slot) {
                new (slot) LocationIndexDistance(distance, locationIndex);
            }
        }
    }
};

// src: PC_PDB_2019 0x141097c60
template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return left > right; }
};

// src: PC_PDB_2019 0x141097d80
namespace TupleUtils {
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& left, const BSTTuple<First, Second>& right) const {
        return left.first > right.first;
    }
};
}

// src: PC_PDB_2019 0x141097c60
template <class Array, class Value, class Compare>
inline uint32_t FindFirstGreaterEqualSorted(Array& array, Value& value, Compare& compare, bool* exact = nullptr) {
    const uint32_t count = array.GetSize();
    uint32_t index = UINT32_MAX;
    if (exact)
        *exact = false;
    if (count == 0) {
        index = 0;
    } else {
        int last = static_cast<int>(count) - 1;
        int first = 0;
        while (first <= last && index == UINT32_MAX) {
            const int middle = first + ((last - first) >> 1);
            const Value& element = array[middle];
            if (!compare(value, element)) {
                if (compare(element, value)) {
                    last = middle - 1;
                } else {
                    index = middle;
                    if (exact)
                        *exact = true;
                }
            } else {
                first = middle + 1;
            }
        }
        if (index == UINT32_MAX)
            index = first;
    }
    return index;
}

// src: PC_PDB_2019 0x1410925f0
bool CombatTargetLocationSearch::FindGoal(const BSFastNavmeshTriLocation& arTriangleLocation,
                                          const CombatNavmeshSearch* apSearch) {
    if (eState == kSearching) {
        uint32_t triangleKey = (arTriangleLocation.pNavMesh->QNavmeshID() << 16) |
                                     arTriangleLocation.usTriangle;
        bool exact;
        ArrayQuickSortFunctor<uint32_t> compareKeys;
        const uint32_t keyIndex = FindFirstGreaterEqualSorted(GoalTriangleKeyArray, triangleKey, compareKeys, &exact);
        if ((exact ? keyIndex : UINT32_MAX) != UINT32_MAX) {
            const auto* parent = apSearch->GetLastSearchedNode()->pParent;
            const NiPoint3& origin = parent ? parent->Data.TriangleLocation.Location : apSearch->spRequest->Start;
            const float originX = origin.x;
            const float originY = origin.y;
            const float originZ = origin.z;

            LocationDistanceArray LocationIndexDistanceArray(GoalLocationArray.GetSize());
            for (uint32_t index = 0; index < GoalLocationArray.GetSize(); ++index) {
                if (GoalLocationArray[index].uiTriangleKey == triangleKey) {
                    const CombatTargetLocationData& location = GoalLocationArray[index];
                    const float dx = location.Location.x - originX;
                    const float dy = location.Location.y - originY;
                    const float dz = location.Location.z - originZ;
                    float distance = dx * dx;
                    distance += dy * dy;
                    distance += dz * dz;
                    LocationIndexDistance entry(distance, index);
                    TupleUtils::FirstObjectSortingFunctor<float, uint32_t> compareDistances;
                    const uint32_t position =
                        FindFirstGreaterEqualSorted(LocationIndexDistanceArray, entry, compareDistances);
                    if (position != UINT32_MAX)
                        LocationIndexDistanceArray.Insert(position, distance, index);
                }
            }

            for (uint32_t index = 0; index < LocationIndexDistanceArray.GetSize(); ++index) {
                if (ReserveGoalLocation(LocationIndexDistanceArray[index].second))
                    break;
            }
            LocationIndexDistanceArray.Clear();
        }
    }
    return eState != kSearching;
}
}   // namespace f4m_1410925f0

// @f4 0x1410938d0
// CombatTargetLocationSearch::LoadGame   combattargetmap.cpp:435
namespace f4m_1410938e0 {
class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *, unsigned, unsigned);
  unsigned LoadVariableSizedValue();
  bool LoadFormID(unsigned &);
  template <class T> void Read(T &value) { LoadDataEndian(&value, sizeof(T), sizeof(T)); }
  void Read(NiPoint3 &value) { LoadDataEndian(&value, sizeof(value), sizeof(float)); }
};
class HandleManager;
extern TESForm *TESForm_GetFormByNumericID(unsigned);
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  unsigned refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle() : value(0) {}
  BSPointerHandle(unsigned v) : value(v) {}
  BSPointerHandle(const BSPointerHandle &v) : value(v.value) {}
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *);
};
extern unsigned BSUntypedPointerHandle_hNull;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T> __forceinline BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> MakeHandle(T *p) {
  if (p && !(p->refCount & 0x3ff))
    return BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>(BSUntypedPointerHandle_hNull);
  return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(p);
}

template <class T>
__forceinline void LoadHandle(BGSLoadGameBuffer *buf, BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &out) {
  unsigned formID = 0;
  buf->LoadFormID(formID);
  T *form = dynamic_cast<T *>(TESForm_GetFormByNumericID(formID));
  out = MakeHandle<T>(form);
}

class CombatObject : public NiRefObject {};
class CombatTargetLocationSearchResult : public CombatObject {};
extern CombatObject *CombatObjectT_Load(BGSLoadGameBuffer *);
struct CombatTargetLocationAngle {
  float fAngle, fWidth, fStart, fEnd;
  void LoadGame(BGSLoadGameBuffer *b) {
    b->Read(fAngle);
    b->Read(fWidth);
    b->Read(fStart);
    b->Read(fEnd);
  }
};
struct CombatTargetLocationData {
  unsigned uiKey;
  CombatTargetLocationAngle Angle;
  NiPoint3 Location;
};
template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray : public Alloc, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  bool SetSize(unsigned count) {
    if (!count) {
      if (data)
        size = 0;
    } else if (count != size && count > capacity) {
      bool ok = !capacity ? Allocate(count, sizeof(T)) : Reallocate(count, size, 0, 0, sizeof(T));
      if (!ok)
        return false;
    }
    size = count;
    return true;
  }
};
template <> bool BSTArray<unsigned>::SetSize(unsigned);
class CombatTargetLocationSearch : public CombatObject {
public:
  virtual void LoadGame(BGSLoadGameBuffer *);
  CombatTargetLocationSearchResult *pTargetLocationSearchResult;
  BSTArray<unsigned> GoalTriangleKeyArray;
  BSTArray<CombatTargetLocationData> GoalLocationArray;
  ActorHandle hActor, hTarget;
  unsigned uiTargetID;
  NiPoint3 TargetLocation;
  float fDistance, fActorSize;
  unsigned eState, uiGoalLocationIndex;
  BSSpinLock ResultLock;
};
// src: PC_PDB_2019 0x1410938e0
void CombatTargetLocationSearch::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  pTargetLocationSearchResult =
      static_cast<CombatTargetLocationSearchResult *>(CombatObjectT_Load(apLoadGameBuffer));
  unsigned keys = apLoadGameBuffer->LoadVariableSizedValue();
  GoalTriangleKeyArray.SetSize(keys);
  for (unsigned i = 0; i < keys; ++i)
    apLoadGameBuffer->Read(GoalTriangleKeyArray[i]);
  unsigned locations = apLoadGameBuffer->LoadVariableSizedValue();
  GoalLocationArray.SetSize(locations);
  for (unsigned i = 0; i < locations; ++i) {
    CombatTargetLocationData &loc = GoalLocationArray[i];
    apLoadGameBuffer->Read(loc.uiKey);
    loc.Angle.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->Read(loc.Location);
  }
  LoadHandle(apLoadGameBuffer, hActor);
  LoadHandle(apLoadGameBuffer, hTarget);
  apLoadGameBuffer->LoadFormID(uiTargetID);
  apLoadGameBuffer->Read(TargetLocation);
  apLoadGameBuffer->Read(fDistance);
  apLoadGameBuffer->Read(fActorSize);
  apLoadGameBuffer->Read(eState);
  apLoadGameBuffer->Read(uiGoalLocationIndex);
}
}   // namespace f4m_1410938e0

// @f4 0x141093bd0
// CombatTargetLocationSearch::GetObjectType   combattargetmap.cpp:42
namespace f4m_141093be0 {
extern uint32_t DAT_145ad865c, DAT_145ad8658;
extern const char DAT_142d64190[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocationSearch; caches the registered type ID.
uint32_t CombatTargetLocationSearch_GetObjectType() {
    if (!(DAT_145ad865c & 1)) {
        DAT_145ad865c |= 1;
        return DAT_145ad8658 = CombatObjectBase_GenerateClassType(DAT_142d64190);
    }
    return DAT_145ad8658;
}
}   // namespace f4m_141093be0

// @f4 0x141093c10
// CombatTargetLocationSearchResult::CombatTargetLocationSearchResult   combattargetmap.cpp:463
namespace f4m_141093c20 {
// NiRefObject vtable.  src: RTTI (??_7NiRefObject@@6B@)
extern "C" char DAT_142c4cc38[];

// CombatTargetLocationSearchResult vtable.  src: RTTI
extern "C" char DAT_142d641b8[];

// The global live-object counter.  src: reasoned name
extern "C" volatile long NiRefObject_ms_uiObjects;

// The reference-counted argument.  src: reasoned name
struct RefObject {
    uint8_t m_pad000[8];
    volatile long m_lCount;   // +0x08
    uint8_t m_pad00c[4];
    void* m_pBack10;          // +0x10
};

// The search result.  src: RTTI (CombatTargetLocationSearchResult)
struct CombatTargetLocationSearchResult {
    void* m_pVTable;         // +0x00
    uint32_t m_uField08;     // +0x08
    uint32_t m_pad00c;
    RefObject* m_pField10;   // +0x10
    uint64_t m_uField18;     // +0x18
};

// Constructs the search result.  src: RTTI (CombatTargetLocationSearchResult)
CombatTargetLocationSearchResult* CombatTargetLocationSearchResult_ctor(
    CombatTargetLocationSearchResult* self, RefObject* arg)
{
    void** pVTable = &self->m_pVTable;
    *pVTable = DAT_142c4cc38;
    self->m_uField08 = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);

    *pVTable = DAT_142d641b8;
    self->m_pField10 = arg;
    if (arg)
        _InterlockedIncrement(&arg->m_lCount);

    uint64_t* pField18 = &self->m_uField18;
    *pField18 = 0;

    self->m_pField10->m_pBack10 = self;
    return self;
}
}   // namespace f4m_141093c20

// @f4 0x141093eb0
// CombatTargetLocationSearchResult::GetObjectType   combattargetmap.cpp:43
namespace f4m_141093ec0 {
extern uint32_t DAT_145ad8664, DAT_145ad8660;
extern const char DAT_142d641e0[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocationSearchResult; caches the registered type ID.
uint32_t CombatTargetLocationSearchResult_GetObjectType() {
    if (!(DAT_145ad8664 & 1)) {
        DAT_145ad8664 |= 1;
        return DAT_145ad8660 = CombatObjectBase_GenerateClassType(DAT_142d641e0);
    }
    return DAT_145ad8660;
}
}   // namespace f4m_141093ec0

// @f4 0x141094950
// CombatTargetReservation::UnreserveTarget   combattargetmap.cpp:674
namespace f4m_141094960 {
struct KeyedEntry {
    uint64_t unk00;
    uint64_t unk08;
    void* key;
};

struct KeyedArray {
    KeyedEntry* data;
    uint64_t unk08;
    uint32_t size;
};

void CombatTargetReservationUtilities_ClearReservation(KeyedArray* array, uint32_t index);

struct KeyedList {
    uint64_t unk00;
    KeyedArray entries;
};

// Removes the entry for key; true when the list is then empty.
bool CombatTargetReservation_UnreserveTarget(KeyedList* list, void* key) {
    for (uint32_t i = 0; i < list->entries.size; ++i) {
        if (list->entries.data[i].key == key) {
            CombatTargetReservationUtilities_ClearReservation(&list->entries, i);
            break;
        }
    }
    return list->entries.size == 0;
}
}   // namespace f4m_141094960

// @f4 0x141094bd0
// CombatTargetReservation::GetReservedAngle   combattargetmap.cpp:717
namespace f4m_141094be0 {
struct CombatTargetLocationAngle  // src: PDB 1.10.155
{
    unsigned int fAngle;
    unsigned int fWidth;
    unsigned int fStart;
    unsigned int fEnd;
};

struct CombatTargetLocation  // src: PDB 1.10.155
{
    unsigned char pad[0x10];
    unsigned int uiTargetID;
};

struct CombatTargetArc : CombatTargetLocationAngle  // src: PDB 1.10.155
{
    CombatTargetLocation* pTargetLocation;
};

struct CombatTargetArcArray  // src: PDB 1.10.155 (BSTArray<CombatTargetArc,BSTArrayHeapAllocator>)
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct CombatTargetReservation  // src: PDB 1.10.155
{
    unsigned int uiTargetID;
    CombatTargetArcArray ArcArray;
};

// Returns the angle reserved for the given actor, if any.  // src: PDB 1.10.155
char CombatTargetReservation_GetReservedAngle(CombatTargetReservation* self, unsigned int* ahActor, CombatTargetLocationAngle& arAngle)
{
    unsigned int iSize = self->ArcArray.base.size;
    for (unsigned int i = 0; i < iSize; ++i)
    {
        CombatTargetArc* pArc = (CombatTargetArc*)self->ArcArray.allocator.data + i;
        CombatTargetLocation* pTarget = pArc->pTargetLocation;
        if (pTarget != nullptr && pTarget->uiTargetID == *ahActor)
        {
            CombatTargetLocationAngle angle = *pArc;
            arAngle = angle;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141094be0

// @f4 0x141094ed0
// CombatTargetReservation::GetReservedTargetLocation   combattargetmap.cpp:773
namespace f4m_141094ee0 {
class Actor;

template <uint32_t Bits, uint32_t Offset>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class CombatTargetLocation {
public:
    uint8_t pad0[0x10];
    uint32_t hOwner;
    int32_t uiTargetID;
    uint8_t pad18[0x20];
};

struct CombatTargetArc {
    uint8_t pad0[0x10];
    CombatTargetLocation* location;

    bool IsReservedBy(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const {
        return location && location->hOwner == ahActor.handle;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class CombatTargetReservation {
public:
    uint32_t uiTargetID;
    int32_t pad04;
    BSTArray<CombatTargetArc, BSTArrayHeapAllocator> ArcArray;

    CombatTargetLocation* GetReservedTargetLocation(
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
};

// src: PC_PDB_2019 0x141094ee0
CombatTargetLocation* CombatTargetReservation::GetReservedTargetLocation(
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const {
    uint32_t foundIndex;
    foundIndex = 0xFFFFFFFFu;
    for (unsigned int i = 0; i < ArcArray.size && 0xFFFFFFFFu == foundIndex; ++i) {
        CombatTargetArc* arcs = static_cast<CombatTargetArc*>(ArcArray.data);
        if (arcs[i].IsReservedBy(ahActor)) {
            foundIndex = i;
        }
    }
    return foundIndex < 0xFFFFFFFFu ? static_cast<CombatTargetArc*>(ArcArray.data)[foundIndex].location : nullptr;
}
}   // namespace f4m_141094ee0

// @f4 0x1410952c0
// CombatTargetMap::CombatTargetMap   combattargetmap.cpp:879
namespace f4m_1410952d0 {
extern void* DAT_145ad8390;
extern char DAT_1437c9a28[];

// BSSpinLock constructed out of line (BSReadWriteLock_ctor).
struct BSSpinLock_FUN_141b10910 : BSSpinLock
{
    BSSpinLock_FUN_141b10910() throw();
};

#pragma pack(push, 1)
struct Obj_1410952d0
{
    Obj_1410952d0* CombatTargetMap_ctor();

    char pad00[0x14];
    uint64_t a14;           // 0x14
    uint32_t a1c;           // 0x1c
    const void* table;      // 0x20
    char pad28[8];
    uint64_t a30;           // 0x30
    BSSpinLock_FUN_141b10910 lock;  // 0x38
};
#pragma pack(pop)

Obj_1410952d0* Obj_1410952d0::CombatTargetMap_ctor()
{
    DAT_145ad8390 = this;
    a14 = 0;
    a1c = 0;
    table = DAT_1437c9a28;
    a30 = 0;
    lock.BSSpinLock_FUN_141b10910::BSSpinLock_FUN_141b10910();
    return this;
}
}   // namespace f4m_1410952d0

// @f4 0x141095310
// CombatTargetMap::~CombatTargetMap   combattargetmap.cpp:884
namespace f4m_141095320 {
// src: reasoned layout from this function: the owner (the list at +0x10)
struct ClearedListOwner {
    uint8_t unk00[0x10];
    uint8_t list[8];   // 10
};

void BSTScatterTableBase_KillTable(void* list, void** removed, void* extra);   // takes from the list
void BSTScatterTableBase_dtor(void* list);                                // then finishes it
extern void* DAT_145ad8390;                                     // cleared afterwards

// src: the function's name is not known. Runs BSTScatterTableBase_KillTable (into a local) and BSTScatterTableBase_dtor on the +0x10 list, then clears
// DAT_145ad8390.
void CombatTargetMap_dtor(ClearedListOwner* owner)
{
    void* list = owner->list;
    void* removed;
    BSTScatterTableBase_KillTable(list, &removed, 0);
    BSTScatterTableBase_dtor(list);
    DAT_145ad8390 = 0;
}
}   // namespace f4m_141095320

// @f4 0x141095a60
// CombatTargetMap::GetReservedAngle   combattargetmap.cpp:997
namespace f4m_141095a70 {
class Actor;

template <uint32_t Bits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) {
        this->handle = rhs.handle;
    }
};

class CombatTargetLocationAngle {
public:
    float fAngle;
    float fWidth;
    float fStart;
    float fEnd;
};

class CombatTargetReservation {
public:
    bool GetReservedAngle(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatTargetLocationAngle& arAngle) const;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiData, uint32_t auiInit);
}

class BSReadWriteLock {
public:
    uint32_t writerThread;
    volatile uint32_t lockValue;

    void LockForRead();
    void UnlockRead();
};

struct ReservationEntry {
    uint32_t key;
    CombatTargetReservation* value;
    ReservationEntry* next;
};

struct ReservationScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t unk10;
    ReservationEntry* sentinel;
    uint64_t unk20;
    ReservationEntry* entries;

    ReservationEntry* Find(uint32_t key) const {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        if (!entries) {
            return 0;
        }
        ReservationEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        do {
            if (entry->key == key) {
                return entry;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return 0;
    }
};

class CombatTargetMap {
public:
    uint64_t unk00;
    ReservationScatterTable ReservationMap;
    mutable BSReadWriteLock Lock;

    bool GetReservedAngle(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatTargetLocationAngle& arAngle) const;
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;
    void Enter(BSReadWriteLock& lock) { pLock = &lock; pLock->LockForRead(); }
    void Leave() { if (pLock) pLock->UnlockRead(); }
};

// src: PC_PDB_2019 0x141095a70
bool CombatTargetMap::GetReservedAngle(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatTargetLocationAngle& arAngle) const {
    BSAutoReadLock autoLock;
    autoLock.Enter(Lock);

    bool result;
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, auiTargetID, 0);
    ReservationEntry* found = 0;
    if (ReservationMap.entries) {
        ReservationEntry* entry = &ReservationMap.entries[hash & (ReservationMap.capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == auiTargetID) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != ReservationMap.sentinel);
        }
    }
    CombatTargetReservation* reservation = 0;
    if (found) {
        reservation = found->value;
    }
    if (reservation) {
        result = reservation->GetReservedAngle(ahActor, arAngle);
    } else {
        result = false;
    }

    autoLock.Leave();
    return result;
}
}   // namespace f4m_141095a70

// @f4 0x141095cd0
// CombatTargetMap::GetReservedTargetLocation   combattargetmap.cpp:1031
namespace f4m_141095ce0 {
// addr: 0x141095ce0
// src: public symbol PC_PDB_2019 0x141095ce0
// CombatTargetMap::GetReservedTargetLocation(auiTargetID, ahActor)

class Actor_141095ce0;
class CombatTargetLocation_141095ce0;
class CombatTargetReservation_141095ce0;
class BSReadWriteLock_141095ce0;

template <int ID, int Version>
class BSUntypedPointerHandle_141095ce0
{
public:
    uint32_t iHandle;
};

template <class T>
class BSPointerHandle_141095ce0 : public BSUntypedPointerHandle_141095ce0<21, 5>
{
public:
    BSPointerHandle_141095ce0() throw() {}
    BSPointerHandle_141095ce0(const BSPointerHandle_141095ce0& other) throw() { iHandle = other.iHandle; }
};

// BSReadWriteLock::LockForRead, UnlockRead, BSCRC32::GenerateCRC
extern void BSReadWriteLock_LockForRead(BSReadWriteLock_141095ce0* self) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock_141095ce0* self) throw();
extern void BSCRC32_GenerateCRC(uint32_t& result, uint32_t value, uint32_t seed) throw();
// CombatTargetReservation::GetReservedTargetLocation
extern CombatTargetLocation_141095ce0* CombatTargetReservation_GetReservedTargetLocation(const CombatTargetReservation_141095ce0* self, BSPointerHandle_141095ce0<Actor_141095ce0> ahActor) throw();

class BSReadWriteLock_141095ce0
{
public:
    void LockForRead() throw() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() throw() { BSReadWriteLock_UnlockRead(this); }

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoReadLock_141095ce0
{
public:
    explicit BSAutoReadLock_141095ce0(BSReadWriteLock_141095ce0* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_141095ce0() throw() { if (lock) lock->UnlockRead(); }
    BSReadWriteLock_141095ce0* lock;
};

struct BSTTuple_141095ce0
{
    uint32_t key;                                   // 0x00
    CombatTargetReservation_141095ce0* value;       // 0x08
};

struct BSTScatterTableEntry_141095ce0 : public BSTTuple_141095ce0
{
    BSTScatterTableEntry_141095ce0* next;           // 0x10
};

struct BSTScatterTableIterator_141095ce0
{
    BSTScatterTableIterator_141095ce0(BSTScatterTableEntry_141095ce0* e) throw() : entry(e) {}
    bool operator!=(const BSTScatterTableIterator_141095ce0& rhs) const throw() { return entry != rhs.entry; }
    BSTScatterTableEntry_141095ce0* operator->() const throw() { return entry; }
    BSTScatterTableEntry_141095ce0* entry;
};

class CombatTargetMap_141095ce0
{
public:
    BSTScatterTableEntry_141095ce0* FindEntry(unsigned int key, uint32_t hash) const throw()
    {
        if (!entries)
            return 0;
        BSTScatterTableEntry_141095ce0* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        do
        {
            if (entry->key == key)
                return entry;
            entry = entry->next;
        } while (entry && entry != sentinel);
        return 0;
    }

    CombatTargetLocation_141095ce0* CombatTargetMap_GetReservedTargetLocation(unsigned int auiTargetID, BSPointerHandle_141095ce0<Actor_141095ce0> ahActor) const;

    char pad00[0x14];
    uint32_t capacity;                              // 0x14
    char pad18[8];
    BSTScatterTableEntry_141095ce0* sentinel;       // 0x20
    char pad28[8];
    BSTScatterTableEntry_141095ce0* entries;        // 0x30
    BSReadWriteLock_141095ce0 Lock;                 // 0x38
};

CombatTargetLocation_141095ce0* CombatTargetMap_141095ce0::CombatTargetMap_GetReservedTargetLocation(unsigned int auiTargetID, BSPointerHandle_141095ce0<Actor_141095ce0> ahActor) const
{
    BSAutoReadLock_141095ce0 guard(const_cast<BSReadWriteLock_141095ce0*>(&Lock));
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, auiTargetID, 0);
    BSTScatterTableIterator_141095ce0 it(FindEntry(auiTargetID, hash));
    if (it != BSTScatterTableIterator_141095ce0(0) && it->value)
        return CombatTargetReservation_GetReservedTargetLocation(it->value, ahActor);
    return 0;
}
}   // namespace f4m_141095ce0

// @f4 0x1410962b0
// CombatPathingGoalPolicyFindTargetLocation::GetGoalLocation   combattargetmap.cpp:1199
namespace f4m_1410962c0 {
uint8_t CombatPathingGoalPolicyFindTargetLocation_GetGoalLocation(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x6c);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x30);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>((static_cast<uint64_t>(value2) << 5) + value3 + 0x14);
        *reinterpret_cast<uint32_t*>(arg2) = value4;
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>((static_cast<uint64_t>(value2) << 5) + value3 + 0x18);
        *reinterpret_cast<uint32_t*>(arg2 + 0x4) = value6;
        const uint32_t value8 = *reinterpret_cast<const uint32_t*>((static_cast<uint64_t>(value2) << 5) + value3 + 0x1c);
        *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value8;
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    *reinterpret_cast<uint32_t*>(arg2) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg2 + 0x4) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value6;
    return 1;
}
}   // namespace f4m_1410962c0

// @f4 0x141096720
// <lambda_0151eece92aae08f506f36a18b97562b>::operator()   combatsharedpath.inl:260
namespace f4m_141096730 {
struct Object_141096730 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_141096730 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_141096730 handleRef;
};

struct PathSource_141096730 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_141096730 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_141096730* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_141096730 {
    Params_141096730* params;
};

struct __declspec(align(16)) ReferenceHolder_141096730 {
    Reference_141096730* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, Reference_141096730** reference);
float CombatUtilities_CalculateDistanceSquared(Reference_141096730* reference, const void* points);

static inline const void* PointsOrNull_141096730(const PathSource_141096730* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_141096730(const Filter_141096730* self, Reference_141096730* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared(reference, PointsOrNull_141096730(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x141096730
int lambda_0151eece_op_call(Filter_141096730* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_141096730 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, &sppartner.pointer);

    Reference_141096730* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_141096730(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_141096730

// @f4 0x1410967f0
// <lambda_ce0e782ed5bed337bfbb2512380410be>::operator()   combatsharedpath.inl:260
namespace f4m_141096800 {
struct Reference_141096730;
struct Reference_140853bf0;

struct Object_141096800 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_141096800 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_141096800 handleRef;
};

struct PathSource_141096800 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_141096800 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_141096800* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_141096800 {
    Params_141096800* params;
};

struct __declspec(align(16)) ReferenceHolder_141096800 {
    Reference_141096800* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*,Reference_141096730**);
float CombatUtilities_CalculateDistanceSquared(Reference_141096730*,const void*);

static inline const void* PointsOrNull_141096800(const PathSource_141096800* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_141096800(const Filter_141096800* self, Reference_141096800* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_141096730*)((Reference_140853bf0*)reference), PointsOrNull_141096800(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x141096800
int lambda_ce0e782e_op_call(Filter_141096800* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_141096800 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, (Reference_141096730**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_141096800* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_141096800(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_141096800

// @f4 0x141096950
// BSTArray<CombatTargetLocationData,BSTArrayHeapAllocator>::Add<unsigned int,float,float,NiPoint3>   bstarray.inl:665
namespace f4m_141096960 {
struct Angle_141096960 {
    float first;                                  
    float second;                                 
};

struct Point_141096960 {
    float x;                                      
    float y;                                      
    float z;                                      
};

struct CombatTargetLocationData_141096960 {
    unsigned int id;                              
    Angle_141096960 angle;                        
    uint32_t unk0c;                               
    uint32_t unk10;                               
    Point_141096960 point;                        
};

struct TypedHeader_141096960 {
    CombatTargetLocationData_141096960* data;     
    uint32_t capacity;                            
};

struct Array_141096960 {
    union {
        BSTArrayHeapAllocator allocator;          
        TypedHeader_141096960 typed;              
    };
    BSTArrayBase base;                            
};

struct AllocatorStorage_141096960 {
    void* unk00;                                  
    BSTArrayHeapAllocator* allocator;             
};

extern uint8_t DAT_142c4a948[];
extern uint8_t DAT_142c496c8[];

void CombatTargetLocationAngle_ctor(Angle_141096960* angle, float first, float second);


// src: PC_PDB_2019 0x141096960
uint32_t BSTArray_Add(Array_141096960* array, unsigned int id, float first, float second, const Point_141096960* point)
{
    AllocatorStorage_141096960 allocator;
    void* derivedVtable = &DAT_142c4a948;
    allocator.allocator = &array->allocator;
    allocator.unk00 = derivedVtable;

    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&allocator),
        (&array->allocator.capacity)[0],
        sizeof(CombatTargetLocationData_141096960));

    void* baseVtable = &DAT_142c496c8;
    allocator.unk00 = baseVtable;

    if (index != (uint32_t)-1) {
        float pointX = point->x;
        float pointY = point->y;
        float pointZ = point->z;
        uint32_t slot = index;
        CombatTargetLocationData_141096960* item = array->typed.data + slot;
        if (item != 0) {
            item->id = id;
            CombatTargetLocationAngle_ctor(&item->angle, first, second);
            (&item->point.x)[0] = pointX;
            (&item->point.y)[0] = pointY;
            (&item->point.z)[0] = pointZ;
        }
    }

    return index;
}
}   // namespace f4m_141096960

// @f4 0x141096a60
// BSTArray<CombatTargetLocationAngle,BSScrapArrayAllocator>::Add<float,float>   bstarray.inl:641
namespace f4m_141096a70 {
class BSScrapArrayAllocator;
uint64_t BSTArray_ConstructItems(uint64_t, uint32_t, uint32_t, float, float);

uint32_t BSTArray_Add_2(uint64_t arg1, float arg2, float arg3)
{
    const uint32_t value251 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocatorFunctor1(reinterpret_cast<BSScrapArrayAllocator*>(arg1));
    const uint32_t callResult651 = reinterpret_cast<BSTArrayBase*>((arg1 + 0x18))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value251), static_cast<uint32_t>(16));
    if (!(callResult651 == 0xffffffffu)) {
        BSTArray_ConstructItems(arg1, callResult651, 1, arg2, arg3);
    }
    return callResult651;
}
}   // namespace f4m_141096a70

// @f4 0x141096f90
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_0151eece92aae08f506f36a18b97562b> >   bstarray.h:614
namespace f4m_141096fa0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove(HandleList &list, const ProximityVisitor<0x40> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_141096fa0

// @f4 0x1410971a0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_ce0e782ed5bed337bfbb2512380410be> >   bstarray.h:614
namespace f4m_1410971b0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_2(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1410971b0

// @f4 0x141097670
// BSTArray<CombatTargetLocationAngle,BSScrapArrayAllocator>::ConstructItems<float,float>   bstarray.inl:1366
namespace f4m_141097680 {
// addr: 0x141097680
// src: reasoned layout from PC_PDB_2019 0x141097680, BSTArray ConstructItems of CombatTargetLocationAngle

extern const float DEG_360_f;

struct CombatTargetLocationAngle_141097680
{
    float fAngle;
    float fRange;
    float fMin;
    float fMax;
};

struct ScrapArray_141097680
{
    void* heap;
    CombatTargetLocationAngle_141097680* data;
};

void BSTArray_ConstructItems(ScrapArray_141097680* self, unsigned int aiStartIndex, unsigned int aiCount, float aP0, float aP1)
{
    CombatTargetLocationAngle_141097680* p = self->data + aiStartIndex;
    if (aiCount == 0)
        return;
    const float fPeriod = DEG_360_f;
    for (unsigned int i = 0; i != aiCount; ++i, ++p)
    {
        if (p)
        {
            p->fAngle = aP0;
            p->fRange = aP1;
            float r = fmodf(aP0 - aP1 * 0.5f, fPeriod);
            if (!(r >= 0.0f))
                r += fPeriod;
            p->fMin = r;
            r = fmodf(aP1 * 0.5f + aP0, fPeriod);
            if (!(r >= 0.0f))
                r += fPeriod;
            p->fMax = r;
        }
    }
}
}   // namespace f4m_141097680

// @f4 0x141097770
// BSTArray<CombatTargetArc,BSTArrayHeapAllocator>::CopyTo<CombatTargetArc,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_141097780 {
class CombatTargetArc
{
public:
    void* pTarget;
    float fData[4];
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

// src: PC_PDB_2019 0x141097780
template <>
template <>
bool BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::CopyTo<CombatTargetArc, BSScrapArrayAllocator>(BSTArray<CombatTargetArc, BSScrapArrayAllocator>& arDestArray) const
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
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(CombatTargetArc)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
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
}   // namespace f4m_141097780

// @f4 0x1410978d0
// BSTArray<CombatTargetArc,BSScrapArrayAllocator>::CopyTo<CombatTargetArc,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1410978e0 {
class CombatTargetArc
{
public:
    void* pTarget;
    float fData[4];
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

// src: PC_PDB_2019 0x1410978e0
template <>
template <>
bool BSTArray<CombatTargetArc, BSScrapArrayAllocator>::CopyTo<CombatTargetArc, BSTArrayHeapAllocator>(BSTArray<CombatTargetArc, BSTArrayHeapAllocator>& arDestArray) const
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
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(CombatTargetArc)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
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
}   // namespace f4m_1410978e0

// @f4 0x141097b70
// Find<CombatTargetArc,<lambda_39c5f911de18309455672a4963a1e4a0>,BSTArrayHeapAllocator,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:197
namespace f4m_141097b80 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

// A 32-bit handle to an actor.  src: modding community
class ActorHandle {
public:
    ActorHandle(const ActorHandle& other) : handle(other.handle) {}
    bool operator==(const ActorHandle& other) const { return handle == other.handle; }

    uint32_t handle;
};

struct CombatTarget {
    uint8_t unk00[0x10];
    ActorHandle targetHandle;
};

// src: RTTI (template argument)
struct CombatTargetArc {
    uint8_t unk00[0x10];
    CombatTarget* target;
};

struct MatchesTargetFunctor {
    bool operator()(const CombatTargetArc& arc, ActorHandle handle) const {
        return arc.target && arc.target->targetHandle == handle;
    }
};

template <class T, class F, class V>
uint32_t Find(const BSTArray<T>& arArray, const V& arValue, uint32_t aiStartIndex, const F& arFunctor) {
    uint32_t result = static_cast<uint32_t>(-1);
    for (uint32_t i = aiStartIndex; i < arArray.size && result == static_cast<uint32_t>(-1); ++i) {
        if (arFunctor(arArray[i], arValue)) {
            result = i;
        }
    }
    return result;
}

// src: RTTI (Find<CombatTargetArc, lambda, BSTArrayHeapAllocator, BSPointerHandle<Actor>>)
uint32_t Find_2(const BSTArray<CombatTargetArc>& arArray, const ActorHandle& arValue, uint32_t aiStartIndex,
                       const MatchesTargetFunctor& arFunctor) {
    return Find(arArray, arValue, aiStartIndex, arFunctor);
}
}   // namespace f4m_141097b80

// @f4 0x141097fb0
// BSTArray<CombatTargetArc,BSTArrayHeapAllocator>::ForEach<<lambda_cbda6858889cd0928f51bec4f1eceb3a> >   bstarray.h:712
namespace f4m_141097fc0 {
struct Element
{
    uint8_t unknown000[0x18];
};

class Visitor
{
public:
    uint32_t lambda_cbda6858_op_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_3(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_3(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->lambda_cbda6858_op_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141097fc0

// @f4 0x141098060
// CombatTargetMap::ForEachTargetArc<<lambda_cbda6858889cd0928f51bec4f1eceb3a> >   combattargetmap.cpp:1044
namespace f4m_141098070 {
// src: PC_PDB_2019 0x141098070

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
};

struct ArcEntry {
    unsigned int key;
    unsigned int pad;
    void* arcs;
    ArcEntry* next;
};

struct CombatTargetMap {
    char pad00[0x14];
    unsigned int count;
    char pad18[0x08];
    ArcEntry* mapEnd;
    char pad28[0x08];
    ArcEntry* table;
    BSReadWriteLock Lock;
};

extern "C" void BSTArray_ForEach_3(void* arcs, void const* functor);

struct WLock { BSReadWriteLock* p; };

struct Result { ArcEntry* e; bool ok; };
static inline void CallArcs(Result const& r, void const* f) {
    if (r.ok) BSTArray_ForEach_3((char*)r.e->arcs + 8, f);
}

extern "C" void CombatTargetMap_ForEachTargetArc(CombatTargetMap* self, unsigned int id, void const* functor)
{
    WLock lr = { &self->Lock };
    lr.p->LockForRead();
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, id, 0);
    ArcEntry* found = 0;
    ArcEntry* tbl = self->table;
    if (tbl) {
        ArcEntry* e = tbl + ((unsigned __int64)(self->count - 1) & (unsigned __int64)crc);
        if (e && e->next != found) {
            do {
                if (e->key == id) { found = e; break; }
                e = e->next;
                if (!e) break;
                if (e == self->mapEnd) break;
            } while (e);
        }
    }
    Result r = { found, found != 0 };
    CallArcs(r, functor);
    if (lr.p) lr.p->UnlockRead();
}
}   // namespace f4m_141098070

// @f4 0x14109a1e0
// CombatTargetLocationAngle::CombatTargetLocationAngle   combattargetmap.h:33
namespace f4m_14109a1f0 {
// src: PC_PDB_2019 0x14109a1f0 (CombatTargetLocationAngle::CombatTargetLocationAngle, Game/AI/Combat/CombatTargetMap.cpp)

extern const float DEG_360_f;   // DEG_360

// src: PC_PDB_2019 (CombatTargetLocationAngle)
class CombatTargetLocationAngle
{
public:
    CombatTargetLocationAngle(float afAngle, float afWidth);

    static float NormalizeAngle(float afAngle, float afFull)
    {
        float fResult = fmodf(afAngle, afFull);
        if (!(fResult >= 0.0f))
            fResult += afFull;
        return fResult;
    }

    float fAngle;   // 00
    float fWidth;   // 04
    float fStart;   // 08
    float fEnd;     // 0c
};

CombatTargetLocationAngle::CombatTargetLocationAngle(float afAngle, float afWidth)
{
    float fFull = DEG_360_f;
    fAngle = afAngle;
    fWidth = afWidth;
    float fHalfWidth = afWidth * 0.5f;
    fStart = NormalizeAngle(afAngle - fHalfWidth, fFull);
    fEnd = NormalizeAngle(afAngle + fHalfWidth, fFull);
}
}   // namespace f4m_14109a1f0

// @f4 0x14109a290
// CombatTargetLocationData::CombatTargetLocationData   combattargetmap.h:88
namespace f4m_14109a2a0 {
// Angular range: centre, width and the wrapped start/end angles.
struct AngleRange
{
    float center;
    float width;
    float start;
    float end;

    AngleRange* CombatTargetLocationAngle_ctor(float centerAngle, float widthAngle);
};

struct RangeEntry
{
    uint32_t type;
    AngleRange range;
    NiPoint3 point;

    RangeEntry* CombatTargetLocationData_ctor(uint32_t entryType, float centerAngle, float widthAngle, const NiPoint3& position);
};

RangeEntry* RangeEntry::CombatTargetLocationData_ctor(uint32_t entryType, float centerAngle, float widthAngle, const NiPoint3& position)
{
    type = entryType;
    range.CombatTargetLocationAngle_ctor(centerAngle, widthAngle);
    point.x = position.x;
    point.y = position.y;
    point.z = position.z;
    return this;
}
}   // namespace f4m_14109a2a0

// @f4 0x14109a570
// BSScrapArray<BSTTuple<float,unsigned int> >::~BSScrapArray<BSTTuple<float,unsigned int> >
namespace f4m_14109a580 {
struct BSTTupleFloatUint;  // BSTTuple<float,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<float,uint>, BSScrapArrayAllocator>
struct BSTTupleFloatUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatUintArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_14109a580

// @f4 0x14109a5a0
// BSScrapArray<CombatTargetArc>::~BSScrapArray<CombatTargetArc>
namespace f4m_14109a5b0 {
struct CombatTargetArc;  // CombatTargetArc
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<CombatTargetArc, BSScrapArrayAllocator>
struct CombatTargetArcArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CombatTargetArcArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_14109a5b0

// @f4 0x14109a5d0
// BSScrapArray<CombatTargetLocationAngle>::~BSScrapArray<CombatTargetLocationAngle>
namespace f4m_14109a5e0 {
struct CombatTargetLocationAngle;  // CombatTargetLocationAngle
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>
struct CombatTargetLocationAngleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_3();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CombatTargetLocationAngleArrayScrap::BSScrapArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_14109a5e0

// @f4 0x1410a1770
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1410a1780 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct Triangle {
  void *mesh;
  unsigned short index;
  Triangle(const Triangle &rhs) : mesh(rhs.mesh), index(rhs.index) {}
  bool operator==(const Triangle &rhs) const {
    return mesh == rhs.mesh && index == rhs.index;
  }
};
class CombatNavmeshSearchNode {
public:
  Triangle triangle;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
};
struct BSFastNavmeshEdgeHandle {
  Triangle triangle;
  unsigned edge;
};
template <class T> struct SearchArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  T &back() const { return (*this)[size - 1]; }
  void Clear() {
    if (data)
      size = 0;
  }
};
struct CombatTargetLocationData {
  char locationData[20];
  NiPoint3 position;
};
struct CombatTargetLocationSearch {
  char objectAndKeys[48];
  SearchArray<CombatTargetLocationData> GoalLocationArray;
  char targetState[36];
  unsigned uiGoalLocationIndex;
};
class CombatNavmeshSearch;
class CombatPathingRequest;
struct RequestOperations {
  void *beforeStart[9];
  bool (*StartSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
  bool (*FinishSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
struct ShapeHeader {
  unsigned short id;
  unsigned char shape, flags;
  ShapeHeader() : id(0), shape(CombatMathUtilities_ShapeT_uiShapeType), flags(0) {}
};
struct SearchSphere : ShapeHeader {
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &pos, float r) : center(pos), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct Collection;
extern int BSTArray_ForEach_2(const Collection *, const ShapeVisitor &);
struct Collection {
  bool Check(const SearchSphere &s) const {
    ShapeVisitor visitor = {s};
    return BSTArray_ForEach_2(this, visitor) == 1;
  }
};
struct CombatPathingSearchArea {
  char refData[16];
  Collection shapes;
  bool Check(const NiPoint3 &pos, float radius) const {
    return shapes.Check(SearchSphere(pos, radius));
  }
};
extern bool CombatPathingRequest_CheckLocationBlocked(const CombatPathingRequest *, const NiPoint3 &,
                          float);
class CombatPathingRequest {
public:
  RequestOperations *methods;
  char pathingData[178];
  unsigned char searchFlags;
  char searchParameters[5];
  float actorRadius;
  char combatParameters[148];
  CombatPathingSearchArea *spSearchArea;
};
struct CombatPathBuilder {
  virtual ~CombatPathBuilder();
  virtual void Start();
  virtual void Update();
  virtual float GetGoalRadius() const;
};
class CombatNavmeshSearch {
public:
  enum STATE { Searching, Success, Failed };
  virtual STATE Search() = 0;
  char heapAndQueue[0x110];
  void *pLastSearchedNode;
  char timingAndConnections[0x48];
  CombatPathBuilder *pBuilder;
  CombatPathingRequest *spRequest;
  SearchArray<CombatNavmeshSearchNode> NodeArray;
  SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
  SearchArray<CombatNavmeshSearchNode> WaypointArray;
  void *pAlternateGoalNode;
  STATE eState;

protected:
  void SetupSearch();
  bool InProgress() const { return pLastSearchedNode != 0; }
};
class CombatPathingGoalPolicyFindTargetLocation {
public:
  char goalPolicy[24];
  NiPoint3 position;
  CombatTargetLocationSearch *spTargetLocationSearch;
  NiPoint3 GetGoalLocation() const {
    if (spTargetLocationSearch)
      return spTargetLocationSearch
          ->GoalLocationArray[spTargetLocationSearch->uiGoalLocationIndex]
          .position;
    return position;
  }
};
class CombatPathingSearchPolicyStandard {
  char policy[24];
};
template <class T> class CombatPathingSearchPolicyTunnel : public T {
  char tunnel[8];
};
template <class Goal, class Policy>
class CombatNavmeshSearchT : public CombatNavmeshSearch,
                             public Goal,
                             public Policy {
public:
  STATE Search();
};
extern bool AStarSearch_Search(CombatNavmeshSearch *,
                          SearchArray<CombatNavmeshSearchNode> &,
                          SearchArray<BSFastNavmeshEdgeHandle> &, bool);
extern void AStarSearch_GetPathToNode(CombatNavmeshSearch *, const void *,
                          SearchArray<CombatNavmeshSearchNode> &,
                          SearchArray<BSFastNavmeshEdgeHandle> &);
extern unsigned BSTArray_Add_4(SearchArray<CombatNavmeshSearchNode> *,
                              const CombatNavmeshSearchNode &);

// src: PC_PDB_2019 0x1410a1780
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
                     CombatPathingSearchPolicyTunnel<
                         CombatPathingSearchPolicyStandard>>::Search() {
  if (eState != Failed) {
    STATE result = Failed;
    SetupSearch();
    bool started = InProgress();
    if (!started)
      started = spRequest->methods->StartSearch(spRequest, this);
    if (started) {
      if (AStarSearch_Search(this, NodeArray, LinkArray,
                        (spRequest->searchFlags & 1) != 0))
        result = Success;
      else
        result = !InProgress() ? Failed : Searching;
      if (result == Failed && pAlternateGoalNode) {
        AStarSearch_GetPathToNode(this, pAlternateGoalNode, NodeArray, LinkArray);
        result = Success;
      }
      if (result == Success && NodeArray.size) {
        if (NodeArray.size == 2 && Triangle(NodeArray[0].triangle) ==
                                       Triangle(NodeArray.back().triangle))
          LinkArray.Clear();
        NiPoint3 goalLocation = GetGoalLocation();
        if (NodeArray.size == 1)
          BSTArray_Add_4(&NodeArray, NodeArray[0]);
        CombatPathingRequest *request = spRequest;
        float radius = pBuilder->GetGoalRadius();
        if ((!request->spSearchArea ||
             request->spSearchArea->Check(goalLocation,
                                          request->actorRadius)) &&
            !CombatPathingRequest_CheckLocationBlocked(request, goalLocation, radius))
          NodeArray[NodeArray.size - 1].position = goalLocation;
        else
          result = Failed;
      }
    }
    eState = result;
  }
  if (eState != Searching && !spRequest->methods->FinishSearch(spRequest, this))
    eState = Failed;
  return eState;
}
}   // namespace f4m_1410a1780

// @f4 0x1410a1a60
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1410a1a70 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct Triangle {
  void *mesh;
  unsigned short index;
  Triangle(const Triangle &rhs) : mesh(rhs.mesh), index(rhs.index) {}
  bool operator==(const Triangle &rhs) const {
    return mesh == rhs.mesh && index == rhs.index;
  }
};
class CombatNavmeshSearchNode {
public:
  Triangle triangle;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
};
struct BSFastNavmeshEdgeHandle {
  Triangle triangle;
  unsigned edge;
};
template <class T> struct SearchArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  T &back() const { return (*this)[size - 1]; }
  void Clear() {
    if (data)
      size = 0;
  }
};
struct CombatTargetLocationData {
  char locationData[20];
  NiPoint3 position;
};
struct CombatTargetLocationSearch {
  char objectAndKeys[48];
  SearchArray<CombatTargetLocationData> GoalLocationArray;
  char targetState[36];
  unsigned uiGoalLocationIndex;
};
class CombatNavmeshSearch;
class CombatPathingRequest;
struct RequestOperations {
  void *beforeStart[9];
  bool (*StartSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
  bool (*FinishSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
struct ShapeHeader {
  unsigned short id;
  unsigned char shape, flags;
  ShapeHeader() : id(0), shape(CombatMathUtilities_ShapeT_uiShapeType), flags(0) {}
};
struct SearchSphere : ShapeHeader {
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &pos, float r) : center(pos), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct Collection;
extern int BSTArray_ForEach_2(const Collection *, const ShapeVisitor &);
struct Collection {
  bool Check(const SearchSphere &s) const {
    ShapeVisitor visitor = {s};
    return BSTArray_ForEach_2(this, visitor) == 1;
  }
};
struct CombatPathingSearchArea {
  char refData[16];
  Collection shapes;
  bool Check(const NiPoint3 &pos, float radius) const {
    return shapes.Check(SearchSphere(pos, radius));
  }
};
extern bool CombatPathingRequest_CheckLocationBlocked(const CombatPathingRequest *, const NiPoint3 &,
                          float);
class CombatPathingRequest {
public:
  RequestOperations *methods;
  char pathingData[178];
  unsigned char searchFlags;
  char searchParameters[5];
  float actorRadius;
  char combatParameters[148];
  CombatPathingSearchArea *spSearchArea;
};
struct CombatPathBuilder {
  virtual ~CombatPathBuilder();
  virtual void Start();
  virtual void Update();
  virtual float GetGoalRadius() const;
};
class CombatNavmeshSearch {
public:
  enum STATE { Searching, Success, Failed };
  virtual STATE Search() = 0;
  char heapAndQueue[0x110];
  void *pLastSearchedNode;
  char timingAndConnections[0x48];
  CombatPathBuilder *pBuilder;
  CombatPathingRequest *spRequest;
  SearchArray<CombatNavmeshSearchNode> NodeArray;
  SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
  SearchArray<CombatNavmeshSearchNode> WaypointArray;
  void *pAlternateGoalNode;
  STATE eState;

protected:
  void SetupSearch();
  bool InProgress() const { return pLastSearchedNode != 0; }
};
class CombatPathingGoalPolicyFindTargetLocation {
public:
  char goalPolicy[24];
  NiPoint3 position;
  CombatTargetLocationSearch *spTargetLocationSearch;
  NiPoint3 GetGoalLocation() const {
    if (spTargetLocationSearch)
      return spTargetLocationSearch
          ->GoalLocationArray[spTargetLocationSearch->uiGoalLocationIndex]
          .position;
    return position;
  }
};
class CombatPathingSearchPolicyStandard {
  char policy[24];
};
template <class Goal, class Policy>
class CombatNavmeshSearchT : public CombatNavmeshSearch,
                             public Goal,
                             public Policy {
public:
  STATE Search();
};
extern bool AStarSearch_Search(CombatNavmeshSearch *,
                          SearchArray<CombatNavmeshSearchNode> &,
                          SearchArray<BSFastNavmeshEdgeHandle> &, bool);
extern void AStarSearch_GetPathToNode(CombatNavmeshSearch *, const void *,
                          SearchArray<CombatNavmeshSearchNode> &,
                          SearchArray<BSFastNavmeshEdgeHandle> &);
extern unsigned BSTArray_Add_4(SearchArray<CombatNavmeshSearchNode> *,
                              const CombatNavmeshSearchNode &);

// src: PC_PDB_2019 0x1410a1a70
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
                     CombatPathingSearchPolicyStandard>::Search() {
  if (eState != Failed) {
    STATE result = Failed;
    SetupSearch();
    bool started = InProgress();
    if (!started)
      started = spRequest->methods->StartSearch(spRequest, this);
    if (started) {
      if (AStarSearch_Search(this, NodeArray, LinkArray,
                        (spRequest->searchFlags & 1) != 0))
        result = Success;
      else
        result = !InProgress() ? Failed : Searching;
      if (result == Failed && pAlternateGoalNode) {
        AStarSearch_GetPathToNode(this, pAlternateGoalNode, NodeArray, LinkArray);
        result = Success;
      }
      if (result == Success && NodeArray.size) {
        if (NodeArray.size == 2 && Triangle(NodeArray[0].triangle) ==
                                       Triangle(NodeArray.back().triangle))
          LinkArray.Clear();
        NiPoint3 goalLocation = GetGoalLocation();
        if (NodeArray.size == 1)
          BSTArray_Add_4(&NodeArray, NodeArray[0]);
        CombatPathingRequest *request = spRequest;
        float radius = pBuilder->GetGoalRadius();
        if ((!request->spSearchArea ||
             request->spSearchArea->Check(goalLocation,
                                          request->actorRadius)) &&
            !CombatPathingRequest_CheckLocationBlocked(request, goalLocation, radius))
          NodeArray[NodeArray.size - 1].position = goalLocation;
        else
          result = Failed;
      }
    }
    eState = result;
  }
  if (eState != Searching && !spRequest->methods->FinishSearch(spRequest, this))
    eState = Failed;
  return eState;
}
}   // namespace f4m_1410a1a70
