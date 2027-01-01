#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <new>
#include <windows.h>
#include "BSScrapArray.h"
#include <string.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x14255b0f0
// BSNavmeshObstacleCutter::BSNavmeshObstacleCutter   bsnavmeshobstaclecutter.cpp:117
namespace f4m_14255b100 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Cuts the shapes of obstacles out of a navmesh.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSNavmeshObstacleCutter {
public:
    BSNavmeshObstacleCutter();

    void* navmesh;
    uint64_t unknown08;
    BSTArray obstacles;
};

// src: modding community (Buffout 4 PDB)
BSNavmeshObstacleCutter::BSNavmeshObstacleCutter() : navmesh(0)
{
}
}   // namespace f4m_14255b100

// @f4 0x14255b130
// BSNavmeshObstacleCutter::~BSNavmeshObstacleCutter   bsnavmeshobstaclecutter.cpp:122
namespace f4m_14255b140 {
// A reference-counted object; the count sits after the vtable pointer.  src: reasoned name
class RefObject {
public:
    virtual void Destroy();     // vtable +0
    virtual void Release();     // vtable +8
    volatile long refCount;     // +0x08
};

// Empty allocator and array-base destructors, out of line in the game.  src: reasoned name
extern "C" void BSTArrayBase_dtor(void* object);
extern "C" void BSTArrayHeapAllocator_dtor(void* object);

// The array embedded in the holder.  src: reasoned name
struct HeapArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The object being torn down.  src: reasoned name
struct ArrayHolder {
    RefObject* ref;        // +0x00
    char pad08[0x08];      // +0x08
    HeapArray array;       // +0x10
};

// Releases the holder's array storage, its members, and its reference.
void BSNavmeshObstacleCutter_dtor(ArrayHolder* self)
{
    HeapArray* array = &self->array;
    RefObject** ref = &self->ref;

    if (array->allocator.data != NULL) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);

    RefObject* object = *ref;
    if (object != NULL) {
        long count = _InterlockedDecrement(&object->refCount);
        if (count == 0)
            object->Release();
    }
}
}   // namespace f4m_14255b140

// @f4 0x14255c9b0
// BSNavmeshObstacleCutter::ResetNavmesh   bsnavmeshobstaclecutter.cpp:1124
namespace f4m_14255c9c0 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize) throw();
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
    uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize) throw();

struct ScopedMemoryContext_14255c9c0 {
    ScopedMemoryContext_14255c9c0(uint32_t auiContext) : uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }
    ~ScopedMemoryContext_14255c9c0()
    {
        etMemContextS = uiPrevious;
    }
    uint32_t uiPrevious;
};

template <uint32_t ITEM_SIZE>
struct Object_14255c9c0 {
    void Resize(uint32_t auiSize)
    {
        if (auiSize == 0) {
            if (allocator.data) {
                base.size = 0;
            }
        } else if (auiSize != base.size && auiSize > allocator.capacity) {
            bool success = allocator.capacity == 0
                ? BSTArrayHeapAllocator_Allocate(&allocator, auiSize, ITEM_SIZE)
                : BSTArrayHeapAllocator_Reallocate(&allocator, auiSize, base.size, 0, 0, ITEM_SIZE);
            if (!success) {
                return;
            }
        }
        base.size = auiSize;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI
class BSNavmesh {
public:
    bool RemoveTrianglesFromGrid(unsigned short ausFirst, unsigned short ausLast) throw();  // src: PC_PDB_2019 0x1424b18a0
    void RemovePrecutsForTriangleRange(unsigned short ausFirst, unsigned short ausLast) throw();  // src: PC_PDB_2019 0x1424b7d70
    void ClearPortalSwapsForTriangleRange(unsigned short ausFirst, unsigned short ausLast) throw();  // src: PC_PDB_2019 0x1424b8b60
    void RemoveCoverFromTriangle(unsigned short ausTriangle) throw();  // src: PC_PDB_2019 0x1424ae960

    unsigned char _00[0x10];
    Object_14255c9c0<0xc> Vertices;
    Object_14255c9c0<0x18> Triangles;
    unsigned char _40[0x88 - 0x40];
    Object_14255c9c0<8> CoverArray;
};

// src: RTTI
class BSNavmeshObstacleUndoData {
public:
    unsigned char _00[0x10];
    int eState;
    unsigned char _14[0x20 - 0x14];
    int iFirstAddedVertexIndex;
    int iAddedVertexCount;
    int iFirstAddedTriangleIndex;
    int iAddedTriangleCount;
    int iFirstAddedCoverEdgeIndex;
};

// src: PC_PDB_2019 BSNavmeshObstacleCutter
class BSNavmeshObstacleCutter {
public:
    bool ResetNavmesh(BSNavmesh& arNavmesh, BSNavmeshObstacleUndoData& arUndoData, bool abUpdateState);

    void* spObstacle;
    BSNavmeshObstacleUndoData* pUndoData;
};

// src: PC_PDB_2019 0x14255c9c0
bool BSNavmeshObstacleCutter::ResetNavmesh(BSNavmesh& arNavmesh, BSNavmeshObstacleUndoData& arUndoData,
    bool abUpdateState)
{
    ScopedMemoryContext_14255c9c0 context(0x48);
    pUndoData = &arUndoData;
    if (pUndoData->iAddedTriangleCount != 0) {
        unsigned short gridFirst = static_cast<unsigned short>(pUndoData->iFirstAddedTriangleIndex);
        unsigned short gridCount = static_cast<unsigned short>(pUndoData->iAddedTriangleCount);
        arNavmesh.RemoveTrianglesFromGrid(gridFirst, gridCount - 1 + gridFirst);
    }
    unsigned short first = static_cast<unsigned short>(arUndoData.iFirstAddedTriangleIndex);
    unsigned short count = static_cast<unsigned short>(arUndoData.iAddedTriangleCount);
    count = count + first;
    unsigned short last = count - 1;
    arNavmesh.RemovePrecutsForTriangleRange(first, last);
    arNavmesh.ClearPortalSwapsForTriangleRange(first, last);
    int end = count;
    for (unsigned short i = first; i < end; ++i) {
        arNavmesh.RemoveCoverFromTriangle(i);
    }
    arNavmesh.CoverArray.Resize(pUndoData->iFirstAddedCoverEdgeIndex);
    arNavmesh.Vertices.Resize(pUndoData->iFirstAddedVertexIndex);
    arNavmesh.Triangles.Resize(pUndoData->iFirstAddedTriangleIndex);
    if (abUpdateState) {
        pUndoData->eState = 3;
    }
    return true;
}
}   // namespace f4m_14255c9c0

// @f4 0x14255cec0
// BSNavmeshObstacleCutter::Plane::GetIntersection   bsnavmeshobstaclecutter.cpp:173
namespace f4m_14255ced0 {
extern const __m128 DAT_142c48f30;
extern const float DAT_142c4b198;
extern const float DAT_142c48d60;

struct Object_14255ced0 {
    float x;                    
    float y;                    
    float z;                    

    float Dot(const Object_14255ced0& other) const {
        return y * other.y + x * other.x + z * other.z;
    }

    Object_14255ced0 operator-(const Object_14255ced0& other) const {
        Object_14255ced0 delta;
        delta.x = x - other.x;
        delta.y = y - other.y;
        delta.z = z - other.z;
        return delta;
    }
};

struct Plane_14255ced0 {
    Object_14255ced0 normal;    
    float distance;             
};

struct Segment_14255ced0 {
    Object_14255ced0 start;     
    Object_14255ced0 end;       
};

bool BSNavmeshObstacleCutter_Plane_GetIntersection(const Plane_14255ced0* plane, const Segment_14255ced0* segment, Object_14255ced0& result)
{
    Object_14255ced0 delta = segment->end - segment->start;
    float distA = plane->normal.Dot(segment->start);
    float distB = plane->normal.Dot(segment->end);

    if ((!(distA >= plane->distance) && distB > plane->distance) ||
        (!(distB >= plane->distance) && distA > plane->distance))
    {
        float denominator = plane->normal.x * delta.x
                          + plane->normal.y * delta.y
                          + plane->normal.z * delta.z;
        float absDenominator = _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(denominator), DAT_142c48f30));

        if (absDenominator > DAT_142c4b198)
        {
            float t = (plane->distance - distA) / denominator;

            if (t >= 0.0f && !(t > DAT_142c48d60))
            {
                result.x = t * delta.x + segment->start.x;
                result.y = t * delta.y + segment->start.y;
                result.z = t * delta.z + segment->start.z;
                return true;
            }
        }
    }

    return false;
}
}   // namespace f4m_14255ced0

