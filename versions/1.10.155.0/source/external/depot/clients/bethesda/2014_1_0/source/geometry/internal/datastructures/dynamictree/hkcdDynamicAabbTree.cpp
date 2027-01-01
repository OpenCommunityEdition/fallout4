#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/dynamictree/hkcddynamicaabbtree.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

template <class T> unsigned int hkcdAabbTree_getClosestPoint(const void *, const hkVector4f &, const hkSimdFloat32 &, hkcdAabbTreeQueries::ClosestPointCollector *, hkVector4f &);

unsigned int hkcdDynamicAabbTree::insertPoint(const hkVector4f &point, unsigned int key) {
    hkAabb pointAabb;
    pointAabb.m_min.m_quad = point.m_quad;
    pointAabb.m_max.m_quad = point.m_quad;
    return insert(pointAabb, key);
}

unsigned int hkcdDynamicAabbTree::tryInsertPoint(const hkVector4f &point, unsigned int key, hkResult &res) {
    hkAabb pointAabb;
    pointAabb.m_min.m_quad = point.m_quad;
    pointAabb.m_max.m_quad = point.m_quad;
    return tryInsert(pointAabb, key, res);
}

void hkcdDynamicAabbTree::optimizeIncremental(int passes, int lookahead) {
    static_cast<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> *>(m_treePtr)->optimizeIncremental(passes, lookahead);
}

unsigned int hkcdDynamicAabbTree::getClosestPoint(const hkVector4f &point, const hkSimdFloat32 &maxDistance,
    hkVector4f &closestPointOut) const {
    return hkcdAabbTree_getClosestPoint<hkcdDynamicTree::DefaultTree48Storage>(m_treePtr, point, maxDistance, 0, closestPointOut);
}
