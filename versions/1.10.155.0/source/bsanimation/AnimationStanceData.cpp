#include "bsanimation/animationstancedata.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace AnimationStanceDataUtils { void ConvertTransformData(const AnimationBoneTransformData &, AnimationBoneTransform &); }

namespace AnimationStanceDataUtils {

void ConvertTransformData(const AnimationBoneTransformData &arTransformData, NiPoint3 &arTransform) {
    AnimationBoneTransform kAnimationBoneTransform;
    ConvertTransformData(arTransformData, kAnimationBoneTransform);
    arTransform = kAnimationBoneTransform.Translation;
}

}  // namespace AnimationStanceDataUtils

IAnimationStanceData::IAnimationStanceData() {}

IAnimationStanceData::~IAnimationStanceData() {}
