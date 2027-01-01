#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/visualize/shape/hkdisplaybox.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkDisplayBox::getWireframeGeometry(hkArrayBase<hkVector4f> &lines, hkMemoryAllocator &a) {
    lines._setSize(a, 24);
    hkVector4f points[8];
    for (int i = 0; i < 8; ++i) {
        hkVector4f v = m_halfExtents;
        if (i & 1)
            v(0) *= -1.0f;
        if (i & 2)
            v(1) *= -1.0f;
        if (i & 4)
            v(2) *= -1.0f;
        points[i] = v;
    }
    int j = 0;
    for (int k = 0; k < 8; ++k) {
        for (int bit = 1; bit < 8; bit <<= 1) {
            int l = k ^ bit;
            if (k < l) {
                lines[j++] = points[k];
                lines[j++] = points[l];
            }
        }
    }
}
