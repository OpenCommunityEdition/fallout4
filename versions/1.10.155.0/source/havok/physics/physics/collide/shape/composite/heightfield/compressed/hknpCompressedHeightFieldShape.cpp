#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/shape/composite/heightfield/compressed/hknpcompressedheightfieldshape.h"
#include "havok/source/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshape.h"

hknpCompressedHeightFieldShape::hknpCompressedHeightFieldShape(const hknpHeightFieldShapeCinfo &cinfo, const hkArray<unsigned short,
    hkContainerHeapAllocator> &samples, float quantizationOffset, float quantizationScale, hkArray<unsigned short,
    hkContainerHeapAllocator> *shapeTags) : hknpHeightFieldShape(cinfo), m_triangleFlip(false) {
    m_storage = samples;
    m_offset = quantizationOffset;
    m_scale = quantizationScale;
    if (shapeTags)
        m_shapeTags = *shapeTags;
}

int hknpCompressedHeightFieldShape::calcSize() const {
    return 288;
}
