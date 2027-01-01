#include "havok/behavior/behavior/modifier/handik/hkbhandikcontroldata.h"
#include "havok/behavior/behavior/modifier/handik/hkbhandikcontrolsmodifier.h"
#include "havok/behavior/behavior/modifier/handik/hkbhandikcontrolsmodifierutils.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

void hkbHandIkControlsModifier::deactivate(const hkbContext &) {
    for (int i = 0; i < m_hands.getSize(); ++i) {
        if (m_hands[i].m_controlData.m_targetHandle) {
            m_hands[i].m_controlData.m_targetHandle->removeReference();
            m_hands[i].m_controlData.m_targetHandle = 0;
        }
    }
}

bool hkbHandIkControlsModifier::isValid(const hkbCharacter *character, hkStringPtr &errorString) const {
    if (m_hands.getSize() > 4) {
        errorString = "Too many hands.";
        return false;
    }
    hkLocalBuffer<hkBool> usedIndices(4);
    hkString::memSet(const_cast<hkBool *>(usedIndices.begin()), 0, 4);
    for (int i = 0; i < m_hands.getSize(); ++i) {
        if (usedIndices[m_hands[i].m_handIndex]) {
            errorString = "Each hand must have a unique index.";
            return false;
        }
        usedIndices[m_hands[i].m_handIndex] = true;
        if (m_hands[i].m_handIndex >= 4) {
            errorString = "Invalid hand index.";
            return false;
        }
    }
    return true;
}

hkbNode *hkbHandIkControlsModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbHandIkControlsModifier(*this);
}

void hkbHandIkControlsModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbHandIkControlsModifierUtils::modifyInternal(*this, arHkbGeneratorOutput);
}
