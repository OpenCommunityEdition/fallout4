#include "havok/cloth/cloth/collide/shape/convexheightfield/hclconvexheightfieldshape.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclConvexHeightFieldShape::~hclConvexHeightFieldShape() {
}

void hclConvexHeightFieldShape::setResolution(int res) {
    m_res = res;
    m_resIncBorder = res + 2;
    m_heights.setSize(m_resIncBorder * m_resIncBorder * 6);
    for (int iValue = 0; iValue < 6; ++iValue)
        m_faces[iValue] = m_resIncBorder * m_resIncBorder * iValue;
}
