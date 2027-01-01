#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"

// @f4 0x1411e74d0
// CombatPathBuilderUtilities::SmoothPath   combatpathbuilder.cpp:675
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1411e74e0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    BSNavmesh *pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};
typedef BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> EdgeArray;

// The array copy constructor receives the scrap array first, then the heap array.
// The base destructor receives only the size subobject after buffer cleanup.
extern void BSTArray_ctor(BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator> *, const EdgeArray &);
extern void BSTArrayBase_dtor(BSTArrayBase *);
// CopyTo and Add pass the owning array first, followed by the destination or element.
extern bool BSTArray_CopyTo(const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator> *, EdgeArray &);
extern unsigned BSTArray_Add(EdgeArray *, const BSFastNavmeshEdgeHandle &);
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
  public:
    BSScrapArray(const EdgeArray &source) { BSTArray_ctor(this, source); }
    ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    const T *elements() const { return static_cast<const T *>(this->data); }
    const T &operator[](unsigned index) const { return elements()[index]; }
    const T &first() const { return elements()[0]; }
    const T &last() const { return elements()[this->size - 1]; }
    const T *begin() const {
        if (!this->size)
            return 0;
        return elements();
    }
    const T *end() const {
        if (!this->size)
            return 0;
        return elements() + this->size;
    }
};

