#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <math.h>
#include <float.h>
#include "NiPoint3.h"

// @f4 0x1425224f0
// BSPathBuilder::BuildDetailedPath   bspathbuilder.cpp:723
namespace f4m_142522500 {
class BSPathingSolution
{
public:
    void ClearCurrentDetailedPath();
    void SmoothHeights(const class BSPathingRequest* request);
    char m_unused00[0x88];
    uint32_t m_startIndex;
    uint32_t m_endIndex;
    char m_unused90[0x10];
    uint32_t m_nodeCount;
};

class IPathBuilderTracker {};
class NullPathBuilderTracker {};

class BSPathingRequest
{
public:
    IPathBuilderTracker& GetPathBuilderTracker() const;
    char m_unused00[0x3b];
    uint8_t m_flags3b;
    char m_unused3c[0x54];
    float m_distance;
    char m_unused94[0x2c];
    float m_curvature;
    char m_unusedc4[0x18];
    uint8_t m_flags;
};

class IPathBuilderTracker;
extern "C" IPathBuilderTracker* BSTSingletonImplicit_QInstance();
extern "C" void IPathBuilderTracker_Error(IPathBuilderTracker* tracker, const char* text, int start, int end);
extern "C" bool BSPathing_AdjustPathStartTangent(void* pathing, BSPathingRequest* request, BSPathingSolution& solution);
extern "C" bool BSPathing_AdjustPathEndTangent(void* pathing, BSPathingRequest* request, BSPathingSolution& solution);
extern "C" bool BSPathing_ComputePathTangents(void* pathing, BSPathingSolution& solution, bool start, bool end);
extern "C" void BSPathBuilder_ApplyMeanderSettings(void* builder);
extern "C" const char DAT_143031650[];
extern char DAT_1438a6c68;
extern void* DAT_1458ceb18;

struct RequestRef
{
    BSPathingRequest* m_ptr;
    __forceinline BSPathingRequest* get() const { return m_ptr; }
};

class BSPathBuilder
{
public:
    char m_unused00[0x38];
    BSPathingRequest* m_request;
    BSPathingSolution* m_solution;

private:
    bool BuildDetailedPath(uint32_t index);
    bool FindLoadedNodeIndices(uint32_t index, int& start, int& end);
    bool BuildDetailedPathForLoadedVirtualNodes();
    bool ValidateCurvatureOrClearTangentAtNode(BSPathingSolution& solution, uint32_t node, float curvature);
};

// src: PC_PDB_2019 0x142522500
bool BSPathBuilder::BuildDetailedPath(uint32_t index)
{
    m_solution->ClearCurrentDetailedPath();
    int start = -1;
    int end = -1;
    if (!FindLoadedNodeIndices(index, start, end))
        return true;

    m_solution->m_startIndex = start;
    m_solution->m_endIndex = end;
    bool detailed = BuildDetailedPathForLoadedVirtualNodes();
    if (!detailed)
    {
        BSPathingSolution* solution = m_solution;
        IPathBuilderTracker* tracker = m_request ? &m_request->GetPathBuilderTracker() : BSTSingletonImplicit_QInstance();
        IPathBuilderTracker_Error(tracker, DAT_143031650, solution->m_startIndex, solution->m_endIndex);
        if (m_solution->m_nodeCount < 2)
            return false;
    }

    BSPathBuilder_ApplyMeanderSettings(this);
    if (m_request->m_flags & 8)
        m_solution->SmoothHeights(m_request);
    bool startTangent = BSPathing_AdjustPathStartTangent(DAT_1458ceb18, m_request, *m_solution);
    bool endTangent = false;
    if (detailed)
        endTangent = BSPathing_AdjustPathEndTangent(DAT_1458ceb18, m_request, *m_solution);

    if (DAT_1438a6c68)
    {
        BSPathing_ComputePathTangents(DAT_1458ceb18, *m_solution, startTangent, endTangent);
        if (startTangent)
        {
            RequestRef ref = { m_request };
            if (!(ref.get()->m_flags3b & 8))
                ValidateCurvatureOrClearTangentAtNode(*m_solution, 0, ref.get()->m_curvature);
        }
        if (endTangent)
        {
            if (m_request->m_distance == 0.0f)
                ValidateCurvatureOrClearTangentAtNode(*m_solution, m_solution->m_nodeCount - 1, m_request->m_curvature);
        }
    }
    return detailed;
}
}   // namespace f4m_142522500