// @f4 0x14255d610
// BSNavmeshObstacleCutter::SplitEdge   bsnavmeshobstaclecutter.cpp:610
namespace f4m_14255d620 {
typedef unsigned short TriangleIndex;
const TriangleIndex invalidTriangle = 0xffff;
struct BSNavmeshTriangle {
    TriangleIndex Vertices[3], Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;
    void SetTriangle(unsigned edge, TriangleIndex index) {
        ClearPortal(edge);
        Triangles[edge] = index;
    }
    void ClearPortal(int edge) {
        TriangleFlags &= ~(1u << edge);
        Triangles[edge] = invalidTriangle;
    }
    void SetPortal(int edge, TriangleIndex portal) {
        TriangleFlags |= 1u << edge;
        Triangles[edge] = portal;
    }
    bool IsPortal(int edge) const { return (TriangleFlags & (1u << edge)) != 0; }
    bool HasFlag(unsigned bit) const { return ((TriangleFlags >> bit) & 1) != 0; }
};
template <class T> struct NavArray : BSTArray<T, BSTArrayHeapAllocator> {
    T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
};
struct BSNavmeshVertex;
class BSNavmesh : public BSIntrusiveRefCounted {
  public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    NavArray<BSNavmeshTriangle> Triangles;
    TriangleIndex AddTriangle(const BSNavmeshTriangle &);
    void CloneTriangleSettings(TriangleIndex, TriangleIndex);
    void DisablePortal(TriangleIndex, int);
    void SetPortalSwap(TriangleIndex, int, TriangleIndex, int);
    unsigned short GetCoverIndexForEdge(TriangleIndex, int) const;
};

// @f4-second-body 0x14255fe30
bool GetAdjacentTriAndEdge_f(BSNavmesh &arNavmesh, TriangleIndex ausTriIndex, int aiEdgeIndex,
                   TriangleIndex &arusOutAdjTriIndex, int &ariOutAdjEdgeIndex) {
    arusOutAdjTriIndex = invalidTriangle;
    ariOutAdjEdgeIndex = -1;
    const BSNavmeshTriangle &tri = arNavmesh.Triangles[ausTriIndex];
    if (!tri.IsPortal(aiEdgeIndex)) {
        TriangleIndex adjacent = tri.Triangles[static_cast<unsigned>(aiEdgeIndex)];
        if (adjacent != invalidTriangle && adjacent < arNavmesh.Triangles.size) {
            const BSNavmeshTriangle *other = &arNavmesh.Triangles[adjacent];
            if (other) {
                for (int edge = 0; edge < 3; ++edge) {
                    if (!other->IsPortal(edge) && other->Triangles[edge] == ausTriIndex) {
                        arusOutAdjTriIndex = adjacent;
                        ariOutAdjEdgeIndex = edge;
                        break;
                    }
                }
            }
        }
    }
    return arusOutAdjTriIndex != invalidTriangle && ariOutAdjEdgeIndex != -1;
}

class BSNavmeshObstacleCutter {
    friend void BSNavmeshObstacleCutter_BreakTriangleAlongEdge(BSNavmeshObstacleCutter *, BSNavmesh &, TriangleIndex, int, TriangleIndex,
                              TriangleIndex &, TriangleIndex &);
    void DisableTriangle(BSNavmesh &, TriangleIndex);
    void SetEdge(BSNavmesh &, TriangleIndex, int, TriangleIndex);
    void AddCoverToEdge(BSNavmesh &, TriangleIndex, int, TriangleIndex);
    void SplitEdge(BSNavmesh &, TriangleIndex, int, TriangleIndex);
    __forceinline void CopyCover(BSNavmesh &mesh, const BSNavmeshTriangle &tri, TriangleIndex from, int edge,
                                 TriangleIndex to) {
        if (!tri.IsPortal(edge) && tri.Triangles[static_cast<unsigned>(edge)] == invalidTriangle) {
            TriangleIndex cover = mesh.GetCoverIndexForEdge(from, edge);
            if (cover != invalidTriangle)
                AddCoverToEdge(mesh, to, edge, cover);
        }
    }
};

// The cutter arrives first at both split calls and is forwarded to SetEdge and DisableTriangle.
// @f4-second-body 0x14255dae0
void BSNavmeshObstacleCutter_BreakTriangleAlongEdge(BSNavmeshObstacleCutter *self, BSNavmesh &arNavmesh, TriangleIndex ausTriIndex,
                   int aiSplitEdgeIndex, TriangleIndex ausCutVertIndex, TriangleIndex &arusOutTri0,
                   TriangleIndex &arusOutTri1) {
    const BSNavmeshTriangle &source = arNavmesh.Triangles[ausTriIndex];
    TriangleIndex startVertex = source.Vertices[static_cast<unsigned>(aiSplitEdgeIndex)];
    TriangleIndex endVertex = source.Vertices[static_cast<unsigned>((aiSplitEdgeIndex + 1) % 3)];
    TriangleIndex oppositeVertex = source.Vertices[static_cast<unsigned>((aiSplitEdgeIndex + 2) % 3)];

    BSNavmeshTriangle tri0, tri1;
    TriangleIndex ustri0Verts[3] = {invalidTriangle, invalidTriangle, invalidTriangle};
    ustri0Verts[aiSplitEdgeIndex % 3] = startVertex;
    ustri0Verts[(aiSplitEdgeIndex + 1) % 3] = ausCutVertIndex;
    ustri0Verts[(aiSplitEdgeIndex + 2) % 3] = oppositeVertex;
    tri0.Vertices[0] = ustri0Verts[0];
    tri0.Vertices[1] = ustri0Verts[1];
    tri0.Vertices[2] = ustri0Verts[2];

    TriangleIndex ustri1Verts[3];
    ustri1Verts[aiSplitEdgeIndex % 3] = ausCutVertIndex;
    ustri1Verts[(aiSplitEdgeIndex + 1) % 3] = endVertex;
    ustri1Verts[(aiSplitEdgeIndex + 2) % 3] = oppositeVertex;
    tri1.Vertices[0] = ustri1Verts[0];
    tri1.Vertices[1] = ustri1Verts[1];
    tri1.Vertices[2] = ustri1Verts[2];

    arusOutTri0 = arNavmesh.AddTriangle(tri0);
    arusOutTri1 = arNavmesh.AddTriangle(tri1);
    arNavmesh.CloneTriangleSettings(ausTriIndex, arusOutTri0);
    arNavmesh.CloneTriangleSettings(ausTriIndex, arusOutTri1);

    const int prev = (aiSplitEdgeIndex + 2) % 3;
    const int next = (aiSplitEdgeIndex + 1) % 3;
    BSNavmeshTriangle &orig = arNavmesh.Triangles[ausTriIndex];
    BSNavmeshTriangle &a = arNavmesh.Triangles[arusOutTri0];
    BSNavmeshTriangle &b = arNavmesh.Triangles[arusOutTri1];
    if (orig.IsPortal(aiSplitEdgeIndex))
        arNavmesh.DisablePortal(ausTriIndex, aiSplitEdgeIndex);
    a.SetTriangle(aiSplitEdgeIndex, invalidTriangle);
    a.SetTriangle(next, arusOutTri1);
    TriangleIndex adj;
    int edge;
    if (orig.IsPortal(prev)) {
        arNavmesh.SetPortalSwap(ausTriIndex, prev, arusOutTri0, prev);
        a.SetPortal(prev, orig.Triangles[prev]);
    } else {
        TriangleIndex adjacent = orig.Triangles[static_cast<unsigned>(prev)];
        a.SetTriangle(prev, adjacent);
        if (GetAdjacentTriAndEdge_f(arNavmesh, ausTriIndex, prev, adj, edge))
            self->SetEdge(arNavmesh, adj, edge, arusOutTri0);
    }

    b.SetTriangle(aiSplitEdgeIndex, invalidTriangle);
    if (orig.IsPortal(next)) {
        arNavmesh.SetPortalSwap(ausTriIndex, next, arusOutTri1, next);
        b.SetPortal(next, orig.Triangles[next]);
    } else {
        TriangleIndex adjacent = orig.Triangles[static_cast<unsigned>(next)];
        b.SetTriangle(next, adjacent);
        if (GetAdjacentTriAndEdge_f(arNavmesh, ausTriIndex, next, adj, edge))
            self->SetEdge(arNavmesh, adj, edge, arusOutTri1);
    }
    b.SetTriangle(prev, arusOutTri0);
    self->DisableTriangle(arNavmesh, ausTriIndex);
}

// src: PC_PDB_2019 0x14255d620
void BSNavmeshObstacleCutter::SplitEdge(BSNavmesh &arNavmesh, TriangleIndex ausPrimaryTriIndex,
                                        int aiPrimarySplitEdgeIndex, TriangleIndex ausCutVertIndex) {
    TriangleIndex usnewPrimaryTriIndex0 = invalidTriangle, usnewPrimaryTriIndex1 = invalidTriangle;
    TriangleIndex usprevPrimaryAdjTris[2] = {invalidTriangle, invalidTriangle};
    int usprevPrimaryAdjEdges[2] = {-1, -1};
    GetAdjacentTriAndEdge_f(arNavmesh, ausPrimaryTriIndex, (aiPrimarySplitEdgeIndex + 2) % 3, usprevPrimaryAdjTris[0],
                  usprevPrimaryAdjEdges[0]);
    GetAdjacentTriAndEdge_f(arNavmesh, ausPrimaryTriIndex, (aiPrimarySplitEdgeIndex + 1) % 3, usprevPrimaryAdjTris[1],
                  usprevPrimaryAdjEdges[1]);
    if (arNavmesh.Triangles[ausPrimaryTriIndex]
            .Vertices[static_cast<unsigned>((aiPrimarySplitEdgeIndex + 2) % 3)] == ausCutVertIndex)
        return;

    TriangleIndex usnewSecondaryTriIndex0 = invalidTriangle, usnewSecondaryTriIndex1 = invalidTriangle;
    TriangleIndex usprevSecondaryAdjTris[2] = {invalidTriangle, invalidTriangle};
    int usprevSecondaryAdjEdges[2] = {-1, -1};
    TriangleIndex secondaryIndex = invalidTriangle;
    int secondaryEdge = -1;
    bool cutAtVertex = false;
    if (GetAdjacentTriAndEdge_f(arNavmesh, ausPrimaryTriIndex, aiPrimarySplitEdgeIndex, secondaryIndex, secondaryEdge)) {
        const BSNavmeshTriangle *other = &arNavmesh.Triangles[secondaryIndex];
        if (!other->HasFlag(5)) {
            GetAdjacentTriAndEdge_f(arNavmesh, secondaryIndex, (secondaryEdge + 2) % 3, usprevSecondaryAdjTris[0],
                          usprevSecondaryAdjEdges[0]);
            GetAdjacentTriAndEdge_f(arNavmesh, secondaryIndex, (secondaryEdge + 1) % 3, usprevSecondaryAdjTris[1],
                          usprevSecondaryAdjEdges[1]);
            cutAtVertex = other->Vertices[static_cast<unsigned>((secondaryEdge + 2) % 3)] == ausCutVertIndex;
        } else {
            secondaryIndex = invalidTriangle;
            secondaryEdge = -1;
        }
    }
    if (cutAtVertex)
        return;

    BSNavmeshObstacleCutter_BreakTriangleAlongEdge(this, arNavmesh, ausPrimaryTriIndex, aiPrimarySplitEdgeIndex, ausCutVertIndex,
                  usnewPrimaryTriIndex0, usnewPrimaryTriIndex1);
    if (secondaryIndex != invalidTriangle && static_cast<unsigned>(secondaryEdge) <= 2)
        BSNavmeshObstacleCutter_BreakTriangleAlongEdge(this, arNavmesh, secondaryIndex, secondaryEdge, ausCutVertIndex, usnewSecondaryTriIndex0,
                      usnewSecondaryTriIndex1);
    SetEdge(arNavmesh, usnewPrimaryTriIndex0, aiPrimarySplitEdgeIndex, usnewSecondaryTriIndex1);
    SetEdge(arNavmesh, usnewPrimaryTriIndex1, aiPrimarySplitEdgeIndex, usnewSecondaryTriIndex0);
    SetEdge(arNavmesh, usnewSecondaryTriIndex0, secondaryEdge, usnewPrimaryTriIndex1);
    SetEdge(arNavmesh, usnewSecondaryTriIndex1, secondaryEdge, usnewPrimaryTriIndex0);

    const BSNavmeshTriangle &primaryTriangle = arNavmesh.Triangles[ausPrimaryTriIndex];
    const BSNavmeshTriangle *secondaryTriangle =
        secondaryIndex != invalidTriangle ? &arNavmesh.Triangles[secondaryIndex] : 0;
    int prevPrimary = (aiPrimarySplitEdgeIndex + 2) % 3;
    int nextPrimary = (aiPrimarySplitEdgeIndex + 1) % 3;
    if (!primaryTriangle.IsPortal(prevPrimary) &&
        primaryTriangle.Triangles[static_cast<unsigned>(prevPrimary)] == invalidTriangle) {
        TriangleIndex cover = arNavmesh.GetCoverIndexForEdge(ausPrimaryTriIndex, prevPrimary);
        if (cover != invalidTriangle)
            AddCoverToEdge(arNavmesh, usnewPrimaryTriIndex0, prevPrimary, cover);
    }
    if (!primaryTriangle.IsPortal(nextPrimary) &&
        primaryTriangle.Triangles[static_cast<unsigned>(nextPrimary)] == invalidTriangle) {
        TriangleIndex cover = arNavmesh.GetCoverIndexForEdge(ausPrimaryTriIndex, nextPrimary);
        if (cover != invalidTriangle)
            AddCoverToEdge(arNavmesh, usnewPrimaryTriIndex1, nextPrimary, cover);
    }
    unsigned nextSecondary = (secondaryEdge + 1) % 3, prevSecondary = (secondaryEdge + 2) % 3;
    if (usnewSecondaryTriIndex0 != invalidTriangle && secondaryTriangle)
        CopyCover(arNavmesh, *secondaryTriangle, secondaryIndex, prevSecondary, usnewSecondaryTriIndex0);
    if (usnewSecondaryTriIndex1 != invalidTriangle && secondaryTriangle)
        CopyCover(arNavmesh, *secondaryTriangle, secondaryIndex, nextSecondary, usnewSecondaryTriIndex1);
}
}   // namespace f4m_14255d620

// @f4 0x14255dad0
// BSNavmeshObstacleCutter::BreakTriangleAlongEdge   bsnavmeshobstaclecutter.cpp:452
namespace f4m_14255dae0 {
struct BSNavmeshVertex { NiPoint3 Location; };
class BSNavmeshObstacleData;
class BSNavmeshObstacleUndoData;
template<class T> class NiPointer;
template<> class NiPointer<BSNavmeshObstacleData>
{
public:
    BSNavmeshObstacleData* m_pObject;
};

// src: PC_PDB_2019 BSNavmeshTriangle
struct BSNavmeshTriangle {
    unsigned short GetVert(unsigned int aiVertIndex) const { return Vertices[aiVertIndex]; }   // 0x140023a80

    __forceinline void SetTri(unsigned index, unsigned short adjacent)
    {
        ClearPortal(int(index));
        Triangles[index] = adjacent;
    }
    __forceinline void ClearPortal(int index)
    {
        TriangleFlags &= ~(1u << index);
        Triangles[index] = 0xffff;
    }
    __forceinline void SetPortal(int index, unsigned short portal)
    {
        TriangleFlags |= 1u << index;
        Triangles[index] = portal;
    }
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

// src: PC_PDB_2019 BSNavmesh (members up to Triangles)
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    unsigned short AddTriangle(const BSNavmeshTriangle& aTriangle);
    void CloneTriangleSettings(unsigned short ausSource, unsigned short ausDest);
    void DisablePortal(unsigned short ausTri, int aiEdge);
    void SetPortalSwap(unsigned short ausTri, int aiEdge, unsigned short ausSwapTri, int aiSwapEdge);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// src: PC_PDB_2019 BSNavmeshObstacleCutter
class BSNavmeshObstacleCutter {
    NiPointer<BSNavmeshObstacleData> spObstacle;
    BSNavmeshObstacleUndoData* pUndoData;
    BSTArray<unsigned short, BSTArrayHeapAllocator> OverlappedTriangles;
    void BreakTriangleAlongEdge(BSNavmesh& arNavmesh, unsigned short ausTriIndex, int aiSplitEdgeIndex,
                                unsigned short ausCutVertIndex, unsigned short& arusOutTri0, unsigned short& arusOutTri1);
    void SetEdge(BSNavmesh& arNavmesh, unsigned short ausTri, int aiEdge, unsigned short ausAdjTri);
    void DisableTriangle(BSNavmesh& arNavmesh, unsigned short ausTri);
};

static_assert(sizeof(BSNavmeshTriangle)==24 && sizeof(BSNavmeshObstacleCutter)==40, "navigation layouts");

// src: PC_PDB_2019 0x14255dae0
void BSNavmeshObstacleCutter::BreakTriangleAlongEdge(BSNavmesh& arNavmesh, unsigned short ausTriIndex, int aiSplitEdgeIndex,
                                                     unsigned short ausCutVertIndex, unsigned short& arusOutTri0,
                                                     unsigned short& arusOutTri1)
{
    const BSNavmeshTriangle& kTri = static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[ausTriIndex];

    const unsigned short usNextVert = kTri.GetVert((aiSplitEdgeIndex + 1) % 3);
    const unsigned short usPrevVert = kTri.GetVert((aiSplitEdgeIndex + 2) % 3);
    BSNavmeshTriangle tri0;
    BSNavmeshTriangle tri1;
    {
        unsigned short ustri0Verts[3] = { 0xFFFF, 0xFFFF, 0xFFFF };
        ustri0Verts[aiSplitEdgeIndex % 3] = kTri.GetVert(aiSplitEdgeIndex);
        ustri0Verts[(aiSplitEdgeIndex + 1) % 3] = ausCutVertIndex;
        ustri0Verts[(aiSplitEdgeIndex + 2) % 3] = usPrevVert;
        tri0.Vertices[0] = ustri0Verts[0];
        tri0.Vertices[1] = ustri0Verts[1];
        tri0.Vertices[2] = ustri0Verts[2];
    }
    {
        unsigned short ustri1Verts[3];
        ustri1Verts[aiSplitEdgeIndex % 3] = ausCutVertIndex;
        ustri1Verts[(aiSplitEdgeIndex + 1) % 3] = usNextVert;
        ustri1Verts[(aiSplitEdgeIndex + 2) % 3] = usPrevVert;
        tri1.Vertices[0] = ustri1Verts[0];
        tri1.Vertices[1] = ustri1Verts[1];
        tri1.Vertices[2] = ustri1Verts[2];
    }

    int iNext = (aiSplitEdgeIndex + 1) % 3;
    int iPrev = (aiSplitEdgeIndex + 2) % 3;
    arusOutTri0 = arNavmesh.AddTriangle(tri0);
    arusOutTri1 = arNavmesh.AddTriangle(tri1);
    arNavmesh.CloneTriangleSettings(ausTriIndex, arusOutTri0);
    arNavmesh.CloneTriangleSettings(ausTriIndex, arusOutTri1);

    BSNavmeshTriangle* pTriangles = static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data);
    BSNavmeshTriangle& rTri = pTriangles[ausTriIndex];
    BSNavmeshTriangle& rTri0 = static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[arusOutTri0]; 
    BSNavmeshTriangle& rTri1 = static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[arusOutTri1]; 
    if (rTri.TriangleFlags & (1 << aiSplitEdgeIndex))
        arNavmesh.DisablePortal(ausTriIndex, aiSplitEdgeIndex);

