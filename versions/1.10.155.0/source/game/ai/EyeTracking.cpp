#include <math.h>
#include "bscore/bsautolock.h"
#include "bscore/bsrandom.h"
#include "bscore/bsspinlock.h"
#include "bsmain/setting.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "shared/facegen/bsfacegenanimationdata.h"
#include "shared/misc/xgamesetting.h"

namespace { extern BSSpinLock EyeTrackingLock; }
namespace { extern unsigned int HandleMap[30]; }
namespace { extern unsigned int uiCurrentNumberTracking; }
namespace { extern unsigned short EyeTrackingState[30]; }
extern SettingT<GameSettingCollection> fEyeDownMaximumSaccadeCoordOffset;
extern SettingT<GameSettingCollection> fEyeLeftRightMaximumSaccadeCoordOffset;
extern SettingT<GameSettingCollection> fEyeUpMaximumSaccadeCoordOffset;
namespace { extern float fRandomLeftRightPositionsA[16]; }
namespace { extern float fRandomUpDownPositionsA[16]; }
extern SettingT<GameSettingCollection> fEyeMaxTimeOnTargetBeforeSaccade;
namespace { extern float fRandomFromTargetTransitionTimesA[32]; }
extern SettingT<GameSettingCollection> fEyeMinTimeOnTargetBeforeSaccade;
extern SettingT<GameSettingCollection> fEyeMaxTimeOnSaccadeBeforeTransition;
namespace { extern float fRandomFromSaccadeTransitionTimesA[32]; }
extern SettingT<GameSettingCollection> fEyeMinTimeOnSaccadeBeforeTransition;
namespace { extern NiPointer<BSFaceGenAnimationData> FaceAnimationDatas[30]; }

namespace {

NiPointer<NiAVObject> HeadTrackTargets[30];
NiPointer<BSGeometry> EyesTracking[30];
NiPointer<NiNode> EyeRotationParents[30];
NiPointer<BSFaceGenAnimationData> FaceAnimationDatas[30];
NiPointer<NiAVObject> spEyeTrackingDebugSphere[30];
BSSpinLock EyeTrackingLock;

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

void GetEyeWorldSpaceTransforms(const NiPointer<BSGeometry> *apNodes, const NiPointer<NiNode> *pEyeRotationParents,
    unsigned int uiNumNodes, NiPoint3 *apEyeWorldTranslations, const NiMatrix3 **apEyeParentWorldMatrices) {
    for (unsigned int i = 0; i < uiNumNodes; ++i) {
        apEyeWorldTranslations[i] = apNodes[i]->GetWorldBound().GetCenter();
        apEyeParentWorldMatrices[i] = &pEyeRotationParents[i]->GetWorldRotate();
    }
}

float PickRandomFromArray(const float *apFromValuesA, unsigned int auiMaskC) {
    unsigned int uivalue = BSRandom::UnsignedInt();
    uivalue &= auiMaskC;
    return apFromValuesA[uivalue];
}

void GenerateSmallSaccade(const NiPoint2 *apStartingFrom, NiPoint2 *apSaccadeTarget) {
    NiPoint2 temp;
    temp.x = fRandomLeftRightPositionsA[BSRandom::UnsignedInt() % 16];
    temp.y = fRandomUpDownPositionsA[BSRandom::UnsignedInt() % 16];
    if (fabsf(apStartingFrom->x) > fEyeLeftRightMaximumSaccadeCoordOffset.uValue.f) {
        if (apStartingFrom->x > 0.0f)
            temp.x = apStartingFrom->x - temp.x;
        else
            temp.x += apStartingFrom->x;
    } else {
        if (BSRandom::UnsignedInt() >= 0x7FFFFFFF)
            temp.x = -temp.x;
        temp.x += apStartingFrom->x;
    }
    if (apStartingFrom->y < fEyeDownMaximumSaccadeCoordOffset.uValue.f) {
        if (temp.y > 0.0f)
            temp.y += apStartingFrom->y;
        else
            temp.y = apStartingFrom->y - temp.y;
    } else if (apStartingFrom->y > fEyeUpMaximumSaccadeCoordOffset.uValue.f) {
        if (temp.y > 0.0f)
            temp.y = apStartingFrom->y - temp.y;
        else
            temp.y += apStartingFrom->y;
    } else {
        temp.y += apStartingFrom->y;
    }
    *apSaccadeTarget = temp;
}

void ValidateEyeTrackingInvariants() {}

void UpdateFaceAnimationDatas(float *apYCoordsA, unsigned int auiCount) {
    for (unsigned int i = 0; i < auiCount; ++i) {
        if (FaceAnimationDatas[i])
            FaceAnimationDatas[i]->SetLidsToFollowEyes(apYCoordsA[i]);
    }
}

}  // namespace

namespace EyeTrackingService {

void ReleaseAtExtents(unsigned int auiHandleC) {
    BSAutoLock<BSSpinLock> guard(EyeTrackingLock);
    unsigned int i = uiCurrentNumberTracking;
    for (unsigned int j = 0; j < i; ++j) {
        if (HandleMap[j] == auiHandleC) {
            EyeTrackingState[j] |= 0x100;
            j = i;
        }
    }
}

}  // namespace EyeTrackingService