// @f4 0x142525900
// BSPathBuilder::FindEntryPoint   bspathbuilder.cpp:2495
namespace f4m_142525910 {
class NiPoint3 {
  public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator+=(const NiPoint3 &p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3 &operator*=(float k) {
        x *= k;
        y *= k;
        z *= k;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3 &p) const {
        return NiPoint3(x + p.x, y + p.y, z + p.z);
    }
    NiPoint3 operator-(const NiPoint3 &p) const {
        return NiPoint3(x - p.x, y - p.y, z - p.z);
    }
    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};
class BSNavmeshInfo {
  public:
    unsigned NavMeshID;
    NiPoint3 ApproxLocation;
};
class BSPathingLocation {
  public:
    NiPoint3 Location;
    const BSNavmeshInfo *pNavMesh;
    void *pNavMeshes, *spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation(const NiPoint3 &, const BSNavmeshInfo *,
                      unsigned short) throw();
    BSPathingLocation &operator=(const BSPathingLocation &) throw();
    ~BSPathingLocation() throw();
};
class BSVirtualPathingNode {
  public:
    BSPathingLocation Location;
};
struct BSNavmeshTriangle {
    unsigned short vertices[3], triangles[3];
    float height;
    unsigned triangleFlags;
    unsigned char traversalFlags;
};
template <class T> struct NavmeshArray : BSTArrayHeapAllocator, BSTArrayBase {
    const T &operator[](unsigned i) const {
        return static_cast<const T *>(data)[i];
    }
};
class BSNavmesh {
  public:
    void *vtable;
    unsigned long long refCount;
    NavmeshArray<NiPoint3> Vertices;
    NavmeshArray<BSNavmeshTriangle> Triangles;
    NiPoint3 GetCenter(unsigned short index) const {
        const BSNavmeshTriangle &triangle = Triangles[index];
        NiPoint3 center(Vertices[triangle.vertices[0]]);
        center += Vertices[triangle.vertices[1]];
        center += Vertices[triangle.vertices[2]];
        center *= 0.333333f;
        return center;
    }
};
class IPathBuilderTracker {};
class NullPathBuilderTracker : public IPathBuilderTracker {};
struct BSPathingActorAttributes {
    float fRadius;
};
class BSPathingRequest {
  public:
    char pathingParameters[192];
    BSPathingActorAttributes ActorAttributes;
};
class BSScrapArrayAllocator {
  public:
    void *pScrapHeap;
    void *pBuffer;
    unsigned uiAllocSize;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSPathingLocation_ResolveNavMeshInfoOnly(BSPathingLocation *self) throw();
extern class BSNavmeshInfo const *
BSPathingLocation_GetBestNavMeshInfo(BSPathingLocation const *self) throw();
extern bool BSNavmeshInfo_GetNavMesh(BSNavmeshInfo const *self,
                          class BSNavmesh *&aReturnNavMeshPtr) throw();
extern bool BSNavmesh_FindClosestOpenEdgeForLocation(BSNavmesh *self, class NiPoint3 const &aLocation,
                          float afRadius, unsigned short *apRetTriIndex,
                          int *apRetEdgeIndex, bool abFlipForStartNode) throw();
extern bool BSNavmesh_GetEdgeVertices(BSNavmesh *self, unsigned short ausTriIndex,
                          int aiEdgeIndex, class NiPoint3 *apRetVert1,
                          class NiPoint3 *apRetVert2) throw();
extern class BSNavmeshInfo *BSNavmesh_QNavmeshInfo(BSNavmesh const *self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, void *arFunctor,
                          unsigned int auiReserveSize,
                          unsigned int auiElemSize) throw();
extern bool BSNavmesh_FindPortalTriangles(BSNavmesh *self,
                          class BSNavmeshInfo const *apNavMeshInfo,
                          void *arOUTPortalTriangleIndicesA) throw();
extern class IPathBuilderTracker &
BSPathingRequest_GetPathBuilderTracker(BSPathingRequest const *self) throw();
extern class NullPathBuilderTracker &BSTSingletonImplicit_QInstance() throw();
extern void IPathBuilderTracker_Message(IPathBuilderTracker *self, char const *apFormatString,
                          ...) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self) throw();
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    BSScrapArray() {
        pScrapHeap = 0;
        pBuffer = 0;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        size = 0;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, &functor, 0, sizeof(T));
    }
    ~BSScrapArray() {
        if (pBuffer) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T &operator[](unsigned i) { return static_cast<T *>(pBuffer)[i]; }
};
class BSPathBuilder {
    void *vtable;
    BSPathingLocation StartLocation;
    BSPathingRequest *spRequest;
    bool FindEntryPoint(BSVirtualPathingNode *, BSVirtualPathingNode *,
                        BSPathingLocation &);
};

// src: PC_PDB_2019 0x142525910
bool BSPathBuilder::FindEntryPoint(BSVirtualPathingNode *apPrevNode,
                                   BSVirtualPathingNode *apCurrentNode,
                                   BSPathingLocation &aRetLocation) {
    BSPathingLocation_ResolveNavMeshInfoOnly(&apCurrentNode->Location);
    BSNavmesh *pcurrentMesh = 0;
    if (!BSNavmeshInfo_GetNavMesh(BSPathingLocation_GetBestNavMeshInfo(&apCurrentNode->Location), pcurrentMesh))
        return false;
    if (apCurrentNode->Location.uiClientData & 2) {
        const NiPoint3 &previous = apPrevNode->Location.Location;
        const NiPoint3 &origin =
            BSPathingLocation_GetBestNavMeshInfo(&apCurrentNode->Location)->ApproxLocation;
        float dx = previous.x - origin.x;
        float dy = previous.y - origin.y;
        float dz = previous.z - origin.z;
        float distance = sqrtf(dx * dx + dy * dy + dz * dz);
        int iedge = -1;
        unsigned short usTriIndex = 0xffff;
        if (BSNavmesh_FindClosestOpenEdgeForLocation(pcurrentMesh, apPrevNode->Location.Location,
                          distance * 2, &usTriIndex, &iedge, true)) {
            NiPoint3 point1, point2;
            BSNavmesh_GetEdgeVertices(pcurrentMesh, usTriIndex, iedge, &point1, &point2);
            NiPoint3 center = pcurrentMesh->GetCenter(usTriIndex);
            aRetLocation =
                BSPathingLocation((point1 + point2) * 0.45f + center * 0.1f,
                                  BSNavmesh_QNavmeshInfo(pcurrentMesh), usTriIndex);
            return true;
        }
    } else {
        BSScrapArray<int> portalTriangles;
        BSNavmesh_FindPortalTriangles(pcurrentMesh, BSPathingLocation_GetBestNavMeshInfo(&apPrevNode->Location),
                      &portalTriangles);
        int bestTriangle = 0xffff;
        const unsigned count = portalTriangles.size;
        for (unsigned i = 0; i < count; ++i) {
            if (spRequest->ActorAttributes.fRadius > 150 &&
                (pcurrentMesh
                     ->Triangles[static_cast<unsigned short>(
                         portalTriangles[i])]
                     .traversalFlags &
                 1))
                continue;
            if ((pcurrentMesh->GetCenter(
                     static_cast<unsigned short>(portalTriangles[i])) -
                 StartLocation.Location)
                    .Length() < FLT_MAX)
                bestTriangle = portalTriangles[i];
        }
        if (bestTriangle != 0xffff) {
            IPathBuilderTracker &tracker =
                spRequest ? BSPathingRequest_GetPathBuilderTracker(spRequest) : BSTSingletonImplicit_QInstance();
            IPathBuilderTracker_Message(&tracker, "Found valid portal");
            unsigned short index = static_cast<unsigned short>(bestTriangle);
            NiPoint3 center = pcurrentMesh->GetCenter(index);
            aRetLocation = BSPathingLocation(
                center, BSPathingLocation_GetBestNavMeshInfo(&apCurrentNode->Location), index);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142525910

// @f4 0x142526b00
// BSPathBuilder::FindClosestOpenEdge   bspathbuilder.cpp:2435
namespace f4m_142526b10 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator+=(const NiPoint3 &k) {
    x += k.x;
    y += k.y;
    z += k.z;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &k) {
    x -= k.x;
    y -= k.y;
    z -= k.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiPoint3 NiPoint3_ZERO, NiPoint3_INFINITY_POINT3;
class BSNavmesh;
class BSNavmeshInfo {
public:
  bool GetNavMesh(BSNavmesh *&) const throw();
};
class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P> class BSTSmartPointer {
  T *ptr;
};
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>
    CellPtr;
class BSPathingLocation {
public:
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  const void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation(const NiPoint3 &, const BSNavmeshInfo *,
                    unsigned short) throw();
  BSPathingLocation(const BSPathingLocation &) throw();
  const CellPtr &GetCell() const throw();
  BSPathingLocation(const NiPoint3 &, const CellPtr &) throw();
  BSPathingLocation &operator=(const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
struct BSNavmeshEdgeVertices {
  const NiPoint3 *start, *end;
};
class BSNavmesh {
public:
  BSNavmeshEdgeVertices GetEdgeVertices(unsigned short, int) throw();
  void *methods;
  size_t references;
  NiPoint3 *Vertices;
  size_t vertexCapacity, vertexCount;
  BSNavmeshTriangle *Triangles;
};
class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  void *spActionAtNode;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw(),
    BSTArrayBase_dtor(BSTArrayBase *) throw();
class BSScrapArrayAllocator {
public:
  void *heap, *data;
  unsigned capacity;
  void Deallocate() throw();
};
struct InfoList : BSScrapArrayAllocator, BSTArrayBase {
  InfoList() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  ~InfoList() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  const BSNavmeshInfo *const &operator[](unsigned i) const {
    return static_cast<const BSNavmeshInfo **>(data)[i];
  }
};
class IPathBuilderTracker;
class BSPathingRequest {
public:
  char settings[140];
  float fRadius;
  IPathBuilderTracker &GetPathBuilderTracker() const throw();
};
extern IPathBuilderTracker &BSTSingletonImplicit_QInstance() throw();
extern void IPathBuilderTracker_Error(IPathBuilderTracker *, const char *, ...) throw();
extern bool BSPathingLocation_GetNavMeshInfos(const BSPathingLocation *, InfoList &) throw();
extern bool BSNavmeshInfo_GetNavMesh(const BSNavmeshInfo *, BSNavmesh *&);
extern bool BSNavmesh_FindClosestOpenEdgeForLocation(BSNavmesh *, const NiPoint3 &, float,
                          unsigned short *, int *, bool) throw();
extern bool BSNavmeshMath_Find2DIntersection(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          const NiPoint3 &, NiPoint3 *) throw();
class BSPathBuilder {
  void *methods;
  BSPathingLocation StartLocation;
  BSPathingRequest *spRequest;
  bool FindClosestOpenEdge(BSVirtualPathingNode *, const NiPoint3 &,
                           BSPathingLocation *, bool);
};
// src: PC_PDB_2019 0x142526b10
bool BSPathBuilder::FindClosestOpenEdge(BSVirtualPathingNode *apCurrentNode,
                                        const NiPoint3 &apDestLocation,
                                        BSPathingLocation *apRetPathingLocation,
                                        bool abStartingLocation) {
  NiPoint3 bestLoc(NiPoint3_ZERO);
  float bestDist = FLT_MAX;
  unsigned bestIndex = ~0u;
  unsigned short bestTri = 0xffff;
  BSPathingLocation tempLoc(apDestLocation, apCurrentNode->Location.GetCell());
  InfoList infos;
  BSPathingLocation_GetNavMeshInfos(&tempLoc, infos);
  for (unsigned i = 0, n = infos.size; i < n; ++i) {
    BSNavmesh *pmesh = 0;
    unsigned short usTriIndex;
    int iedge;
    if (!infos[i]->GetNavMesh(pmesh) ||
        !BSNavmesh_FindClosestOpenEdgeForLocation(pmesh, apDestLocation, spRequest->fRadius, &usTriIndex,
                       &iedge, abStartingLocation))
      continue;
    BSNavmeshEdgeVertices verts = pmesh->GetEdgeVertices(usTriIndex, iedge);
    const BSNavmeshTriangle &tri = pmesh->Triangles[usTriIndex];
    NiPoint3 center(pmesh->Vertices[tri.Vertices[0]]);
    center += pmesh->Vertices[tri.Vertices[1]];
    center += pmesh->Vertices[tri.Vertices[2]];
    center *= 0.333333f;
    NiPoint3 loc(center);
    if (BSNavmeshMath_Find2DIntersection(apDestLocation, center, *verts.start, *verts.end, &loc)) {
      NiPoint3 delta(center);
      delta -= loc;
      delta *= 0.1f;
      loc += delta;
    }
    float x = loc.x - apDestLocation.x, y = loc.y - apDestLocation.y,
          z = loc.z - apDestLocation.z;
    float dist = x * x + y * y + z * z;
    if (dist < bestDist) {
      bestLoc = loc;
      bestDist = dist;
      bestIndex = i;
      bestTri = usTriIndex;
    }
  }
  if (bestIndex != ~0u) {
    *apRetPathingLocation =
        BSPathingLocation(bestLoc, infos[bestIndex], bestTri);
    return true;
  }
  IPathBuilderTracker &tracker =
      spRequest ? spRequest->GetPathBuilderTracker() : BSTSingletonImplicit_QInstance();
  IPathBuilderTracker_Error(&tracker, "Could not find any open edges nearby");
  return false;
}
}   // namespace f4m_142526b10

// @f4 0x142527ca0
// `anonymous namespace'::CheckEndLocationAgainstHighLevelPath   bspathbuilder.cpp:1688
namespace f4m_142527cb0 {
// src: PC_PDB_2019 0x142527cb0 (BSPathfinding/BSPathBuilder.cpp, anonymous namespace)
// Classifies a path end location against the last loaded virtual node of the high-level path: off that node, inside
// the goal radius, or only inside the radius widened by the additional radius.

// src: PC_PDB_2019 (BSVirtualPathingNode, 0x38 bytes; the node's location first)
class BSVirtualPathingNode
{
public:
    bool IsVirtualTeleportDoorNode() const;

    NiPoint3 Location;   // 00
    char cNodeData[0x38 - 0x0c];
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>: allocator, then the size)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->GetBuffer())[auiIndex]; }

    unsigned int uiSize;
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    unsigned int uiRefCount;                                  // 00 (BSIntrusiveRefCounted)
    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;   // 08
    int iFirstLoadedVirtualNodeIndex;                         // 88
    int iLastLoadedVirtualNodeIndex;                          // 8c
};

// src: PC_PDB_2019 (BSPathingGoal, fields this function needs)
class BSPathingGoal
{
public:
    NiPoint3 Location;      // 00
    char cLocationData[0x44 - 0x0c];
    float fGoalRadius;      // 44
};

// src: PC_PDB_2019 (BSPathingRequest, fields this function needs)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    unsigned int uiRefCount;     // 08 (BSIntrusiveRefCounted)
    char cStart[0x48 - 0x0c];
    BSPathingGoal Goal;          // 48
};

// src: PC_PDB_2019 (anonymous namespace)::CHECK_END_LOCATION_RESULT; enumerator names reasoned
enum CHECK_END_LOCATION_RESULT
{
    CELR_NOT_ON_NODE = 0,
    CELR_WITHIN_ADDITIONAL_RADIUS = 1,
    CELR_WITHIN_GOAL_RADIUS = 2
};

CHECK_END_LOCATION_RESULT CheckEndLocationAgainstHighLevelPath(const BSPathingRequest& arRequest,
                                                               const BSPathingSolution& arPathSoFar,
                                                               unsigned int auiLastLoadedVirtualNode,
                                                               const NiPoint3& arEndLocation, float afAdditionalRadius)
{
    CHECK_END_LOCATION_RESULT eResult = CELR_NOT_ON_NODE;
    if (arPathSoFar.iLastLoadedVirtualNodeIndex == auiLastLoadedVirtualNode) {
        const BSVirtualPathingNode& rNode = arPathSoFar.VirtualPathingNodes[auiLastLoadedVirtualNode];
        float fDeltaX = arEndLocation.x - rNode.Location.x;
        float fDeltaY = arEndLocation.y - rNode.Location.y;
        float fDeltaZ = arEndLocation.z - rNode.Location.z;
        float fRadius = rNode.IsVirtualTeleportDoorNode() ? 10.0f : arRequest.Goal.fGoalRadius;
        float fOuterRadius = fRadius + afAdditionalRadius;
        if (fabsf(fDeltaZ) < 180.0f) {
            float fDistSq = fDeltaY * fDeltaY + fDeltaX * fDeltaX;
            if (fDistSq < fOuterRadius * fOuterRadius) {
                eResult = CELR_WITHIN_ADDITIONAL_RADIUS;
                if (fDistSq < fRadius * fRadius)
                    eResult = CELR_WITHIN_GOAL_RADIUS;
            }
        }
    }
    return eResult;
}
}   // namespace f4m_142527cb0