    // new triangle 0
    rTri0.SetTri(aiSplitEdgeIndex, 0xFFFF);
    rTri0.SetTri(iNext, arusOutTri1);
    if (rTri.TriangleFlags & (1 << iPrev)) {
        arNavmesh.SetPortalSwap(ausTriIndex, iPrev, arusOutTri0, iPrev);
        rTri0.SetPortal(iPrev, rTri.Triangles[iPrev]);
    } else {
        unsigned short usAdj = rTri.Triangles[(unsigned int)iPrev];
        rTri0.SetTri(iPrev, usAdj);
        const BSNavmeshTriangle& kOld = static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[ausTriIndex];
        if (!(kOld.TriangleFlags & (1 << iPrev))) {
            unsigned short usAdjTri = kOld.Triangles[(unsigned int)iPrev];
            if (usAdjTri != 0xFFFF && usAdjTri < arNavmesh.Triangles.size) {
                const BSNavmeshTriangle* pAdj = &static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[usAdjTri];
                if (pAdj) {
                    int iAdjEdge = -1;
                    for (int i = 0; i < 3; ++i) {
                        if (!(pAdj->TriangleFlags & (1 << i)) && pAdj->Triangles[i] == ausTriIndex) {
                            iAdjEdge = i;
                            break;
                        }
                    }
                    if (iAdjEdge != -1)
                        SetEdge(arNavmesh, usAdjTri, iAdjEdge, arusOutTri0);
                }
            }
        }
    }

    // new triangle 1
    rTri1.SetTri(aiSplitEdgeIndex, 0xFFFF);
    if (rTri.TriangleFlags & (1 << iNext)) {
        arNavmesh.SetPortalSwap(ausTriIndex, iNext, arusOutTri1, iNext);
        rTri1.SetPortal(iNext, rTri.Triangles[iNext]);
    } else {
        unsigned short usAdj = rTri.Triangles[(unsigned int)iNext];
        rTri1.SetTri(iNext, usAdj);
        const BSNavmeshTriangle& kOld = static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[ausTriIndex];
        if (!(kOld.TriangleFlags & (1 << iNext))) {
            unsigned short usAdjTri = kOld.Triangles[(unsigned int)iNext];
            if (usAdjTri != 0xFFFF && usAdjTri < arNavmesh.Triangles.size) {
                const BSNavmeshTriangle* pAdj = &static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[usAdjTri];
                if (pAdj) {
                    int iAdjEdge = -1;
                    for (int i = 0; i < 3; ++i) {
                        if (!(pAdj->TriangleFlags & (1 << i)) && pAdj->Triangles[i] == ausTriIndex) {
                            iAdjEdge = i;
                            break;
                        }
                    }
                    if (iAdjEdge != -1)
                        SetEdge(arNavmesh, usAdjTri, iAdjEdge, arusOutTri1);
                }
            }
        }
    }
    rTri1.SetTri(iPrev, arusOutTri0);

    DisableTriangle(arNavmesh, ausTriIndex);
}
}   // namespace f4m_14255dae0

// @f4 0x14255e030
// BSNavmeshObstacleCutter::BreakTriangleWithInteriorVert   bsnavmeshobstaclecutter.cpp:313
namespace f4m_14255e040 {
class BSNavmesh;
class NiPoint3;

enum { kInvalidNavmeshIndex = 0xffff };

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(BSNavmesh* mesh, uint16_t triangleIndex) : navmesh(mesh), triangle(triangleIndex) {}

    BSNavmesh* navmesh;
    uint16_t triangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle() : BSFastNavmeshTriHandle(0, kInvalidNavmeshIndex), edge(-1) {}
    BSFastNavmeshEdgeHandle(BSNavmesh* mesh, uint16_t triangleIndex, int edgeIndex)
        : BSFastNavmeshTriHandle(mesh, triangleIndex), edge(edgeIndex)
    {}

    bool IsValid() const;

    int edge;
};

struct BSNavmeshTriangle {
    bool HasPortal(int edge) const { return ((edgeFlags >> edge) & 1u) != 0; }
    bool HasCover(int edge) const { return (edgeFlags & (0x10000u << edge)) > 0; }

    void SetInternalEdge(int edge, uint16_t triangle)
    {
        edgeFlags &= ~(1u << edge);
        adjacentTriangles[edge] = triangle;
    }

    void SetPortalEdge(int edge, uint16_t portal)
    {
        edgeFlags |= 1u << edge;
        adjacentTriangles[edge] = portal;
    }

    uint16_t vertices[3];
    uint16_t adjacentTriangles[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

class BSNavmeshTriangleArray : public BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> {};

struct BSIntrusiveRefCounted {
    long refCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);
    uint16_t AddTriangle(const BSNavmeshTriangle& triangle);
    void CloneTriangleSettings(uint16_t source, uint16_t destination);
    uint16_t GetCoverIndexForEdge(uint16_t triangle, int edge) const;
    void SetPortalSwap(uint16_t sourceTriangle, int sourceEdge, uint16_t targetTriangle, int targetEdge);

    BSNavmeshTriangle& Triangle(uint16_t index) { return triangles[index]; }
    uint32_t TriangleCount() const { return triangles.size; }

private:
    BSTArray<NiPoint3, BSTArrayHeapAllocator> vertices;
    BSNavmeshTriangleArray triangles;
};

inline bool BSFastNavmeshEdgeHandle::IsValid() const
{
    return navmesh && triangle < navmesh->TriangleCount() && static_cast<unsigned int>(edge) <= 2;
}

class BSNavmeshObstacleCutter {
    void BreakTriangleWithInteriorVert(BSNavmesh& navmesh, uint16_t triangle, uint16_t interiorVertex);
    void SetEdge(BSNavmesh& navmesh, uint16_t triangle, int edge, uint16_t adjacentTriangle);
    void AddCoverToEdge(BSNavmesh& navmesh, uint16_t triangle, int edge, uint16_t cover);
    void DisableTriangle(BSNavmesh& navmesh, uint16_t triangle);
};

// src: PC_PDB_2019 0x14255e040
void BSNavmeshObstacleCutter::BreakTriangleWithInteriorVert(BSNavmesh& navmesh, uint16_t triangle,
                                                         uint16_t interiorVertex)
{
    const uint16_t vertexA = navmesh.Triangle(triangle).vertices[0];
    const uint16_t vertexB = navmesh.Triangle(triangle).vertices[1];
    const uint16_t vertexC = navmesh.Triangle(triangle).vertices[2];

    BSFastNavmeshEdgeHandle matchingAB;
    BSFastNavmeshEdgeHandle matchingBC;
    BSFastNavmeshEdgeHandle matchingCA;
    BSNavmesh::GetMatchingEdge(BSFastNavmeshEdgeHandle(&navmesh, triangle, 0), matchingAB);
    BSNavmesh::GetMatchingEdge(BSFastNavmeshEdgeHandle(&navmesh, triangle, 1), matchingBC);
    BSNavmesh::GetMatchingEdge(BSFastNavmeshEdgeHandle(&navmesh, triangle, 2), matchingCA);

    BSNavmeshTriangle triangleAB;
    BSNavmeshTriangle triangleBC;
    BSNavmeshTriangle triangleCA;
    triangleAB.vertices[0] = vertexA;
    triangleAB.vertices[1] = vertexB;
    triangleAB.vertices[2] = interiorVertex;
    triangleBC.vertices[0] = interiorVertex;
    triangleBC.vertices[1] = vertexB;
    triangleBC.vertices[2] = vertexC;
    triangleCA.vertices[0] = vertexA;
    triangleCA.vertices[1] = interiorVertex;
    triangleCA.vertices[2] = vertexC;

    const uint16_t indexAB = navmesh.AddTriangle(triangleAB);
    const uint16_t indexBC = navmesh.AddTriangle(triangleBC);
    const uint16_t indexCA = navmesh.AddTriangle(triangleCA);
    navmesh.CloneTriangleSettings(triangle, indexAB);
    navmesh.CloneTriangleSettings(triangle, indexBC);
    navmesh.CloneTriangleSettings(triangle, indexCA);

    const BSNavmeshTriangle& original = navmesh.Triangle(triangle);
    BSNavmeshTriangle& splitAB = navmesh.Triangle(indexAB);
    BSNavmeshTriangle& splitBC = navmesh.Triangle(indexBC);
    BSNavmeshTriangle& splitCA = navmesh.Triangle(indexCA);

    splitAB.SetInternalEdge(1, indexBC);
    splitAB.SetInternalEdge(2, indexCA);
    splitBC.SetInternalEdge(0, indexAB);
    splitBC.SetInternalEdge(2, indexCA);
    splitCA.SetInternalEdge(0, indexAB);
    splitCA.SetInternalEdge(1, indexBC);

    if (!original.HasPortal(0)) {
        if (matchingAB.IsValid()) {
            splitAB.SetInternalEdge(0, matchingAB.triangle);
            SetEdge(navmesh, matchingAB.triangle, matchingAB.edge, indexAB);
        } else {
            splitAB.SetInternalEdge(0, kInvalidNavmeshIndex);
            if (original.HasCover(0)) {
                const uint16_t cover = navmesh.GetCoverIndexForEdge(triangle, 0);
                if (cover != kInvalidNavmeshIndex)
                    AddCoverToEdge(navmesh, indexAB, 0, cover);
            }
        }
    } else {
        splitAB.SetPortalEdge(0, original.adjacentTriangles[0]);
        navmesh.SetPortalSwap(triangle, 0, indexAB, 0);
    }

    if (!original.HasPortal(1)) {
        if (matchingBC.IsValid()) {
            splitBC.SetInternalEdge(1, matchingBC.triangle);
            SetEdge(navmesh, matchingBC.triangle, matchingBC.edge, indexBC);
        } else {
            splitBC.SetInternalEdge(1, kInvalidNavmeshIndex);
            if (original.HasCover(1)) {
                const uint16_t cover = navmesh.GetCoverIndexForEdge(triangle, 1);
                if (cover != kInvalidNavmeshIndex)
                    AddCoverToEdge(navmesh, indexBC, 1, cover);
            }
        }
    } else {
        splitBC.SetPortalEdge(1, original.adjacentTriangles[1]);
        navmesh.SetPortalSwap(triangle, 1, indexBC, 1);
    }

    if (!original.HasPortal(2)) {
        if (matchingCA.IsValid()) {
            splitCA.SetInternalEdge(2, matchingCA.triangle);
            SetEdge(navmesh, matchingCA.triangle, matchingCA.edge, indexCA);
        } else {
            splitCA.SetInternalEdge(2, kInvalidNavmeshIndex);
            if (original.HasCover(2)) {
                const uint16_t cover = navmesh.GetCoverIndexForEdge(triangle, 2);
                if (cover != kInvalidNavmeshIndex)
                    AddCoverToEdge(navmesh, indexCA, 2, cover);
            }
        }
    } else {
        splitCA.SetPortalEdge(2, original.adjacentTriangles[2]);
        navmesh.SetPortalSwap(triangle, 2, indexCA, 2);
    }

    DisableTriangle(navmesh, triangle);
}
}   // namespace f4m_14255e040

// @f4 0x14255e4a0
// BSNavmeshObstacleCutter::DisableTriangle   bsnavmeshobstaclecutter.cpp:704
namespace f4m_14255e4b0 {
// src: PC_PDB_2019 0x14255e4b0

class BSNavmesh;
class BSNavmeshVertex;
class BSNavmeshObstacleUndoData;

class BSNavmeshTriangle
{
public:
    bool IsDisabled() const { return (flags >> 5) & 1; }
    void SetDisabled() { flags |= 0x20; }

    int unk00;          // 0x00
    int unk04;          // 0x04
    int unk08;          // 0x08
    int unk0c;          // 0x0c
    uint32_t flags;     // 0x10
    int unk14;          // 0x14
};

template <class T, class Allocator>
class BSTArray
{
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(allocator.data)[index];
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(functor, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
            *pEntry = arValue;
    }
    return index;
}

class BSNavmesh
{
public:
    uint64_t refCount;      // 0x00
    void* vtable;           // 0x08
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;       // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;    // 0x28
};

class BSNavmeshObstacleUndoData
{
public:
    void* vtable;           // 0x00
    int refCount;           // 0x08
    int unk0c;              // 0x0c
    int unk10;              // 0x10
    int unk14;              // 0x14
    void* spObstacle;       // 0x18
    int vertexCount;        // 0x20
    int unk24;              // 0x24
    int triangleCount;      // 0x28
    int unk2c;              // 0x2c
    int coverEdgeCount;     // 0x30
    int unk34;              // 0x34
    BSTArray<unsigned short, BSTArrayHeapAllocator> OverlappedTriangles;    // 0x38
};

class BSNavmeshObstacleCutter
{
public:
    void* spObstacle;                        // 0x00
    BSNavmeshObstacleUndoData* pUndoData;    // 0x08

private:
    void DisableTriangle(BSNavmesh& arNavmesh, unsigned short ausTriIndex);
};

void BSNavmeshObstacleCutter::DisableTriangle(BSNavmesh& arNavmesh, unsigned short ausTriIndex)
{
    if (arNavmesh.Triangles[ausTriIndex].IsDisabled())
        return;

    BSNavmeshTriangle& rTriangle = arNavmesh.Triangles[ausTriIndex];
    if (pUndoData && ausTriIndex < pUndoData->triangleCount)
        AppendValue(pUndoData->OverlappedTriangles, ausTriIndex);

    rTriangle.SetDisabled();
}
}   // namespace f4m_14255e4b0

// @f4 0x14255e570
// BSNavmeshObstacleCutter::AddCoverToEdge   bsnavmeshobstaclecutter.cpp:565
namespace f4m_14255e580 {
// src: PC_PDB_2019 0x14255e580 (BSPathfinding/BSNavmeshObstacleCutter.cpp)
// BSNavmeshObstacleCutter::AddCoverToEdge: before giving an edge of an original triangle new cover, remember the
// cover index it had (first write wins) so that undoing the cut can restore it.

class BSNavmesh {
public:
    unsigned short GetCoverIndexForEdge(unsigned short aTriIndex, int aEdgeIndex) const;
    void AddCoverToEdge(unsigned short aTriIndex, int aEdgeIndex, unsigned short aCoverIndex);
};

// src: PC_PDB_2019 (BSNavmeshTriangleHandle / BSNavmeshEdgeHandle)
struct BSNavmeshTriangleHandle {
    BSNavmeshTriangleHandle(unsigned short aTriIndex) : pNavmesh(0), iTriangle(aTriIndex) {}

