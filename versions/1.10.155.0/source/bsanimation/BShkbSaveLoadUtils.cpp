#include "bsanimation/bshkbsaveloadutils.h"
#include "bsanimation/bshkbsaveloadutils.local.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"

namespace { bool GetIdentifierForStateIndex(const hkbBehaviorGraph &, const hkbStateMachine &, int, SubgraphIdentifier &); }

namespace {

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
