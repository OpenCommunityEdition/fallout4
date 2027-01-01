#include "havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h"
#include "havok/behavior/utilities/visualdebugger/client/hkbbehaviorclient.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/error/hkerror.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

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

hkbClientCharacterState::~hkbClientCharacterState() {
    delete m_nodeIdToInternalStateMap;
}

hkbBehaviorClient::~hkbBehaviorClient() {
}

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

hkbClientCharacterState *hkbBehaviorClient::getCharacterStateById(unsigned __int64 key) const {
    __int64 count = m_characters.getSize();
    int index = 0;
    __int64 i = 0;
    if (count > 0) {
        const hkRefPtr<hkbClientCharacterState> *entry = m_characters.begin();
        do {
            if ((*entry)->m_characterId == key)
                return m_characters[index].val();
            ++i;
            ++index;
            ++entry;
        } while (i < count);
    }
    return 0;
}

unsigned __int64 hkbBehaviorClient::getSelectedCharacterId() const {
    return m_selectedCharacterId;
}

void hkbBehaviorClient::computeWorldSpaceTransform(unsigned __int64 characterId, unsigned short boneIndex, hkQsTransformf &out) {
    hkbClientCharacterState *state = getCharacterStateById(characterId);
    out.setIdentity();
    if (state && boneIndex < state->m_poseModelSpace.getSize())
        out.setMul(state->m_worldFromModel, state->m_poseModelSpace[boneIndex]);
}

const hkbLinkedSymbolInfo *hkbBehaviorClient::getLinkedSymbolInfo() const {
    return m_linkedSymbolInfo;
}

void hkbBehaviorClient::handleCharacterAddedInfo(const hkbCharacterAddedInfo &info) {
    if (!getCharacterStateById(info.m_characterId)) {
        hkbClientCharacterState *state = new hkbClientCharacterState(info.m_characterId);
        state->m_instanceName = info.m_instanceName;
        state->m_templateName = info.m_templateName;
        state->m_fullPathToProject = info.m_fullPathToProject;
        state->m_localScriptsPath = info.m_localScriptsPath;
        state->m_remoteScriptsPath = info.m_remoteScriptsPath;
        state->m_skeleton = info.m_skeleton;
        state->m_worldFromModel = info.m_worldFromModel;
        state->m_poseModelSpace.setSize(info.m_poseModelSpace.getSize());
        hkString::memCpy(const_cast<hkQsTransformf *>(state->m_poseModelSpace.begin()), info.m_poseModelSpace.begin(),
            static_cast<unsigned __int64>(info.m_poseModelSpace.getSize()) * 48);
        m_characters.pushBack(hkRefPtr<hkbClientCharacterState>(state));
        for (int i = 0; i < m_listeners.getSize(); ++i)
            m_listeners[i]->onCharacterAdded(this, info.m_characterId, info.m_instanceName);
        state->removeReference();
    } else {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, 512);
        ostr << *reinterpret_cast<const hkOstream::CustomFormater *>("Character already exists in client.");
        hkError::messageWarning(1339687186, assertBuf, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 599);
    }
}

