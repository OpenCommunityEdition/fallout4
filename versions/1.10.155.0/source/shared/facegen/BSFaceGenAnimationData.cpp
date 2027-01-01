#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "shared/facegen/bsfacegenmorphdata.h"
#include "shared/misc/xgamesetting.h"

namespace { extern SettingT<GameSettingCollection> fBlinkDownTime; }
namespace { extern SettingT<GameSettingCollection> fBlinkUpTime; }
namespace { extern SettingT<GameSettingCollection> fBlinkDelayMin; }
namespace { extern SettingT<GameSettingCollection> fBlinkDelayMax; }
namespace { extern bool bConstantsAllowForBlinking; }
namespace { extern float fBlinkDownTimeRecip; }
namespace { extern float fBlinkUpTimeRecip; }
namespace { extern float fBlendInTimeRecip; }

SettingT<GameSettingCollection> fEyeUpMaximumTexCoordOffset("fEyeUpMaximumTexCoordOffset", 0.08f);
SettingT<GameSettingCollection> fEyeDownMaximumTexCoordOffset("fEyeDownMaximumTexCoordOffset", -0.1f);
SettingT<GameSettingCollection> fEyeLeftRightMaximumTexCoordOffset("fEyeLeftRightMaximumTexCoordOffset", 0.2f);
SettingT<GameSettingCollection> fEyeUpMaximumAngleDegrees("fEyeUpMaximumAngleDegrees", 20.0f);
SettingT<GameSettingCollection> fEyeDownMaximumAngleDegrees("fEyeDownMaximumAngleDegrees", -24.0f);
SettingT<GameSettingCollection> fEyeUpDownOffsetAtNeutralTexCoords("fEyeUpDownOffsetAtNeutralTexCoords", 0.0f);
SettingT<GameSettingCollection> fEyeLeftRightMaximumAngleDegrees("fEyeLeftRightMaximumAngleDegrees", 45.0f);
SettingT<GameSettingCollection> fEyeProjectionMult("fEyeProjectionMult", 0.25f);
SettingT<GameSettingCollection> fMaxLeftRightEyeMovementPerSecondTexCoords("fMaxLeftRightEyeMovementPerSecondTexCoords", 2.0f);
SettingT<GameSettingCollection> fMaxUpDownEyeMovementPerSecondTexCoords("fMaxUpDownEyeMovementPerSecondTexCoords", 2.0f);
SettingT<GameSettingCollection> fMaxEyeSaccadePerSecondTexCoords("fMaxEyeSaccadePerSecondTexCoords", 1.6f);
SettingT<GameSettingCollection> fEyeMinTimeOnTargetBeforeSaccade("fEyeMinTimeOnTargetBeforeSaccade", 1.2f);
SettingT<GameSettingCollection> fEyeMaxTimeOnTargetBeforeSaccade("fEyeMaxTimeOnTargetBeforeSaccade", 2.0f);
SettingT<GameSettingCollection> fEyeMinTimeOnSaccadeBeforeTransition("fEyeMinTimeOnSaccadeBeforeTransition", 0.6f);
SettingT<GameSettingCollection> fEyeMaxTimeOnSaccadeBeforeTransition("fEyeMaxTimeOnSaccadeBeforeTransition", 0.9f);
SettingT<GameSettingCollection> fEyeUpMaximumSaccadeCoordOffset("fEyeUpMaximumSaccadeCoordOffset", 0.0f);
SettingT<GameSettingCollection> fEyeDownMaximumSaccadeCoordOffset("fEyeDownMaximumSaccadeCoordOffset", -0.03f);
SettingT<GameSettingCollection> fEyeLeftRightMaximumSaccadeCoordOffset("fEyeLeftRightMaximumSaccadeCoordOffset", 0.07f);
SettingT<GameSettingCollection> fEyeUpReleaseOnExtents("fEyeUpReleaseOnExtents", 0.07f);
SettingT<GameSettingCollection> fEyeDownReleaseOnExtents("fEyeDownReleaseOnExtents", -0.08f);
SettingT<GameSettingCollection> fEyeLeftRightReleaseOnExtents("fEyeLeftRightReleaseOnExtents", 0.16f);
SettingT<GameSettingCollection> fEyeTrackTimeToDiscomfort("fEyeTrackTimeToDiscomfort", 0.25f);
SettingT<GameSettingCollection> fEyeTrackTimeToRestAfterDiscomfort("fEyeTrackTimeToRestAfterDiscomfort", 0.5f);
SettingT<GameSettingCollection> fTimeBetweenHeadtrackSelectAndEyeMove("fTimeBetweenHeadtrackSelectAndEyeMove", 0.4f);
SettingT<GameSettingCollection> fEyeHoldTimeDuringSpeaking("fEyeHoldTimeDuringSpeaking", 3.5f);
SettingT<GameSettingCollection> fEyeAnimUpMaxTexCoordOffset("fEyeAnimUpMaxTexCoordOffset", 0.1f);
SettingT<GameSettingCollection> fEyeAnimDownMaxTexCoordOffset("fEyeAnimDownMaxTexCoordOffset", -0.1f);
SettingT<GameSettingCollection> fEyeAnimLeftRightMaxTexCoordOffset("fEyeAnimLeftRightMaxTexCoordOffset", 0.2f);
SettingT<GameSettingCollection> fEyeForceBlinkMaxTime("fEyeForceBlinkMaxTime", 6.0f);
SettingT<GameSettingCollection> fEyeForceBlinkMinTexCoordOffset("fEyeForceBlinkMinTexCoordOffset", 0.04f);
SettingT<GameSettingCollection> fEyeProjectionDistance("fEyeProjectionDistance", 300.0f);
SettingT<INISettingCollection> bBlendPCapEmotions("bBlendPCapEmotions:Dialogue", false);

