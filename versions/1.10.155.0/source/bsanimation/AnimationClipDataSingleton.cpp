#include "bsanimation/animationclipdatasingleton.local.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

extern const char ClipGeneratorDataRelativePathSC[39];

namespace {

SlerpCalculationPolicy::~SlerpCalculationPolicy() {}

void SlerpCalculationPolicy::operator()(const NiQuaternion &arFirstVal, const NiQuaternion &arSecondVal, float afPercent, NiQuaternion &arOutData) const {
    arOutData.Slerp(afPercent, arFirstVal, arSecondVal);
}

}  // namespace

namespace AnimationClipDataSingletonUtils {

const char *GetClipGeneratorDataRelativePath() {
    return ClipGeneratorDataRelativePathSC;
}

}  // namespace AnimationClipDataSingletonUtils
