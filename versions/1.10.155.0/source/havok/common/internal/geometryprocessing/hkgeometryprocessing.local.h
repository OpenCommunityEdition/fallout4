#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"

class hkPseudoRandomGenerator;
class hkgpMesh;
struct hkContainerHeapAllocator;
struct hkGeometry;
template <class T, class Allocator> class hkArray;
namespace hkcdDynamicTree { struct CodecRawUlong; struct DynamicStorage32; struct DynamicStoragePtr; }

struct hkGeometryProcessingInternals : public hkGeometryProcessing {
    struct HashedEdgeValue {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HashedEdgeValue);
        HashedEdgeValue(int, int);
        HashedEdgeValue();
        unsigned int getHash() const;
        bool operator==(const HashedEdgeValue &) const;
        int m_a;
        int m_b;
        int m_c;
    };
    struct NearestFeaturePolicy {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(NearestFeaturePolicy);
        NearestFeaturePolicy();
        unsigned int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &, const hkVector4f &, hkSimdFloat32 &);
        const hkcdDynamicTree::CodecRawUlong *m_leaf;
    };
    struct ClusterQueueNode {
        ClusterQueueNode(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> &, unsigned int);
        ClusterQueueNode();
        bool operator<(const ClusterQueueNode &) const;
        unsigned int m_index;
        int m_value;
    };
    struct TJunctionsQuery {
        TJunctionsQuery(const hkSimdFloat32 &, hkGeometry &, hkgpIndexedMeshDefinitions::Edge);
        bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext &);
        bool m_found;
        hkSimdFloat32 m_distanceSq;
        hkGeometry &m_geometry;
        hkgpIndexedMeshDefinitions::Edge m_edge;
        int m_verticesIndex[3];
        hkVector4f m_verticesPosition[3];
    };
    static bool generateRandomDistribution(const hkgpMesh &, int, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkPseudoRandomGenerator &);
};