    BSNavmesh* pNavmesh;
    unsigned short iTriangle;
};

struct BSNavmeshEdgeHandle {
    BSNavmeshEdgeHandle(unsigned short aTriIndex, int aEdgeIndex) : Triangle(aTriIndex), iEdge(aEdgeIndex) {}

    BSNavmeshTriangleHandle Triangle;
    int iEdge;
};

// BSTHashMap<BSNavmeshEdgeHandle, unsigned short> (BSTScatterTableKernel members by address)
class BSNavmeshEdgeCoverMap {
public:
    struct Entry;
    struct NoOpPreviousValueFunctor {};

    int BSTScatterTableKernel_SetAtIfNotPresent(Entry* apEntries, unsigned int auiHash, const BSNavmeshEdgeHandle& arKey,
        const unsigned short& arValue, NoOpPreviousValueFunctor& arFunctor);   // SetAtIfNotPresent<NoOpPreviousValueFunctor>
    void BSTScatterTableBase_Rehash();                                                      // Rehash

    void SetAt(unsigned short aTriIndex, int aEdgeIndex, const unsigned short& arValue)
    {
        unsigned int uiHash = aTriIndex * 4 + aEdgeIndex;
        BSNavmeshEdgeHandle key(aTriIndex, aEdgeIndex);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAtIfNotPresent(pEntries, uiHash, key, arValue, functor))
            BSTScatterTableBase_Rehash();
    }

    void SetAt(const BSNavmeshEdgeHandle& arKey, const unsigned short& arValue)
    {
        unsigned int uiHash = arKey.Triangle.iTriangle * 4 + arKey.iEdge;
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAtIfNotPresent(pEntries, uiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash();
    }

    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pSentinel;
    void* pAllocatorPad;
    Entry* pEntries;
};

struct BSNavmeshObstacleUndoData {
    char cHeader[0x28];
    int iOriginalTriangleCount;
    char cData[0xd0 - 0x2c];
    BSNavmeshEdgeCoverMap OriginalCoverMap;
};

class BSNavmeshObstacleCutter {
    void AddCoverToEdge(BSNavmesh& arNavmesh, unsigned short aTriIndex, int aEdgeIndex, unsigned short aCoverIndex);

    void* spObstacle;
    BSNavmeshObstacleUndoData* pUndoData;
};

void BSNavmeshObstacleCutter::AddCoverToEdge(BSNavmesh& arNavmesh, unsigned short aTriIndex, int aEdgeIndex, unsigned short aCoverIndex)
{
    if (aTriIndex < pUndoData->iOriginalTriangleCount)
    {
        unsigned short usCover = arNavmesh.GetCoverIndexForEdge(aTriIndex, aEdgeIndex);
        pUndoData->OriginalCoverMap.SetAt(aTriIndex, aEdgeIndex, usCover);
    }
    arNavmesh.AddCoverToEdge(aTriIndex, aEdgeIndex, aCoverIndex);
}
}   // namespace f4m_14255e580

// @f4 0x14255e670
// BSNavmeshObstacleCutter::SetEdge   bsnavmeshobstaclecutter.cpp:579
namespace f4m_14255e680 {
class BSNavmesh;
class BSNavmeshInfo;
class BSNavmeshObstacleData;
struct BSNavmeshVertex;

// src: PDB 1.10.155 (struct BSNavmeshTriangle, size 0x18)
struct BSNavmeshTriangle
{
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t uiData;
    uint32_t uiCoverData;

    bool HasEdgeExtraInfo(int aiEdge) const { return (uiData & (1 << aiEdge)) != 0; }
    uint16_t GetTriangle(uint32_t auiEdge) const { return Triangles[auiEdge]; }
    void SetTriangle(uint32_t auiEdge, uint16_t ausTriangle) { Triangles[auiEdge] = ausTriangle; }
    void ClearEdgeExtraInfo(int aiEdge)
    {
        uiData &= ~(1 << aiEdge);
        Triangles[aiEdge] = 0xffff;
    }
};

// src: PDB 1.10.155 (struct BSNavmeshTriHandle)
struct BSNavmeshTriHandle
{
    BSNavmeshInfo* pNavMeshInfo;
    uint16_t usTriIndex;
};

// src: PDB 1.10.155 (struct BSNavmeshEdgeHandle)
struct BSNavmeshEdgeHandle : public BSNavmeshTriHandle
{
    int32_t iEdgeIndex;

    BSNavmeshEdgeHandle(BSNavmeshInfo* apNavMeshInfo, uint16_t ausTriIndex, int32_t aiEdgeIndex)
    {
        pNavMeshInfo = apNavMeshInfo;
        usTriIndex = ausTriIndex;
        iEdgeIndex = aiEdgeIndex;
    }

    bool operator==(const BSNavmeshEdgeHandle& arOther) const
    {
        return pNavMeshInfo == arOther.pNavMeshInfo && usTriIndex == arOther.usTriIndex && iEdgeIndex == arOther.iEdgeIndex;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>
{
    unsigned int operator()(const BSNavmeshEdgeHandle& arKey) const
    {
        return arKey.iEdgeIndex + arKey.usTriIndex * 4;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiAllocatorHeader;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    struct NoOpPreviousValueFunctor
    {
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    // Q14: SetAt is defined in the same translation unit in the game (template in BSTScatterTable), so the compiler
    // knows &edgeHandle does not escape and can load pEntries before completing the edgeHandle stores.
    template <class Functor>
    __declspec(noalias) bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    unsigned int GetHash(const key_type& arKey) const { return hash_policy()(arKey); }

    entry_type* Find(unsigned int auiHash, const key_type& arKey) const
    {
        return FindEntry(kAllocator.pEntries, auiHash, arKey);
    }

    void SetAt(unsigned int auiHash, const key_type& arKey, const mapped_type& arValue)
    {
        NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, auiHash, arKey, arValue, kNoOp))
        {
            Rehash();
        }
    }

    entry_type* FindEntry(entry_type* apEntries, unsigned int auiHash, const key_type& arKey) const
    {
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[auiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
                        return pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pSentinel);
            }
        }
        return 0;
    }

private:
    void Rehash();
};

typedef BSTScatterTableBase<BSTScatterTableTraits<
    BSNavmeshEdgeHandle,
    unsigned short,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage> >,
    8> >
    EdgeHandleTable;

// src: PDB 1.10.155 (class BSNavmeshObstacleUndoData, offsets from ctor 0x142560f10)
class BSNavmeshObstacleUndoData : public NiRefObject
{
public:
    int32_t eState;                                                    // 0x10
    BSNavmeshObstacleData* spObstacle;                                 // 0x18
    int32_t iFirstAddedVertexIndex;                                    // 0x20
    int32_t iAddedVertexCount;                                         // 0x24
    int32_t iFirstAddedTriangleIndex;                                  // 0x28
    int32_t iAddedTriangleCount;                                       // 0x2c
    int32_t iFirstAddedCoverEdgeIndex;                                 // 0x30
    int32_t iAddedCoverEdgeCount;                                      // 0x34
    BSTArray<uint16_t, BSTArrayHeapAllocator> DisabledTrianglesA;      // 0x38
    BSTArray<uint16_t, BSTArrayHeapAllocator> BoundsTrianglesA;        // 0x50
    uint64_t unk68;                                                    // 0x68: RemovedTriangleToObstacleMap
    uint64_t unk70;                                                    // 0x70
    uint64_t unk78;                                                    // 0x78
    uint64_t unk80;                                                    // 0x80
    uint64_t unk88;                                                    // 0x88
    uint64_t unk90;                                                    // 0x90
    uint64_t unk98;                                                    // 0x98: PreviousEdgeMap base
    EdgeHandleTable PreviousEdgeMap;                                   // 0xa0
};

// src: PC_PDB_2019 (class BSNavmesh)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    void DisablePortal(unsigned short ausTriIndex, int aiEdgeIndex);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;         // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;      // 0x28
};

// src: PC_PDB_2019 (class BSNavmeshObstacleCutter)
class BSNavmeshObstacleCutter
{
private:
    void SetEdge(BSNavmesh& arNavmesh, unsigned short ausTriIndex, int aiEdgeIndex, unsigned short ausOtherTriIndex);

    BSNavmeshObstacleData* spObstacle;                                 // 0x00
    BSNavmeshObstacleUndoData* pUndoData;                              // 0x08
    BSTArray<uint16_t, BSTArrayHeapAllocator> OverlappedTriangles;     // 0x10
};

// src: PC_PDB_2019 0x14255e680
void BSNavmeshObstacleCutter::SetEdge(BSNavmesh& arNavmesh, unsigned short ausTriIndex, int aiEdgeIndex, unsigned short ausOtherTriIndex)
{
    if (ausTriIndex != 0xffff && aiEdgeIndex >= 0 && aiEdgeIndex <= 2)
    {
        BSNavmeshTriangle& rTriangle = static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[ausTriIndex];
        if (!rTriangle.HasEdgeExtraInfo(aiEdgeIndex))
        {
            if (ausTriIndex < pUndoData->iFirstAddedTriangleIndex)
            {
                BSNavmeshEdgeHandle edgeHandle(0, ausTriIndex, aiEdgeIndex);
                EdgeHandleTable& rOriginalEdges = pUndoData->PreviousEdgeMap;
                const unsigned int uiHash = rOriginalEdges.GetHash(edgeHandle);
                const bool alreadyRecorded = rOriginalEdges.Find(uiHash, edgeHandle) != 0;
                if (!alreadyRecorded)
                    rOriginalEdges.SetAt(uiHash, edgeHandle, rTriangle.GetTriangle(aiEdgeIndex));
            }
            rTriangle.ClearEdgeExtraInfo(aiEdgeIndex);
            rTriangle.SetTriangle(aiEdgeIndex, ausOtherTriIndex);
        }
        else
        {
            arNavmesh.DisablePortal(ausTriIndex, aiEdgeIndex);
        }
    }
}
}   // namespace f4m_14255e680

// @f4 0x14255e810
// BSNavmeshObstacleCutter::EnumerateBoundingTriangles   bsnavmeshobstaclecutter.cpp:737
namespace f4m_14255e820 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14255e820Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A position in a triangle index array.
class Unknown14255e820Iterator {
public:
    explicit Unknown14255e820Iterator(const uint16_t* item) : item(item) {}
    const uint16_t*& Get() { return item; }
    const uint16_t& operator*() const { return *item; }
    Unknown14255e820Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14255e820Iterator& other) const { return item != other.item; }

    const uint16_t* item;
};

// A BSTArray<unsigned short> of triangle indices on the heap allocator.
class Unknown14255e820IndexArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown14255e820Iterator begin() const
    {
        const uint16_t* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const uint16_t*>(data);
        }
        return Unknown14255e820Iterator(first);
    }
    Unknown14255e820Iterator end() const
    {
        const uint16_t* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint16_t*>(data) + size;
        }
        return Unknown14255e820Iterator(last);
    }

    void Add(const uint16_t& item)
    {
        Unknown14255e820Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint16_t));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<uint16_t*>(data) + index) uint16_t(item);
        }
    }

    uint32_t GetItemIndex(const uint16_t& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<const uint16_t*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }
};

