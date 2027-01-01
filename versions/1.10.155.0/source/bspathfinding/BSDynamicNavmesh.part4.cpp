#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1424d8b30
// DynamicNavmesh::UpdateNavmeshZBoundsForXYRange   bsdynamicnavmesh.cpp:2558
namespace f4m_1424d8b40 {
template <class T> inline T NiMin(T a, T b) { return a < b ? a : b; }
template <class T> inline T NiMax(T a, T b) { return a > b ? a : b; }

struct NavMeshVertex
{
    NiPoint3 Location;
};

class NavMesh
{
public:
    NavMeshVertex* VerticesBegin() { return uiNumVertices == 0 ? 0 : pVertices; }
    NavMeshVertex* VerticesEnd() { return uiNumVertices == 0 ? 0 : pVertices + uiNumVertices; }

    char pad00[0x38];
    NavMeshVertex* pVertices;           // 0x38 (BSTArray<NavMeshVertex> data)
    char pad40[0x48 - 0x40];
    uint32_t uiNumVertices;             // 0x48 (BSTArray<NavMeshVertex> size)
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RC>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class DynamicNavmesh
{
private:
    bool UpdateNavmeshZBoundsForXYRange(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                        NiPoint3& arINOUTMinBounds, NiPoint3& arINOUTMaxBounds);
};

// src: PC_PDB_2019 0x1424d8b40
bool DynamicNavmesh::UpdateNavmeshZBoundsForXYRange(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                                    NiPoint3& arINOUTMinBounds, NiPoint3& arINOUTMaxBounds)
{
    bool bFound = false;
    NavMesh* pNavmesh = arspNavmesh.pPtr;
    arINOUTMinBounds.z = 3.402823466e+38f;
    arINOUTMaxBounds.z = -3.402823466e+38f;
    NavMeshVertex* pIter = pNavmesh->VerticesBegin();
    NavMeshVertex* pEnd = pNavmesh->VerticesEnd();
    for (; pIter != pEnd; ++pIter)
    {
        if (!(pIter->Location.x >= arINOUTMinBounds.x) || pIter->Location.x > arINOUTMaxBounds.x
            || !(pIter->Location.y >= arINOUTMinBounds.y) || pIter->Location.y > arINOUTMaxBounds.y)
            continue;
        arINOUTMinBounds.z = NiMin(arINOUTMinBounds.z, pIter->Location.z);
        arINOUTMaxBounds.z = NiMax(arINOUTMinBounds.z, pIter->Location.z);
        bFound = true;
    }
    return bFound;
}
}   // namespace f4m_1424d8b40

// @f4 0x1424e0870
// `DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection::GetMinHeight   bsdynamicnavmesh.cpp:1234
namespace f4m_1424e0880 {
// src: PC_PDB_2019 (class name: the shared iterator recipe)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

extern const float DAT_142c48d68;  // the starting value (the largest float)

// Reasoned layout: an element with its distance at +0xE8.
struct NavmeshEntry {
    uint8_t pad00[0xe8];
    float fDistance;  // E8
};

// Reasoned layout: the dynamic navmesh owner with its entry array at +0xA8.
struct NavmeshOwner {
    uint8_t pad00[0xa8];
    BSTArray<NavmeshEntry*, BSTArrayHeapAllocator> Entries;  // A8
};

// Reasoned layout: the closure (captures the owner).
struct MinDistanceClosure {
    NavmeshOwner* pOwner;
};

// src: inferred 0x1424e0880 (BSDynamicNavmesh.cpp, no symbol): the smallest entry distance.
float f_5_NavmeshInjection_GetMinHeight(const MinDistanceClosure* apClosure)
{
    float fMin = DAT_142c48d68;
    BSTArray<NavmeshEntry*, BSTArrayHeapAllocator>& rEntries = apClosure->pOwner->Entries;
    auto current = rEntries.begin();
    const auto last = rEntries.end();
    for (; current != last; ++current) {
        const float fDistance = (*current)->fDistance;
        if (fDistance < fMin)
            fMin = fDistance;
    }
    return fMin;
}
}   // namespace f4m_1424e0880