namespace {

SettingT<GameSettingCollection> fSpeechDelay("fSpeechDelay", 0.1f);
SettingT<GameSettingCollection> fBlinkDownTime("fBlinkDownTime", 0.2f);
SettingT<GameSettingCollection> fBlinkUpTime("fBlinkUpTime", 0.17f);
SettingT<GameSettingCollection> fBlinkDelayMin("fBlinkDelayMin", 4.0f);
SettingT<GameSettingCollection> fBlinkDelayMax("fBlinkDelayMax", 10.0f);
SettingT<GameSettingCollection> fLidsFollowingEyesScale("fLidsFollowingEyesScale", -2.5f);
SettingT<GameSettingCollection> fFGBlinkClosedValue("fFGBlinkClosedValue", 1.0f);
SettingT<GameSettingCollection> uFGBlinkLeftEyeMorphIndex("uFGBlinkLeftEyeMorphIndex", 18u);
SettingT<GameSettingCollection> uFGBlinkRightEyeMorphIndex("uFGBlinkRightEyeMorphIndex", 41u);
SettingT<GameSettingCollection> fBlendInTimeAtStartOfLineGeneratedLips("fBlendInTimeAtStartOfLineGeneratedLips", 0.07f);
SettingT<GameSettingCollection> fBlendInTimeAtStartOfLineGenerated("fBlendInTimeAtStartOfLineGenerated", 0.5f);
SettingT<GameSettingCollection> fBlendInTimeAtStartOfLine("fBlendInTimeAtStartOfLine", 0.5f);
SettingT<GameSettingCollection> bAllowBlinksDuringSpeech("bAllowBlinksDuringSpeech", false);
SettingT<GameSettingCollection> sNeutralEmotionalState("sDefaultEmotionalState", "AnimFaceArchetypeNeutral");
SettingT<GameSettingCollection> fVATSEmotionTransitionTime("fVATSEmotionTransitionTime", 0.05f);
SettingT<GameSettingCollection> fDefaultEmotionTransitionTime("fDefaultEmotionTransitionTime", 0.1f);
SettingT<GameSettingCollection> fDefaultDialogueEmotionTransitionTime("fDefaultDialogueEmotionTransitionTime", 0.5f);

void UpdateConstantsForBlinking(const Setting &arSetting) {
    if (fBlinkDownTime.Float() > 0.0f && fBlinkUpTime.Float() > 0.0f) {
        float fFloat = fBlinkDelayMin.Float();
        if (fFloat > 0.0f) {
            float fFloat2 = fBlinkDelayMax.Float();
            bConstantsAllowForBlinking = true;
            if (fFloat2 < fFloat)
                bConstantsAllowForBlinking = false;
        } else {
            bConstantsAllowForBlinking = false;
        }
    } else {
        bConstantsAllowForBlinking = false;
    }
}

void UpdateToRecip(const Setting &arSetting, float *apValue) {
    if (arSetting.Float() > 0.001f)
        *apValue = 1.0f / arSetting.Float();
    else
        *apValue = 0.0f;
}

void UpdateBlinkDownTimeRecip(const Setting &arSetting) {
    if (arSetting.Float() > 0.001f)
        fBlinkDownTimeRecip = 1.0f / arSetting.Float();
    else
        fBlinkDownTimeRecip = 0.0f;
    if (fBlinkDownTime.Float() > 0.0f && fBlinkUpTime.Float() > 0.0f) {
        float fFloat = fBlinkDelayMin.Float();
        if (fFloat > 0.0f) {
            float fFloat2 = fBlinkDelayMax.Float();
            bConstantsAllowForBlinking = true;
            if (fFloat2 < fFloat)
                bConstantsAllowForBlinking = false;
        } else {
            bConstantsAllowForBlinking = false;
        }
    } else {
        bConstantsAllowForBlinking = false;
    }
}

void UpdateBlinkUpTimeRecip(const Setting &arSetting) {
    if (arSetting.Float() > 0.001f)
        fBlinkUpTimeRecip = 1.0f / arSetting.Float();
    else
        fBlinkUpTimeRecip = 0.0f;
    if (fBlinkDownTime.Float() > 0.0f && fBlinkUpTime.Float() > 0.0f) {
        float fFloat = fBlinkDelayMin.Float();
        if (fFloat > 0.0f) {
            float fFloat2 = fBlinkDelayMax.Float();
            bConstantsAllowForBlinking = true;
            if (fFloat2 < fFloat)
                bConstantsAllowForBlinking = false;
        } else {
            bConstantsAllowForBlinking = false;
        }
    } else {
        bConstantsAllowForBlinking = false;
    }
}

void UpdateBlendInTimeRecip(const Setting &arSetting) {
    if (arSetting.Float() > 0.001f)
        fBlendInTimeRecip = 1.0f / arSetting.Float();
    else
        fBlendInTimeRecip = 0.0f;
}

SettingT<GameSettingCollection> fAllowedBlendLipMorphOutSpeedPerSecond("fAllowedBlendLipMorphOutSpeedPerSecond", 5.0f);
SettingT<GameSettingCollection> fBlendOutTimeAtEndOfLine("fBlendOutTimeAtEndOfLine", 0.5f);

void BlendInLipFile(float afWeight, float afWeightLips, float *apModify, unsigned int auiNumValues, bool abGenerated) {
    unsigned int i = 0;
    for (; i < auiNumValues; ++i)
        apModify[i] *= abGenerated && !BSFaceGenMorphData::Morphs[i].bBlendIn ? afWeightLips : afWeight;
}

}  // namespace
