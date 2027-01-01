#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

hkcdPlanarSolid::~hkcdPlanarSolid() {
}

unsigned int hkcdPlanarSolid::collapseIdenticalLabels() {
    unsigned int numIterations = -1;
    bool found;
    do {
        found = false;
        ++numIterations;
        for (int ni = m_nodes->getCapacity() - 1; ni >= 0; --ni) {
            if (!getNode(hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>(ni)).m_typeAndFlags) {
                for (hkHandle<unsigned int, 4294967295,
                    NodeIdDiscriminant> nodeId(ni); canCollapse(nodeId); nodeId = getNode(nodeId).m_parent) {
                    accessNode(nodeId).m_typeAndFlags = getNode(getNode(nodeId).m_left).m_typeAndFlags;
                    m_nodes->release(accessNode(nodeId).m_left);
                    m_nodes->release(accessNode(nodeId).m_right);
                    accessNode(nodeId).m_left = hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>(-1);
                    accessNode(nodeId).m_right = hkHandle<unsigned int, 4294967295, NodeIdDiscriminant>(-1);
                    found = true;
                }
            }
        }
    } while (found);
    return numIterations;
}

void hkcdBspImpl::Stack::push(const hkcdBspImpl::StackEntry &entryIn) {
    int total = m_storage.getSize() + entryIn.m_numPlaneIds + entryIn.m_numPolygonIds + 3;
    m_storage.setSize(total);
    int n = entryIn.m_numPlaneIds;
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *src = entryIn.m_planeIds;
    int *dst = &m_storage[total - n - entryIn.m_numPolygonIds - 3];
    for (int i = 0; i < n; ++i)
        *dst++ = src++->value();
    int iValue = entryIn.m_numPolygonIds;
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *pHandle = entryIn.m_polygonIds;
    int *pData = &m_storage[total - iValue - 3];
    for (int j = 0; j < iValue; ++j)
        *pData++ = pHandle++->value();
    m_storage[total - 3] = entryIn.m_numPlaneIds;
    m_storage[total - 2] = (entryIn.m_isLeftChild ? 0x80000000 : 0) | entryIn.m_numPolygonIds;
    m_storage[total - 1] = entryIn.m_parentNodeId.value();
}

unsigned int hkcdPlanarSolid::collapseUnknownLabels() {
    unsigned int numCollapsed = 0;
    bool found = true;
    while (found) {
        found = false;
        for (int ni = m_nodes->getCapacity() - 1; ni >= 0; --ni) {
            hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> nodeId(ni);
            Node &node = accessNode(nodeId);
            if (!node.m_typeAndFlags) {
                const Node &nodeLeft = getNode(node.m_left);
                const Node &nodeRight = getNode(node.m_right);
                if (nodeLeft.m_typeAndFlags == 3 || nodeRight.m_typeAndFlags == 3) {
                    hkHandle<unsigned int, 4294967295,
                        NodeIdDiscriminant> childId = *(nodeLeft.m_typeAndFlags == 3 ? &node.m_right : &node.m_left);
                    Node &child = accessNode(childId);
                    if (node.m_parent.isValid()) {
                        Node &parent = accessNode(node.m_parent);
                        if (parent.m_left == nodeId)
                            parent.m_left = childId;
                        else
                            parent.m_right = childId;
                    } else {
                        m_rootNodeId = childId;
                    }
                    if (child.isAllocated())
                        child.m_parent = node.m_parent;
                    hkHandle<unsigned int, 4294967295,
                        NodeIdDiscriminant> kHandle = *(nodeLeft.m_typeAndFlags == 3 ? &node.m_left : &node.m_right);
                    m_nodes->release(kHandle);
                    m_nodes->release(nodeId);
                    ++numCollapsed;
                    found = true;
                }
            }
        }
    }
    return numCollapsed;
}

namespace hkcdBspImpl {

hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> &Job::input() {
    return *m_arrays;
}

hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> &Job::output() {
    return m_arrays[3];
}

unsigned int MatPoly::less(const MatPoly &arMatPoly, const MatPoly &arMatPoly2) {
    return arMatPoly.m_matId < arMatPoly2.m_matId ? 1 : 0;
}

}  // namespace hkcdBspImpl

int hkcdPlanarSolid::computeMaxDepth() const {
    int maxDepth = 0;
    for (int ni = m_nodes->getCapacity() - 1; ni >= 0; --ni) {
        hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> nodeId(ni);
        const Node &node = getNode(nodeId);
        hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> parentId = nodeId;
        if (!node.m_typeAndFlags && node.m_left.isValid() && getNode(node.m_left).m_typeAndFlags && node.m_right.isValid()
            && getNode(node.m_right).m_typeAndFlags) {
            int depth = 0;
            for (; parentId.isValid(); parentId = getNode(parentId).m_parent)
                ++depth;
            maxDepth = depth > maxDepth ? depth : maxDepth;
        }
    }
    return maxDepth;
}
