#include <xmmintrin.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/visualize/shape/hkdisplaysemicircle.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkDisplaySemiCircle::getWireframeGeometry(hkArrayBase<hkVector4f> &lines, hkMemoryAllocator &a) {
    hkArray<hkVector4f, hkContainerHeapAllocator> points;
    generatePoints(points);
    lines._setSize(a, m_numSegments * 2);
    int di = 0;
    int si = 0;
    for (int i = 0; i < m_numSegments; ++i) {
        lines[di] = points[si];
        ++di;
        lines[di] = points[si + 1];
        ++di;
        ++si;
    }
    points.clearAndDeallocate();
}

hkVector4f hkDisplaySemiCircle::getNormal() {
    return m_normal;
}

hkVector4f hkDisplaySemiCircle::getPerp() {
    return m_perp;
}

float hkDisplaySemiCircle::getThetaMin() {
    return m_thetaMin;
}

float hkDisplaySemiCircle::getThetaMax() {
    return m_thetaMax;
}

float hkDisplaySemiCircle::getRadius() {
    return m_radius;
}

int hkDisplaySemiCircle::getNumSegments() {
    return m_numSegments;
}

hkVector4f hkDisplaySemiCircle::getCenter() {
    return m_center;
}
