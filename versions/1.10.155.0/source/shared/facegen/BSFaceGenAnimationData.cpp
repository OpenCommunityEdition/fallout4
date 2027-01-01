#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "bscore/bsspinlock.h"
#include "bscore/win32/bsmemoryutility_win32.inl"
#include "bsmain/bstexturearray.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "shared/facegen/bsfacegenanimationdata.h"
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
namespace { extern SettingT<GameSettingCollection> fSpeechDelay; }
namespace { void UpdateBlinkDownTimeRecip(const Setting &); }
namespace SettingHandlerMap { void InstallSettingHandler(Setting *, void (*)(const Setting &)); }
namespace { void UpdateBlinkUpTimeRecip(const Setting &); }
namespace { extern SettingT<GameSettingCollection> fBlendInTimeAtStartOfLine; }
namespace { void UpdateBlendInTimeRecip(const Setting &); }
namespace { void UpdateConstantsForBlinking(const Setting &); }
namespace { extern SettingT<GameSettingCollection> fLidsFollowingEyesScale; }
namespace FaceEmotionalIdles { const BSFixedString &GetCurrentExpression(const InstanceData &); }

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

#ifdef BETAVERSION
SettingT<GameSettingCollection> bEyeProjectionDebug("bEyeProjectionDebug", false);
#endif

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

}  // namespace

float BSFaceGenAnimationData::GetSpeechDelay() {
    return fSpeechDelay.Float();
}

const BSFixedString &BSFaceGenAnimationData::Tag() {
    static BSFixedString tag("FAD");
    return tag;
}

BSFaceGenAnimationData::~BSFaceGenAnimationData() {}

void BSFaceGenAnimationData::CopyDataForCharGen(BSFaceGenAnimationData *apOldData) {
    if (apOldData) {
        EmotionalIdleHandle = apOldData->EmotionalIdleHandle;
        sExpression = apOldData->sExpression;
        eBlinkState = apOldData->eBlinkState;
        fBlinkTime = apOldData->fBlinkTime;
        fLidsFollowingEyes = apOldData->fLidsFollowingEyes;
        memcpy_s(CurrentSpeechMorphData, 216, apOldData->CurrentSpeechMorphData, 216);
        memcpy_s(CurrentMorphData, 216, apOldData->CurrentMorphData, 216);
        memcpy_s(CurrentEmotionalStateData, 216, apOldData->CurrentEmotionalStateData, 216);
    }
}

namespace {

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

}  // namespace

void BSFaceGenAnimationData::InitSDM() {
    SettingHandlerMap::InstallSettingHandler(&fBlinkDownTime, UpdateBlinkDownTimeRecip);
    SettingHandlerMap::InstallSettingHandler(&fBlinkUpTime, UpdateBlinkUpTimeRecip);
    SettingHandlerMap::InstallSettingHandler(&fBlendInTimeAtStartOfLine, UpdateBlendInTimeRecip);
    SettingHandlerMap::InstallSettingHandler(&fBlinkDelayMin, UpdateConstantsForBlinking);
    SettingHandlerMap::InstallSettingHandler(&fBlinkDelayMax, UpdateConstantsForBlinking);
}

void BSFaceGenAnimationData::KillSDM() {}

void BSFaceGenAnimationData::ResetCurrentMorphs(float afTime) {
    AnimLock.Lock();
    if (afTime == 0.0f)
        memset(CurrentSpeechMorphData, 0, 216);
    AnimLock.Unlock();
}

void BSFaceGenAnimationData::ResetCurrentMorphsForDeath(float afTime) {
    ResetCurrentMorphs(afTime);
    eBlinkState = PreDead;
    fBlinkTime = afTime;
}

void BSFaceGenAnimationData::SetDead(bool abDead, bool abInstant) {
    if (abDead) {
        if (!bDead) {
            float fValue = abInstant ? 0 : 1.0f;
            ResetCurrentMorphs(fValue);
            fBlinkTime = fValue;
            eBlinkState = PreDead;
            bDead = abDead;
            bChangedLastUpdate = true;
        }
    } else if (bDead) {
        bDead = false;
        eBlinkState = PreBlink;
        ResetCurrentMorphs(abInstant ? 0 : 1.0f);
        bChangedLastUpdate = true;
    }
}

void BSFaceGenAnimationData::SetLidsToFollowEyes(float afEyeUpDown) {
    if (afEyeUpDown != fLidsFollowingEyes) {
        float fFloat = fLidsFollowingEyesScale.Float();
        bMustUpdate = true;
        fLidsFollowingEyes = fFloat * afEyeUpDown;
    }
}

namespace {

SettingT<GameSettingCollection> fAllowedBlendLipMorphOutSpeedPerSecond("fAllowedBlendLipMorphOutSpeedPerSecond", 5.0f);
SettingT<GameSettingCollection> fBlendOutTimeAtEndOfLine("fBlendOutTimeAtEndOfLine", 0.5f);

void BlendInLipFile(float afWeight, float afWeightLips, float *apModify, unsigned int auiNumValues, bool abGenerated) {
    unsigned int i = 0;
    for (; i < auiNumValues; ++i)
        apModify[i] *= abGenerated && !BSFaceGenMorphData::Morphs[i].bBlendIn ? afWeightLips : afWeight;
}

bool BlendOutLipFile(float afBlendOutTime, float afCurrentTimeAfterBlendOutStarts, float *apModify, unsigned int auiNumValues) {
    if (afCurrentTimeAfterBlendOutStarts < afBlendOutTime) {
        float fscale = 1.0f - afCurrentTimeAfterBlendOutStarts / afBlendOutTime;
        for (unsigned int i = 0; i < auiNumValues; ++i)
            apModify[i] *= fscale;
    } else {
        BSmemset(apModify, 0, static_cast<unsigned __int64>(auiNumValues) * 4);
    }
    return true;
}

}  // namespace

const BSFixedString &BSFaceGenAnimationData::GetEmotionalExpression() const {
    return FaceEmotionalIdles::GetCurrentExpression(EmotionalIdleHandle);
}
