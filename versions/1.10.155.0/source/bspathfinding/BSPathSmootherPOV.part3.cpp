#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSPathingLocation.h"
#include <new>
#include "Setting.h"

// @f4 0x1424cc930
// BSPathSmootherPOVSearch::~BSPathSmootherPOVSearch   bspathsmootherpov.cpp:92
namespace f4m_1424cc940 {
class ScrapHeap;

extern "C" void BSTArrayBase_dtor(BSTArrayBase* array); // BSTArrayBase destructor.

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct BSPathSmootherPOVNode;
struct BSPathSmootherPOVLink;
struct BSPathSmootherPOV;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshVertHandle;

template <class Node, class Link> class AStarNode;
template <class T, unsigned int Count> class BSTSmallArray;

template <class Node, class Link, unsigned int Count>
class AStarSearch {
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<Node, Link>* node,
                                    BSTSmallArray<AStarNode<Node, Link>*, Count>& connections) = 0;

protected:
    uint64_t searchState[0x210 / sizeof(uint64_t)];
};

class BSPathSmootherPOVSearch : public AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12> {
public:
    virtual ~BSPathSmootherPOVSearch();
    virtual bool GetNodeConnections(
        const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* node,
        BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& connections);

private:
    uint64_t smootherState[2];
    BSScrapArray<BSPathSmootherPOV> pointsOfView;
    BSScrapArray<BSPathSmootherPOV*> pointLinks;
    BSScrapArray<BSFastNavmeshEdgeHandle> crossedEdges;
    BSScrapArray<BSFastNavmeshVertHandle> edgeVertices;
    BSScrapArray<BSPathSmootherPOV*> avoidPoints;
    BSScrapArray<BSPathSmootherPOV*> goalPoints;
};

// src: PC_PDB_2019 0x1424cc940
BSPathSmootherPOVSearch::~BSPathSmootherPOVSearch()
{
}
}   // namespace f4m_1424cc940

// @f4 0x1424ce170
// BSPathSmootherPOVSearch::AddPOVsFromStaticAvoidNodes   bspathsmootherpov.cpp:516
namespace f4m_1424ce180 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A thread's scrap heap.  src: f4decomp_symbols.json
class ScrapHeap {
public:
    void* Allocate(size_t auiSize, size_t auiAlignment);
};

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424ce180Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* ScrapAlloc(size_t auiSize, size_t auiAlignment);
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* MemoryManager::ScrapAlloc(size_t auiSize, size_t auiAlignment)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980.GetThreadScrapHeap()->Allocate(auiSize, auiAlignment);
}

// A point.  src: PC_PDB_2019 NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& aPt) : x(aPt.x), y(aPt.y), z(aPt.z) {}
    NiPoint3& operator=(const NiPoint3& aPt)
    {
        x = aPt.x;
        y = aPt.y;
        z = aPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO.
extern const NiPoint3 NiPoint3_ZERO;

// A sphere.  src: PC_PDB_2019 Sphere
struct Sphere {
    Sphere() : Center(NiPoint3_ZERO), fRadius(0.0f) {}

    NiPoint3 Center;
    float fRadius;
};

class BSNavmesh;
class BSNavmeshInfo;

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// An edge of a navmesh triangle.  src: PC_PDB_2019 BSFastNavmeshEdgeHandle
struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int32_t iEdgeIndex;
};

// A point on a navmesh triangle.  src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// A point of view the path smoother may pass.  src: PC_PDB_2019 BSPathSmootherPOV
struct BSPathSmootherPOV {
    enum POV_TYPE {
        POV_NONE = -1,
        POV_STATIC_AVOID_NODE = 4
    };

    BSPathSmootherPOV() : eType(POV_NONE), fCostFactor(1.0f), pAvoidNode(nullptr) {}

    POV_TYPE eType;
    Sphere SphereData;
    BSFastNavmeshEdgeHandle EdgeHandle;
    float fCostFactor;
    BSPathSmootherPOV* pAvoidNode;
};

// A static avoid node of a navmesh: a sphere and its data.
struct Unknown1424ce180AvoidNode {
    Sphere SphereData;
    uint32_t uiData;
};

// A BSScrapArray<T>.  src: PC_PDB_2019 (BSScrapArray layout)
template <class T>
class Unknown1424ce180Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit Unknown1424ce180Array(uint32_t auiReserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown1424ce180Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor&>(functor), auiReserve, sizeof(T));
    }
    ~Unknown1424ce180Array()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T& operator[](uint32_t index) const { return static_cast<T*>(pBuffer)[index]; }

    void Clear()
    {
        if (pBuffer) {
            size = 0;
        }
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1424ce180Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(pBuffer) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }
};

// A navmesh.  src: PC_PDB_2019 BSNavmesh
class BSNavmesh {
public:
    // BSNavmesh::QNavmeshInfo  src: PC_PDB_2019 0x1424acdf0
    const BSNavmeshInfo* BSNavmesh_QNavmeshInfo() const;
};

// The source of the static avoid nodes of navmeshes.
class Unknown1424ce180AvoidNodeSource {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void GetStaticAvoidNodes(const BSNavmeshInfo* apInfo, Unknown1424ce180Array<Unknown1424ce180AvoidNode>& arNodes);
};

extern Unknown1424ce180AvoidNodeSource* DAT_1459d75b8;

class BSPathingLockData;

// The size of the actor a path is for.  src: PC_PDB_2019 BSPathingActorAttributes
struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSPathingLockData* spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};


// Where a path starts.  src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// Where a path goes.  src: PC_PDB_2019 BSPathingGoal
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// The area a search may cover.  src: PC_PDB_2019 BSPathingSearchAreaRestrictions
struct BSPathingSearchAreaRestrictions {
    NiPoint3 Center;
    float fRadius;
};

