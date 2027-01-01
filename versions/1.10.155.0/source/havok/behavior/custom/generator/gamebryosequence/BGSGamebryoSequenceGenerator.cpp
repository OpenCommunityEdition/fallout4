#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/behavior/custom/generator/gamebryosequence/bgsgamebryosequencegenerator.h"

BGSGamebryoSequenceTrigger::BGSGamebryoSequenceTrigger() : m_fTime(0.0f) {
    m_Event.m_id = -1;
}

BGSGamebryoSequenceTrigger::BGSGamebryoSequenceTrigger(float afTime, int aiEventID) : m_fTime(afTime), m_Event(aiEventID) {
}

BGSGamebryoSequenceGenerator::~BGSGamebryoSequenceGenerator() {
}

hkbNode *BGSGamebryoSequenceGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BGSGamebryoSequenceGenerator(*this);
}

bool BGSGamebryoSequenceGenerator::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (!m_pSequence) {
        arStringPtr = "m_pSequence is NULL (unset).";
        return false;
    }
    return true;
}

void BGSGamebryoSequenceGenerator::activate(const hkbContext &arHkbContext) {
    m_fTime = 0.0f;
    m_bDelayedActivate = true;
}
