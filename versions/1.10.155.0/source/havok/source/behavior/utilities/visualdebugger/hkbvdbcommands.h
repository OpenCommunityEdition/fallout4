#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkVector4f;
class hkaSkeleton;
class hkbAuxiliaryNodeInfo;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphInternalState;
class hkbGenerator;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbSimulationControlCommand : public hkReferencedObject {
public:
    enum SimulationControlCommand {
        COMMAND_PLAY,
        COMMAND_PAUSE,
        COMMAND_STEP,
        COMMAND_STOP,
        COMMAND_ACCUMULATE_MOTION,
        COMMAND_DO_NOT_ACCUMULATE_MOTION,
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbSimulationControlCommand(hkFinishLoadedObjectFlag);
    hkbSimulationControlCommand();
    static const hkInternalClassMember Members[0];
    hkEnum<hkbSimulationControlCommand::SimulationControlCommand, unsigned char> m_command;  // 0x10
};

class hkbCharacterControlCommand : public hkReferencedObject {
public:
    enum CharacterControlCommand {
        COMMAND_HIDE,
        COMMAND_SHOW,
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbCharacterControlCommand(hkFinishLoadedObjectFlag);
    hkbCharacterControlCommand();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    hkEnum<hkbCharacterControlCommand::CharacterControlCommand, unsigned char> m_command;  // 0x18
    int m_padding;  // 0x1c
};

class hkbRaiseEventCommand : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbRaiseEventCommand(hkFinishLoadedObjectFlag);
    hkbRaiseEventCommand();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    hkBool m_global;  // 0x18
    int m_externalId;  // 0x1c
};

class hkbSetSelectedCharacterCommand : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbSetSelectedCharacterCommand(hkFinishLoadedObjectFlag);
    hkbSetSelectedCharacterCommand();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
};

class hkbSetWordVariableCommand : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbSetWordVariableCommand(hkFinishLoadedObjectFlag);
    hkbSetWordVariableCommand();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    hkStringPtr m_variableName;  // 0x18
    hkbVariableValue m_value;  // 0x20
    hkVector4f m_quadValue;  // 0x30
    hkEnum<hkbVariableInfo::VariableType, unsigned char> m_type;  // 0x40
    hkBool m_global;  // 0x41
};

class hkbSetLocalTimeOfClipGeneratorCommand : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbSetLocalTimeOfClipGeneratorCommand(hkFinishLoadedObjectFlag);
    hkbSetLocalTimeOfClipGeneratorCommand();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    float m_localTime;  // 0x18
    unsigned short m_nodeId;  // 0x1c
};

class hkbSetBehaviorCommand : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbSetBehaviorCommand(hkFinishLoadedObjectFlag);
    hkbSetBehaviorCommand();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    hkRefPtr<hkbBehaviorGraph> m_behavior;  // 0x18
    hkRefPtr<hkbGenerator> m_rootGenerator;  // 0x20
    hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator> m_referencedBehaviors;  // 0x28
    int m_startStateIndex;  // 0x38
    hkBool m_randomizeSimulation;  // 0x3c
    int m_padding;  // 0x40
};

class hkbSetNodePropertyCommand : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbSetNodePropertyCommand(hkFinishLoadedObjectFlag);
    hkbSetNodePropertyCommand();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    hkStringPtr m_nodeName;  // 0x18
    hkStringPtr m_propertyName;  // 0x20
    hkbVariableValue m_propertyValue;  // 0x28
    int m_padding;  // 0x2c
};

class hkbRebuildScriptsCommand : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbRebuildScriptsCommand(hkFinishLoadedObjectFlag);
    hkbRebuildScriptsCommand();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
};

class hkbCameraVariablesChangedCommand : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbCameraVariablesChangedCommand(hkFinishLoadedObjectFlag);
    hkbCameraVariablesChangedCommand();
    static const hkInternalClassMember Members[0];
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_cameraVariableFloatNames;  // 0x10
    hkArray<float, hkContainerHeapAllocator> m_cameraFloatValues;  // 0x20
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_cameraVariableVectorNames;  // 0x30
    hkArray<hkVector4f, hkContainerHeapAllocator> m_cameraVectorValues;  // 0x40
};

class hkbAiControlPathToCommand : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbAiControlPathToCommand(hkFinishLoadedObjectFlag);
    hkbAiControlPathToCommand();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    hkVector4f m_goalPoint;  // 0x20
};

class hkbAiControlCancelPathCommand : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbAiControlCancelPathCommand(hkFinishLoadedObjectFlag);
    hkbAiControlCancelPathCommand();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
};

class hkbToolNodeType {
public:
    enum NodeType {
        NODE_TYPE_UNKNOWN,
        NODE_TYPE_STATE_MACHINE,
        NODE_TYPE_CLIP,
        NODE_TYPE_BLEND = 4,
        NODE_TYPE_MODIFIER = 8,
        NODE_TYPE_GENERATOR = 16,
        NODE_TYPE_MODIFIER_GENERATOR = 32,
        NODE_TYPE_TRANSITION_EFFECT = 64,
        NODE_TYPE_BEHAVIOR_FILE_REFERENCE = 128,
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static hkbToolNodeType::NodeType getNodeType(const hkbNode &);
    static const hkInternalClassMember Members[0];
};

class hkbCharacterAddedInfo : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbCharacterAddedInfo(hkFinishLoadedObjectFlag);
    hkbCharacterAddedInfo();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    hkStringPtr m_instanceName;  // 0x18
    hkStringPtr m_templateName;  // 0x20
    hkStringPtr m_fullPathToProject;  // 0x28
    hkStringPtr m_localScriptsPath;  // 0x30
    hkStringPtr m_remoteScriptsPath;  // 0x38
    hkRefPtr<hkaSkeleton> m_skeleton;  // 0x40
    hkQsTransformf m_worldFromModel;  // 0x50
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_poseModelSpace;  // 0x80
};

