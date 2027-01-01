#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x142519da0
// INavmeshSearchFilterSet::~INavmeshSearchFilterSet   bsnavmeshsearchfilters.cpp:40
namespace f4m_142519db0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143030f80[];
}

void INavmeshSearchFilterSet_dtor(void* self)
{
    *(void**)self = DAT_143030f80;
}
}   // namespace f4m_142519db0

// @f4 0x142519fd0
// BSNavmeshSearchFilters::CanCrossEdge   bsnavmeshsearchfilters.cpp:80
namespace f4m_142519fe0 {
class BSNavmesh;
class BSNavmeshInfo;

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle, 24 bytes: the navmesh first)
struct BSFastNavmeshEdgeHandle
{
    BSNavmesh* pNavmesh;
    char cEdgeData[0x10];
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle, 16 bytes: the navmesh first)
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;
    char cTriData[0x08];
};

// src: reasoned (a navmesh triangle: its traversal flag index at 0x14)
struct BSNavmeshTriangle
{
    char cTriangleData[0x14];
    uint8_t ucTraversalFlags;   // 0x14
};

// src: PC_PDB_2019 (NavmeshSearchTraversalData, 88 bytes)
struct NavmeshSearchTraversalData
{
    NiPoint3 FromNodeCenter;                   // 0x00
    NiPoint3 ToNodeCenter;                     // 0x0c
    BSFastNavmeshEdgeHandle hFromTriAndEdge;   // 0x18
    BSFastNavmeshTriHandle hToTri;             // 0x30
    BSNavmeshTriangle* pFromTriangle;          // 0x40
    BSNavmeshTriangle* pToTriangle;            // 0x48
    float fCostUpToFromNode;                   // 0x50
};

BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh* apNavmesh);   // the navmesh's info

enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_TYPE_NONE = -1,
    EDGE_EXTRA_INFO_TYPE_PORTAL = 0,
    EDGE_EXTRA_INFO_TYPE_LEDGE_UP = 1,
    EDGE_EXTRA_INFO_TYPE_LEDGE_DOWN = 2,
};

class BSNavmesh
{
public:
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge);
};

class BSNavmeshFlagFilters
{
public:
    bool CanTraverse(unsigned int auiFromFlags, unsigned int auiToFlags, float& arfInOutCost) const;
};

// The navmesh infos of a high-level path.
class BSNavmeshInfoList
{
public:
    void* pVTable;
    BSNavmeshInfo** pInfos;     // 0x08
    uint64_t uiCapacity;        // 0x10
    uint32_t uiSize;            // 0x18

    bool Contains(const BSNavmeshInfo* apInfo) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiCount = uiSize;
        for (uint32_t i = 0; i < uiCount && uiIndex == (uint32_t)-1; ++i)
        {
            if (pInfos[i] == apInfo)
                uiIndex = i;
        }
        return uiIndex != (uint32_t)-1;
    }
};

// src: PC_PDB_2019 (NavmeshSearchHighLevelSolutionFilter, 280 bytes)
class NavmeshSearchHighLevelSolutionFilter
{
public:
    // Leaving a navmesh is allowed only into one on the high-level path.
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost)
    {
        bool bAllowed = true;
        if (arTraversalData.hFromTriAndEdge.pNavmesh != arTraversalData.hToTri.pNavmesh)
            bAllowed = pSolution->Contains(BSNavmesh_QNavmeshInfo(arTraversalData.hToTri.pNavmesh));
        return bAllowed;
    }

    const BSNavmeshInfoList* pSolution;   // 0x00
    char cFilterData[0x110];
};

// src: PC_PDB_2019 (NavmeshSearchTriangleFlagFilter)
class NavmeshSearchTriangleFlagFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const
    {
        return FlagFilters.CanTraverse(arTraversalData.pFromTriangle->ucTraversalFlags, arTraversalData.pToTriangle->ucTraversalFlags, arfInOutCost);
    }

    BSNavmeshFlagFilters FlagFilters;
    char cFilterData[0x58 - sizeof(BSNavmeshFlagFilters)];
};

// src: PC_PDB_2019 (NavmeshSearchLedgeFilter)
class NavmeshSearchLedgeFilter
{
public:
    // Ledges can only be dropped down, never climbed.
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const
    {
        switch (BSNavmesh::GetEdgeType(arTraversalData.hFromTriAndEdge))
        {
        case EDGE_EXTRA_INFO_TYPE_NONE:
        case EDGE_EXTRA_INFO_TYPE_PORTAL:
        case EDGE_EXTRA_INFO_TYPE_LEDGE_DOWN:
            return true;
        default:
            return false;
        }
    }

    char cFilterData[0x08];
};

class NavmeshSearchDoorFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const;

    char cFilterData[0x10];
};

class NavmeshSearchBadNodeFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    char cFilterData[0x10];
};

class NavmeshSearchAvoidNodeFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    char cFilterData[0x08];
};

class NavmeshSearchEdgeLengthFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    float fPreferredLength;
};

