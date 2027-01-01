#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"

class hkPseudoRandomGenerator;
class hkgpMesh;
struct hkContainerHeapAllocator;
struct hkGeometry;
template <class T, class U> class hkArray;
namespace hkcdDynamicTree { struct CodecRawUlong; struct DynamicStorage32; struct DynamicStoragePtr; }

struct hkGeometryProcessingInternals : public hkGeometryProcessing {
    struct HashedEdgeValue {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        HashedEdgeValue(int, int);
        HashedEdgeValue();
        unsigned int getHash() const;
        bool operator==(const hkGeometryProcessingInternals::HashedEdgeValue &) const;
        int m_a;  // 0x0
        int m_b;  // 0x4
        int m_c;  // 0x8
    };
    struct NearestFeaturePolicy {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        NearestFeaturePolicy();
        unsigned int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &, const hkVector4f &, hkSimdFloat32 &);
        const hkcdDynamicTree::CodecRawUlong * m_leaf;  // 0x0
    };
    struct ClusterQueueNode {
        ClusterQueueNode(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> &, unsigned int);
        ClusterQueueNode();
        bool operator<(const hkGeometryProcessingInternals::ClusterQueueNode &) const;
        unsigned int m_index;  // 0x0
        int m_value;  // 0x4
    };
    struct TJunctionsQuery {
        TJunctionsQuery(const hkSimdFloat32 &, hkGeometry &, hkgpIndexedMeshDefinitions::Edge);
        bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext &);
        bool m_found;  // 0x0
        hkSimdFloat32 m_distanceSq;  // 0x10
        hkGeometry & m_geometry;  // 0x20
        hkgpIndexedMeshDefinitions::Edge m_edge;  // 0x28
        int m_verticesIndex[3];  // 0x38
        hkVector4f m_verticesPosition[3];  // 0x50
    };
    static bool generateRandomDistribution(const hkgpMesh &, int, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkPseudoRandomGenerator &);
};
