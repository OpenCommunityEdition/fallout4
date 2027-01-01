#include <xmmintrin.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/shape/hkdisplaycone.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkDisplayCone::getWireframeGeometry(hkArrayBase<hkVector4f> &lines, hkMemoryAllocator &a) {
    hkArray<hkVector4f, hkContainerHeapAllocator> verts;
    verts.reserve(256);
    generateConeVertices(verts);
    lines._setSize(a, m_numSegments * 4);
    for (int i = 0; i < m_numSegments; ++i) {
        lines[i * 4 + 0] = m_startPos;
        lines[i * 4 + 1] = verts[i];
        lines[i * 4 + 2] = verts[i];
        lines[i * 4 + 3] = verts[(i + 1) % m_numSegments];
    }
}

hkVector4f hkDisplayCone::getPosition() {
    return m_startPos;
}

hkVector4f hkDisplayCone::getAxis() {
    return m_coneAxis;
}

float hkDisplayCone::getHeight() {
    return m_coneHeight;
}

float hkDisplayCone::getAngle() {
    return m_coneAngle;
}

int hkDisplayCone::getNumSegments() {
    return m_numSegments;
}
