#include "bsmain/setting.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/facegen/bsfacegenanimationdata.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fEyeMaxTimeOnTargetBeforeSaccade;
namespace { extern float fRandomFromTargetTransitionTimesA[32]; }
extern SettingT<GameSettingCollection> fEyeMinTimeOnTargetBeforeSaccade;
extern SettingT<GameSettingCollection> fEyeMaxTimeOnSaccadeBeforeTransition;
namespace { extern float fRandomFromSaccadeTransitionTimesA[32]; }
extern SettingT<GameSettingCollection> fEyeMinTimeOnSaccadeBeforeTransition;
namespace { extern float fRandomLeftRightPositionsA[16]; }
extern SettingT<GameSettingCollection> fEyeUpMaximumSaccadeCoordOffset;
extern SettingT<GameSettingCollection> fEyeDownMaximumSaccadeCoordOffset;
namespace { extern float fRandomUpDownPositionsA[16]; }
namespace { extern NiPointer<BSFaceGenAnimationData> FaceAnimationDatas[30]; }

namespace {

void UpdateMinTimeOnTargetBeforeSaccade(const Setting &arSetting) {
    float fFloat = arSetting.Float();
    float fFloat2 = fEyeMaxTimeOnTargetBeforeSaccade.Float();
    float fValue = fFloat;
    for (unsigned int i = 0; i < 32; ++i) {
        fRandomFromTargetTransitionTimesA[i] = fValue;
        fValue += (fFloat2 - fFloat) * 0.032258064f;
    }
}

void UpdateMaxTimeOnTargetBeforeSaccade(const Setting &arSetting) {
    float fFloat = arSetting.Float();
    float fFloat2 = fEyeMinTimeOnTargetBeforeSaccade.Float();
    float fValue = fFloat2;
    for (unsigned int i = 0; i < 32; ++i) {
        fRandomFromTargetTransitionTimesA[i] = fValue;
        fValue += (fFloat - fFloat2) * 0.032258064f;
    }
}

void UpdateMinTimeOnSaccadeBeforeTransition(const Setting &arSetting) {
    float fFloat = arSetting.Float();
    float fFloat2 = fEyeMaxTimeOnSaccadeBeforeTransition.Float();
    float fValue = fFloat;
    for (unsigned int i = 0; i < 32; ++i) {
        fRandomFromSaccadeTransitionTimesA[i] = fValue;
        fValue += (fFloat2 - fFloat) * 0.032258064f;
    }
}

void UpdateMaxTimeOnSaccadeBeforeTransition(const Setting &arSetting) {
    float fFloat = arSetting.Float();
    float fFloat2 = fEyeMinTimeOnSaccadeBeforeTransition.Float();
    float fValue = fFloat2;
    for (unsigned int i = 0; i < 32; ++i) {
        fRandomFromSaccadeTransitionTimesA[i] = fValue;
        fValue += (fFloat - fFloat2) * 0.032258064f;
    }
}

void UpdateLeftRightEyeSaccadePositions(const Setting &arSetting) {
    float fFloat = arSetting.Float();
    float fValue = fFloat * 0.06666667f;
    for (unsigned int i = 0; i < 16; ++i) {
        fRandomLeftRightPositionsA[i] = fValue;
        fValue += (fFloat - fFloat * 0.06666667f) * 0.06666667f;
    }
}

void UpdateUpDownEyeSaccadePositions(const Setting &arSetting) {
    float fFloat = fEyeUpMaximumSaccadeCoordOffset.Float();
    float fFloat2 = fEyeDownMaximumSaccadeCoordOffset.Float();
    float fValue = fFloat2;
    for (unsigned int i = 0; i < 16; ++i) {
        fRandomUpDownPositionsA[i] = fValue;
        fValue += (fFloat - fFloat2) * 0.06666667f;
    }
}

void ValidateEyeTrackingInvariants() {}

void UpdateFaceAnimationDatas(float *apYCoordsA, unsigned int auiCount) {
    for (unsigned int i = 0; i < auiCount; ++i) {
        if (FaceAnimationDatas[i])
            FaceAnimationDatas[i]->SetLidsToFollowEyes(apYCoordsA[i]);
    }
}

}  // namespace
