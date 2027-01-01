#include "bsanimation/animationspeedinformationconcreteclasses.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"

extern BSFixedString IndividualClipAnimationSpeedContourNameSC;
extern BSFixedString SpeedSampledAnimationSpeedContourNameSC;
extern BSFixedString CollectionAnimationSpeedContourNameSC;

namespace {

SettingT<INISettingCollection> fMaxSpeedAdjustmentPercentS("fMaxSpeedAdjustmentPercent:Animation", 2.0f);

}  // namespace

const BSFixedString &IndividualClipAnimationSpeedContour::GetContourClassName() {
    return IndividualClipAnimationSpeedContourNameSC;
}

const BSFixedString &SpeedSampledAnimationSpeedContour::GetContourClassName() {
    return SpeedSampledAnimationSpeedContourNameSC;
}

const BSFixedString &CollectionAnimationSpeedContour::GetContourClassName() {
    return CollectionAnimationSpeedContourNameSC;
}
