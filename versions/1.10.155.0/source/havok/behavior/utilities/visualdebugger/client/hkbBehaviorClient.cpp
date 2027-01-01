#include "havok/behavior/utilities/visualdebugger/client/hkbbehaviorclient.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hkbClientCharacterState::hkbClientCharacterState(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                 hkReferencedObject(aFinishLoadedObjectFlag), m_deformableSkinIds(aFinishLoadedObjectFlag),
                                                 m_rigidSkinIds(aFinishLoadedObjectFlag), m_externalEventIds(aFinishLoadedObjectFlag),
                                                 m_auxiliaryInfo(aFinishLoadedObjectFlag), m_activeEventIds(aFinishLoadedObjectFlag),
                                                 m_activeVariableIds(aFinishLoadedObjectFlag), m_instanceName(aFinishLoadedObjectFlag),
                                                 m_templateName(aFinishLoadedObjectFlag), m_fullPathToProject(aFinishLoadedObjectFlag),
                                                 m_localScriptsPath(aFinishLoadedObjectFlag), m_remoteScriptsPath(aFinishLoadedObjectFlag),
                                                 m_behaviorData(aFinishLoadedObjectFlag), m_behaviorInternalState(aFinishLoadedObjectFlag),
                                                 m_skeleton(aFinishLoadedObjectFlag), m_poseModelSpace(aFinishLoadedObjectFlag),
                                                 m_rigidAttachmentTransforms(aFinishLoadedObjectFlag) {}

hkbWorldEnums::SimulationState hkbBehaviorClient::getSimulationState() {
    return static_cast<hkbWorldEnums::SimulationState>(m_simulationState.val());
}

void hkbBehaviorClient::rebuildScriptsAll() {
    for (int i = 0; i < m_characters.getSize(); ++i)
        rebuildScripts(getCharacterStateByIndex(i)->m_characterId);
}

void hkbBehaviorClient::addListener(hkbBehaviorClientListener *apHkbBehaviorClientListener) {
    m_listeners.pushBack(apHkbBehaviorClientListener);
}

int hkbBehaviorClient::getNumCharacters() const {
    return m_characters.getSize();
}

hkbClientCharacterState *hkbBehaviorClient::getCharacterStateByIndex(int aiValue) const {
    if (m_characters.getSize() > aiValue)
        return m_characters[aiValue];
    return 0;
}

unsigned __int64 hkbBehaviorClient::getSelectedCharacterId() const {
    return m_selectedCharacterId;
}

const hkbLinkedSymbolInfo *hkbBehaviorClient::getLinkedSymbolInfo() const {
    return m_linkedSymbolInfo;
}

void hkbBehaviorClient::handleCharacterSelectedInfo(const hkbCharacterSelectedInfo &arHkbCharacterSelectedInfo) {
    m_selectedCharacterId = arHkbCharacterSelectedInfo.m_characterId;
    for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterSelectedChanged(this, arHkbCharacterSelectedInfo.m_characterId,
            arHkbCharacterSelectedInfo.m_scriptDebuggingPort);
}
