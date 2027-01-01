#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/interleaved/hkainterleaveduncompressedanimation.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkaInterleavedUncompressedAnimation::hkaInterleavedUncompressedAnimation(const hkaInterleavedUncompressedAnimation &that) : hkaAnimation(that) {
    m_transforms = that.m_transforms;
    m_floats = that.m_floats;
}

int hkaInterleavedUncompressedAnimation::getSizeInBytes() const {
    return (m_floats.getSize() + static_cast<__int64>(m_transforms.getSize()) * 3 * 4) * 4 + 88;
}

int hkaInterleavedUncompressedAnimation::getNumOriginalFrames() const {
    if (m_numberOfTransformTracks != 0)
        return m_transforms.getSize() / m_numberOfTransformTracks;
    return m_floats.getSize() / m_numberOfFloatTracks;
}

void hkaInterleavedUncompressedAnimation::sampleTracks(float afValue, hkQsTransformf *apQsTransformf, float *apValue) const {
    samplePartialTracks(afValue, m_numberOfTransformTracks, apQsTransformf, m_numberOfFloatTracks, apValue);
}

int hkaInterleavedUncompressedAnimation::getMaxSizeOfCombinedDataChunks() const {
    return (m_numberOfFloatTracks * 8 + 31 & ~0xF) + ((m_numberOfTransformTracks + 1) * 3 << 5);
}
