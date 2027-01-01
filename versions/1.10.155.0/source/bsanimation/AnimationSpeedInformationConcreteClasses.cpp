#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/animationspeedinformationconcreteclasses.h"
#include "bsanimation/bsanimationenums.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

extern BSFixedString IndividualClipAnimationSpeedContourNameSC;
extern BSFixedString SpeedSampledAnimationSpeedContourNameSC;
extern BSFixedString CollectionAnimationSpeedContourNameSC;

namespace {

SettingT<INISettingCollection> fMaxSpeedAdjustmentPercentS("fMaxSpeedAdjustmentPercent:Animation", 2.0f);

}  // namespace

IndividualClipAnimationSpeedContour::IndividualClipAnimationSpeedContour() : MovementDirection(NiPoint3::ZERO), fSpeed(0.0f) {}

IndividualClipAnimationSpeedContour::~IndividualClipAnimationSpeedContour() {}

const BSFixedString &IndividualClipAnimationSpeedContour::GetContourClassName() {
    return IndividualClipAnimationSpeedContourNameSC;
}

const BSFixedString &IndividualClipAnimationSpeedContour::GetContourTypeImpl() const {
    return IndividualClipAnimationSpeedContourNameSC;
}

const BSFixedString &SpeedSampledAnimationSpeedContour::GetContourClassName() {
    return SpeedSampledAnimationSpeedContourNameSC;
}

const BSFixedString &SpeedSampledAnimationSpeedContour::GetContourTypeImpl() const {
    return SpeedSampledAnimationSpeedContourNameSC;
}

CollectionAnimationSpeedContour::~CollectionAnimationSpeedContour() {}

const BSFixedString &CollectionAnimationSpeedContour::GetContourClassName() {
    return CollectionAnimationSpeedContourNameSC;
}

AnimationSpeedInformationTypes::GraphSpeedInputResponse CollectionAnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirectionImpl(const AnimationSpeedInformationTypes::RequestedSpeed &arRequestedSpeed, float afDirectionC, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &arLastStateAdjustementMadeAC, AnimationSpeedInformationTypes::GraphSpeedInput &arGraphSpeedInput, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &arStateAdjustementToMakeA) const {
    if (bDirectionCollection)
        return GetGraphSpeedForRequestedSpeedAndDirectionForDirectionContourHelper(arRequestedSpeed, afDirectionC,
            arLastStateAdjustementMadeAC, arGraphSpeedInput, arStateAdjustementToMakeA);
    return GetGraphSpeedForRequestedSpeedAndDirectionForSpeedContourHelper(arRequestedSpeed, afDirectionC, arLastStateAdjustementMadeAC,
        arGraphSpeedInput, arStateAdjustementToMakeA);
}

const BSFixedString &CollectionAnimationSpeedContour::GetContourTypeImpl() const {
    return CollectionAnimationSpeedContourNameSC;
}
