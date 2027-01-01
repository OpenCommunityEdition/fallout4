#include "f4_common.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"

// @f4 0x1411e4530
// CombatPathBuilder::FinishPath   combatpathbuilder.cpp:472
namespace f4m_1411e4540 {
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
    char pad34[4];
};
struct BSPathingNode {
    BSPathingLocation Location;
    char pad2C[72 - sizeof(BSPathingLocation)];
};
template <class T>
struct BSTArrayData : BSTArrayHeapAllocator, BSTArrayBase {
    T* data() const { return (T*)BSTArrayHeapAllocator::data; }
};
struct BSPathingSolution {
    char pad00[0x90];
    BSTArrayData<BSPathingNode> CurrentPathingNodes;
};
struct CombatPathingRequest {
    char pad00[0x48];
    BSPathingGoal Goal;
    char padGoal[0x120 - 0x48 - sizeof(BSPathingGoal)];
    BSTArrayData<BSPathingStart> OptionalStartArray;
    char padArray[0x144 - 0x120 - sizeof(BSTArrayData<BSPathingStart>)];
    uint32_t Flags;
};
struct CombatPathBuilder {
    void* vtable;
    CombatPathingRequest* spRequest;
    BSPathingSolution* spSolution;
    void FinishPath();
};
extern "C" {
    extern float DAT_14371c308, DEG_1, DAT_142c4caf0;
    void CombatPathBuilder_SetupPath(CombatPathingRequest*, BSPathingSolution*);
    BSPathingLocation* BSPathingLocation_op_assign(BSPathingLocation*, const BSPathingLocation*);
    void BSPathingGoal_SetPointToFace(BSPathingGoal*, const NiPoint3*, float);
}

void CombatPathBuilder::FinishPath() {
    BSPathingSolution* sol = this->spSolution;
    unsigned int index = 0;
    if (sol->CurrentPathingNodes.size != 0) {
        CombatPathingRequest* req = this->spRequest;
        if ((req->Goal.Location.uiFlags & 2u) > 0u) {
            BSPathingSolution* sol2 = this->spSolution;
            uint32_t count = sol2->CurrentPathingNodes.size;
            const BSPathingLocation* loc = (count == 0) ? nullptr : &sol2->CurrentPathingNodes.data()[count - 1].Location;
            uint8_t cd = req->Goal.Location.uiClientData;
            BSPathingLocation_op_assign(&req->Goal.Location, loc);
            req->Goal.Location.uiClientData = cd;
        }
    }

    CombatPathingRequest* request = this->spRequest;
    if (((unsigned char)(request->Flags >> 20) & 1) != 0) {
        BSPathingGoal_SetPointToFace(&request->Goal, &request->Goal.Location.Location, DEG_1 * DAT_14371c308);
    }

    BSPathingSolution* curSolution = this->spSolution;
    if (curSolution->CurrentPathingNodes.size != 0) {
        CombatPathBuilder_SetupPath(this->spRequest, curSolution);
        CombatPathingRequest* curRequest = this->spRequest;
        if (curRequest->OptionalStartArray.size == 0)
            return;
        BSPathingSolution* s = this->spSolution;
        const float* buffer = s->CurrentPathingNodes.size == 0 ? nullptr : (const float*)s->CurrentPathingNodes.data();
        for (uint32_t i = 0; i < curRequest->OptionalStartArray.size; ++i) {
            BSPathingStart* start = &curRequest->OptionalStartArray.data()[i];
            if (fabsf(start->Location.Location.x - buffer[0]) < DAT_142c4caf0 &&
                fabsf(start->Location.Location.y - buffer[1]) < DAT_142c4caf0) {
                start->Location.uiClientData |= 4;
                break;
            }
        }
    }
}
}   // namespace f4m_1411e4540

