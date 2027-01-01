#pragma once
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkVector4f;
class hkcdDynamicAabbTree;
struct hkContainerTempAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;

class hkcdDynamicAabbTree : public hkReferencedObject {
public:
    typedef unsigned int TreeHandle;
    static const hkClass & staticClass();
    static void *operator new(unsigned __int64 aiValue, void *apBuffer) { return apBuffer; }
    static void * operator new(unsigned __int64 p);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkcdDynamicAabbTree(hkFinishLoadedObjectFlag f);
    hkcdDynamicAabbTree();
    virtual ~hkcdDynamicAabbTree();
    hkResult reserveLeaves(int numLeaves);
    unsigned int insert(const hkAabb & aabb, unsigned int key);
    unsigned int insertPoint(const hkVector4f & point, unsigned int key);
    unsigned int tryInsert(const hkAabb & aabb, unsigned int key, hkResult & res);
    unsigned int tryInsertPoint(const hkVector4f & point, unsigned int key, hkResult & res);
    void update(unsigned int handle, const hkAabb & aabb);
    void remove(unsigned int handle);
    hkResult rebuild();
    void rebuildFast(int numPasses);
    void optimizeIncremental(int passes, int lookahead);
    void clear();
    unsigned int getLeafData(unsigned int handle);
    unsigned int castRay(const hkVector4f & start, const hkVector4f & end, hkcdAabbTreeQueries::RaycastCollector * collector) const;
    unsigned int castSphere(const hkVector4f & start, const hkVector4f & end, const hkSimdFloat32 & radius, hkcdAabbTreeQueries::RaycastCollector * collector) const;
    hkResult queryAabb(const hkAabb & aabb, hkArray<unsigned int, hkContainerTempAllocator> & collector) const;
    void queryAabb(const hkAabb & aabb, hkcdAabbTreeQueries::AabbCollector * collector) const;
    unsigned int getClosestPoint(const hkVector4f & point, const hkSimdFloat32 & maxDistance, hkVector4f & closestPointOut) const;
    unsigned int getClosestPoint(const hkVector4f & point, const hkSimdFloat32 & maxDistance, hkcdAabbTreeQueries::ClosestPointCollector * collector, hkVector4f & closestPointOut) const;
    void getAllPairs(const hkcdDynamicAabbTree * otherTree, hkcdAabbTreeQueries::AllPairsCollector * collector) const;
    void getAllPairs(hkcdAabbTreeQueries::AllPairsCollector * collector) const;
    int getMemoryFootPrint() const;
    int getNumLeaves() const;
    void * getTreePtr();
    const void * getTreePtr() const { return m_treePtr; }
    static const hkInternalClassMember Members[0];
    hkBool m_shouldDeleteTree;  // 0x10
protected:
    void * m_treePtr;  // 0x18
};