// src: PC_PDB_2019 (NavmeshSearchDistFromCenterFilter; its fields reasoned: keeps the search within a radius of a point)
class NavmeshSearchDistFromCenterFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const
    {
        bool bInside = true;
        if (fMaxDistanceSquared > 0.0f)
        {
            const float fDX = arTraversalData.ToNodeCenter.x - pCenter->x;
            const float fDY = arTraversalData.ToNodeCenter.y - pCenter->y;
            const float fDZ = arTraversalData.ToNodeCenter.z - pCenter->z;
            bInside = fDX * fDX + fDY * fDY + fDZ * fDZ <= fMaxDistanceSquared;
        }
        return bInside;
    }

    const NiPoint3* pCenter;        // 0x00
    float fMaxDistanceSquared;      // 0x08
};

// src: PC_PDB_2019 (INavmeshSearchFilterSet)
class INavmeshSearchFilterSet
{
public:
    virtual bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) = 0;
};

// src: PC_PDB_2019 (BSNavmeshSearchFilters, 448 bytes)
class BSNavmeshSearchFilters : public INavmeshSearchFilterSet
{
public:
    virtual bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;   // 0x008
    NavmeshSearchLedgeFilter LedgeFilter;                           // 0x120
    NavmeshSearchDistFromCenterFilter DistFromCenterFilter;         // 0x128
    NavmeshSearchDoorFilter DoorFilter;                             // 0x138
    NavmeshSearchBadNodeFilter BadNodeFilter;                       // 0x148
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;            // 0x158
    NavmeshSearchAvoidNodeFilter AvoidNodeFilter;                   // 0x1b0
    NavmeshSearchEdgeLengthFilter EdgeLengthFilter;                 // 0x1b8
};

// src: PC_PDB_2019 0x142519fe0
bool BSNavmeshSearchFilters::CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost)
{
    return HighLevelSolutionFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && TriangleFlagsFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && DistFromCenterFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && LedgeFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && DoorFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && BadNodeFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && AvoidNodeFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && EdgeLengthFilter.CanCrossEdge(arTraversalData, arfInOutCost);
}
}   // namespace f4m_142519fe0

// @f4 0x14251a1b0
// BSNavmeshSearchFilters::`scalar deleting destructor'
namespace f4m_14251a1c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSNavmeshSearchFilters_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSNavmeshSearchFilters_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSNavmeshSearchFilters_dtor(apArg1, apArg2);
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
}   // namespace f4m_14251a1c0

// @f4 0x14251a210
// INavmeshSearchFilterSet::`scalar deleting destructor'
namespace f4m_14251a220 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (INavmeshSearchFilterSet, vtable slot 0 is its scalar deleting destructor)
class INavmeshSearchFilterSet
{
public:
	virtual ~INavmeshSearchFilterSet() {}

	void* INavmeshSearchFilterSet_scalar_deleting_destructor(unsigned int flags);
};

void* INavmeshSearchFilterSet::INavmeshSearchFilterSet_scalar_deleting_destructor(unsigned int flags)
{
	this->INavmeshSearchFilterSet::~INavmeshSearchFilterSet();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14251a220

// @f4 0x14251a260
// NavmeshSearchAvoidNodeFilter::CanCrossEdge   bsnavmeshsearchfilters.h:319
namespace f4m_14251a270 {
extern const float DAT_142c48d60;  // the base factor

float BSPathingAvoidNodeArray_GetCostForPoint(void* source, const void* point);

// Scales *factor by the source's value at the point (+0xC of the record, BSPathingAvoidNodeArray_GetCostForPoint) plus DAT_142c48d60, when the
// holder has a source; always answers true.
bool NavmeshSearchAvoidNodeFilter_CanCrossEdge(void** holder, const char* record, float* factor)
{
    if (*holder) {
        *factor = (BSPathingAvoidNodeArray_GetCostForPoint(*holder, record + 0xC) + DAT_142c48d60) * *factor;
    }
    return true;
}
}   // namespace f4m_14251a270

// @f4 0x14251a2a0
// NavmeshSearchBadNodeFilter::CanCrossEdge   bsnavmeshsearchfilters.h:219
namespace f4m_14251a2b0 {
struct NiPoint3Value {
    float x, y, z;
};

struct BSFastNavmeshTriHandle {
    const void *mesh;
    unsigned short triangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
    bool operator==(const BSFastNavmeshEdgeHandle &rhs) const {
        return mesh == rhs.mesh && triangle == rhs.triangle && edge == rhs.edge;
    }
};

struct NavmeshSearchTraversalData {
    NiPoint3Value from;
    NiPoint3Value to;
    BSFastNavmeshEdgeHandle edge;
};

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    const T &operator[](unsigned i) const { return static_cast<const T *>(data)[i]; }
};

struct NavmeshSearchBadNodeFilter {
    const BSScrapArray<BSFastNavmeshEdgeHandle> &rBadNodes;
    float fBadNodeCostMultiplier;
    bool CanCrossEdge(const NavmeshSearchTraversalData &arTraversalData, float &arfInOutCost);
};

// src: PC_PDB_2019 0x14251a2b0
bool NavmeshSearchBadNodeFilter::CanCrossEdge(const NavmeshSearchTraversalData &arTraversalData,
                                              float &arfInOutCost) {
    bool bFound = false;
    const unsigned count = rBadNodes.size;
    for (unsigned i = 0; i < count && !bFound; ++i) {
        if (rBadNodes[i] == arTraversalData.edge) {
            arfInOutCost *= fBadNodeCostMultiplier;
            bFound = true;
        }
    }
    return true;
}
}   // namespace f4m_14251a2b0