// One triangle of a navmesh.  src: PC_PDB_2019 (BSNavmeshTriangle layout)
struct Unknown14255e820Triangle {
    bool IsDeleted() const { return (TriangleFlags >> 5) & 1; }

    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

// A BSTArray<BSNavmeshTriangle> on the heap allocator.
struct Unknown14255e820TriangleArray {
    Unknown14255e820Triangle& operator[](uint32_t index) const { return static_cast<Unknown14255e820Triangle*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A navmesh, as far as this code reads it.  src: PC_PDB_2019 (BSNavmesh layout)
class Unknown14255e820Navmesh {
public:
    virtual ~Unknown14255e820Navmesh();

    uint32_t uiRefCount;
    Unknown14255e820TriangleArray Vertices;
    Unknown14255e820TriangleArray Triangles;
};

// Cuts an obstacle out of a navmesh.  src: PC_PDB_2019 (BSNavmeshObstacleCutter layout)
class Unknown14255e820Cutter {
    // Collects the live triangles next to arTrianglesA that are in neither array.
    void BSNavmeshObstacleCutter_EnumerateBoundingTriangles(Unknown14255e820Navmesh& arNavmesh, const Unknown14255e820IndexArray& arTrianglesA, Unknown14255e820IndexArray& arOutBoundingTrianglesA);

    void* spObstacle;
    void* pUndoData;
    Unknown14255e820IndexArray OverlappedTriangles;
};

// src: PC_PDB_2019 0x14255e820 (BSNavmeshObstacleCutter::EnumerateBoundingTriangles)
void Unknown14255e820Cutter::BSNavmeshObstacleCutter_EnumerateBoundingTriangles(Unknown14255e820Navmesh& arNavmesh, const Unknown14255e820IndexArray& arTrianglesA, Unknown14255e820IndexArray& arOutBoundingTrianglesA)
{
    for (auto& triangle : arTrianglesA) {
        Unknown14255e820Triangle* pTriangle = &arNavmesh.Triangles[triangle];
        if (pTriangle && !pTriangle->IsDeleted()) {
            for (uint32_t i = 0; i < 3; ++i) {
                if (!(pTriangle->TriangleFlags & (1 << i))) {
                    uint16_t neighbor = pTriangle->Triangles[i];
                    if (neighbor != 0xffff && !arNavmesh.Triangles[neighbor].IsDeleted()) {
                        if (arTrianglesA.GetItemIndex(neighbor) == (uint32_t)-1 && arOutBoundingTrianglesA.GetItemIndex(neighbor) == (uint32_t)-1) {
                            arOutBoundingTrianglesA.Add(neighbor);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14255e820

// @f4 0x14255fda0
// `anonymous namespace'::AddVertex   bsnavmeshobstaclecutter.cpp:55
namespace f4m_14255fdb0 {
extern "C" void BSNavmesh_AddVertex(void* self, const float* vec);

extern "C" void AddVertex_f(void* self, const float* vec)
{
    float tmp[3];
    tmp[0] = vec[0];
    tmp[1] = vec[1];
    tmp[2] = vec[2];
    BSNavmesh_AddVertex(self, tmp);
}
}   // namespace f4m_14255fdb0

// @f4 0x14255fe20
// `anonymous namespace'::GetAdjacentTriAndEdge   bsnavmeshobstaclecutter.cpp:87
namespace f4m_14255fe30 {
struct Triangle {
    uint8_t pad00[6];
    uint16_t neighbor[3];
    uint8_t pad0c[4];
    uint32_t flags;
    uint8_t pad14[4];
};

struct Mesh {
    uint8_t pad00[0x28];
    Triangle* triangles;
    uint8_t pad30[8];
    uint32_t count;
};

bool GetAdjacentTriAndEdge_f(Mesh* mesh, uint16_t index, uint32_t edge, uint16_t* outIndex, uint32_t* outEdge)
{
    *outIndex = 0xffff;
    *outEdge = 0xffffffff;
    Triangle* tris = mesh->triangles;
    Triangle* tri = &tris[index];
    if (!(tri->flags & (1 << edge))) {
        uint16_t other = tri->neighbor[edge];
        if (other != 0xffff && other < mesh->count) {
            Triangle* n = &tris[other];
            if (n) {
                for (int32_t i = 0; i < 3; ++i) {
                    if (!(n->flags & (1 << i)) && n->neighbor[i] == index) {
                        *outIndex = other;
                        *outEdge = i;
                        break;
                    }
                }
            }
        }
    }
    if (*outIndex != 0xffff && *outEdge != 0xffffffff)
        return true;
    return false;
}
}   // namespace f4m_14255fe30

// @f4 0x14255ff60
// <lambda_ad760492bb9ad3b72f0894f92fa7a463>::operator()   bsnavmeshobstaclecutter.cpp:1083
namespace f4m_14255ff70 {
extern "C" void BSNavmesh_AddCoverToEdge(void* self, uint16_t a, uint32_t b, uint32_t c);
extern "C" void BSNavmesh_RemoveCoverFromEdge(void* self, uint16_t a, uint32_t b);

struct Param_14255ff70 {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" int lambda_ad760492_op_call(void** self, Param_14255ff70* param, uint16_t value)
{
    void* obj = *self;
    if (value != 0xFFFF) {
        BSNavmesh_AddCoverToEdge(obj, param->unk08, param->unk10, value);
        return 1;
    }
    BSNavmesh_RemoveCoverFromEdge(obj, param->unk08, param->unk10);
    return 1;
}
}   // namespace f4m_14255ff70

// @f4 0x14255ffc0
// <lambda_20d549fbc6c23a13cf6911184969668b>::operator()   bsnavmeshobstaclecutter.cpp:1102
namespace f4m_14255ffd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x118];
    Object3* m118; // +0x118
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

unsigned char BSTScatterTableKernel_SetAt(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_2(void*);
void BSCRC32_GenerateCRC(void*, int, int);

int lambda_20d549fb_op_call(Object* apArg1, unsigned short apArg2, void* apArg3)
{
    int tmp;
    char tmp2;
    Object4* value = (Object4*)&apArg1->m0->m118->m8;
    BSCRC32_GenerateCRC(&tmp, apArg2, 0);
    int value2 = tmp;
    if ((BSTScatterTableKernel_SetAt(value, value->m20, tmp, &apArg2, apArg3, &tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_2(value);
        } while ((BSTScatterTableKernel_SetAt(value, value->m20, value2, &apArg2, apArg3, &tmp2)) == 0);
    }
    return 1;
}
}   // namespace f4m_14255ffd0

// @f4 0x142560060
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocato   bstscattertable.h:606
namespace f4m_142560070 {
// src: PC_PDB_2019 0x142560070

class BSNavmeshObstacleData {
public:
    void** vftable;
    volatile long m_refCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

static inline void releaseObject(BSNavmeshObstacleData* p) throw()
{
    if (p) {
        long r = _InterlockedDecrement(&p->m_refCount);
        if (!r)
            ((void (**)(BSNavmeshObstacleData*))p->vftable)[1](p);
    }
}

struct BSTScatterTableDefaultKVStorage {
    template <class K, class V>
    struct Storage {
        K key;
        V value;
    };
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class StoragePolicy>
struct BSTScatterTableEntry : public StoragePolicy::template Storage<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class StoragePolicy, class HashPolicy, class Allocator, unsigned int T_SIZE>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, StoragePolicy> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor {
        bool operator()(const entry_type&) {
            return true;
        }
    };

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor);
};

template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor) {
    bool bRemoved = false;
    if (apTable) {
        entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->pNext) {
            entry_type* pPrev = 0;
            do {
                if (pEntry->key == arKey && arFunctor(*pEntry)) {
                    bRemoved = true;
                    entry_type* pNext = pEntry->pNext;
                    if (pNext == pTerminator) {
                        if (pPrev) {
                            pPrev->pNext = pTerminator;
                        }
                        pEntry->pNext = 0;
                        releaseObject(pEntry->value.m_pObject);
                    } else {
                        pEntry->pNext = 0;
                        releaseObject(pEntry->value.m_pObject);
                        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}

typedef BSTScatterTableTraits<
    unsigned short,
    NiPointer<BSNavmeshObstacleData>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned short>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, BSTScatterTableDefaultKVStorage> >,
    8
> ObstacleTraits;

typedef BSTScatterTableKernel<ObstacleTraits> ObstacleKernel;

template bool ObstacleKernel::ConditionalRemoveAt<ObstacleKernel::AlwaysMatchFunctor>(
    BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, BSTScatterTableDefaultKVStorage>*,
    unsigned int,
    unsigned short const&,
    ObstacleKernel::AlwaysMatchFunctor&
);
}   // namespace f4m_142560070

// @f4 0x1425601c0
// FindFirstGreaterEqualSorted<ObstacleCoverEdgeSegment,ArrayQuickSortFunctor<ObstacleCoverEdgeSegment>,BSScrapArrayAllocator,ObstacleCoverEdgeSegment>   bstarrayalg.inl:262
namespace f4m_1425601d0 {
class ScrapHeap; // src: reasoned name, allocator backing heap

// src: PC_PDB_2019 0x1425601d0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// src: PC_PDB_2019 0x1425601d0
struct ObstacleCoverEdgeSegment {
    unsigned short usTriangleIndex;
    unsigned short usEdgeIndex;
    unsigned short usVertexArray[2];
    float fStartPosition;
    float fEndPosition;

    bool operator>(const ObstacleCoverEdgeSegment& other) const { return fStartPosition > other.fStartPosition; }
};

// src: PC_PDB_2019 0x1425601d0
template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& left, const T& right) const
    {
        if (left > right) {
            return 1;
        }
        if (right > left) {
            return -1;
        }
        return 0;
    }
};

// src: reasoned name, finds the insertion point and records an exact hit
template <class T, class Functor, class Allocator, class Value>
inline unsigned int SearchSortedRange(const BSTArray<T, Allocator>& arArray, const Value& arValue,
                                       const Functor& arFunctor, int upper, unsigned int& found)
{
    unsigned int lower = 0;
    if (upper < 0) {
        return lower;
    }

    do {
        if (found != static_cast<unsigned int>(-1)) {
            break;
        }
        unsigned int middle = lower + ((upper - static_cast<int>(lower)) >> 1);
        const T& element = arArray[middle];
        const int comparison = arFunctor(arValue, element);
        if (comparison <= 0) {
            if (comparison < 0) {
                upper = static_cast<int>(middle) - 1;
            } else {
                found = middle;
            }
        } else {
            lower = middle + 1;
        }
    } while (static_cast<int>(lower) <= upper);
    return lower;
}

// src: PC_PDB_2019 0x1425601d0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue,
                                         const Functor& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted<ObstacleCoverEdgeSegment,
                                         ArrayQuickSortFunctor<ObstacleCoverEdgeSegment>,
                                         BSScrapArrayAllocator, ObstacleCoverEdgeSegment>(
    const BSTArray<ObstacleCoverEdgeSegment, BSScrapArrayAllocator>& arArray,
    const ObstacleCoverEdgeSegment& arValue,
    const ArrayQuickSortFunctor<ObstacleCoverEdgeSegment>& arFunctor)
{
    unsigned int found = static_cast<unsigned int>(-1);
    const unsigned int size = arArray.size;
    unsigned int lower = size == 0 ? 0 : SearchSortedRange(arArray, arValue, arFunctor,
                                                           static_cast<int>(size - 1), found);
    if (found != static_cast<unsigned int>(-1)) {
        return found;
    }
    return lower;
}
}   // namespace f4m_1425601d0

// @f4 0x142560230
// FindFirstGreaterEqualSorted<ObstacleCoverEdgeSegment,ArrayQuickSortFunctor<ObstacleCoverEdgeSegment>,BSScrapArrayAllocator,ObstacleCoverEdgeSegment>   bstarrayalg.inl:210
namespace f4m_142560240 {
struct ObstacleCoverEdgeSegment
{
    bool operator>(const ObstacleCoverEdgeSegment& arOther) const { return fDistance > arOther.fDistance; }
    char pad00[8];
    float fDistance;     // +0x08
    char pad0c[4];
};

template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x142560240
template <>
unsigned int FindFirstGreaterEqualSorted<ObstacleCoverEdgeSegment, ArrayQuickSortFunctor<ObstacleCoverEdgeSegment>, BSScrapArrayAllocator, ObstacleCoverEdgeSegment>(const BSTArray<ObstacleCoverEdgeSegment, BSScrapArrayAllocator>& arArray, const ObstacleCoverEdgeSegment& arKey, const ArrayQuickSortFunctor<ObstacleCoverEdgeSegment>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    unsigned int uiResult;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, iFound, arbFoundExact);
        if (iFound != -1)
            uiResult = iFound;
        else
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace f4m_142560240

// @f4 0x1425602f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<   bstscattertable.h:1505
namespace f4m_142560300 {
class BSNavmeshObstacleData;

template <class T>
class NiPointer {
    T* pointer;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static __forceinline unsigned int Hash(Key key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
    typedef Hash hash_type;
};

template <class Traits>
class BSTScatterTableKernel {
protected:
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;

    unsigned char tableState[4];
    unsigned int capacity;
    unsigned char kernelState[0x11];

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key,
               const Value& value, PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>,
                            private Traits::allocator_type {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Value Value;
    typedef typename Kernel::Entry Entry;

    Entry* entries;

    void Rehash();

public:
    struct iterator {
        Entry* current;
        Entry* limit;

        iterator(Entry* entries, unsigned int capacity)
            : current(0), limit(0) {
            if (entries) {
                limit = entries + capacity;
                current = entries;
                bool done;
                do {
                    done = current >= limit || current->next;
                    if (!done)
                        ++current;
                } while (!done);
            }
        }

        explicit iterator(Entry* last) : current(last), limit(last) {}

        const Entry& operator*() const { return *current; }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }

        iterator& operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
    };

    iterator begin() const {
        return iterator(entries, this->capacity);
    }

    iterator end() const {
        Entry* last = entries ? entries + this->capacity : 0;
        return iterator(last);
    }

    __forceinline void Insert(Key key, const Value& value) {
        const unsigned int hash = Traits::hash_type::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        if (this->SetAt(entries, hash, key, value, previousValue))
            return;
        do {
            Rehash();
        } while (!this->SetAt(entries, hash, key, value, previousValue));
    }
};

typedef NiPointer<BSNavmeshObstacleData> ObstacleDataPtr;
typedef BSTScatterTableEntry<unsigned short, ObstacleDataPtr,
                             BSTScatterTableDefaultKVStorage> ObstacleEntry;
typedef BSTScatterTableTraits<unsigned short, ObstacleDataPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned short>,
                              BSTScatterTableHeapAllocator<ObstacleEntry>, 8> ObstacleTraits;
typedef BSTScatterTableBase<ObstacleTraits> ObstacleTable;

struct ObstacleTableOwner {
    unsigned char ownerState[8];
    ObstacleTable obstacles;
};

struct BSNavmeshObstacleCutter {
    unsigned char cutterState[0x118];
    ObstacleTableOwner* destination;
};

struct CopyObstacle {
    BSNavmeshObstacleCutter& cutter;

    __forceinline void operator()(const ObstacleEntry& entry) const {
        ObstacleTableOwner* destination = cutter.destination;
        destination->obstacles.Insert(entry.key, entry.value);
    }
};

// src: PC_PDB_2019 0x142560300
void BSTScatterTableBase_ForEachImpl(const ObstacleTable* table, const CopyObstacle& aFunctor) {
    auto it = table->begin();
    const auto end = table->end();
    for (; it != end; ++it)
        aFunctor(*it);
}
}   // namespace f4m_142560300

// @f4 0x142560430
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1505
namespace f4m_142560440 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A navmesh triangle.  src: modding community (CommonLibF4, name); layout src: reasoned (0x18 bytes: the linked
// triangles at +6, flags at +0x10)
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t triangles[3];
    float height;
    uint32_t flags;
    uint32_t pad14;

    void ClearEdge(int32_t edge)
    {
        flags &= ~(1 << edge);
        triangles[edge] = 0xFFFF;
    }
};

// A navmesh.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (its triangles at +0x28)
class BSNavmesh {
public:
    uint8_t pad00[0x28];
    BSNavmeshTriangle* triangles;
};

// One edge of a navmesh triangle.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (the triangle
// at +8, the edge at +0x10)
struct BSNavmeshEdgeHandle {
    void* navmesh;
    uint16_t triangle;
    int32_t pad0c;
    uint32_t edge;
    uint32_t pad14;
};

// A hash table: navmesh edges to the triangles they link to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class EdgeLinkTable {
public:
    struct Entry {
        BSNavmeshEdgeHandle key;
        uint16_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_4aaa8f7f566eac17fac2c20378919e6c_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_4aaa8f7f566eac17fac2c20378919e6c_: links each edge to its triangle again (its type has no name in C++).
struct RelinkEdges {
    BSContainer::ForEachResult operator()(BSNavmeshEdgeHandle& edge, uint16_t& linked)
    {
        uint16_t link = linked;
        BSNavmeshTriangle& triangle = navmesh->triangles[edge.triangle];
        uint32_t side = edge.edge;
        triangle.ClearEdge(side);
        triangle.triangles[side] = link;
        return BSContainer::kContinue;
    }

    BSNavmesh* navmesh;
};

// Calls the functor on each used entry until it says to stop.
template <>
void EdgeLinkTable::BSTScatterTableBase_ForEachImpl_2<RelinkEdges>(RelinkEdges& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_142560440

// @f4 0x142560500
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1505
namespace f4m_142560510 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A navmesh.  src: modding community (Buffout 4 PDB, name)
class BSNavmesh {
public:
    // BSNavmesh::AddCoverToEdge  // src: modding community (Buffout 4 PDB)
    void BSNavmesh_AddCoverToEdge(uint16_t triangle, int32_t edge, uint16_t cover);
    // BSNavmesh::RemoveCoverFromEdge  // src: modding community (Buffout 4 PDB)
    void BSNavmesh_RemoveCoverFromEdge(uint16_t triangle, int32_t edge);
};

// One edge of a navmesh triangle.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (the triangle
// at +8, the edge at +0x10)
struct BSNavmeshEdgeHandle {
    void* navmesh;
    uint16_t triangle;
    int32_t pad0c;
    int32_t edge;
    uint32_t pad14;
};

// A hash table: navmesh edges to their cover.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class EdgeCoverTable {
public:
    struct Entry {
        BSNavmeshEdgeHandle key;
        uint16_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_ad760492bb9ad3b72f0894f92fa7a463_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_3(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_ad760492bb9ad3b72f0894f92fa7a463_: adds or removes the cover of each edge (its type has no name in C++).
struct UpdateEdgeCover {
    BSContainer::ForEachResult operator()(BSNavmeshEdgeHandle& edge, uint16_t& cover)
    {
        if (cover != 0xFFFF) {
            navmesh->BSNavmesh_AddCoverToEdge(edge.triangle, edge.edge, cover);
        } else {
            navmesh->BSNavmesh_RemoveCoverFromEdge(edge.triangle, edge.edge);
        }
        return BSContainer::kContinue;
    }

    BSNavmesh* navmesh;
};

// Calls the functor on each used entry until it says to stop.
template <>
void EdgeCoverTable::BSTScatterTableBase_ForEachImpl_3<UpdateEdgeCover>(UpdateEdgeCover& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_142560510

// @f4 0x1425605d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:342
namespace f4m_1425605e0 {
unsigned char BSTScatterTableKernel_GetAt(__int64 a0, __int64 a1, int a2, __int64 a3)
{
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1001;
    __int64 v1010;
    unsigned int v1011;
    unsigned int v1012;
    __int64 t2;
    __int64 t3;
    v1003 = (unsigned int)((unsigned int)0);
    v1004 = (__int64)((__int64)(a0));
    if ((__int64)(a1) != (__int64)0) {
        v1005 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 4));
        v1006 = (unsigned int)((unsigned int)(a2));
        v1007 = (unsigned int)(v1005 - (unsigned int)1);
        v1008 = (__int64)(v1007 & v1006);
        t2 = (__int64)(v1008 << (int)2);
        v1009 = (__int64)(v1008 + t2);
        t3 = (__int64)(v1009 << (int)3);
        v1001 = (__int64)((__int64)(a1) + t3);
        if (v1001 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1001) + 32) != v1003) {
                v1010 = (__int64)(*(__int64*)((char*)((__int64)(a3))));
                while (true) {
                    if ((__int64)*(__int64*)((char*)(v1001)) == v1010) {
                        v1011 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a3)) + 8));
                        if ((unsigned short)*(unsigned short*)((char*)(v1001) + 8) == (unsigned short)(v1011)) {
                            v1012 = (unsigned int)(*(int*)((char*)((__int64)(a3)) + 16));
                            if ((int)*(int*)((char*)(v1001) + 16) == (int)(v1012)) {
                                v1003 = v1001;
                                break;
                            }
                        }
                    }
                    v1001 = (__int64)(*(__int64*)((char*)(v1001) + 32));
                    if (v1001 == (__int64)0) break;
                    if (v1001 == (__int64)*(__int64*)((char*)(v1004) + 16)) break;
                }
            }
        }
    }
    return (unsigned char)(v1003 != (__int64)0);
}
}   // namespace f4m_1425605e0

// @f4 0x142560650
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:962
namespace f4m_142560660 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_KillTable(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 32) != nullptr) {
                fn(table, table + 24);
                *reinterpret_cast<void**>(table + 32) = nullptr;
            }
            table += 40;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_142560660

// @f4 0x142560710
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:438
namespace f4m_142560720 {
struct BSNavmeshInfo {
    unsigned int uiID;
};
struct BSNavmeshTriangleHandle {
    const BSNavmeshInfo *pNavmeshInfo;
    unsigned short usTriangle;
};
struct BSNavmeshEdgeHandle {
    BSNavmeshTriangleHandle Triangle;
    int iEdge;
    BSNavmeshEdgeHandle(const BSNavmeshEdgeHandle &o) : Triangle(o.Triangle), iEdge(o.iEdge) {}
    BSNavmeshEdgeHandle &operator=(const BSNavmeshEdgeHandle &o) {
        Triangle.pNavmeshInfo = o.Triangle.pNavmeshInfo;
        Triangle.usTriangle = o.Triangle.usTriangle;
        iEdge = o.iEdge;
        return *this;
    }
    bool operator==(const BSNavmeshEdgeHandle &o) const {
        return Triangle.pNavmeshInfo == o.Triangle.pNavmeshInfo && Triangle.usTriangle == o.Triangle.usTriangle &&
               iEdge == o.iEdge;
    }
};
struct BSTScatterTableDefaultKVStorage;
template <class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry *next;
};
template <class E> struct BSTScatterTableHeapAllocator;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits;

template <class Traits> struct BSTScatterTableKernel;

typedef BSTScatterTableEntry<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage> Entry;

template <> struct BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle> {
    static unsigned int GetHash(const BSNavmeshEdgeHandle &k) {
        if (k.Triangle.pNavmeshInfo)
            return k.Triangle.pNavmeshInfo->uiID;
        return k.iEdge + k.Triangle.usTriangle * 4;
    }
};

template <>
struct BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage,
                                                   BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,
                                                   BSTScatterTableHeapAllocator<Entry>, 8> > {
    unsigned int uiPad;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry *pSentinel;
    struct NoOpPreviousValueFunctor {
        void operator()(unsigned short &) {}
    };
    Entry *GetNewEntry(Entry *apTable);
    template <class F>
    bool SetAt(Entry *apTable, unsigned int auiHashValue, const BSNavmeshEdgeHandle &aKey, const unsigned short &aValue,
               F &arPreviousValueHandler);
};
typedef BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage,
                                                    BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,
                                                    BSTScatterTableHeapAllocator<Entry>, 8> > Kernel;

// src: PC_PDB_2019 0x142560720
template <>
bool Kernel::SetAt<Kernel::NoOpPreviousValueFunctor>(Entry *apTable, unsigned int auiHashValue, const BSNavmeshEdgeHandle &aKey,
                                                     const unsigned short &aValue,
                                                     NoOpPreviousValueFunctor &arPreviousValueHandler) {
    if (apTable) {
        Entry *home = apTable + (static_cast<size_t>(auiHashValue) & (uiCapacity - 1));
        if (!home->next) {
            Entry *next = pSentinel;
            home->key = aKey;
            home->value = aValue;
            home->next = next;
            --uiFree;
            return true;
        }
        Entry *p = home;
        do {
            if (p->key == aKey) {
                arPreviousValueHandler(p->value);
                p->value = aValue;
                return true;
            }
            p = p->next;
        } while (p != pSentinel);
        Entry *slot = GetNewEntry(apTable);
        if (slot) {
            unsigned int hash = BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>::GetHash(home->key);
            Entry *prev = apTable + (static_cast<size_t>(hash) & (uiCapacity - 1));
            if (home == prev) {
                Entry *next = home->next;
                slot->key = aKey;
                slot->value = aValue;
                slot->next = next;
                home->next = slot;
            } else {
                while (prev->next != home)
                    prev = prev->next;
                memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
                prev->next = slot;
                Entry *next = pSentinel;
                home->key = aKey;
                home->value = aValue;
                home->next = next;
            }
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_142560720

// @f4 0x1425608d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:527
namespace f4m_1425608e0 {
struct BSNavmeshInfo {
    unsigned int uiID;
};
struct BSNavmeshTriangleHandle {
    const BSNavmeshInfo *pNavmeshInfo;
    unsigned short usTriangle;
};
struct BSNavmeshEdgeHandle {
    BSNavmeshTriangleHandle Triangle;
    int iEdge;
    BSNavmeshEdgeHandle(const BSNavmeshEdgeHandle &o) : Triangle(o.Triangle), iEdge(o.iEdge) {}
    BSNavmeshEdgeHandle &operator=(const BSNavmeshEdgeHandle &o) {
        Triangle.pNavmeshInfo = o.Triangle.pNavmeshInfo;
        Triangle.usTriangle = o.Triangle.usTriangle;
        iEdge = o.iEdge;
        return *this;
    }
    bool operator==(const BSNavmeshEdgeHandle &o) const {
        return Triangle.pNavmeshInfo == o.Triangle.pNavmeshInfo && Triangle.usTriangle == o.Triangle.usTriangle &&
               iEdge == o.iEdge;
    }
};
struct BSTScatterTableDefaultKVStorage;
template <class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry *next;
};
template <class E> struct BSTScatterTableHeapAllocator;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits;

template <class Traits> struct BSTScatterTableKernel;

typedef BSTScatterTableEntry<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage> Entry;

template <> struct BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle> {
    static unsigned int GetHash(const BSNavmeshEdgeHandle &k) {
        if (k.Triangle.pNavmeshInfo)
            return k.Triangle.pNavmeshInfo->uiID;
        return k.iEdge + k.Triangle.usTriangle * 4;
    }
};

template <>
struct BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage,
                                                   BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,
                                                   BSTScatterTableHeapAllocator<Entry>, 8> > {
    unsigned int uiPad;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry *pSentinel;
    struct NoOpPreviousValueFunctor {
        void operator()(unsigned short &) {}
    };
    Entry *GetNewEntry(Entry *apTable);
    template <class F>
    int SetAtIfNotPresent(Entry *apTable, unsigned int auiHashValue, const BSNavmeshEdgeHandle &aKey, const unsigned short &aValue,
               F &arPreviousValueHandler);
};
typedef BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage,
                                                    BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,
                                                    BSTScatterTableHeapAllocator<Entry>, 8> > Kernel;

// src: PC_PDB_2019 0x1425608e0
template <>
int Kernel::SetAtIfNotPresent<Kernel::NoOpPreviousValueFunctor>(Entry *apTable, unsigned int auiHashValue, const BSNavmeshEdgeHandle &aKey,
                                                     const unsigned short &aValue,
                                                     NoOpPreviousValueFunctor &arPreviousValueHandler) {
    if (apTable) {
        Entry *home = apTable + (static_cast<size_t>(auiHashValue) & (uiCapacity - 1));
        if (!home->next) {
            Entry *next = pSentinel;
            home->key = aKey;
            home->value = aValue;
            home->next = next;
            --uiFree;
            return 1;
        }
        Entry *p = home;
        do {
            if (p->key == aKey)
                return -1;
            p = p->next;
        } while (p != pSentinel);
        Entry *slot = GetNewEntry(apTable);
        if (slot) {
            unsigned int hash = BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>::GetHash(home->key);
            Entry *prev = apTable + (static_cast<size_t>(hash) & (uiCapacity - 1));
            if (home == prev) {
                Entry *next = home->next;
                slot->key = aKey;
                slot->value = aValue;
                slot->next = next;
                home->next = slot;
            } else {
                while (prev->next != home)
                    prev = prev->next;
                memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
                prev->next = slot;
                Entry *next = pSentinel;
                home->key = aKey;
                home->value = aValue;
                home->next = next;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1425608e0

// @f4 0x142560a90
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1098
namespace f4m_142560aa0 {
extern "C" uint32_t BSTScatterTableKernel_SetAtIfNotPresent(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash(void* self);

struct Cls_142560aa0 {
    uint8_t unk00[0x20];
    void* unk20;
};

struct Sub_142560aa0 {
    uint32_t* unk00;
    uint16_t unk08;
    uint8_t unk0a[6];
    uint32_t unk10;
};

extern "C" bool BSTScatterTableBase_SetAtIfNotPresentImpl(Cls_142560aa0* self, Sub_142560aa0* a, void* b, void* c)
{
    uint32_t esi;
    uint32_t* rax = a->unk00;
    if (rax != nullptr) {
        esi = *rax;
    } else {
        esi = a->unk10 + a->unk08 * 4;
    }
    uint32_t ecx = BSTScatterTableKernel_SetAtIfNotPresent(self, self->unk20, esi, a, b, c);
    while (ecx == 0) {
        BSTScatterTableBase_Rehash(self);
        ecx = BSTScatterTableKernel_SetAtIfNotPresent(self, self->unk20, esi, a, b, c);
    }
    return ecx == 1;
}
}   // namespace f4m_142560aa0

// @f4 0x142560b40
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1058
namespace f4m_142560b50 {
extern "C" bool BSTScatterTableKernel_SetAt_2(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash(void* self);

struct Cls_142560b50 {
    uint8_t unk00[0x20];
    void* unk20;
};

struct Sub_142560b50 {
    uint32_t* unk00;
    uint16_t unk08;
    uint8_t unk0a[6];
    uint32_t unk10;
};

extern "C" void BSTScatterTableBase_SetAtImpl(Cls_142560b50* self, Sub_142560b50* a, void* b, void* c)
{
    uint32_t* p = a->unk00;
    uint32_t esi;
    if (p != nullptr) {
        esi = *p;
    } else {
        esi = a->unk10 + a->unk08 * 4;
    }
    if (!BSTScatterTableKernel_SetAt_2(self, self->unk20, esi, a, b, c)) {
        do {
            BSTScatterTableBase_Rehash(self);
        } while (!BSTScatterTableKernel_SetAt_2(self, self->unk20, esi, a, b, c));
    }
}
}   // namespace f4m_142560b50

// @f4 0x142560bf0
// SortedInsert<ObstacleCoverEdgeSegment,ArrayQuickSortFunctor<ObstacleCoverEdgeSegment>,BSScrapArrayAllocator>   bstarrayalg.inl:336
namespace f4m_142560c00 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_f(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_f(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_142560c00

// @f4 0x142560c30
// SortedInsert<ObstacleCoverEdgeSegment,BSScrapArrayAllocator>   bstarrayalg.inl:346
namespace f4m_142560c40 {
struct ObstacleCoverEdgeSegment {
    unsigned char edge[8];
    float start, end;
    bool operator>(const ObstacleCoverEdgeSegment& other) const { return start > other.start; }
};

class ScrapHeap;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x142560c40
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<ObstacleCoverEdgeSegment, BSScrapArrayAllocator>&, const ObstacleCoverEdgeSegment&);
}   // namespace f4m_142560c40

// @f4 0x142560cc0
// BSScrapArray<ObstacleCoverEdgeSegment>::BSScrapArray<ObstacleCoverEdgeSegment>   bsscraparray.inl:35
namespace f4m_142560cd0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<ObstacleCoverEdgeSegment>: a BSTArray<ObstacleCoverEdgeSegment, BSScrapArrayAllocator>.
class ObstacleCoverEdgeSegmentScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    ObstacleCoverEdgeSegmentScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ObstacleCoverEdgeSegmentScrapArray* ObstacleCoverEdgeSegmentScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(ObstacleCoverEdgeSegment) */);
    return this;
}
}   // namespace f4m_142560cd0

// @f4 0x142560d30
// BSTArray<ObstacleCoverEdgeSegment,BSScrapArrayAllocator>::BSTArray<ObstacleCoverEdgeSegment,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_142560d40 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<ObstacleCoverEdgeSegment, BSScrapArrayAllocator>
class ObstacleCoverEdgeSegmentScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    ObstacleCoverEdgeSegmentScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ObstacleCoverEdgeSegmentScrapBSTArray* ObstacleCoverEdgeSegmentScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(ObstacleCoverEdgeSegment) */);
    return this;
}
}   // namespace f4m_142560d40

// @f4 0x142560da0
// BSTArray<PortalEdgeSwap,BSTArrayHeapAllocator>::BSTArray<PortalEdgeSwap,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_142560db0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_142560db0

// @f4 0x142560f00
// BSNavmeshObstacleUndoData::BSNavmeshObstacleUndoData   bsnavmeshobstacledata.h:196
namespace f4m_142560f10 {
// src: PC_PDB_2019 0x142560f10

extern int32_t NiRefObject_ms_uiObjects;   // NiRefObject live-object counter (src: PC_PDB_2019)
extern uint8_t DAT_1438a3a9c;   // empty scatter table of the triangle map (src: PC_PDB_2019)
extern uint8_t DAT_1438ad3f0;   // empty scatter table of the edge maps (src: PC_PDB_2019)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocatorFunctor,
                   uint32_t capacity, uint32_t itemSize);

// Reference counted base of the scene graph objects.  src: RTTI
class NiRefObject
{
public:
    NiRefObject() : refCount(0)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects));
    }
    virtual void Unk_00();
    uint32_t refCount;
};

class BSNavmeshObstacleData;

// A counted pointer to an obstacle.  src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    NiPointer() { m_pObject = 0; }
    T* m_pObject;
};

// BSTArray<unsigned short, BSTArrayHeapAllocator> with an initial capacity.
class UndoArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    UndoArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&base);
        base.size = 0;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor(this);
        BSTArrayBase_InitialReserve(&base, allocatorFunctor, 0x20, 2);
    }
};

// BSTArray<unsigned short, BSTArrayHeapAllocator> without one.
class UndoPlainArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    UndoPlainArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&base);
    }
};

// BSTHashMap<..., BSTDefaultScatterTable>: an empty table with its shared sentinel.
class UndoMap
{
public:
    UndoMap(const void* emptyTable)
        : unk0c(0), unk10(0), unk14(0), empty(emptyTable), unk28(0)
    {
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    const void* empty;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
};

class BSNavmeshObstacleUndoData : public NiRefObject
{
public:
    enum OBSTACLE_UNDO_STATE
    {
        kUndoState_None = 0
    };

    BSNavmeshObstacleUndoData();
    virtual void Unk_08();

    OBSTACLE_UNDO_STATE eState;                 // 0x10
    NiPointer<BSNavmeshObstacleData> spObstacle; // 0x18
    int32_t iFirstAddedVertexIndex;             // 0x20
    int32_t iAddedVertexCount;                  // 0x24
    int32_t iFirstAddedTriangleIndex;           // 0x28
    int32_t iAddedTriangleCount;                // 0x2c
    int32_t iFirstAddedCoverEdgeIndex;          // 0x30
    int32_t iAddedCoverEdgeCount;               // 0x34
    UndoArray DisabledTrianglesA;               // 0x38
    UndoPlainArray BoundsTrianglesA;            // 0x50
    UndoMap RemovedTriangleToObstacleMap;       // 0x68
    UndoMap PreviousEdgeMap;                    // 0x98
    UndoMap PreviousCoverEdgeMap;               // 0xc8
    UndoPlainArray PortalSwapsA;                // 0xf8
    UndoPlainArray BrokenPortalsA;              // 0x110
};

BSNavmeshObstacleUndoData::BSNavmeshObstacleUndoData()
    : spObstacle()
    , DisabledTrianglesA()
    , BoundsTrianglesA()
    , RemovedTriangleToObstacleMap(&DAT_1438a3a9c)
    , PreviousEdgeMap(&DAT_1438ad3f0)
    , PreviousCoverEdgeMap(&DAT_1438ad3f0)
    , PortalSwapsA()
    , BrokenPortalsA()
{
    eState = kUndoState_None;
}
}   // namespace f4m_142560f10

// @f4 0x1425610a0
// BSScrapArray<ObstacleCoverEdgeSegment>::~BSScrapArray<ObstacleCoverEdgeSegment>
namespace f4m_1425610b0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1425610b0

// @f4 0x1425610d0
// BSTArray<ObstacleCoverEdgeSegment,BSScrapArrayAllocator>::~BSTArray<ObstacleCoverEdgeSegment,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1425610e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1425610e0

// @f4 0x142561100
// BSTArray<PortalEdgeSwap,BSTArrayHeapAllocator>::~BSTArray<PortalEdgeSwap,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142561110 {
struct PortalEdgeSwap;  // PortalEdgeSwap
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<PortalEdgeSwap, BSTArrayHeapAllocator>
struct PortalEdgeSwapArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void PortalEdgeSwapArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_142561110

// @f4 0x142561180
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1024
namespace f4m_142561190 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 32)) {
                BSTScatterTableKernel_NoOpFunctor(entries, entries + 24);
                *reinterpret_cast<void**>(entries + 32) = nullptr;
            }
            entries += 40;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_142561190

// @f4 0x142561280
// BSNavmeshObstacleUndoData::~BSNavmeshObstacleUndoData
namespace f4m_142561290 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
    uint8_t pad20[0x18];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    int m48; // +0x48
    uint8_t pad4c[0x4];
    void* m50; // +0x50
    uint8_t pad58[0x8];
    int m60; // +0x60
    uint8_t pad64[0xc];
    unsigned char m70; // +0x70
    uint8_t pad71[0x2f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x2f];
    unsigned char md0; // +0xd0
    uint8_t padd1[0x27];
    void* mf8; // +0xf8
    uint8_t pad100[0x8];
    int m108; // +0x108
    uint8_t pad10c[0x4];
    void* m110; // +0x110
    uint8_t pad118[0x8];
    int m120; // +0x120
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSTScatterTableBase_dtor_2(void*);
void* BSTScatterTableBase_dtor(void*);

void* BSNavmeshObstacleUndoData_dtor(Object* apArg1)
{
    if (apArg1->m110 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m110);
        apArg1->m120 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m120);
    BSTArrayHeapAllocator_dtor(&apArg1->m110);
    if (apArg1->mf8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->mf8);
        apArg1->m108 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m108);
    BSTArrayHeapAllocator_dtor(&apArg1->mf8);
    BSTScatterTableBase_dtor(&apArg1->md0);
    BSTScatterTableBase_dtor(&apArg1->ma0);
    BSTScatterTableBase_dtor_2(&apArg1->m70);
    if (apArg1->m50 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m50);
        apArg1->m60 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m60);
    BSTArrayHeapAllocator_dtor(&apArg1->m50);
    if (apArg1->m38 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m38);
        apArg1->m48 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m48);
    BSTArrayHeapAllocator_dtor(&apArg1->m38);
    if (apArg1->m18 != 0)
    {
        Object2* value16 = apArg1->m18;
        long count0 = _InterlockedDecrement((long*)&apArg1->m18->m8);
        if (count0 == 0)
        {
            value16->vf1();
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    return DAT_142c4cc38;
}
}   // namespace f4m_142561290

