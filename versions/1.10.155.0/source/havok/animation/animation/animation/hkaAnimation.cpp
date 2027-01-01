#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"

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
