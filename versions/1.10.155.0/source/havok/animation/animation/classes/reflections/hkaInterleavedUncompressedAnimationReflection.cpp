#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/animation/interleaved/hkainterleaveduncompressedanimation.h"

extern hkClass hkaInterleavedUncompressedAnimationClass;

const hkClass &hkaInterleavedUncompressedAnimation::staticClass() {
    return hkaInterleavedUncompressedAnimationClass;
}