// @f4 0x142561480
// BSTScatterTableEntry<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_142561490 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[4] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142561490

// @f4 0x1425614d0
// BSNavmeshObstacleUndoData::`scalar deleting destructor'
namespace f4m_1425614e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSNavmeshObstacleUndoData_dtor(void*, int);

void* BSNavmeshObstacleUndoData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSNavmeshObstacleUndoData_dtor(apArg1, apArg2);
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
}   // namespace f4m_1425614e0

// @f4 0x142561530
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_142561540 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 40;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142561540

// @f4 0x1425615c0
// BSTArray<ObstacleCoverEdgeSegment,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1425615d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1425615d0

// @f4 0x1425615f0
// BSTArray<PortalEdgeSwap,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_142561600 {
struct PortalEdgeSwap;  // PortalEdgeSwap

// BSTArray<PortalEdgeSwap, BSTArrayHeapAllocator>
struct PortalEdgeSwapArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PortalEdgeSwapArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142561600

// @f4 0x142561650
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_142561660 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142561660

// @f4 0x1425616f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:301
namespace f4m_142561700 {
class BSNavmeshInfo;

// src: PDB (BSNavmeshTriHandle)
struct BSNavmeshTriHandle
{
    bool operator==(const BSNavmeshTriHandle& other) const { return pNavmesh == other.pNavmesh && iTriangle == other.iTriangle; }

