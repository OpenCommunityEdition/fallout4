#include "havok/behavior/utilities/visualdebugger/client/hkbbehaviorclient.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hkbWorldEnums::SimulationState hkbBehaviorClient::getSimulationState() {
    return static_cast<hkbWorldEnums::SimulationState>(m_simulationState.val());
}

int hkbBehaviorClient::getNumCharacters() const {
    return m_characters.getSize();
}

unsigned __int64 hkbBehaviorClient::getSelectedCharacterId() const {
    return m_selectedCharacterId;
}

const hkbLinkedSymbolInfo *hkbBehaviorClient::getLinkedSymbolInfo() const {
    return m_linkedSymbolInfo;
}
