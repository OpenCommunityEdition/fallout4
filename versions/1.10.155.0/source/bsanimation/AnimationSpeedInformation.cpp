#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbutils.h"
#include "bscore/bsstring.h"
#include "bscore/bsthashmap.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include <windows.h>
#endif

namespace { template <class T> void LoadStringHelper(NiBinaryStream &, T &); }
namespace { bool AreDirectionsCloseEnough(float, float); }
extern const float DEG_90;

namespace {

const float fMaxDirectionAngleDifferenceToConsiderForSpeedSC = DEG_90;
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

#ifdef BETAVERSION
void AnimationSpeedContour::SetBaseContourInformation(const BSFixedString &arEventToReachNodeC, const BSFixedString &arStateVariableToSetC,
                                                      int aiStateToSetC) {
    EventToReachNode = arEventToReachNodeC;
    StateVariableToSet = arStateVariableToSetC;
    iStateToSet = aiStateToSetC;
}
#endif

AnimationSpeedInformation::AnimationSpeedInformation() {}

AnimationSpeedInformation::~AnimationSpeedInformation() {}

#ifdef BETAVERSION
void AnimationSpeedInformation::SetModifyTime(const _FILETIME &arModifyTime) {
    ModifyTime = arModifyTime;
}
#endif

namespace SaveLoadBinaryHelpers {

void LoadFixedString(NiBinaryStream &arStream, BSFixedString &arFixedString) {
    LoadStringHelper(arStream, arFixedString);
}

void LoadStringA(NiBinaryStream &arStream, BSStaticStringT<260> &arString) {
    LoadStringHelper(arStream, arString);
}

}  // namespace SaveLoadBinaryHelpers