    BSNavmeshInfo* pNavmesh;   // 00
    uint16_t iTriangle;        // 08
};

// src: PDB (BSNavmeshEdgeHandle), 0x18 bytes
struct BSNavmeshEdgeHandle : BSNavmeshTriHandle
{
    bool operator==(const BSNavmeshEdgeHandle& other) const
    {
        return BSNavmeshTriHandle::operator==(other) && iEdgeIndex == other.iEdgeIndex;
    }

    int iEdgeIndex;   // 10
};

// src: modding community (BSTScatterTableEntry)
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;                          // 00
    Value value;                      // 18
    BSTScatterTableEntry* pNext;      // 20
};

// src: PDB (BSTScatterTableKernel)
template <class Key, class Value>
class BSTScatterTableKernel
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const;

    uint32_t unk00;        // 00
    uint32_t uiSize;       // 04
    uint32_t uiFree;       // 08
    uint32_t uiLastFree;   // 0C
    Entry* pTerminator;    // 10
};

// src: PC_PDB_2019 0x142561700
template <class Key, class Value>
const BSTScatterTableEntry<Key, Value>* BSTScatterTableKernel<Key, Value>::GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const
{
    const Entry* result = 0;
    if (apTable) {
        const Entry* entry = &apTable[aHashValue & (uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }
    return result;
}

template class BSTScatterTableKernel<BSNavmeshEdgeHandle, unsigned short>;
}   // namespace f4m_142561700

// @f4 0x142561760
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:236
namespace f4m_142561770 {
// Scatter-table free slot search: walks the free offset backwards around the power-of-two table until it finds an
// entry with no chain link, and takes it from the free count.

struct ScatterEntry142561770
{
	uint64_t key;                   // 00
	uint64_t value0;                // 08
	uint64_t value1;                // 10
	uint64_t value2;                // 18
	ScatterEntry142561770* next;    // 20
};

struct ScatterTable142561770
{
	ScatterEntry142561770* BSTScatterTableKernel_GetNewEntry(ScatterEntry142561770* a_entries);

	uint32_t unk00;       // 00
	uint32_t capacity;    // 04
	uint32_t freeCount;   // 08
	uint32_t freeOffset;  // 0C
};

ScatterEntry142561770* ScatterTable142561770::BSTScatterTableKernel_GetNewEntry(ScatterEntry142561770* a_entries)
{
	ScatterEntry142561770* entry = 0;
	if (freeCount) {
		uint32_t mask = capacity - 1;
		do {
			freeOffset = (freeOffset - 1) & mask;
			ScatterEntry142561770* candidate = a_entries + freeOffset;
			if (!candidate->next)
				entry = candidate;
		} while (!entry);
		--freeCount;
	}
	return entry;
}
}   // namespace f4m_142561770

// @f4 0x142561850
// BSTArray<ObstacleCoverEdgeSegment,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_142561860 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_142561860

// @f4 0x1425618b0
// BSTArray<ObstacleCoverEdgeSegment,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_1425618c0 {
class ScrapArray_1425618c0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct Vec3_1425618c0
{
    float x, y, z;
    Vec3_1425618c0() {}
    Vec3_1425618c0(const Vec3_1425618c0& o) : x(o.x), y(o.y), z(o.z) {}
};

struct Elem16_1425618c0
{
    uint32_t id;
    Vec3_1425618c0 pos;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// Inserts a copy of the 16-byte element at the index.
bool BSTArray_Insert(ScrapArray_1425618c0* array, uint32_t index, const Elem16_1425618c0* value)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    bool ok = BSTArrayBase_InsertUninitialized(&array->base, functor, data, capacity, index, 0x10);
    if (ok) {
        Elem16_1425618c0* slot = &((Elem16_1425618c0*)array->data)[index];
        if (slot)
            new (slot) Elem16_1425618c0(*value);
    }
    return ok;
}
}   // namespace f4m_1425618c0

