#pragma once
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hkSimdFloat32;
struct hkContainerTempAllocator;
struct hkResult;
struct hkcdRay;
template <class T, class U> class hkArray;

template <class T>
struct WrappedRaycastQuery {
    WrappedRaycastQuery();
    void processLeaf(const typename T::NodeContext & leaf, hkcdRay & ray, hkSimdFloat32 & radius);
    void processLeaf(const typename T::NodeContext & leaf, hkcdRay & ray);
    hkcdAabbTreeQueries::RaycastCollector * m_collector;
    unsigned int m_hasHit;
};

template <class T>
struct WrappedAabbQuery {
    WrappedAabbQuery();
    unsigned int processLeaf(const typename T::NodeContext & leaf);
    hkcdAabbTreeQueries::AabbCollector * m_collector;
};

template <class T>
struct WrappedAabbHitsQuery {
    WrappedAabbHitsQuery(hkArray<unsigned int, hkContainerTempAllocator> & hits, hkResult & res);
    void processLeaf(const typename T::NodeContext & leaf);
    hkArray<unsigned int, hkContainerTempAllocator> & m_hits;
    hkResult & m_resultOut;
};

template <class T>
struct WrappedClosestPointQuery {
    WrappedClosestPointQuery();
    unsigned int processLeaf(const typename T::NodeContext & leaf, const hkVector4f & point, hkSimdFloat32 & distanceSquared);
    typename T::Index m_bestIndex;
    hkVector4f m_closestPoint;
    hkcdAabbTreeQueries::ClosestPointCollector * m_collector;
};

template <class T>
struct WrappedAllPairsQuery {
    WrappedAllPairsQuery();
    void processLeaves(const typename T::NodeContext & a, const typename T::NodeContext & b);
    hkcdAabbTreeQueries::AllPairsCollector * m_collector;
};