class BSPathingNode;
// Both constructors take the location storage first. The copy returns that storage
// for Add, which takes ownership of the indirect by-value location argument.
// The destructor runs on the original location at the end of each iteration.
extern void BSPathingLocation_ctor(BSPathingLocation *, const BSFastNavmeshTriLocation &);
extern BSPathingLocation *BSPathingLocation_ctor_2(BSPathingLocation *, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
// Add receives the node array, the returned location pointer and a by-value tangent.
extern unsigned BSTArray_Add_2(BSTArray<BSPathingNode, BSTArrayHeapAllocator> *, BSPathingLocation *,
                              NiPoint3);
class BSPathingSolution {
  public:
    char virtualNodeStorage[0x88];
    int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    void AddNode(const BSPathingLocation &loc, const NiPoint3 &tangent) {
        BSPathingLocation copy;
        BSTArray_Add_2(&CurrentPathingNodes, BSPathingLocation_ctor_2(&copy, loc), tangent);
    }
};

class BSPathingLockData : public BSIntrusiveRefCounted {
  public:
    virtual ~BSPathingLockData();
};

struct BSPathSmootherRayCastParams {
    float fPreferredCostMultiplier;
    BSPathingLockData *spActorLockData;
    unsigned char ucTraversalFlags;
    bool IgnoreLocks;
    BSPathSmootherRayCastParams() : spActorLockData(0) {}
    ~BSPathSmootherRayCastParams() {
        BSPathingLockData *lockData = spActorLockData;
        if (lockData && _InterlockedDecrement(reinterpret_cast<long *>(&lockData->uiRefCount)) == 0)
            delete lockData;
    }
};

class BSPathingRequest {
  public:
    void GetSmoothingParameters(BSPathSmootherRayCastParams &) const;
};

class CombatPathingRequest : public BSPathingRequest {
  public:
    char pathSettings[0x140];
    unsigned hActor;
    union {
        unsigned Flags;
        struct {
            unsigned short movementFlags;
            unsigned char smoothingFlags, requestFlags;
        };
    };
    bool SkipSmoothing() const { return (Flags >> 18) & 1; }
};

class CombatPathBuilder {
  public:
    unsigned long long builderState;
    CombatPathingRequest *spRequest;
    BSPathingSolution *spSolution;
    BSPathingLocation StartLocation;
    unsigned eState, uiStage;
    void *spSearch;
    unsigned long long NavmeshLock;
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> BadLinkArray;
};

struct IPathSmootherRayCast {
    virtual ~IPathSmootherRayCast();
};

class PathSmootherRayCastUseTrianglePath : public IPathSmootherRayCast {
    const BSScrapArray<BSFastNavmeshTriLocation> &rTrianglePath;
    char TriangleToPathTriangleIndexMap[0x30];
    BSPathSmootherRayCastParams Params;

  public:
    PathSmootherRayCastUseTrianglePath(const BSScrapArray<BSFastNavmeshTriLocation> &,
                                       const BSPathSmootherRayCastParams &);
    virtual ~PathSmootherRayCastUseTrianglePath();
};

class PathSmootherRayCastUsePreferredTris : public IPathSmootherRayCast {
    BSPathSmootherRayCastParams Params;

  public:
    PathSmootherRayCastUsePreferredTris(const BSPathSmootherRayCastParams &);
    virtual ~PathSmootherRayCastUsePreferredTris();
};

class BSPathing {
  public:
    bool PiecewiseSmoothPath(BSPathingRequest &, BSPathingSolution &, IPathSmootherRayCast &,
                             const NiPoint3 &, const NiPoint3 &, BSScrapArray<BSFastNavmeshEdgeHandle> &,
                             const BSScrapArray<BSFastNavmeshTriLocation> &,
                             const BSScrapArray<BSFastNavmeshEdgeHandle> &) const;
};
extern BSPathing *DAT_1458ceb18;
extern bool DAT_1437f0008;
extern float DAT_143724128;

namespace CombatPathBuilderUtilities {
// src: PC_PDB_2019 0x1411e74e0
bool SmoothPath(CombatPathBuilder *apBuilder,
                const BSScrapArray<BSFastNavmeshTriLocation> &arPathNodeArray,
                const BSScrapArray<BSFastNavmeshTriLocation> &arNodeArray,
                const BSScrapArray<BSFastNavmeshEdgeHandle> &arLinkArray) {
    if (!apBuilder->spRequest->SkipSmoothing() && DAT_1437f0008) {
        BSPathSmootherRayCastParams smoothingParams;
        apBuilder->spRequest->GetSmoothingParameters(smoothingParams);
        BSScrapArray<BSFastNavmeshEdgeHandle> badLinkArray(apBuilder->BadLinkArray);
        struct SmoothingResult {
            bool success;
        } result;
        if (apBuilder->spRequest->smoothingFlags & 1) {
            smoothingParams.fPreferredCostMultiplier = DAT_143724128;
            PathSmootherRayCastUseTrianglePath useTrianglePathFunctor(arPathNodeArray, smoothingParams);
            const BSFastNavmeshTriLocation &last = arNodeArray.last();
            BSPathingRequest &request = *apBuilder->spRequest;
            result.success = DAT_1458ceb18->PiecewiseSmoothPath(
                request, *apBuilder->spSolution, useTrianglePathFunctor, arNodeArray.first().Location,
                last.Location, badLinkArray, arNodeArray, arLinkArray);
        } else {
            PathSmootherRayCastUsePreferredTris usePreferredTrianglesFunctor(smoothingParams);
            const BSFastNavmeshTriLocation &last = arNodeArray.last();
            BSPathingRequest &request = *apBuilder->spRequest;
            result.success = DAT_1458ceb18->PiecewiseSmoothPath(
                request, *apBuilder->spSolution, usePreferredTrianglesFunctor,
                arNodeArray.first().Location, last.Location, badLinkArray, arNodeArray, arLinkArray);
        }
        BSTArray_CopyTo(&badLinkArray, apBuilder->BadLinkArray);
        if (!result.success && !badLinkArray.size) {
            const unsigned &count = arLinkArray.size;
            if (count)
                BSTArray_Add(&apBuilder->BadLinkArray, arLinkArray[count - 1]);
        }
        return result.success;
    }

    struct Iterator {
        const BSFastNavmeshTriLocation *ptr;
    };
    Iterator node = {arPathNodeArray.begin()};
    const BSFastNavmeshTriLocation *end = arPathNodeArray.end();
    for (; node.ptr != end; ++node.ptr) {
        BSPathingLocation location;
        BSPathingLocation_ctor(&location, *node.ptr);
        apBuilder->spSolution->AddNode(location, NiPoint3::ZERO);
        BSPathingLocation_dtor(&location);
    }
    return true;
}
} // namespace CombatPathBuilderUtilities
}   // namespace f4m_1411e74e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
