#include <string.h>
#include "bsanimation/bshkbsaveloadutils.h"
#include "bsanimation/bshkbsaveloadutils.local.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifierbonedata.h"

namespace { bool GetIdentifierForStateIndex(const hkbBehaviorGraph &, const hkbStateMachine &, int, SubgraphIdentifier &); }

namespace {

void CopyToLookAtModifierBoneData(const BShkbUtils::SavedLookAtModifierBoneData &arSaveDataC, BSLookAtModifierBoneData &arBone) {
    BSmemcpy(&arBone.m_currentFwdAxisLS, 16, &arSaveDataC, 16);
    BSmemcpy(&arBone.m_currentRotMS, 16, &arSaveDataC.CurrentRotMS, 16);
    arBone.m_currentGain = arSaveDataC.fCurrentGain;
    arBone.m_defaultOffsetFwd = arSaveDataC.fDefaultOffsetFwd;
    arBone.m_defaultOffsetVert = arSaveDataC.fDefaultOffsetVert;
    arSaveDataC.CustomRefTransformMS.GetTransform(arBone.m_customRefTransformMS);
    arSaveDataC.CustomRefTransformLS.GetTransform(arBone.m_customRefTransformLS);
    arBone.m_customOffsetFwd = arSaveDataC.fCustomOffsetFwd;
    arBone.m_customOffsetVert = arSaveDataC.fCustomOffsetVert;
    arSaveDataC.CurrentRefTransformMS.GetTransform(arBone.m_currentRefTransformMS);
    arSaveDataC.CurrentRefTransformLS.GetTransform(arBone.m_currentRefTransformLS);
    arBone.m_currentOffsetFwd = arSaveDataC.fCurrentOffsetFwd;
    arBone.m_currentOffsetVert = arSaveDataC.fCurrentOffsetVert;
}

bool GetIdentifierForStateID(const hkbBehaviorGraph &arRootGenerator, const hkbStateMachine &arStateMachine, int aStateID,
                             SubgraphIdentifier &arIdentifier) {
    int iStateIndex = arStateMachine.getStateIndex(aStateID);
    bool bIdentifierForStateIndex = GetIdentifierForStateIndex(arRootGenerator, arStateMachine, iStateIndex, arIdentifier);
    return bIdentifierForStateIndex;
}

}  // namespace

namespace BShkbUtils {

SavedStateMachineData::SavedStateMachineData(const char *apActiveStateName, const SubgraphIdentifier &arIdentifierC, int aiActiveStateID,
                                             unsigned int auiActiveTransitionInfoArrayIndex, unsigned int auiNumActiveTransitions,
                                             unsigned int auiIntervalTransitionInfoArrayIndex, unsigned int auiNumIntervalTransitions) :
                                             ActiveStateName(apActiveStateName), ActiveSubgraphIdentifier(arIdentifierC),
                                             iActiveStateID(aiActiveStateID),
                                             usActiveTransitionInfoArrayIndex(static_cast<unsigned short>(auiActiveTransitionInfoArrayIndex)), usNumActiveTransitions(static_cast<unsigned short>(auiNumActiveTransitions)), usIntervalTransitionInfoArrayIndex(static_cast<unsigned short>(auiIntervalTransitionInfoArrayIndex)), usNumIntervalTransitions(static_cast<unsigned short>(auiNumIntervalTransitions)) {}

}  // namespace BShkbUtils

namespace {

SaveDataRestoreFunctor::SaveDataRestoreFunctor(const BShkbUtils::DataToLoad &arDataToLoadC,
                                               const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &arEventToIDC,
                                               unsigned char aSaveVersion) : rDataToLoadC(arDataToLoadC), rEventToIDC(arEventToIDC),
                                               SaveVersionC(aSaveVersion) {}

}  // namespace
