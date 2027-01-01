#pragma once
#include "havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/process/hkremoteobjectprocess.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkStringPtr;
class hkVector4f;
class hkaSkeleton;
class hkbAuxiliaryNodeInfo;
class hkbBehaviorClient;
class hkbBehaviorClientListener;
class hkbBehaviorEventsInfo;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphInternalState;
class hkbBehaviorGraphInternalStateInfo;
class hkbBehaviorInfo;
class hkbCharacterAddedInfo;
class hkbCharacterInfo;
class hkbCharacterSelectedInfo;
class hkbCharacterSkinInfo;
class hkbCharacterSteppedInfo;
class hkbClientCharacterState;
class hkbEvent;
class hkbEventRaisedInfo;
class hkbGenerator;
class hkbLinkedSymbolInfo;
class hkbSimulationStateInfo;
class hkbVariableValue;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U, class V> class hkPointerMap;

class hkbBehaviorClientListener {
public:
    virtual ~hkbBehaviorClientListener();
    virtual void onCharacterAdded(hkbBehaviorClient *, unsigned __int64, const char *);
    virtual void onCharacterRemoved(hkbBehaviorClient *, unsigned __int64, const char *);
    virtual void onCharacterHidden(hkbBehaviorClient *, unsigned __int64, const char *);
    virtual void onCharacterShown(hkbBehaviorClient *, unsigned __int64, const char *);
    virtual void onCharacterActivated(hkbBehaviorClient *, unsigned __int64, const char *);
    virtual void onCharacterDeactivated(hkbBehaviorClient *, unsigned __int64, const char *);
    virtual void onCharacterSkinChanged(hkbBehaviorClient *, unsigned __int64);
    virtual void onCharacterBehaviorChanged(hkbBehaviorClient *, unsigned __int64, const char *, const hkbBehaviorInfo &);
    virtual void OnCharacterStepped(hkbBehaviorClient *, unsigned __int64, float);
    virtual void onCharacterSelectedChanged(hkbBehaviorClient *, unsigned __int64, int);
    virtual void onSimulationStateChanged(hkbBehaviorClient *, hkbWorldEnums::SimulationState);
    virtual void onBehaviorEventsChanged(hkbBehaviorClient *, unsigned __int64, const char *);
    virtual void onEventRaised(hkbBehaviorClient *, unsigned __int64, const char *, bool, int);
    virtual void onVariableValueChanged(hkbBehaviorClient *, unsigned __int64, int);
    virtual void onActiveNodesChanged(hkbBehaviorClient *, unsigned __int64);
    virtual void onBehaviorInternalStateChanged(hkbBehaviorClient *, unsigned __int64, hkbBehaviorGraphInternalState *);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbBehaviorClientListener);
};

