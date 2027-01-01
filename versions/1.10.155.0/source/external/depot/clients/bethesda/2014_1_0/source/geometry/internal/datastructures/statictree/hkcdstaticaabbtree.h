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
class hkcdStaticAabbTree;
struct hkContainerTempAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkcdStaticAabbTree : public hkReferencedObject {
public:
    typedef unsigned int TreeHandle;
    static const hkClass & staticClass();
    static void *operator new(unsigned __int64 aiValue, void *apBuffer) { return apBuffer; }
    static void * operator new(unsigned __int64 p);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkcdStaticAabbTree(hkFinishLoadedObjectFlag f);
    hkcdStaticAabbTree();
    virtual ~hkcdStaticAabbTree();
    void buildFromDynamicTree(const hkcdDynamicAabbTree * dynTree);
    unsigned int castRay(const hkVector4f & start, const hkVector4f & end, hkcdAabbTreeQueries::RaycastCollector * collector) const;
    unsigned int castSphere(const hkVector4f & start, const hkVector4f & end, const hkSimdFloat32 & radius, hkcdAabbTreeQueries::RaycastCollector * collector) const;
    void queryAabb(const hkAabb & aabb, hkArray<unsigned int, hkContainerTempAllocator> & collector) const;
    void queryAabb(const hkAabb & aabb, hkcdAabbTreeQueries::AabbCollector * collector) const;
    unsigned int getClosestPoint(const hkVector4f & point, const hkSimdFloat32 & maxDistance, hkcdAabbTreeQueries::ClosestPointCollector * collector, hkVector4f & closestPointOut) const;
    void getAllPairs(const hkcdStaticAabbTree * otherTree, hkcdAabbTreeQueries::AllPairsCollector * collector) const;
    void getAllPairs(hkcdAabbTreeQueries::AllPairsCollector * collector) const;
    int getMemoryFootPrint() const;
    int getNumLeaves() const;
    void * getTreePtr();
    const void * getTreePtr() const;
    static const hkInternalClassMember Members[0];
    hkBool m_shouldDeleteTree;  // 0x10
protected:
    void * m_treePtr;  // 0x18
};