class hkbCharacterInfo : public hkReferencedObject {
public:
    enum Event {
        REMOVED_FROM_WORLD,
        SHOWN,
        HIDDEN,
        ACTIVATED,
        DEACTIVATED,
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbCharacterInfo(hkFinishLoadedObjectFlag);
    hkbCharacterInfo();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    hkEnum<hkbCharacterInfo::Event, unsigned char> m_event;  // 0x18
    int m_padding;  // 0x1c
};

class hkbCharacterSteppedInfo : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbCharacterSteppedInfo(hkFinishLoadedObjectFlag);
    hkbCharacterSteppedInfo();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    float m_deltaTime;  // 0x18
    hkQsTransformf m_worldFromModel;  // 0x20
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_poseModelSpace;  // 0x50
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_rigidAttachmentTransforms;  // 0x60
};

class hkbCharacterSkinInfo : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbCharacterSkinInfo(hkFinishLoadedObjectFlag);
    hkbCharacterSkinInfo();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    hkArray<unsigned __int64, hkContainerHeapAllocator> m_deformableSkins;  // 0x18
    hkArray<unsigned __int64, hkContainerHeapAllocator> m_rigidSkins;  // 0x28
};

class hkbBehaviorInfo : public hkReferencedObject {
public:
    struct IdToNamePair {
        static const hkClass & staticClass();
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        IdToNamePair(hkFinishLoadedObjectFlag);
        IdToNamePair();
        void initFromNode(const hkbBehaviorGraph &, const hkbNode &);
        static const hkInternalClassMember Members[0];
        hkStringPtr m_behaviorName;  // 0x0
        hkStringPtr m_nodeName;  // 0x8
        hkEnum<hkbToolNodeType::NodeType, unsigned short> m_toolType;  // 0x10
        unsigned short m_id;  // 0x12
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbBehaviorInfo(hkFinishLoadedObjectFlag);
    hkbBehaviorInfo();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    hkRefPtr<hkbBehaviorGraphData> m_data;  // 0x18
    hkArray<hkbBehaviorInfo::IdToNamePair, hkContainerHeapAllocator> m_idToNamePairs;  // 0x20
};

class hkbBehaviorEventsInfo : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbBehaviorEventsInfo(hkFinishLoadedObjectFlag);
    hkbBehaviorEventsInfo();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    hkArray<short, hkContainerHeapAllocator> m_externalEventIds;  // 0x18
    int m_padding;  // 0x28
};

class hkbEventRaisedInfo : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbEventRaisedInfo(hkFinishLoadedObjectFlag);
    hkbEventRaisedInfo();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    hkStringPtr m_eventName;  // 0x18
    hkBool m_raisedBySdk;  // 0x20
    int m_senderId;  // 0x24
    int m_padding;  // 0x28
};

class hkbSimulationStateInfo : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbSimulationStateInfo(hkFinishLoadedObjectFlag);
    hkbSimulationStateInfo();
    static const hkInternalClassMember Members[0];
    hkEnum<hkbWorldEnums::SimulationState, unsigned char> m_simulationState;  // 0x10
};

class hkbLinkedSymbolInfo : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbLinkedSymbolInfo(hkFinishLoadedObjectFlag);
    hkbLinkedSymbolInfo();
    static const hkInternalClassMember Members[0];
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_eventNames;  // 0x10
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_variableNames;  // 0x20
};

class hkbAuxiliaryNodeInfo : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbAuxiliaryNodeInfo(hkFinishLoadedObjectFlag);
    hkbAuxiliaryNodeInfo();
    static const hkInternalClassMember Members[0];
    hkEnum<hkbToolNodeType::NodeType, unsigned short> m_type;  // 0x10
    unsigned char m_depth;  // 0x12
    hkStringPtr m_referenceBehaviorName;  // 0x18
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_selfTransitionNames;  // 0x20
};

class hkbBehaviorGraphInternalStateInfo : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbBehaviorGraphInternalStateInfo(hkFinishLoadedObjectFlag);
    hkbBehaviorGraphInternalStateInfo();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    hkRefPtr<hkbBehaviorGraphInternalState> m_internalState;  // 0x18
    hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator> m_auxiliaryNodeInfo;  // 0x20
    hkArray<short, hkContainerHeapAllocator> m_activeEventIds;  // 0x30
    hkArray<short, hkContainerHeapAllocator> m_activeVariableIds;  // 0x40
};

class hkbCharacterSelectedInfo : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbCharacterSelectedInfo(hkFinishLoadedObjectFlag);
    hkbCharacterSelectedInfo();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_characterId;  // 0x10
    int m_scriptDebuggingPort;  // 0x18
    int m_padding;  // 0x1c
};
