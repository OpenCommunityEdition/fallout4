#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x1424fc470
// BSNavmeshInfoSearch::Pathfind   bsnavmeshinfosearch.cpp:289
namespace f4m_1424fc480 {
class BSPathingLockData;
class BSPathingDoor;
class BSPathingSpace;
struct PathingCellHandle;
namespace BSPathing { enum DOOR_LOCK_DISPOSITION : int; }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSPathingCell {
public:
    // Preceding virtuals in the cell interface.
    virtual ~BSPathingCell();
    virtual void UnknownVirtual08() = 0;
    virtual void UnknownVirtual10() = 0;
    virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0;
    virtual bool operator==(const PathingCellHandle&) const = 0;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace>&) const = 0;
    virtual void UnknownVirtual38() = 0;
    virtual void UnknownVirtual40() = 0;
    virtual void UnknownVirtual48() = 0;
    virtual void UnknownVirtual50() = 0;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell>&) const = 0;
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

template<class T, class A> class BSTArray : public A, public BSTArrayBase {};

class BSNavmesh;
class BSCompressedNavmeshBounds;
class BSNavmeshInfo {
public:
    unsigned NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor>* pConnectedDoorsA;
    unsigned* pAdjacentMeshesA;
    BSTArray<unsigned, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount, usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell> spCell;
};

typedef const BSNavmeshInfo* Mesh;
typedef BSTSmartPointer<BSPathingDoor> Door;
template<class A> class BSNavmeshInfoPathBase {
public:
    BSTArray<Mesh,A> meshes;
    BSTArray<Door,A> doors;
};
struct BSScrapNavmeshInfoPath : BSNavmeshInfoPathBase<BSScrapArrayAllocator> {};

template<class N, class E> class AStarNode {
public:
    float fCost, fHeuristic;
};
template<class N, class E> class AStarQueue {
    float costLimit;  // guessed name
    AStarNode<N,E>* buckets[20];  // guessed: cost buckets, including the overflow bucket.
public:
    void AddNode(AStarNode<N,E>*);
};

struct BSTObjectArenaHeapAlloc {};
template<class T, class A, unsigned Count> class BSTObjectArena : public A {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
};
template<class N, class E, unsigned Count> class AStarNodeHeap :
    public BSTObjectArena<AStarNode<N,E>,BSTObjectArenaHeapAlloc,Count> {};

template<class K,class V,class Entry,class A,unsigned Bytes,unsigned Flags>
class BSTBTreePolicy : public A {
    struct Node;
    unsigned uiActiveEntry, uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};
template<class K,class V,class Table> struct BSTHashMapTraits { typedef Table table_type; };
template<class Traits> class BSTHashMapBase : public Traits, public Traits::table_type {};
template<class K,class V,class Entry,class A,unsigned Bytes,unsigned Flags> class BSTBTree :
    public BSTHashMapBase<BSTHashMapTraits<K,V,BSTBTreePolicy<K,V,Entry,A,Bytes,Flags> > > {};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
    unsigned capacity;
    union { void* heapBuffer; char localBuffer[Bytes]; }; // Inline element storage.
};
template<class T, unsigned Capacity> class BSTSmallArray :
    public BSTArray<T,BSTSmallArrayHeapAllocator<sizeof(T) * Capacity> > {};

class BSPrecisionTimer { __int64 start, limit; };  // field names guessed
class AStarSearchBase { unsigned uiUnknown08; /* meaning unknown */ };
enum CREATE_ASTARNODE_RESULT { NodeCreated, CostImproved, CostUnchanged };  // value names guessed
template<class N,class E> struct CopyConstructNodeHelper {
    AStarNodeHeap<N,E,512>& heap;
    const N& data;
};

template<class N,class E,int Connections> class AStarSearch : public AStarSearchBase {
    typedef AStarNode<N,E> Node;
    struct MapEntry { uint64_t Key; Node* Value; };
    AStarNodeHeap<N,E,512> NodeHeap;
    BSTBTree<uint64_t,Node*,MapEntry,BSTObjectArenaHeapAlloc,2048,0> AStarNodeMap;
    AStarQueue<N,E> SearchQueue;
    Node* pBestNodeSoFar;
    Node* pLastSearchedNode;
protected:
    Node* pStartAStarNode;
private:
    BSPrecisionTimer SearchTimer;
    BSTSmallArray<Node*, Connections> ConnectedNodes;
    bool bIsRunningInTasklet;

    template<class H> CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(uint64_t, float, const H&, Node*&);
public:
    Node* AddNode(uint64_t key, const N& data, float cost, float heuristic) {
        Node* node = 0;
        CopyConstructNodeHelper<N,E> helper = { NodeHeap, data };
        switch (GetOrCreateAStarNode(key, cost, helper, node)) {
        case NodeCreated:
            node->fHeuristic = heuristic;
            SearchQueue.AddNode(node);
        case CostImproved:
            return node;
        case CostUnchanged:
            return 0;
        }
        return 0;
    }
public:
    virtual ~AStarSearch();
    template<class A> bool Search(BSTArray<N,A>&, BSTArray<E,A>&, bool);
};

class BSNavmeshInfoSearch : public AStarSearch<Mesh,Door,22> {
    NiPoint3 StartLocation;
    Mesh pStartMesh;
    NiPoint3 GoalLocation;
    Mesh pGoalMesh;
    BSPathingLockData* pActorLockData;
    BSPathing::DOOR_LOCK_DISPOSITION DoorLockDisposition;
    bool bSameSpace;
    bool bReverseDoorLockCheck;
public:
    bool Pathfind(BSPathingLockData*, const NiPoint3&, Mesh, const NiPoint3&, Mesh,
                  BSScrapNavmeshInfoPath&, BSPathing::DOOR_LOCK_DISPOSITION, bool);
};

// src: PC_PDB_2019 0x1424fc480
bool BSNavmeshInfoSearch::Pathfind(BSPathingLockData* apActorLockData,
    const NiPoint3& aStartLocation, Mesh apStartMesh, const NiPoint3& aGoalLocation,
    Mesh apGoalMesh, BSScrapNavmeshInfoPath& arReturnPath,
    BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition, bool abReverseDoorLockCheck)
{
    StartLocation = aStartLocation;
    pStartMesh = apStartMesh;
    GoalLocation = aGoalLocation;
    pGoalMesh = apGoalMesh;
    DoorLockDisposition = aeDoorLockDisposition;
    pActorLockData = apActorLockData;
    bReverseDoorLockCheck = abReverseDoorLockCheck;
    bSameSpace = apStartMesh->spCell.pPtr->IsInSameSpace(apGoalMesh->spCell);

    float heuristic;
    if (bSameSpace) {
        const NiPoint3& start = pStartMesh->ApproxLocation;
        float dx = GoalLocation.x - start.x;
        float dy = GoalLocation.y - start.y;
        float dz = GoalLocation.z - start.z;
        float squaredDistance = dx * dx + dy * dy + dz * dz;
        heuristic = sqrtf(squaredDistance) * 0.1f;
    } else {
        heuristic = 1.0f;
    }
    AStarNode<Mesh,Door>* node = AddNode(reinterpret_cast<uint64_t>(apStartMesh),
                                         apStartMesh, 0.0f, heuristic);
    if (!pStartAStarNode)
        pStartAStarNode = node;
    return Search(arReturnPath.meshes, arReturnPath.doors, true);
}
}   // namespace f4m_1424fc480
