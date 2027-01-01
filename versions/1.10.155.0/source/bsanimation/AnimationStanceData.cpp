#include "bsanimation/animationstancedata.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bscore/bsassert.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#endif

namespace AnimationStanceDataUtils { void ConvertTransformData(const AnimationBoneTransformData &, AnimationBoneTransform &); }

#ifdef BETAVERSION
#undef BS_FILE
#define BS_FILE "AnimationStanceData.cpp"
namespace AnimationStanceDataUtils { bool VerifyData(const NiPoint3 &); }
#endif

namespace {

BSFixedString AnimationStanceDataType_NiPoint3("NiPoint3");
BSFixedString AnimationStanceDataType_AnimationBoneTransform("AnimationBoneTransform");

}  // namespace

namespace AnimationStanceDataUtils {

void ConvertTransformData(const AnimationBoneTransformData &arTransformData, NiPoint3 &arTransform) {
    AnimationBoneTransform kAnimationBoneTransform;
    ConvertTransformData(arTransformData, kAnimationBoneTransform);
    arTransform = kAnimationBoneTransform.Translation;
}

#ifdef BETAVERSION
bool VerifyData(const AnimationBoneTransform &arInput) {
    BSASSERT(107, arInput.Rotation.isNormalized(), "Invalid stance data rotation (%.2f, %.2f, %.2f, %.2f)", arInput.Rotation.m_fW,
        arInput.Rotation.m_fX, arInput.Rotation.m_fY, arInput.Rotation.m_fZ);
    return VerifyData(arInput.Translation) && arInput.Rotation.isNormalized();
}
#endif

}  // namespace AnimationStanceDataUtils

IAnimationStanceData::IAnimationStanceData() {}

IAnimationStanceData::~IAnimationStanceData() {}