class BSPathingAvoidNodeArray;

// What a path must avoid.  src: PC_PDB_2019 BSPathingRestrictions
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

// How a search weighs its paths.  src: PC_PDB_2019 BSPathingSearchParameters
struct BSPathingSearchParameters {
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;
};

// A request for a path, up to the actor's size.  src: PC_PDB_2019 BSPathingRequest (layout)
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    uint32_t uiRefCount;
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
};

static_assert(offsetof(BSPathingRequest, ActorAttributes) == 0xc0, "ActorAttributes");

// The heap of the nodes of an A* search; this function does not reach into it.  src: PC_PDB_2019 (AStarNodeHeap, 56 bytes)
struct Unknown1424ce180NodeHeap {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

// The map of the nodes of an A* search; this function does not reach into it.  src: PC_PDB_2019 (BSTBTree, 32 bytes)
struct Unknown1424ce180NodeMap {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// The open queue of an A* search; this function does not reach into it.  src: PC_PDB_2019 (AStarQueue, 168 bytes)
struct Unknown1424ce180SearchQueue {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
};

// A timer.  src: PC_PDB_2019 BSPrecisionTimer
struct BSPrecisionTimer {
    int64_t iStartTime;
    int64_t iTargetTime;
};

// A BSTSmallArray of up to 12 node pointers kept in place.  src: PC_PDB_2019 (BSTSmallArray<AStarNode*,12>)
struct Unknown1424ce180NodeArray {
    uint32_t capacity;
    union {
        void* heap;
        void* local[12];
    };
    BSTArrayBase base;
};

// An A* search over points of view.  src: PC_PDB_2019 AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>
class Unknown1424ce180AStarSearch {
public:
    virtual ~Unknown1424ce180AStarSearch();

    uint32_t uiRefCount;
    Unknown1424ce180NodeHeap NodeHeap;
    Unknown1424ce180NodeMap AStarNodeMap;
    Unknown1424ce180SearchQueue SearchQueue;
    void* pBestNodeSoFar;
    void* pLastSearchedNode;
    void* pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    Unknown1424ce180NodeArray ConnectedNodes;
    bool bIsRunningInTasklet;
};

// The search for the points of view a smoothed path passes.  src: PC_PDB_2019 BSPathSmootherPOVSearch (layout)
class BSPathSmootherPOVSearch : public Unknown1424ce180AStarSearch {
public:
    void AddPOVsFromStaticAvoidNodes();

    BSPathingRequest& rRequest;
    BSFastNavmeshTriLocation StartTriLocation;
    BSFastNavmeshTriLocation GoalTriLocation;
    void* rPreferredRayCast;
    void* rRayValidator;
    void* rNodeGenerator;
    const Unknown1424ce180Array<BSFastNavmeshTriLocation>& rTriangles;
    const void* rEdges;
    void* rBadNodes;
    Unknown1424ce180Array<BSPathSmootherPOV*> LeftPOVs;
    Unknown1424ce180Array<BSPathSmootherPOV*> RightPOVs;
    Unknown1424ce180Array<BSPathSmootherPOV*> AvoidNodePOVs;
};

static_assert(offsetof(BSPathSmootherPOVSearch, AvoidNodePOVs) == 0x268, "AvoidNodePOVs");

// Adds a point of view for every static avoid node of the navmeshes the path crosses, each navmesh once.
// src: PC_PDB_2019 0x1424ce180
void BSPathSmootherPOVSearch::AddPOVsFromStaticAvoidNodes()
{
    if (DAT_1459d75b8) {
        Unknown1424ce180Array<Unknown1424ce180AvoidNode> tempAvoidNodeArray(32);
        Unknown1424ce180Array<const BSNavmesh*> pathMeshes(32);
        for (uint32_t i = 0; i < rTriangles.size; ++i) {
            const BSNavmesh* mesh = rTriangles[i].pNavMesh;
            if (i == 0 || mesh != pathMeshes[pathMeshes.size - 1]) {
                if (pathMeshes.GetItemIndex(mesh) == (uint32_t)-1) {
                    tempAvoidNodeArray.Clear();
                    const BSNavmeshInfo* info = mesh->BSNavmesh_QNavmeshInfo();
                    if (info) {
                        DAT_1459d75b8->GetStaticAvoidNodes(info, tempAvoidNodeArray);
                        for (uint32_t j = 0; j < tempAvoidNodeArray.size; ++j) {
                            const Unknown1424ce180AvoidNode& node = tempAvoidNodeArray[j];
                            BSPathSmootherPOV* pov = new (MemoryManager::ScrapAlloc(sizeof(BSPathSmootherPOV), 8)) BSPathSmootherPOV;
                            pov->eType = BSPathSmootherPOV::POV_STATIC_AVOID_NODE;
                            pov->SphereData.Center = node.SphereData.Center;
                            pov->SphereData.fRadius = rRequest.ActorAttributes.fRadius + node.SphereData.fRadius;
                            AvoidNodePOVs.Add(pov);
                        }
                    }
                }
                pathMeshes.Add(mesh);
            }
        }
    }
}
}   // namespace f4m_1424ce180

// @f4 0x142c021d0
// `dynamic atexit destructor for 'fPOVSmootherAvoidNodeCost''
namespace f4m_142c021e0 {
// src: PC_PDB_2019 0x142b392c0: fPOVSmootherAvoidNodeCost. One definition, two functions: its dynamic initializer 0x142b392c0 and its atexit
// destructor 0x142c021e0.
SettingT<INISettingCollection> fPOVSmootherAvoidNodeCost("fPOVSmootherAvoidNodeCost:Pathfinding", 7.0f);
}   // namespace f4m_142c021e0