void hkbBehaviorClient::handleCharacterInfo(const hkbCharacterInfo &info) {
    switch (info.m_event.val()) {
    case 0: {
        hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
        if (state) {
            hkStringPtr instanceName = state->m_instanceName;
            m_characters.removeAt(m_characters.indexOf(hkRefPtr<hkbClientCharacterState>(state)));
            for (int i = 0; i < m_listeners.getSize(); ++i)
                m_listeners[i]->onCharacterRemoved(this, info.m_characterId, instanceName);
        } else {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, 512);
            ostr << *reinterpret_cast<const hkOstream::CustomFormater *>("Character does not exist in client.");
            hkError::messageWarning(1339687187, assertBuf, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 627);
        }
        break;
    }
    case 1: {
        hkbClientCharacterState *pClientCharacterState = getCharacterStateById(info.m_characterId);
        if (pClientCharacterState) {
            pClientCharacterState->m_visible = true;
            for (int j = 0; j < m_listeners.getSize(); ++j)
                m_listeners[j]->onCharacterShown(this, info.m_characterId, pClientCharacterState->m_instanceName);
        }
        break;
    }
    case 2: {
        hkbClientCharacterState *otherState = getCharacterStateById(info.m_characterId);
        if (otherState) {
            otherState->m_visible = false;
            for (int k = 0; k < m_listeners.getSize(); ++k)
                m_listeners[k]->onCharacterHidden(this, info.m_characterId, otherState->m_instanceName);
        }
        break;
    }
    case 3: {
        hkbClientCharacterState *newState = getCharacterStateById(info.m_characterId);
        if (newState) {
            for (int l = 0; l < m_listeners.getSize(); ++l)
                m_listeners[l]->onCharacterActivated(this, info.m_characterId, newState->m_instanceName);
        }
        break;
    }
    case 4: {
        hkbClientCharacterState *nextState = getCharacterStateById(info.m_characterId);
        if (nextState) {
            for (int m = 0; m < m_listeners.getSize(); ++m)
                m_listeners[m]->onCharacterDeactivated(this, info.m_characterId, nextState->m_instanceName);
        }
        break;
    }
    }
}

void hkbBehaviorClient::handleCharacterSteppedInfo(const hkbCharacterSteppedInfo &info) {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
        state->m_elapsedSimulationTime += info.m_deltaTime;
        state->m_worldFromModel = info.m_worldFromModel;
        state->m_poseModelSpace.setSize(info.m_poseModelSpace.getSize());
        hkString::memCpy(const_cast<hkQsTransformf *>(state->m_poseModelSpace.begin()), info.m_poseModelSpace.begin(),
            info.m_poseModelSpace.getSize() * 48);
        state->m_rigidAttachmentTransforms.setSize(info.m_rigidAttachmentTransforms.getSize());
        hkString::memCpy(const_cast<hkQsTransformf *>(state->m_rigidAttachmentTransforms.begin()),
            info.m_rigidAttachmentTransforms.begin(), info.m_rigidAttachmentTransforms.getSize() * 48);
        for (int i = 0; i < m_listeners.getSize(); ++i)
            m_listeners[i]->OnCharacterStepped(this, info.m_characterId, info.m_deltaTime);
    }
}

void hkbBehaviorClient::handleEventRaisedInfo(const hkbEventRaisedInfo &info) {
    if (getCharacterStateById(info.m_characterId)) {
        for (int i = 0; i < m_listeners.getSize(); ++i)
            m_listeners[i]->onEventRaised(this, info.m_characterId, info.m_eventName.cString(), info.m_raisedBySdk, info.m_senderId);
    } else {
        char buf[512];
        hkErrStream ostr(buf, 512);
        ostr << "Character does not exist in client.";
        hkError::messageWarning(1339687189, buf, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 798);
    }
}

void hkbBehaviorClient::handleBehaviorEventsInfo(const hkbBehaviorEventsInfo &info) {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
        state->m_externalEventIds = info.m_externalEventIds;
        for (int i = 0; i < m_listeners.getSize(); ++i)
            m_listeners[i]->onBehaviorEventsChanged(this, info.m_characterId, state->m_instanceName.cString());
    } else {
        char text[512];
        hkErrStream stream(text, 512);
        stream << *reinterpret_cast<const hkOstream::CustomFormater *>("Character does not exist in client.");
        hkError::messageWarning(1339687188, text, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 1095);
    }
}

void hkbBehaviorClient::handleCharacterSelectedInfo(const hkbCharacterSelectedInfo &arHkbCharacterSelectedInfo) {
    m_selectedCharacterId = arHkbCharacterSelectedInfo.m_characterId;
    for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterSelectedChanged(this, arHkbCharacterSelectedInfo.m_characterId,
            arHkbCharacterSelectedInfo.m_scriptDebuggingPort);
}
