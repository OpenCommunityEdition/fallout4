#include "bsanimation/animationspeedinformation.h"
#include "bscore/bsthashmap.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"

namespace { bool AreDirectionsCloseEnough(float, float); }

namespace {

SettingT<INISettingCollection> fSameBinAdjustmentFactorS("fSameBinAdjustment:Animation", 0.03f);

}  // namespace

namespace AnimationSpeedInformationTypes {

RequestedSpeed::RequestedSpeed() : fRequestedSpeed(0.0f) {}

RequestedSpeed::RequestedSpeed(float afRequestedSpeedC) : fRequestedSpeed(afRequestedSpeedC) {}

GraphSpeedInput::GraphSpeedInput() : fGraphSpeedInput(0.0f) {}

GraphSpeedInput::GraphSpeedInput(float afGraphSpeedInputC) : fGraphSpeedInput(afGraphSpeedInputC) {}

}  // namespace AnimationSpeedInformationTypes

AnimationSpeedContour::AnimationSpeedContour() : iStateToSet(-1), fMoveStopDistanceSpeedFactor(0.0f) {}

AnimationSpeedContour::~AnimationSpeedContour() {}

bool AnimationSpeedContour::AreDirectionsCloseEnoughToUseAsBin(float afDirection1C, float afDirection2C) const {
    return AreDirectionsCloseEnough(afDirection1C, afDirection2C);
}

AnimationSpeedInformation::AnimationSpeedInformation() {}

AnimationSpeedInformation::~AnimationSpeedInformation() {}
