#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14078d850
// NavMeshSearchSLPoint::BuildPathToSafeStraightLine   navmeshsearchslpoint.cpp:100
namespace f4m_14078d860 {
// External routines used by this search.
void BSTArrayRefCounted_DecRefCount(void* p);                       // avoid-node array DecRefCount
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* p);                       // small-array allocator Deallocate
void BSTArrayBase_dtor(void* p);                       // BSTArrayBase destructor
void BSTArray_dtor(void* p);                       // navmesh smart-pointer array destructor
void BSNavmeshSearchFilters_ctor(void* filters, const void* request, const void* highLevel, const void* badNodes);
bool BSNavmeshSearch_BuildNodePath(void* self, const void* start, const void* goal, void* nodes, void* links, void* filters, const void* navmesh);
void INavmeshSearchFilterSet_dtor(void* p);                       // filter-set base destructor

struct BSFastNavmeshTriLocation { char opaque[32]; };
struct BSFastNavmeshEdgeHandle { char opaque[8]; };
struct BSPathingRequest { char opaque[8]; };
struct BSNavmeshInfo { char opaque[8]; };

template <class T> class BSScrapArray { public: char opaque[32]; };

// A released-by-reference-count array of avoid nodes held by the filter set.
struct BSTArrayRefCountedBSPathingAvoidNode { char opaque[8]; };

// An intrusive-reference-counted target released with an argument of one.
struct IntrusiveRefTarget {
    void* vftable;
    volatile long refCount;
};

// The allocator and array bookkeeping of the small avoid-node array.
struct SmallArrayPart {
    uint32_t flags;
    uint32_t reserved0;
    void* data;
    char inlineStorage[0x38];
    uint32_t size;
    char tail[8];
};

// Layout of the filter set built by the constructor.
struct FiltersLayout {
    char base[0x10];
    char navmeshes[0x128];
    IntrusiveRefTarget* navmeshRef;      // +0x138
    char gap[0x18];
    SmallArrayPart small;                // +0x158
    BSTArrayRefCountedBSPathingAvoidNode* avoidNodes; // +0x1b0
    char tail[8];
};

class NavMeshSearchSLPoint {
    char base[0x1e0];
    const BSPathingRequest* currentRequest;                         // +0x1e0
    const BSScrapArray<const BSNavmeshInfo*>* badNodes;             // +0x1e8
    const BSScrapArray<BSFastNavmeshEdgeHandle>* highLevelSolution; // +0x1f0
public:
    // src: PC_PDB_2019 0x14078d860
    bool BuildPathToSafeStraightLine(BSFastNavmeshTriLocation& arStartNode, BSFastNavmeshTriLocation& arGoalNode, BSScrapArray<BSFastNavmeshTriLocation>& arNodesA, BSScrapArray<BSFastNavmeshEdgeHandle>& arLinksA);
};

bool NavMeshSearchSLPoint::BuildPathToSafeStraightLine(BSFastNavmeshTriLocation& arStartNode, BSFastNavmeshTriLocation& arGoalNode, BSScrapArray<BSFastNavmeshTriLocation>& arNodesA, BSScrapArray<BSFastNavmeshEdgeHandle>& arLinksA)
{
    FiltersLayout filters;
    BSNavmeshSearchFilters_ctor(&filters, currentRequest, highLevelSolution, badNodes);
    const bool result = BSNavmeshSearch_BuildNodePath(this, &arStartNode, &arGoalNode, &arNodesA, &arLinksA, &filters, 0);

    if (filters.avoidNodes)
        BSTArrayRefCounted_DecRefCount(filters.avoidNodes);
    if ((filters.small.flags & 0x80000000u) || filters.small.data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&filters.small);
        filters.small.size = 0;
    }
    BSTArrayBase_dtor(&filters.small.size);
    IntrusiveRefTarget* ref = filters.navmeshRef;
    if (ref) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (__fastcall* ReleaseFn)(IntrusiveRefTarget*, int);
            (reinterpret_cast<ReleaseFn*>(ref->vftable))[0](ref, 1);
        }
    }
    BSTArray_dtor(filters.navmeshes);
    INavmeshSearchFilterSet_dtor(&filters);
    return result;
}
}   // namespace f4m_14078d860
