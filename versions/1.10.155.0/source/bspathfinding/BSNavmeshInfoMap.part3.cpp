#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x142514030
// BSNavmeshInfoMap::BSNavmeshInfoMap   bsnavmeshinfomap.cpp:29
namespace f4m_142514040 {
extern "C" void* DAT_143030da8;
extern "C" void* DAT_145a05f90;

struct BSNavmeshInfoMap_142514040 {
    void* vtable;
};

extern "C" BSNavmeshInfoMap_142514040* BSNavmeshInfoMap_ctor(BSNavmeshInfoMap_142514040* self)
{
    void* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_145a05f90 = reinterpret_cast<uint8_t*>(p) - 8;
    } else {
        DAT_145a05f90 = nullptr;
    }
    self->vtable = &DAT_143030da8;
    return self;
}
}   // namespace f4m_142514040

// @f4 0x142514790
// BSNavmeshInfoMap::FindPreferredConnectedNavmeshInfosFromPoint   bsnavmeshinfomap.cpp:215
namespace f4m_1425147a0 {
struct NavMeshInfo;
struct NavMeshInfoMap;
struct NavMeshInfoList;
struct SearchOrigin;

// The virtual function table of the visitor below. The visitor is a class in an unnamed namespace
// (FindPreferredConnectedNavmeshInfosWithinRadiusVisitor), so its table is referred to by address here.
extern const void* const DAT_143030de0[];

// Collects the navmesh infos connected to a starting one that lie within a radius of the origin.
struct FindWithinRadiusVisitor {
    FindWithinRadiusVisitor(NavMeshInfoList* results, const SearchOrigin* origin, float radiusSquared)
        : vtable(DAT_143030de0), results(results), origin(origin), radiusSquared(radiusSquared)
    {
    }

    const void* const* vtable;
    NavMeshInfoList* results;
    const SearchOrigin* origin;
    float radiusSquared;
};

void AddUnique_f(NavMeshInfoList* list, NavMeshInfo** info);
void BSNavmeshInfoMap_TraverseConnectedNavmeshInfos(NavMeshInfoMap* map, NavMeshInfo* start, FindWithinRadiusVisitor* visitor);

// Puts the starting navmesh info into the results and then adds every connected one within the radius.
void BSNavmeshInfoMap_FindPreferredConnectedNavmeshInfosFromPoint(NavMeshInfoMap* map, NavMeshInfo* start, const SearchOrigin* origin, float radius,
                   NavMeshInfoList* results)
{
    // The value is kept aside because the first call is given the parameter itself.
    NavMeshInfo* first = start;
    AddUnique_f(results, &start);
    FindWithinRadiusVisitor visitor(results, origin, radius * radius);
    BSNavmeshInfoMap_TraverseConnectedNavmeshInfos(map, first, &visitor);
}
}   // namespace f4m_1425147a0

// @f4 0x142514960
// BSScrapList<BSNavmeshInfo const *>::~BSScrapList<BSNavmeshInfo const *>
namespace f4m_142514970 {
extern "C" void BSTList_Clear(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* owner);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void BSScrapList_dtor(void* self)
{
    BSTList_Clear(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        ScrapHeap_Deallocate(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace f4m_142514970

// @f4 0x142514f80
// `anonymous namespace'::FindPreferredConnectedNavmeshInfosWithinRadiusVisitor::TraversePortal   bsnavmeshinfomap.cpp:173
namespace f4m_142514f90 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class BSNavmeshInfo {
public:
    uint32_t NavMeshID;
    NiPoint3 ApproxLocation;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t Find(const T& arValue) const {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i) {
            if (static_cast<const T*>(data)[i] == arValue) {
                uiFound = i;
            }
        }
        return uiFound;
    }

    void Add(const T& arValue) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        T* pSlot = static_cast<T*>(data) + uiIndex;
        if (pSlot) {
            new (pSlot) T(arValue);
        }
    }
};

static inline float SqrDistance(const NiPoint3& a, const NiPoint3& b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float fDist2D = dy * dy + dx * dx;
    float dz = a.z - b.z;
    return fDist2D + dz * dz;
}

namespace {

class FindPreferredConnectedNavmeshInfosWithinRadiusVisitor {
public:
    virtual ~FindPreferredConnectedNavmeshInfosWithinRadiusVisitor();
    virtual BSContainer::ForEachResult TraversePortal(const BSNavmeshInfo& arSourceInfo, const BSNavmeshInfo& arDestInfo, bool abIsPreferred);

    BSScrapArray<const BSNavmeshInfo*>* pResults;
    const NiPoint3* pCenter;
    float fRadiusSquared;
};

// src: PC_PDB_2019 0x142514f90
BSContainer::ForEachResult FindPreferredConnectedNavmeshInfosWithinRadiusVisitor::TraversePortal(const BSNavmeshInfo& arSourceInfo, const BSNavmeshInfo& arDestInfo, bool abIsPreferred)
{
    BSContainer::ForEachResult eResult = BSContainer::kStop;
    if (abIsPreferred) {
        if (pResults->Find(&arDestInfo) == 0xFFFFFFFF) {
            if (!(SqrDistance(arDestInfo.ApproxLocation, *pCenter) > fRadiusSquared)) {
                pResults->Add(&arDestInfo);
                eResult = BSContainer::kContinue;
            }
        }
    }
    return eResult;
}

} // namespace
}   // namespace f4m_142514f90