// @f4 0x1411e66d0
// CombatPathBuilderOpen::ConstructDetailedPath   combatpathbuilder.cpp:1383
namespace f4m_1411e66e0 {
struct NiPoint3 {
    float x, y, z;
    float DistanceSquared(const NiPoint3 &p) const {
        float dx = x - p.x, dy = y - p.y, dz = z - p.z;
        return dx * dx + dy * dy + dz * dz;
    }
};
struct BSPathingLocation {
    NiPoint3 Location;
    void *pNavMesh;
    void *pNavMeshes;
    void *spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};
struct BSPathingNode {
    BSPathingLocation Location;
    void *spActionAtNode;
    NiPoint3 Tangent;
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
    T *front() { return size ? static_cast<T *>(data) : 0; }
    T *back() {
        if (!size)
            return 0;
        return &(*this)[size - 1];
    }
    unsigned BSTArray_Add(const T &);
};
struct BSVirtualPathingNode {
    BSPathingLocation Location;
    void *spActionAtNode;
};
struct BSPathingSolution {
    unsigned refCount;
    struct {
        unsigned capacity;
        union {
            void *heap;
            BSVirtualPathingNode localNodes[2];
        };
        unsigned count;
    } VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode> CurrentPathingNodes;
    bool CombatPathBuilder_SetupIncompletePath();
};
struct CombatNavmeshSearch {
    virtual ~CombatNavmeshSearch();
    long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }
};
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
struct CombatPathingRequest {
    struct Table {
        void *precedingMethods[12];
        void (*FinishSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
    } *methods;
    unsigned refCount;
    struct {
        BSPathingLocation location;
        float radius;
    } Start;
    BSPathingGoal Goal;
    unsigned long long Restrictions[3];
    struct {
        float distanceLimit, timeLimit;
        unsigned short maxRetries;
        unsigned char flags;
    } SearchParameters;
};
struct CombatRayCastPath {
    CombatPathingRequest *spRequest;
    BSPathingLocation StartLocation, EndLocation;
    unsigned eResult;
    BSTArray<BSPathingNode> PathNodeArray;
};
class CombatPathBuilder {
  public:
    virtual ~CombatPathBuilder();
    CombatPathingRequest *spRequest;
    BSPathingSolution *spSolution;
    BSPathingLocation StartLocation;
    unsigned eState, uiStage;
    CombatNavmeshSearch *spSearch;
    void *NavmeshLock;
    BSTArray<unsigned> BadLinkArray;
    unsigned uiRetryCount;
    bool CombatPathBuilder_ConstructPath(const CombatNavmeshSearch *);
    void CombatPathBuilder_RetryPathSearch(unsigned);
};
class CombatPathBuilderOpen : public CombatPathBuilder {
    CombatRayCastPath RayCastPath;
    NiPoint3 Destination;

  protected:
    void ConstructDetailedPath();
};
extern float DAT_143724158;
extern void BSPathingLocation_op_assign(BSPathingLocation *, const BSPathingLocation *);

// src: PC_PDB_2019 0x1411e66e0
void CombatPathBuilderOpen::ConstructDetailedPath() {
    unsigned badLinks = BadLinkArray.size;
    int count = RayCastPath.PathNodeArray.size;
    if (count) {
        if ((RayCastPath.StartLocation.uiFlags & 2u) <= 0) {
            if ((RayCastPath.EndLocation.uiFlags & 2u) > 0)
                --count;
            for (int i = 0; i < count; ++i)
                spSolution->CurrentPathingNodes.BSTArray_Add(RayCastPath.PathNodeArray[i]);
        } else {
            for (int i = count - 2; i >= 0; --i)
                spSolution->CurrentPathingNodes.BSTArray_Add(RayCastPath.PathNodeArray[i]);
        }
    }
    bool success = CombatPathBuilder_ConstructPath(spSearch);
    spRequest->methods->FinishSearch(spRequest, spSearch);
    if (spSearch) {
        CombatNavmeshSearch *search = spSearch;
        spSearch = 0;
        if (search)
            search->DecRef();
    }
    if (success) {
        CombatPathingRequest *request = spRequest;
        if (!(request->Goal.Location.Location.x != Destination.x ||
              request->Goal.Location.Location.y != Destination.y ||
              request->Goal.Location.Location.z != Destination.z)) {
            BSTArray<BSPathingNode> &nodes = spSolution->CurrentPathingNodes;
            BSPathingNode *last = nodes.size ? &nodes[nodes.size - 1] : 0;
            unsigned char clientData = request->Goal.Location.uiClientData;
            BSPathingLocation_op_assign(&request->Goal.Location, &last->Location);
            request->Goal.Location.uiClientData = clientData;
        }
    } else {
        if (BadLinkArray.size != badLinks &&
            ++uiRetryCount < spRequest->SearchParameters.maxRetries) {
            CombatPathBuilder_RetryPathSearch(1);
        } else if (spSolution->CurrentPathingNodes.size &&
                   (spRequest->SearchParameters.flags & 1)) {
            BSPathingNode *last = spSolution->CurrentPathingNodes.back();
            BSPathingNode *first = spSolution->CurrentPathingNodes.front();
            if (first->Location.Location.DistanceSquared(last->Location.Location) >
                    DAT_143724158 * DAT_143724158 &&
                spSolution->CombatPathBuilder_SetupIncompletePath()) {
                success = true;
            }
        }
    }
    if (success)
        eState = 4;
    else
        eState = uiStage == 1 ? 2 : 5;
}
}   // namespace f4m_1411e66e0
