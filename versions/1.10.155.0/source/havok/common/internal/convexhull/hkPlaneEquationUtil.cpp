#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/internal/convexhull/hkplaneequationutil.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkPlaneEquationUtil::calculateIntersectionLine(const hkArray<hkVector4f, hkContainerHeapAllocator> &planeEquations,
    int planeAIndex, int planeBIndex, int planeCIndex, hkVector4f &intersectionLineDir) {
    intersectionLineDir.setCross(planeEquations[planeAIndex], planeEquations[planeBIndex]);
    hkSimdFloat32 d = intersectionLineDir.dot3(planeEquations[planeCIndex]);
    intersectionLineDir.setFlipSign(intersectionLineDir, *reinterpret_cast<const hkSimdFloat32 *>(&d.greaterZero()));
}

void hkPlaneEquationUtil::walkAlongEdge(hkPlaneEquationUtil::VisitedEdge &v, const hkArray<hkVector4f,
    hkContainerHeapAllocator> &planeEquations, hkArray<hkPlaneEquationUtil::VisitedEdge, hkContainerHeapAllocator> &visitedEdges,
    hkArray<hkVector4f, hkContainerHeapAllocator> &vertexCloudOut) {
    if (visitedEdges.indexOf(v) != -1)
        return;
    visitedEdges.pushBack(v);
    hkArray<IntersectionPoint, hkContainerHeapAllocator> nextPoints;
    if (isNextIntersectionPoint(v.m_intersectionLineDir, planeEquations, v.m_planeA, v.m_planeB, v.m_fromPoint->m_location, nextPoints)) {
        vertexCloudOut.pushBack(nextPoints[0].m_location);
        for (int i = 0; i < nextPoints.getSize(); ++i) {
            VisitedEdge next;
            VisitedEdge kVisitedEdge;
            next.m_planeA = nextPoints[i].m_planeA;
            next.m_planeB = nextPoints[i].m_planeC;
            next.m_fromPoint = &nextPoints[i];
            calculateIntersectionLine(planeEquations, nextPoints[i].m_planeA, nextPoints[i].m_planeC, nextPoints[i].m_planeB,
                next.m_intersectionLineDir);
            walkAlongEdge(next, planeEquations, visitedEdges, vertexCloudOut);
            kVisitedEdge.m_planeA = nextPoints[i].m_planeB;
            kVisitedEdge.m_planeB = nextPoints[i].m_planeC;
            kVisitedEdge.m_fromPoint = &nextPoints[i];
            calculateIntersectionLine(planeEquations, nextPoints[i].m_planeB, nextPoints[i].m_planeC, nextPoints[i].m_planeA,
                kVisitedEdge.m_intersectionLineDir);
            walkAlongEdge(kVisitedEdge, planeEquations, visitedEdges, vertexCloudOut);
        }
    }
}