class hkbClientCharacterState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbClientCharacterState);

    hkbClientCharacterState(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_deformableSkinIds(flag), m_rigidSkinIds(flag), m_externalEventIds(flag), m_auxiliaryInfo(flag),
          m_activeEventIds(flag), m_activeVariableIds(flag), m_instanceName(flag), m_templateName(flag), m_fullPathToProject(flag),
          m_localScriptsPath(flag), m_remoteScriptsPath(flag), m_behaviorData(flag), m_behaviorInternalState(flag), m_skeleton(flag),
          m_poseModelSpace(flag), m_rigidAttachmentTransforms(flag) {}

    hkbClientCharacterState(unsigned __int64);
    virtual ~hkbClientCharacterState();
    static const hkInternalClassMember Members[0];
    hkArray<unsigned __int64, hkContainerHeapAllocator> m_deformableSkinIds;  // 0x10
    hkArray<unsigned __int64, hkContainerHeapAllocator> m_rigidSkinIds;  // 0x20
    hkArray<short, hkContainerHeapAllocator> m_externalEventIds;  // 0x30
    hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator> m_auxiliaryInfo;  // 0x40
    hkArray<short, hkContainerHeapAllocator> m_activeEventIds;  // 0x50
    hkArray<short, hkContainerHeapAllocator> m_activeVariableIds;  // 0x60
    unsigned __int64 m_characterId;  // 0x70
    hkStringPtr m_instanceName;  // 0x78
    hkStringPtr m_templateName;  // 0x80
    hkStringPtr m_fullPathToProject;  // 0x88
    hkStringPtr m_localScriptsPath;  // 0x90
    hkStringPtr m_remoteScriptsPath;  // 0x98
    hkRefPtr<hkbBehaviorGraphData> m_behaviorData;  // 0xa0
    hkRefPtr<hkbBehaviorGraphInternalState> m_behaviorInternalState;  // 0xa8
    hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator> * m_nodeIdToInternalStateMap;  // 0xb0
    hkBool m_visible;  // 0xb8
    float m_elapsedSimulationTime;  // 0xbc
    hkRefPtr<hkaSkeleton> m_skeleton;  // 0xc0
    hkQsTransformf m_worldFromModel;  // 0xd0
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_poseModelSpace;  // 0x100
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_rigidAttachmentTransforms;  // 0x110
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbBehaviorClient);
    hkbBehaviorClient(void (*)(hkReferencedObject *));
    virtual ~hkbBehaviorClient();
    void playAll();
    void pauseAll();
    void stopAll();
    hkbWorldEnums::SimulationState getSimulationState();
    void accumulateMotionAll(bool);
    int getEventIdFromName(const char *) const;
    void enqueueEvent(unsigned __int64, hkbEvent);
    void enqueueEventForAll(hkbEvent);
    int getVariableGlobalIdFromName(const char *) const;
    int getVariableIdFromName(unsigned __int64, const char *) const;
    void setVariableValueWord(unsigned __int64, const char *, const hkbVariableValue &, hkbVariableInfo::VariableType);
    void setVariableValueWordForAll(const char *, const hkbVariableValue &, hkbVariableInfo::VariableType);
    void setVariableValueQuad(unsigned __int64, const char *, const hkVector4f &, hkbVariableInfo::VariableType);
    void setVariableValueQuadForAll(const char *, const hkVector4f &, hkbVariableInfo::VariableType);
    void updateCameraVariables(const hkArray<hkStringPtr, hkContainerHeapAllocator> &, const hkArray<hkStringPtr, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &, const hkArray<hkVector4f, hkContainerHeapAllocator> &);
    void setBehavior(unsigned __int64, hkbBehaviorGraph *, hkbGenerator *, int, bool);
    void setLocalTimeOfClipGenerator(unsigned __int64, unsigned short, float);
    void setNodeProperty(unsigned __int64, const char *, const char *, hkbVariableValue);
    void addListener(hkbBehaviorClientListener *);
    void removeListener(hkbBehaviorClientListener *);
    int getNumCharacters() const;
    hkbClientCharacterState * getCharacterStateByIndex(int) const;
    hkbClientCharacterState * getCharacterStateById(unsigned __int64) const;
    void clearCharacters();
    unsigned __int64 getSelectedCharacterId() const;
    void showCharacter(unsigned __int64);
    void hideCharacter(unsigned __int64);
    void selectCharacter(unsigned __int64);
    void rebuildScriptsAll();
    void rebuildScripts(unsigned __int64);
    void computeAabb(unsigned __int64, hkAabb &);
    void computeWorldSpaceTransform(unsigned __int64, unsigned short, hkQsTransformf &);
    const hkbLinkedSymbolInfo * getLinkedSymbolInfo() const;
    hkReferencedObject * getNodeInternalState(unsigned __int64, unsigned short);
    void aiControlPathTo(unsigned __int64, const hkVector4f &);
    void aiControlCancelPath(unsigned __int64);
    virtual void receiveObjectCallback(hkReferencedObject *, const hkClass *);
private:
    void handleCharacterAddedInfo(const hkbCharacterAddedInfo &);
    void handleCharacterInfo(const hkbCharacterInfo &);
    void handleCharacterSteppedInfo(const hkbCharacterSteppedInfo &);
    void handleBehaviorInfo(const hkbBehaviorInfo &);
    void handleCharacterSkinInfo(const hkbCharacterSkinInfo &);
    void handleEventRaisedInfo(const hkbEventRaisedInfo &);
    void handleBehaviorGraphInternalStateInfo(const hkbBehaviorGraphInternalStateInfo &);
    void handleSimulationStateInfo(const hkbSimulationStateInfo &);
    void handleLinkedSymbolInfo(const hkbLinkedSymbolInfo &);
    void handleBehaviorEventsInfo(const hkbBehaviorEventsInfo &);
    void handleCharacterSelectedInfo(const hkbCharacterSelectedInfo &);
    hkArray<hkRefPtr<hkbClientCharacterState>, hkContainerHeapAllocator> m_characters;  // 0x20
    hkArray<hkbBehaviorClientListener *, hkContainerHeapAllocator> m_listeners;  // 0x30
    hkRefPtr<const hkbLinkedSymbolInfo> m_linkedSymbolInfo;  // 0x40
    hkStringMap<int, hkContainerHeapAllocator> m_eventNameToIdMap;  // 0x48
    hkStringMap<int, hkContainerHeapAllocator> m_variableNameToIdMap;  // 0x60
    hkEnum<hkbWorldEnums::SimulationState, unsigned char> m_simulationState;  // 0x78
    unsigned __int64 m_selectedCharacterId;  // 0x80
};
