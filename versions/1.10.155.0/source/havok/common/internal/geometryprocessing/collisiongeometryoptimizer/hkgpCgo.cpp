#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpcgo.h"
#include "havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpcgointernals.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkgpCgo::optimize(const hkgpCgo::Config &config, hkGeometry &geometry, hkgpCgo::IProgress *progress, hkArray<hkgpCgo::ClusterData,
    hkContainerHeapAllocator> *clusters) {
    bool first = true;
    bool repeat = true;
    while (repeat) {
        int count = geometry.m_triangles.getSize();
        hkgpCgoInternal worker;
        worker.m_config = config;
        worker.load(&geometry);
        if (first && clusters)
            worker.analyze(*clusters);
        repeat = false;
        first = false;
        while (worker.getBestEdge() && worker.getBestEdge()->m_error < config.m_maxDistance
            && worker.m_topology.m_vertices.getSize() > config.m_maxVertices) {
            float previous = worker.getBestEdge()->m_error;
            while (worker.getBestEdge() && worker.getBestEdge()->m_error < config.m_maxDistance
                && worker.m_topology.m_vertices.getSize() > config.m_maxVertices) {
                if (progress && !progress->step(worker.m_config, worker.getBestEdge()->m_error, worker.m_topology.m_vertices.getSize(),
                    worker.m_triangles.getSize()))
                    break;
                worker.collapseEdge(worker.getBestEdge());
                if (worker.getBestEdge()) {
                    float next = worker.getBestEdge()->m_error;
                    if (config.m_updateThreshold > 0.0f && next - previous > config.m_updateThreshold)
                        break;
                    previous = next;
                }
            }
            worker.update();
        }
        worker.bake();
        if (geometry.m_triangles.getSize() < count && config.m_multiPass)
            repeat = true;
    }
}
