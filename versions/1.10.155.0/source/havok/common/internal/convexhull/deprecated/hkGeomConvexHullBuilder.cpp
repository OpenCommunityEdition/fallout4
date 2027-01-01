#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/internal/convexhull/deprecated/hkgeomconvexhullbuilder.h"
#include "havok/common/internal/convexhull/deprecated/hkgeomedge.h"
#include "havok/common/internal/convexhull/deprecated/hkgeomhull.h"

void hkGeomConvexHullBuilder::printEdges(hkGeomHull &arGeomHull) {}

void hkGeomConvexHullBuilder::drawPlane(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, unsigned int auiValue) {}

void hkGeomConvexHullBuilder::PlaneAndPoints::sort() {
    hkGeomEdge *pV1 = m_v1;
    hkGeomEdge *pV0 = m_v0;
    if (pV0->m_vertex > pV1->m_vertex) {
        m_v0 = pV1;
        m_v1 = pV0;
    }
    hkGeomEdge *pV2 = m_v2;
    hkGeomEdge *pV12 = m_v1;
    if (pV12->m_vertex > pV2->m_vertex) {
        m_v1 = pV2;
        m_v2 = pV12;
    }
    hkGeomEdge *pV13 = m_v1;
    hkGeomEdge *pV02 = m_v0;
    if (pV02->m_vertex > pV13->m_vertex) {
        m_v0 = pV13;
        m_v1 = pV02;
    }
}
