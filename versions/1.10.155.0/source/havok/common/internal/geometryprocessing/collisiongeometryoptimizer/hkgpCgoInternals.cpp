#include "havok/common/base/container/tree/hksortedtree.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpcgointernals.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkgpCgoInternal::EdgeInfo *hkgpCgoInternal::getBestEdge() {
    hkSortedTree<EdgeInfo *, EdgeInfo, int, 16> *tree = &m_edgesTree;
    if (m_edgesTree.m_root) {
        int node = tree->m_root;
        while (node) {
            int left = tree->m_nodes[node].m_children[0];
            if (!left)
                break;
            node = left;
        }
        EdgeInfo *best = m_edgesTree.m_nodes[node].m_value;
        if (3.40282e+38f > best->m_error)
            return best;
    }
    return 0;
}

bool hkgpCgoInternal::solveVertex(hkgpCgoInternal::ProcessConfig &pcfg, bool project, const hkVector4f &vertex) const {
    hkVector4f position = vertex;
    if (!project || projectVertex(pcfg.m_planes, position)) {
        ProcessedVertex pv;
        if (processVertex(pcfg, position, pv)) {
            Action action;
            action.m_flip = 0;
            action.m_collapse = 1;
            pcfg.m_action = action;
            pcfg.m_vertex = pv.m_vertex;
            pcfg.m_maxError = pv.m_error;
            return true;
        }
    }
    return false;
}

void hkgpCgoInternal::removeEdgeInfoFromInvalidQueue(hkgpCgoInternal::EdgeInfo *edgeInfo) {
    if (edgeInfo->m_invalidIndex != -1) {
        m_invalidEdges.back()->m_invalidIndex = edgeInfo->m_invalidIndex;
        m_invalidEdges.removeAt(edgeInfo->m_invalidIndex);
        edgeInfo->m_invalidIndex = -1;
    }
}
