#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"

hkaAnimation::hkaAnimation(const hkaAnimation &that) {
    m_type = that.m_type;
    m_duration = that.m_duration;
    m_numberOfTransformTracks = that.m_numberOfTransformTracks;
    m_numberOfFloatTracks = that.m_numberOfFloatTracks;
    m_extractedMotion = that.m_extractedMotion;
    m_annotationTracks = that.m_annotationTracks;
}

int hkaAnimation::getNumDataChunks(unsigned int auiValue, float afValue) const {
    return 0;
}

int hkaAnimation::getMaxSizeOfCombinedDataChunks() const {
    return 0;
}

int hkaAnimation::getMaxDecompressionTempBytes() const {
    return 0;
}

bool hkaAnimation::requiresSkeleton() const {
    return false;
}

const hkaSkeleton *hkaAnimation::getSkeleton() const {
    return 0;
}

void hkaAnimation::setSkeleton(const hkaSkeleton *apHkaSkeleton) {}