// @f4 0x142561940
// BSTArray<ObstacleCoverEdgeSegment,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_142561950 {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace f4m_142561950

// @f4 0x1425619b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:148
namespace f4m_1425619c0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1425619c0

// @f4 0x1425619c0
// BSTHashMapBase<BSTHashMapTraits<BSNavmeshEdgeHandle,unsigned short,BSTDefaultScatterTable<BSNavmeshEdgeHandle,unsigned short> > >::QContainsKey   bsthashmap.h:216
namespace f4m_1425619d0 {
struct BSNavmeshTriHandle {
    uint32_t* pNavmesh;
    uint16_t iTriIndex;
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
    int iEdgeIndex;
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {};

template <class Traits>
struct BSTScatterTableKernel {
    typedef BSTScatterTableEntry<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage> Entry;

    bool QContainsKey(const Entry* apEntries, unsigned int auiHash, const BSNavmeshEdgeHandle& aKey) const;

    uint8_t pad[0x20];
    const Entry* pEntries;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : BSTScatterTableKernel<BSTScatterTableTraits<
          Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
          8> > {
    bool QContainsKey(const BSNavmeshEdgeHandle& aKey) const {
        unsigned int hash = aKey.pNavmesh
            ? *aKey.pNavmesh
            : static_cast<unsigned int>(aKey.iEdgeIndex + aKey.iTriIndex * 4);
        return BSTScatterTableKernel::QContainsKey(this->pEntries, hash, aKey);
    }
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits {
    uint64_t pad;
};

template <class Traits>
class BSTHashMapBase
    : public Traits,
      public BSTDefaultScatterTable<BSNavmeshEdgeHandle, unsigned short> {
public:
    bool QContainsKey(const BSNavmeshEdgeHandle& aKey) const;
};

// src: PC_PDB_2019 0x1425619d0
template <>
bool BSTHashMapBase<BSTHashMapTraits<BSNavmeshEdgeHandle, unsigned short,
                                     BSTDefaultScatterTable<BSNavmeshEdgeHandle, unsigned short> > >::
    QContainsKey(const BSNavmeshEdgeHandle& aKey) const {
    return BSTDefaultScatterTable<BSNavmeshEdgeHandle, unsigned short>::QContainsKey(aKey);
}
}   // namespace f4m_1425619d0

// @f4 0x1425619f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:360
namespace f4m_142561a00 {
unsigned char BSTScatterTableKernel_QContainsKey(__int64 a0, __int64 a1, int a2, __int64 a3)
{
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1001;
    __int64 v1010;
    unsigned int v1011;
    unsigned int v1012;
    __int64 t2;
    __int64 t3;
    v1003 = (unsigned int)((unsigned int)0);
    v1004 = (__int64)((__int64)(a0));
    if ((__int64)(a1) != (__int64)0) {
        v1005 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 4));
        v1006 = (unsigned int)((unsigned int)(a2));
        v1007 = (unsigned int)(v1005 - (unsigned int)1);
        v1008 = (__int64)(v1007 & v1006);
        t2 = (__int64)(v1008 << (int)2);
        v1009 = (__int64)(v1008 + t2);
        t3 = (__int64)(v1009 << (int)3);
        v1001 = (__int64)((__int64)(a1) + t3);
        if (v1001 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1001) + 32) != v1003) {
                v1010 = (__int64)(*(__int64*)((char*)((__int64)(a3))));
                while (true) {
                    if ((__int64)*(__int64*)((char*)(v1001)) == v1010) {
                        v1011 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a3)) + 8));
                        if ((unsigned short)*(unsigned short*)((char*)(v1001) + 8) == (unsigned short)(v1011)) {
                            v1012 = (unsigned int)(*(int*)((char*)((__int64)(a3)) + 16));
                            if ((int)*(int*)((char*)(v1001) + 16) == (int)(v1012)) {
                                v1003 = v1001;
                                break;
                            }
                        }
                    }
                    v1001 = (__int64)(*(__int64*)((char*)(v1001) + 32));
                    if (v1001 == (__int64)0) break;
                    if (v1001 == (__int64)*(__int64*)((char*)(v1004) + 16)) break;
                }
            }
        }
    }
    return (unsigned char)(v1003 != (__int64)0);
}
}   // namespace f4m_142561a00

// @f4 0x142561b30
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:916
namespace f4m_142561b40 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

// Private stand-ins (Q5 debt): 40-byte scatter cells. The key lives in the
// referenced entry when there is one, inline otherwise.
struct HashedThing {
    unsigned int hash;
};

struct Cell40 {
    HashedThing* entry;        // 0x00
    unsigned short keyA;       // 0x08
    char pad000A[0x06];
    unsigned int keyB;         // 0x10
    char pad0014[0x0C];
    Cell40* next;              // 0x20
};

struct Map40 {
    char pad0000[4];
    unsigned int bucketCount;  // 0x04
    unsigned int field8;       // 0x08
    unsigned int growAt;       // 0x0C
    char pad0010[0x10];
    Cell40* buckets;           // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_3(Map40* self, Cell40* table, unsigned int hash,
                    Cell40* cell);

// Doubles the bucket table (minimum 8 cells of 40 bytes) from the guarded
// pool, clears the chain links, re-inserts the still-linked cells of the old
// table under the entry's hash (or the inline key sum), then hands the old
// block back to the pool.
void BSTScatterTableBase_Rehash(Map40* self)
{
    unsigned int oldCount = self->bucketCount;
    Cell40* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    Cell40* newTable = (Cell40*)MemoryManager_Allocate(
        &DAT_1438cc980, static_cast<unsigned long long>(newCount) * 0x28,
        NULL, NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        Cell40* cell = newTable;
        do {
            cell->next = NULL;
            ++cell;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        Cell40* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    unsigned int hash;
                    if (s->entry != NULL) {
                        hash = s->entry->hash;
                    } else {
                        hash = s->keyB + s->keyA * 4;
                    }
                    BSTScatterTableKernel_SetAt_3(self, self->buckets, hash, s);
                }
                ++s;
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, oldTable, 0);
    }
}
}   // namespace f4m_142561b40

// @f4 0x142561c50
// BSTHashMapBase<BSTHashMapTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTDefaultScatterTable<unsigned short,NiPointer<BSNavmeshObstacleData> > > >::Remove   bsthashmap.h:238
namespace f4m_142561c60 {
// BSTHashMapBase<BSTHashMapTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable<unsigned short, NiPointer<BSNavmeshObstacleData> > > >::Remove  // src: PDB 1.10.155

void BSCRC32_GenerateCRC(unsigned int* outCrc, unsigned int key, unsigned int seed);  // BSCRC32::GenerateCRC
__int64 BSTScatterTableKernel_ConditionalRemoveAt(void* scatterTable, void* pTable, unsigned int crc, const unsigned short* key, void* functor);  // ConditionalRemoveAt

struct ScatterTable {
    char reserved0[0x20];
    void* pTable;
};

__int64 BSTHashMapBase_Remove(char* self, const unsigned short* aKey)
{
    ScatterTable* table = (ScatterTable*)(self + 8);
    unsigned int crc;
    BSCRC32_GenerateCRC(&crc, *aKey, 0);
    char functor;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->pTable, crc, aKey, &functor);
}
}   // namespace f4m_142561c60

// @f4 0x142561ca0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocato   bstscattertable.h:691
namespace f4m_142561cb0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_142561cb0

// @f4 0x142561cc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<   bstscattertable.h:1159
namespace f4m_142561cd0 {
// The scatter table and its entries.  src: reasoned (the table is only used through
// these two calls here, so the shared headers do not define it yet).
struct ScatterTableEntry {
    uint16_t id;
};

struct ScatterTable {
    uint8_t unk_00[0x20];
    void* entries;
};

struct ScatterTableKey {
    unsigned int hash;
};

void BSCRC32_GenerateCRC(ScatterTableKey* out, uint16_t id, unsigned int flags);
bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable* table, void* entries, unsigned int hash, ScatterTableEntry* entry, void* removed);

// Removes one entry from a scatter table; the key is built from the entry's id.
bool BSTScatterTableBase_RemoveImpl(ScatterTable* table, ScatterTableEntry* entry)
{
    ScatterTableKey key;
    uint8_t removed;

    BSCRC32_GenerateCRC(&key, entry->id, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, key.hash, entry, &removed);
}
}   // namespace f4m_142561cd0

// @f4 0x142561d20
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:370
namespace f4m_142561d30 {
struct Item_142561d30 {
    uint32_t* ptr;
    uint16_t w08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t f10;
    uint32_t pad14;
    uint64_t f18;
    uint64_t pad20;
};

struct Entry_142561d30 {
    uint32_t* ptr;
    uint16_t w08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t f10;
    uint32_t pad14;
    uint64_t f18;
    Entry_142561d30* next;
};

extern "C" {
    Entry_142561d30* BSTScatterTableKernel_GetNewEntry(void* table, Entry_142561d30* entries);
}

struct Table_142561d30 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_142561d30* sentinel;

    // src: PC_PDB_2019 0x142561d30
    bool Insert(Entry_142561d30* entries, uint32_t hash, const Item_142561d30& item);
};

bool Table_142561d30::Insert(Entry_142561d30* entries, uint32_t hash, const Item_142561d30& item) {
    bool inserted = false;
    if (entries) {
        Entry_142561d30* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_142561d30), &item, sizeof(Entry_142561d30));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_142561d30* spare = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t homeHash = slot->ptr ? *slot->ptr : (slot->f10 + ((uint32_t)slot->w08 << 2));
            Entry_142561d30* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_142561d30), &item, sizeof(Entry_142561d30));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_142561d30* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_142561d30), slot, sizeof(Entry_142561d30));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_142561d30), &item, sizeof(Entry_142561d30));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_142561d30

// @f4 0x142561e90
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1120
namespace f4m_142561ea0 {
struct Key_142561ea0 {
    uint32_t* data;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Table_142561ea0 {
    uint8_t unk00[0x20];
    void* allocator;
};

int BSTScatterTableKernel_SetAtIfNotPresent(Table_142561ea0* table, void* allocator, uint32_t hash, Key_142561ea0* key, void* value, void** out);
void BSTScatterTableBase_Rehash(Table_142561ea0* table);

bool BSTScatterTableBase_SetAtIfNotPresentImpl_2(Table_142561ea0* table, Key_142561ea0* key, void* value)
{
    uint32_t hash;
    if (key->data != 0)
        hash = *key->data;
    else
        hash = key->unk10 + key->unk08 * 4;

    void* out;
    int result = BSTScatterTableKernel_SetAtIfNotPresent(table, table->allocator, hash, key, value, &out);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash(table);
        result = BSTScatterTableKernel_SetAtIfNotPresent(table, table->allocator, hash, key, value, &out);
    }

    return result == 1;
}
}   // namespace f4m_142561ea0

// @f4 0x142561f40
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1077
namespace f4m_142561f50 {
// Forward declarations of types used by this function // src: PDB 1.10.155

struct BSNavmeshInfo {
    unsigned int NavMeshID;
};

struct BSNavmeshTriHandle {
    BSNavmeshInfo* pNavMeshInfo;
    unsigned short usTriangle;
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
    int iEdgeIndex;
};

// The scatter table base for this specialization // src: PDB 1.10.155
struct BSTScatterTableBase_142561f50 {
    uint8_t gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    uint8_t gap18;
    void* pTable;
};

// BSTScatterTableKernel<...>::NoOpPreviousValueFunctor  // src: PDB 1.10.155
struct NoOpPreviousValueFunctor
{
};

// Callees // src: PDB 1.10.155
extern "C" {
    bool __fastcall BSTScatterTableKernel_SetAt_2(
        BSTScatterTableBase_142561f50* thisPtr,
        void* pTable,
        int NavMeshID,
        const BSNavmeshEdgeHandle* aKey,
        unsigned short* aValue,
        NoOpPreviousValueFunctor& previousValue);

    void __fastcall BSTScatterTableBase_Rehash(BSTScatterTableBase_142561f50* thisPtr);
}

// BSTScatterTableBase::SetAtImpl // src: PDB 1.10.155
bool __fastcall BSTScatterTableBase_SetAtImpl_2(
    BSTScatterTableBase_142561f50* thisPtr,
    const BSNavmeshEdgeHandle* aKey,
    unsigned short* aValue)
{
    int NavMeshID;
    if (aKey->pNavMeshInfo != nullptr) {
        NavMeshID = aKey->pNavMeshInfo->NavMeshID;
    } else {
        NavMeshID = aKey->iEdgeIndex + 4 * aKey->usTriangle;
    }
    NoOpPreviousValueFunctor previousValue;
    bool result = BSTScatterTableKernel_SetAt_2(thisPtr, thisPtr->pTable, NavMeshID, aKey, aValue, previousValue);
    while (!result)
    {
        BSTScatterTableBase_Rehash(thisPtr);
        result = BSTScatterTableKernel_SetAt_2(thisPtr, thisPtr->pTable, NavMeshID, aKey, aValue, previousValue);
    }
    return result;
}
}   // namespace f4m_142561f50

// @f4 0x142562020
// BSNavmeshCoverEdge::SetVertexPosition   bsnavmeshcoveredge.h:99
namespace f4m_142562030 {
uint16_t BSNavmeshCoverEdge_GetVertexPositionIndex(float value);

// Stores BSNavmeshCoverEdge_GetVertexPositionIndex's 16-bit encoding of the value into entry `index` of the object's 16-bit table.
void BSNavmeshCoverEdge_SetVertexPosition(uint16_t* table, uint32_t index, float value)
{
    table[index] = BSNavmeshCoverEdge_GetVertexPositionIndex(value);
}
}   // namespace f4m_142562030

// @f4 0x142b40260
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b40270 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b40270

// @f4 0x142b40280
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b40290 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142b40290

// @f4 0x142b402a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b402b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142b402b0

// @f4 0x142b403a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142b403b0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1465950f4;
extern float DAT_1465950f8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1465950f4 = fBS2HkScaleSC_f;
	DAT_1465950f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142b403b0

// @f4 0x142b403d0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142b403e0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1465950e4;
extern float DAT_1465950e8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1465950e4 = fHk2BSScaleSC;
	DAT_1465950e8 = fHk2BSScaleSC;
}
}   // namespace f4m_142b403e0
