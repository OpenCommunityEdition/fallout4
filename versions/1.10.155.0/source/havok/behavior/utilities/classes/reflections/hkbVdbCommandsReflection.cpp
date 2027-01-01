#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"

extern const hkClass hkbSimulationControlCommandClass;
extern const hkClass hkbCharacterControlCommandClass;
extern const hkClass hkbRaiseEventCommandClass;
extern const hkClass hkbSetSelectedCharacterCommandClass;
extern const hkClass hkbSetWordVariableCommandClass;
extern const hkClass hkbSetLocalTimeOfClipGeneratorCommandClass;
extern const hkClass hkbSetBehaviorCommandClass;
extern const hkClass hkbSetNodePropertyCommandClass;
extern const hkClass hkbRebuildScriptsCommandClass;
extern const hkClass hkbCameraVariablesChangedCommandClass;
extern const hkClass hkbAiControlPathToCommandClass;
extern const hkClass hkbAiControlCancelPathCommandClass;
extern const hkClass hkbToolNodeTypeClass;
extern const hkClass hkbCharacterAddedInfoClass;
extern const hkClass hkbCharacterInfoClass;
extern const hkClass hkbCharacterSteppedInfoClass;
extern const hkClass hkbCharacterSkinInfoClass;
extern const hkClass hkbBehaviorInfoClass;
extern const hkClass hkbBehaviorInfoIdToNamePairClass;
extern const hkClass hkbBehaviorEventsInfoClass;
extern const hkClass hkbEventRaisedInfoClass;
extern const hkClass hkbSimulationStateInfoClass;
extern const hkClass hkbLinkedSymbolInfoClass;
extern const hkClass hkbAuxiliaryNodeInfoClass;
extern const hkClass hkbBehaviorGraphInternalStateInfoClass;
extern const hkClass hkbCharacterSelectedInfoClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbAiControlCancelPathCommandTypeInfo;
extern const hkTypeInfo hkbAiControlPathToCommandTypeInfo;
extern const hkClassEnum *hkbToolNodeTypeNodeTypeEnum;
extern const hkTypeInfo hkbAuxiliaryNodeInfoTypeInfo;
extern const hkTypeInfo hkbBehaviorEventsInfoTypeInfo;
extern const hkClass hkbBehaviorGraphInternalStateClass;
extern const hkTypeInfo hkbBehaviorGraphInternalStateInfoTypeInfo;
extern const hkTypeInfo hkbBehaviorInfoIdToNamePairTypeInfo;
extern const hkClass hkbBehaviorGraphDataClass;
extern const hkTypeInfo hkbBehaviorInfoTypeInfo;
extern const hkTypeInfo hkbCameraVariablesChangedCommandTypeInfo;
extern const hkClass hkaSkeletonClass;
extern const hkTypeInfo hkbCharacterAddedInfoTypeInfo;
extern const hkClassEnum *hkbCharacterControlCommandCharacterControlCommandEnum;
extern const hkTypeInfo hkbCharacterControlCommandTypeInfo;
extern const hkClassEnum *hkbCharacterInfoEventEnum;
extern const hkTypeInfo hkbCharacterInfoTypeInfo;
extern const hkTypeInfo hkbCharacterSelectedInfoTypeInfo;
extern const hkTypeInfo hkbCharacterSkinInfoTypeInfo;
extern const hkTypeInfo hkbCharacterSteppedInfoTypeInfo;
extern const hkTypeInfo hkbEventRaisedInfoTypeInfo;
extern const hkTypeInfo hkbLinkedSymbolInfoTypeInfo;
extern const hkTypeInfo hkbRaiseEventCommandTypeInfo;
extern const hkTypeInfo hkbRebuildScriptsCommandTypeInfo;
extern const hkClass hkbBehaviorGraphClass;
extern const hkClass hkbGeneratorClass;
extern const hkTypeInfo hkbSetBehaviorCommandTypeInfo;
extern const hkTypeInfo hkbSetLocalTimeOfClipGeneratorCommandTypeInfo;
extern const hkClass hkbVariableValueClass;
extern const hkTypeInfo hkbSetNodePropertyCommandTypeInfo;
extern const hkTypeInfo hkbSetSelectedCharacterCommandTypeInfo;
extern const hkClassEnum *hkbVariableInfoVariableTypeEnum;
extern const hkTypeInfo hkbSetWordVariableCommandTypeInfo;
extern const hkClassEnum *hkbSimulationControlCommandSimulationControlCommandEnum;
extern const hkTypeInfo hkbSimulationControlCommandTypeInfo;
extern const hkClassEnum *hkbWorldEnumsSimulationStateEnum;
extern const hkTypeInfo hkbSimulationStateInfoTypeInfo;
extern const hkTypeInfo hkbToolNodeTypeTypeInfo;

static const hkInternalClassMember hkbAiControlCancelPathCommandClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAiControlCancelPathCommand, m_characterId), 0},
};

const hkClass hkbAiControlCancelPathCommandClass(
    "hkbAiControlCancelPathCommand",
    &hkReferencedObjectClass,
    sizeof(hkbAiControlCancelPathCommand),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbAiControlCancelPathCommandClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbAiControlCancelPathCommand::staticClass() {
    return hkbAiControlCancelPathCommandClass;
}

static void finishLoadedObjecthkbAiControlCancelPathCommand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbAiControlCancelPathCommand(f);
}

static void cleanupLoadedObjecthkbAiControlCancelPathCommand(void *p) {
    static_cast<hkbAiControlCancelPathCommand *>(p)->~hkbAiControlCancelPathCommand();
}

static const void *getVtablehkbAiControlCancelPathCommand() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbAiControlCancelPathCommand)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbAiControlCancelPathCommand(f);
    return u.pointer;
}

const hkTypeInfo hkbAiControlCancelPathCommandTypeInfo(
    "hkbAiControlCancelPathCommand",
    "!hkbAiControlCancelPathCommand",
    finishLoadedObjecthkbAiControlCancelPathCommand,
    cleanupLoadedObjecthkbAiControlCancelPathCommand,
    getVtablehkbAiControlCancelPathCommand(),
    sizeof(hkbAiControlCancelPathCommand));

static const hkInternalClassMember hkbAiControlPathToCommandClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAiControlPathToCommand, m_characterId), 0},
    {"goalPoint", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAiControlPathToCommand, m_goalPoint), 0},
};

const hkClass hkbAiControlPathToCommandClass(
    "hkbAiControlPathToCommand",
    &hkReferencedObjectClass,
    sizeof(hkbAiControlPathToCommand),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbAiControlPathToCommandClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbAiControlPathToCommand::staticClass() {
    return hkbAiControlPathToCommandClass;
}

static void finishLoadedObjecthkbAiControlPathToCommand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbAiControlPathToCommand(f);
}

static void cleanupLoadedObjecthkbAiControlPathToCommand(void *p) {
    static_cast<hkbAiControlPathToCommand *>(p)->~hkbAiControlPathToCommand();
}

static const void *getVtablehkbAiControlPathToCommand() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbAiControlPathToCommand)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbAiControlPathToCommand(f);
    return u.pointer;
}

const hkTypeInfo hkbAiControlPathToCommandTypeInfo(
    "hkbAiControlPathToCommand",
    "!hkbAiControlPathToCommand",
    finishLoadedObjecthkbAiControlPathToCommand,
    cleanupLoadedObjecthkbAiControlPathToCommand,
    getVtablehkbAiControlPathToCommand(),
    sizeof(hkbAiControlPathToCommand));

static const hkInternalClassMember hkbAuxiliaryNodeInfoClass_Members[] = {
    {"type", 0, hkbToolNodeTypeNodeTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkbAuxiliaryNodeInfo, m_type), 0},
    {"depth", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAuxiliaryNodeInfo, m_depth), 0},
    {"referenceBehaviorName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAuxiliaryNodeInfo, m_referenceBehaviorName), 0},
    {"selfTransitionNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbAuxiliaryNodeInfo, m_selfTransitionNames), 0},
};

const hkClass hkbAuxiliaryNodeInfoClass(
    "hkbAuxiliaryNodeInfo",
    &hkReferencedObjectClass,
    sizeof(hkbAuxiliaryNodeInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbAuxiliaryNodeInfoClass_Members),
    4,
    0,
    0,
    0,
    2);

const hkClass &hkbAuxiliaryNodeInfo::staticClass() {
    return hkbAuxiliaryNodeInfoClass;
}

static void finishLoadedObjecthkbAuxiliaryNodeInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbAuxiliaryNodeInfo(f);
}

static void cleanupLoadedObjecthkbAuxiliaryNodeInfo(void *p) {
    static_cast<hkbAuxiliaryNodeInfo *>(p)->~hkbAuxiliaryNodeInfo();
}

static const void *getVtablehkbAuxiliaryNodeInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbAuxiliaryNodeInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbAuxiliaryNodeInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbAuxiliaryNodeInfoTypeInfo(
    "hkbAuxiliaryNodeInfo",
    "!hkbAuxiliaryNodeInfo",
    finishLoadedObjecthkbAuxiliaryNodeInfo,
    cleanupLoadedObjecthkbAuxiliaryNodeInfo,
    getVtablehkbAuxiliaryNodeInfo(),
    sizeof(hkbAuxiliaryNodeInfo));

static const hkInternalClassMember hkbBehaviorEventsInfoClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBehaviorEventsInfo, m_characterId), 0},
    {"externalEventIds", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbBehaviorEventsInfo, m_externalEventIds), 0},
    {"padding", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBehaviorEventsInfo, m_padding), 0},
};

const hkClass hkbBehaviorEventsInfoClass(
    "hkbBehaviorEventsInfo",
    &hkReferencedObjectClass,
    sizeof(hkbBehaviorEventsInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBehaviorEventsInfoClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkbBehaviorEventsInfo::staticClass() {
    return hkbBehaviorEventsInfoClass;
}

static void finishLoadedObjecthkbBehaviorEventsInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBehaviorEventsInfo(f);
}

static void cleanupLoadedObjecthkbBehaviorEventsInfo(void *p) {
    static_cast<hkbBehaviorEventsInfo *>(p)->~hkbBehaviorEventsInfo();
}

static const void *getVtablehkbBehaviorEventsInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBehaviorEventsInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBehaviorEventsInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbBehaviorEventsInfoTypeInfo(
    "hkbBehaviorEventsInfo",
    "!hkbBehaviorEventsInfo",
    finishLoadedObjecthkbBehaviorEventsInfo,
    cleanupLoadedObjecthkbBehaviorEventsInfo,
    getVtablehkbBehaviorEventsInfo(),
    sizeof(hkbBehaviorEventsInfo));

static const hkInternalClassMember hkbBehaviorGraphInternalStateInfoClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphInternalStateInfo, m_characterId), 0},
    {"internalState", &hkbBehaviorGraphInternalStateClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphInternalStateInfo, m_internalState), 0},
    {"auxiliaryNodeInfo", &hkbAuxiliaryNodeInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphInternalStateInfo, m_auxiliaryNodeInfo), 0},
    {"activeEventIds", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphInternalStateInfo, m_activeEventIds), 0},
    {"activeVariableIds", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphInternalStateInfo, m_activeVariableIds), 0},
};

const hkClass hkbBehaviorGraphInternalStateInfoClass(
    "hkbBehaviorGraphInternalStateInfo",
    &hkReferencedObjectClass,
    sizeof(hkbBehaviorGraphInternalStateInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBehaviorGraphInternalStateInfoClass_Members),
    5,
    0,
    0,
    0,
    1);

const hkClass &hkbBehaviorGraphInternalStateInfo::staticClass() {
    return hkbBehaviorGraphInternalStateInfoClass;
}

static void finishLoadedObjecthkbBehaviorGraphInternalStateInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBehaviorGraphInternalStateInfo(f);
}

static void cleanupLoadedObjecthkbBehaviorGraphInternalStateInfo(void *p) {
    static_cast<hkbBehaviorGraphInternalStateInfo *>(p)->~hkbBehaviorGraphInternalStateInfo();
}

static const void *getVtablehkbBehaviorGraphInternalStateInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBehaviorGraphInternalStateInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBehaviorGraphInternalStateInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbBehaviorGraphInternalStateInfoTypeInfo(
    "hkbBehaviorGraphInternalStateInfo",
    "!hkbBehaviorGraphInternalStateInfo",
    finishLoadedObjecthkbBehaviorGraphInternalStateInfo,
    cleanupLoadedObjecthkbBehaviorGraphInternalStateInfo,
    getVtablehkbBehaviorGraphInternalStateInfo(),
    sizeof(hkbBehaviorGraphInternalStateInfo));

static const hkInternalClassMember hkbBehaviorInfo_IdToNamePairClass_Members[] = {
    {"behaviorName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBehaviorInfo::IdToNamePair, m_behaviorName), 0},
    {"nodeName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBehaviorInfo::IdToNamePair, m_nodeName), 0},
    {"toolType", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkbBehaviorInfo::IdToNamePair, m_toolType), 0},
    {"id", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBehaviorInfo::IdToNamePair, m_id), 0},
};

const hkClass hkbBehaviorInfoIdToNamePairClass(
    "hkbBehaviorInfoIdToNamePair",
    0,
    sizeof(hkbBehaviorInfo::IdToNamePair),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBehaviorInfo_IdToNamePairClass_Members),
    4,
    0,
    0,
    0,
    1);

const hkClass &hkbBehaviorInfo::IdToNamePair::staticClass() {
    return hkbBehaviorInfoIdToNamePairClass;
}

static void finishLoadedObjecthkbBehaviorInfoIdToNamePair(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBehaviorInfo::IdToNamePair(f);
}

static void cleanupLoadedObjecthkbBehaviorInfoIdToNamePair(void *p) {
    static_cast<hkbBehaviorInfo::IdToNamePair *>(p)->~IdToNamePair();
}

const hkTypeInfo hkbBehaviorInfoIdToNamePairTypeInfo(
    "hkbBehaviorInfoIdToNamePair",
    "!hkbBehaviorInfo::IdToNamePair",
    finishLoadedObjecthkbBehaviorInfoIdToNamePair,
    cleanupLoadedObjecthkbBehaviorInfoIdToNamePair,
    0,
    sizeof(hkbBehaviorInfo::IdToNamePair));

static const hkInternalClassMember hkbBehaviorInfoClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBehaviorInfo, m_characterId), 0},
    {"data", &hkbBehaviorGraphDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBehaviorInfo, m_data), 0},
    {"idToNamePairs", &hkbBehaviorInfoIdToNamePairClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBehaviorInfo, m_idToNamePairs), 0},
};

const hkClass hkbBehaviorInfoClass(
    "hkbBehaviorInfo",
    &hkReferencedObjectClass,
    sizeof(hkbBehaviorInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBehaviorInfoClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkbBehaviorInfo::staticClass() {
    return hkbBehaviorInfoClass;
}

static void finishLoadedObjecthkbBehaviorInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBehaviorInfo(f);
}

static void cleanupLoadedObjecthkbBehaviorInfo(void *p) {
    static_cast<hkbBehaviorInfo *>(p)->~hkbBehaviorInfo();
}

static const void *getVtablehkbBehaviorInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBehaviorInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBehaviorInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbBehaviorInfoTypeInfo(
    "hkbBehaviorInfo",
    "!hkbBehaviorInfo",
    finishLoadedObjecthkbBehaviorInfo,
    cleanupLoadedObjecthkbBehaviorInfo,
    getVtablehkbBehaviorInfo(),
    sizeof(hkbBehaviorInfo));

static const hkInternalClassMember hkbCameraVariablesChangedCommandClass_Members[] = {
    {"cameraVariableFloatNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbCameraVariablesChangedCommand, m_cameraVariableFloatNames), 0},
    {"cameraFloatValues", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkbCameraVariablesChangedCommand, m_cameraFloatValues), 0},
    {"cameraVariableVectorNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbCameraVariablesChangedCommand, m_cameraVariableVectorNames), 0},
    {"cameraVectorValues", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hkbCameraVariablesChangedCommand, m_cameraVectorValues), 0},
};

const hkClass hkbCameraVariablesChangedCommandClass(
    "hkbCameraVariablesChangedCommand",
    &hkReferencedObjectClass,
    sizeof(hkbCameraVariablesChangedCommand),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCameraVariablesChangedCommandClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkbCameraVariablesChangedCommand::staticClass() {
    return hkbCameraVariablesChangedCommandClass;
}

static void finishLoadedObjecthkbCameraVariablesChangedCommand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCameraVariablesChangedCommand(f);
}

static void cleanupLoadedObjecthkbCameraVariablesChangedCommand(void *p) {
    static_cast<hkbCameraVariablesChangedCommand *>(p)->~hkbCameraVariablesChangedCommand();
}

static const void *getVtablehkbCameraVariablesChangedCommand() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCameraVariablesChangedCommand)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCameraVariablesChangedCommand(f);
    return u.pointer;
}

const hkTypeInfo hkbCameraVariablesChangedCommandTypeInfo(
    "hkbCameraVariablesChangedCommand",
    "!hkbCameraVariablesChangedCommand",
    finishLoadedObjecthkbCameraVariablesChangedCommand,
    cleanupLoadedObjecthkbCameraVariablesChangedCommand,
    getVtablehkbCameraVariablesChangedCommand(),
    sizeof(hkbCameraVariablesChangedCommand));

static const hkInternalClassMember hkbCharacterAddedInfoClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterAddedInfo, m_characterId), 0},
    {"instanceName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterAddedInfo, m_instanceName), 0},
    {"templateName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterAddedInfo, m_templateName), 0},
    {"fullPathToProject", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterAddedInfo, m_fullPathToProject), 0},
    {"localScriptsPath", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterAddedInfo, m_localScriptsPath), 0},
    {"remoteScriptsPath", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterAddedInfo, m_remoteScriptsPath), 0},
    {"skeleton", &hkaSkeletonClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterAddedInfo, m_skeleton), 0},
    {"worldFromModel", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterAddedInfo, m_worldFromModel), 0},
    {"poseModelSpace", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_QSTRANSFORM, 0, 0, HK_OFFSET_OF(hkbCharacterAddedInfo, m_poseModelSpace), 0},
};

const hkClass hkbCharacterAddedInfoClass(
    "hkbCharacterAddedInfo",
    &hkReferencedObjectClass,
    sizeof(hkbCharacterAddedInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCharacterAddedInfoClass_Members),
    9,
    0,
    0,
    0,
    1);

const hkClass &hkbCharacterAddedInfo::staticClass() {
    return hkbCharacterAddedInfoClass;
}

static void finishLoadedObjecthkbCharacterAddedInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacterAddedInfo(f);
}

static void cleanupLoadedObjecthkbCharacterAddedInfo(void *p) {
    static_cast<hkbCharacterAddedInfo *>(p)->~hkbCharacterAddedInfo();
}

static const void *getVtablehkbCharacterAddedInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCharacterAddedInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCharacterAddedInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbCharacterAddedInfoTypeInfo(
    "hkbCharacterAddedInfo",
    "!hkbCharacterAddedInfo",
    finishLoadedObjecthkbCharacterAddedInfo,
    cleanupLoadedObjecthkbCharacterAddedInfo,
    getVtablehkbCharacterAddedInfo(),
    sizeof(hkbCharacterAddedInfo));

static const hkInternalClassEnumItem hkbCharacterControlCommandCharacterControlCommandEnumItems[] = {
    {0, "COMMAND_HIDE"},
    {1, "COMMAND_SHOW"},
};

static const hkInternalClassEnum hkbCharacterControlCommandEnums[] = {
    {"CharacterControlCommand", hkbCharacterControlCommandCharacterControlCommandEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbCharacterControlCommandCharacterControlCommandEnum = reinterpret_cast<const hkClassEnum *>(&hkbCharacterControlCommandEnums[0]);

static const hkInternalClassMember hkbCharacterControlCommandClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControlCommand, m_characterId), 0},
    {"command", 0, hkbCharacterControlCommandCharacterControlCommandEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkbCharacterControlCommand, m_command), 0},
    {"padding", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControlCommand, m_padding), 0},
};

const hkClass hkbCharacterControlCommandClass(
    "hkbCharacterControlCommand",
    &hkReferencedObjectClass,
    sizeof(hkbCharacterControlCommand),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbCharacterControlCommandEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbCharacterControlCommandClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkbCharacterControlCommand::staticClass() {
    return hkbCharacterControlCommandClass;
}

static void finishLoadedObjecthkbCharacterControlCommand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacterControlCommand(f);
}

static void cleanupLoadedObjecthkbCharacterControlCommand(void *p) {
    static_cast<hkbCharacterControlCommand *>(p)->~hkbCharacterControlCommand();
}

static const void *getVtablehkbCharacterControlCommand() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCharacterControlCommand)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCharacterControlCommand(f);
    return u.pointer;
}

const hkTypeInfo hkbCharacterControlCommandTypeInfo(
    "hkbCharacterControlCommand",
    "!hkbCharacterControlCommand",
    finishLoadedObjecthkbCharacterControlCommand,
    cleanupLoadedObjecthkbCharacterControlCommand,
    getVtablehkbCharacterControlCommand(),
    sizeof(hkbCharacterControlCommand));

static const hkInternalClassEnumItem hkbCharacterInfoEventEnumItems[] = {
    {0, "REMOVED_FROM_WORLD"},
    {1, "SHOWN"},
    {2, "HIDDEN"},
    {3, "ACTIVATED"},
    {4, "DEACTIVATED"},
};

static const hkInternalClassEnum hkbCharacterInfoEnums[] = {
    {"Event", hkbCharacterInfoEventEnumItems, 5, 0, 0},
};

const hkClassEnum *hkbCharacterInfoEventEnum = reinterpret_cast<const hkClassEnum *>(&hkbCharacterInfoEnums[0]);

static const hkInternalClassMember hkbCharacterInfoClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterInfo, m_characterId), 0},
    {"event", 0, hkbCharacterInfoEventEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkbCharacterInfo, m_event), 0},
    {"padding", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterInfo, m_padding), 0},
};

const hkClass hkbCharacterInfoClass(
    "hkbCharacterInfo",
    &hkReferencedObjectClass,
    sizeof(hkbCharacterInfo),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbCharacterInfoEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbCharacterInfoClass_Members),
    3,
    0,
    0,
    0,
    2);

const hkClass &hkbCharacterInfo::staticClass() {
    return hkbCharacterInfoClass;
}

static void finishLoadedObjecthkbCharacterInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacterInfo(f);
}

static void cleanupLoadedObjecthkbCharacterInfo(void *p) {
    static_cast<hkbCharacterInfo *>(p)->~hkbCharacterInfo();
}

static const void *getVtablehkbCharacterInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCharacterInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCharacterInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbCharacterInfoTypeInfo(
    "hkbCharacterInfo",
    "!hkbCharacterInfo",
    finishLoadedObjecthkbCharacterInfo,
    cleanupLoadedObjecthkbCharacterInfo,
    getVtablehkbCharacterInfo(),
    sizeof(hkbCharacterInfo));

static const hkInternalClassMember hkbCharacterSelectedInfoClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterSelectedInfo, m_characterId), 0},
    {"scriptDebuggingPort", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterSelectedInfo, m_scriptDebuggingPort), 0},
    {"padding", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterSelectedInfo, m_padding), 0},
};

const hkClass hkbCharacterSelectedInfoClass(
    "hkbCharacterSelectedInfo",
    &hkReferencedObjectClass,
    sizeof(hkbCharacterSelectedInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCharacterSelectedInfoClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbCharacterSelectedInfo::staticClass() {
    return hkbCharacterSelectedInfoClass;
}

static void finishLoadedObjecthkbCharacterSelectedInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacterSelectedInfo(f);
}

static void cleanupLoadedObjecthkbCharacterSelectedInfo(void *p) {
    static_cast<hkbCharacterSelectedInfo *>(p)->~hkbCharacterSelectedInfo();
}

static const void *getVtablehkbCharacterSelectedInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCharacterSelectedInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCharacterSelectedInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbCharacterSelectedInfoTypeInfo(
    "hkbCharacterSelectedInfo",
    "!hkbCharacterSelectedInfo",
    finishLoadedObjecthkbCharacterSelectedInfo,
    cleanupLoadedObjecthkbCharacterSelectedInfo,
    getVtablehkbCharacterSelectedInfo(),
    sizeof(hkbCharacterSelectedInfo));

static const hkInternalClassMember hkbCharacterSkinInfoClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterSkinInfo, m_characterId), 0},
    {"deformableSkins", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT64, 0, 0, HK_OFFSET_OF(hkbCharacterSkinInfo, m_deformableSkins), 0},
    {"rigidSkins", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT64, 0, 0, HK_OFFSET_OF(hkbCharacterSkinInfo, m_rigidSkins), 0},
};

const hkClass hkbCharacterSkinInfoClass(
    "hkbCharacterSkinInfo",
    &hkReferencedObjectClass,
    sizeof(hkbCharacterSkinInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCharacterSkinInfoClass_Members),
    3,
    0,
    0,
    0,
    2);

const hkClass &hkbCharacterSkinInfo::staticClass() {
    return hkbCharacterSkinInfoClass;
}

static void finishLoadedObjecthkbCharacterSkinInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacterSkinInfo(f);
}

static void cleanupLoadedObjecthkbCharacterSkinInfo(void *p) {
    static_cast<hkbCharacterSkinInfo *>(p)->~hkbCharacterSkinInfo();
}

static const void *getVtablehkbCharacterSkinInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCharacterSkinInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCharacterSkinInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbCharacterSkinInfoTypeInfo(
    "hkbCharacterSkinInfo",
    "!hkbCharacterSkinInfo",
    finishLoadedObjecthkbCharacterSkinInfo,
    cleanupLoadedObjecthkbCharacterSkinInfo,
    getVtablehkbCharacterSkinInfo(),
    sizeof(hkbCharacterSkinInfo));

static const hkInternalClassMember hkbCharacterSteppedInfoClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterSteppedInfo, m_characterId), 0},
    {"deltaTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterSteppedInfo, m_deltaTime), 0},
    {"worldFromModel", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterSteppedInfo, m_worldFromModel), 0},
    {"poseModelSpace", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_QSTRANSFORM, 0, 0, HK_OFFSET_OF(hkbCharacterSteppedInfo, m_poseModelSpace), 0},
    {"rigidAttachmentTransforms", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_QSTRANSFORM, 0, 0, HK_OFFSET_OF(hkbCharacterSteppedInfo, m_rigidAttachmentTransforms), 0},
};

const hkClass hkbCharacterSteppedInfoClass(
    "hkbCharacterSteppedInfo",
    &hkReferencedObjectClass,
    sizeof(hkbCharacterSteppedInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCharacterSteppedInfoClass_Members),
    5,
    0,
    0,
    0,
    2);

const hkClass &hkbCharacterSteppedInfo::staticClass() {
    return hkbCharacterSteppedInfoClass;
}

static void finishLoadedObjecthkbCharacterSteppedInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacterSteppedInfo(f);
}

static void cleanupLoadedObjecthkbCharacterSteppedInfo(void *p) {
    static_cast<hkbCharacterSteppedInfo *>(p)->~hkbCharacterSteppedInfo();
}

static const void *getVtablehkbCharacterSteppedInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCharacterSteppedInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCharacterSteppedInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbCharacterSteppedInfoTypeInfo(
    "hkbCharacterSteppedInfo",
    "!hkbCharacterSteppedInfo",
    finishLoadedObjecthkbCharacterSteppedInfo,
    cleanupLoadedObjecthkbCharacterSteppedInfo,
    getVtablehkbCharacterSteppedInfo(),
    sizeof(hkbCharacterSteppedInfo));

static const hkInternalClassMember hkbEventRaisedInfoClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventRaisedInfo, m_characterId), 0},
    {"eventName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventRaisedInfo, m_eventName), 0},
    {"raisedBySdk", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventRaisedInfo, m_raisedBySdk), 0},
    {"senderId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventRaisedInfo, m_senderId), 0},
    {"padding", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventRaisedInfo, m_padding), 0},
};

const hkClass hkbEventRaisedInfoClass(
    "hkbEventRaisedInfo",
    &hkReferencedObjectClass,
    sizeof(hkbEventRaisedInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbEventRaisedInfoClass_Members),
    5,
    0,
    0,
    0,
    2);

const hkClass &hkbEventRaisedInfo::staticClass() {
    return hkbEventRaisedInfoClass;
}

static void finishLoadedObjecthkbEventRaisedInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEventRaisedInfo(f);
}

static void cleanupLoadedObjecthkbEventRaisedInfo(void *p) {
    static_cast<hkbEventRaisedInfo *>(p)->~hkbEventRaisedInfo();
}

static const void *getVtablehkbEventRaisedInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbEventRaisedInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbEventRaisedInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbEventRaisedInfoTypeInfo(
    "hkbEventRaisedInfo",
    "!hkbEventRaisedInfo",
    finishLoadedObjecthkbEventRaisedInfo,
    cleanupLoadedObjecthkbEventRaisedInfo,
    getVtablehkbEventRaisedInfo(),
    sizeof(hkbEventRaisedInfo));

static const hkInternalClassMember hkbLinkedSymbolInfoClass_Members[] = {
    {"eventNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbLinkedSymbolInfo, m_eventNames), 0},
    {"variableNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbLinkedSymbolInfo, m_variableNames), 0},
};

const hkClass hkbLinkedSymbolInfoClass(
    "hkbLinkedSymbolInfo",
    &hkReferencedObjectClass,
    sizeof(hkbLinkedSymbolInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbLinkedSymbolInfoClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbLinkedSymbolInfo::staticClass() {
    return hkbLinkedSymbolInfoClass;
}

static void finishLoadedObjecthkbLinkedSymbolInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbLinkedSymbolInfo(f);
}

static void cleanupLoadedObjecthkbLinkedSymbolInfo(void *p) {
    static_cast<hkbLinkedSymbolInfo *>(p)->~hkbLinkedSymbolInfo();
}

static const void *getVtablehkbLinkedSymbolInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbLinkedSymbolInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbLinkedSymbolInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbLinkedSymbolInfoTypeInfo(
    "hkbLinkedSymbolInfo",
    "!hkbLinkedSymbolInfo",
    finishLoadedObjecthkbLinkedSymbolInfo,
    cleanupLoadedObjecthkbLinkedSymbolInfo,
    getVtablehkbLinkedSymbolInfo(),
    sizeof(hkbLinkedSymbolInfo));

static const hkInternalClassMember hkbRaiseEventCommandClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRaiseEventCommand, m_characterId), 0},
    {"global", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRaiseEventCommand, m_global), 0},
    {"externalId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRaiseEventCommand, m_externalId), 0},
};

const hkClass hkbRaiseEventCommandClass(
    "hkbRaiseEventCommand",
    &hkReferencedObjectClass,
    sizeof(hkbRaiseEventCommand),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbRaiseEventCommandClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbRaiseEventCommand::staticClass() {
    return hkbRaiseEventCommandClass;
}

static void finishLoadedObjecthkbRaiseEventCommand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbRaiseEventCommand(f);
}

static void cleanupLoadedObjecthkbRaiseEventCommand(void *p) {
    static_cast<hkbRaiseEventCommand *>(p)->~hkbRaiseEventCommand();
}

static const void *getVtablehkbRaiseEventCommand() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbRaiseEventCommand)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbRaiseEventCommand(f);
    return u.pointer;
}

const hkTypeInfo hkbRaiseEventCommandTypeInfo(
    "hkbRaiseEventCommand",
    "!hkbRaiseEventCommand",
    finishLoadedObjecthkbRaiseEventCommand,
    cleanupLoadedObjecthkbRaiseEventCommand,
    getVtablehkbRaiseEventCommand(),
    sizeof(hkbRaiseEventCommand));

static const hkInternalClassMember hkbRebuildScriptsCommandClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRebuildScriptsCommand, m_characterId), 0},
};

const hkClass hkbRebuildScriptsCommandClass(
    "hkbRebuildScriptsCommand",
    &hkReferencedObjectClass,
    sizeof(hkbRebuildScriptsCommand),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbRebuildScriptsCommandClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbRebuildScriptsCommand::staticClass() {
    return hkbRebuildScriptsCommandClass;
}

static void finishLoadedObjecthkbRebuildScriptsCommand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbRebuildScriptsCommand(f);
}

static void cleanupLoadedObjecthkbRebuildScriptsCommand(void *p) {
    static_cast<hkbRebuildScriptsCommand *>(p)->~hkbRebuildScriptsCommand();
}

static const void *getVtablehkbRebuildScriptsCommand() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbRebuildScriptsCommand)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbRebuildScriptsCommand(f);
    return u.pointer;
}

const hkTypeInfo hkbRebuildScriptsCommandTypeInfo(
    "hkbRebuildScriptsCommand",
    "!hkbRebuildScriptsCommand",
    finishLoadedObjecthkbRebuildScriptsCommand,
    cleanupLoadedObjecthkbRebuildScriptsCommand,
    getVtablehkbRebuildScriptsCommand(),
    sizeof(hkbRebuildScriptsCommand));

static const hkInternalClassMember hkbSetBehaviorCommandClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetBehaviorCommand, m_characterId), 0},
    {"behavior", &hkbBehaviorGraphClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbSetBehaviorCommand, m_behavior), 0},
    {"rootGenerator", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbSetBehaviorCommand, m_rootGenerator), 0},
    {"referencedBehaviors", &hkbBehaviorGraphClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbSetBehaviorCommand, m_referencedBehaviors), 0},
    {"startStateIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetBehaviorCommand, m_startStateIndex), 0},
    {"randomizeSimulation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetBehaviorCommand, m_randomizeSimulation), 0},
    {"padding", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetBehaviorCommand, m_padding), 0},
};

const hkClass hkbSetBehaviorCommandClass(
    "hkbSetBehaviorCommand",
    &hkReferencedObjectClass,
    sizeof(hkbSetBehaviorCommand),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbSetBehaviorCommandClass_Members),
    7,
    0,
    0,
    0,
    1);

const hkClass &hkbSetBehaviorCommand::staticClass() {
    return hkbSetBehaviorCommandClass;
}

static void finishLoadedObjecthkbSetBehaviorCommand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbSetBehaviorCommand(f);
}

static void cleanupLoadedObjecthkbSetBehaviorCommand(void *p) {
    static_cast<hkbSetBehaviorCommand *>(p)->~hkbSetBehaviorCommand();
}

static const void *getVtablehkbSetBehaviorCommand() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbSetBehaviorCommand)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbSetBehaviorCommand(f);
    return u.pointer;
}

const hkTypeInfo hkbSetBehaviorCommandTypeInfo(
    "hkbSetBehaviorCommand",
    "!hkbSetBehaviorCommand",
    finishLoadedObjecthkbSetBehaviorCommand,
    cleanupLoadedObjecthkbSetBehaviorCommand,
    getVtablehkbSetBehaviorCommand(),
    sizeof(hkbSetBehaviorCommand));

static const hkInternalClassMember hkbSetLocalTimeOfClipGeneratorCommandClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetLocalTimeOfClipGeneratorCommand, m_characterId), 0},
    {"localTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetLocalTimeOfClipGeneratorCommand, m_localTime), 0},
    {"nodeId", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetLocalTimeOfClipGeneratorCommand, m_nodeId), 0},
};

const hkClass hkbSetLocalTimeOfClipGeneratorCommandClass(
    "hkbSetLocalTimeOfClipGeneratorCommand",
    &hkReferencedObjectClass,
    sizeof(hkbSetLocalTimeOfClipGeneratorCommand),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbSetLocalTimeOfClipGeneratorCommandClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbSetLocalTimeOfClipGeneratorCommand::staticClass() {
    return hkbSetLocalTimeOfClipGeneratorCommandClass;
}

static void finishLoadedObjecthkbSetLocalTimeOfClipGeneratorCommand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbSetLocalTimeOfClipGeneratorCommand(f);
}

static void cleanupLoadedObjecthkbSetLocalTimeOfClipGeneratorCommand(void *p) {
    static_cast<hkbSetLocalTimeOfClipGeneratorCommand *>(p)->~hkbSetLocalTimeOfClipGeneratorCommand();
}

static const void *getVtablehkbSetLocalTimeOfClipGeneratorCommand() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbSetLocalTimeOfClipGeneratorCommand)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbSetLocalTimeOfClipGeneratorCommand(f);
    return u.pointer;
}

const hkTypeInfo hkbSetLocalTimeOfClipGeneratorCommandTypeInfo(
    "hkbSetLocalTimeOfClipGeneratorCommand",
    "!hkbSetLocalTimeOfClipGeneratorCommand",
    finishLoadedObjecthkbSetLocalTimeOfClipGeneratorCommand,
    cleanupLoadedObjecthkbSetLocalTimeOfClipGeneratorCommand,
    getVtablehkbSetLocalTimeOfClipGeneratorCommand(),
    sizeof(hkbSetLocalTimeOfClipGeneratorCommand));

static const hkInternalClassMember hkbSetNodePropertyCommandClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetNodePropertyCommand, m_characterId), 0},
    {"nodeName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetNodePropertyCommand, m_nodeName), 0},
    {"propertyName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetNodePropertyCommand, m_propertyName), 0},
    {"propertyValue", &hkbVariableValueClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetNodePropertyCommand, m_propertyValue), 0},
    {"padding", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetNodePropertyCommand, m_padding), 0},
};

const hkClass hkbSetNodePropertyCommandClass(
    "hkbSetNodePropertyCommand",
    &hkReferencedObjectClass,
    sizeof(hkbSetNodePropertyCommand),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbSetNodePropertyCommandClass_Members),
    5,
    0,
    0,
    0,
    1);

const hkClass &hkbSetNodePropertyCommand::staticClass() {
    return hkbSetNodePropertyCommandClass;
}

static void finishLoadedObjecthkbSetNodePropertyCommand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbSetNodePropertyCommand(f);
}

static void cleanupLoadedObjecthkbSetNodePropertyCommand(void *p) {
    static_cast<hkbSetNodePropertyCommand *>(p)->~hkbSetNodePropertyCommand();
}

static const void *getVtablehkbSetNodePropertyCommand() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbSetNodePropertyCommand)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbSetNodePropertyCommand(f);
    return u.pointer;
}

const hkTypeInfo hkbSetNodePropertyCommandTypeInfo(
    "hkbSetNodePropertyCommand",
    "!hkbSetNodePropertyCommand",
    finishLoadedObjecthkbSetNodePropertyCommand,
    cleanupLoadedObjecthkbSetNodePropertyCommand,
    getVtablehkbSetNodePropertyCommand(),
    sizeof(hkbSetNodePropertyCommand));

static const hkInternalClassMember hkbSetSelectedCharacterCommandClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetSelectedCharacterCommand, m_characterId), 0},
};

const hkClass hkbSetSelectedCharacterCommandClass(
    "hkbSetSelectedCharacterCommand",
    &hkReferencedObjectClass,
    sizeof(hkbSetSelectedCharacterCommand),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbSetSelectedCharacterCommandClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbSetSelectedCharacterCommand::staticClass() {
    return hkbSetSelectedCharacterCommandClass;
}

static void finishLoadedObjecthkbSetSelectedCharacterCommand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbSetSelectedCharacterCommand(f);
}

static void cleanupLoadedObjecthkbSetSelectedCharacterCommand(void *p) {
    static_cast<hkbSetSelectedCharacterCommand *>(p)->~hkbSetSelectedCharacterCommand();
}

static const void *getVtablehkbSetSelectedCharacterCommand() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbSetSelectedCharacterCommand)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbSetSelectedCharacterCommand(f);
    return u.pointer;
}

const hkTypeInfo hkbSetSelectedCharacterCommandTypeInfo(
    "hkbSetSelectedCharacterCommand",
    "!hkbSetSelectedCharacterCommand",
    finishLoadedObjecthkbSetSelectedCharacterCommand,
    cleanupLoadedObjecthkbSetSelectedCharacterCommand,
    getVtablehkbSetSelectedCharacterCommand(),
    sizeof(hkbSetSelectedCharacterCommand));

static const hkInternalClassMember hkbSetWordVariableCommandClass_Members[] = {
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetWordVariableCommand, m_characterId), 0},
    {"variableName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetWordVariableCommand, m_variableName), 0},
    {"value", &hkbVariableValueClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetWordVariableCommand, m_value), 0},
    {"quadValue", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetWordVariableCommand, m_quadValue), 0},
    {"type", 0, hkbVariableInfoVariableTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkbSetWordVariableCommand, m_type), 0},
    {"global", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetWordVariableCommand, m_global), 0},
};

const hkClass hkbSetWordVariableCommandClass(
    "hkbSetWordVariableCommand",
    &hkReferencedObjectClass,
    sizeof(hkbSetWordVariableCommand),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbSetWordVariableCommandClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hkbSetWordVariableCommand::staticClass() {
    return hkbSetWordVariableCommandClass;
}

static void finishLoadedObjecthkbSetWordVariableCommand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbSetWordVariableCommand(f);
}

static void cleanupLoadedObjecthkbSetWordVariableCommand(void *p) {
    static_cast<hkbSetWordVariableCommand *>(p)->~hkbSetWordVariableCommand();
}

static const void *getVtablehkbSetWordVariableCommand() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbSetWordVariableCommand)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbSetWordVariableCommand(f);
    return u.pointer;
}

const hkTypeInfo hkbSetWordVariableCommandTypeInfo(
    "hkbSetWordVariableCommand",
    "!hkbSetWordVariableCommand",
    finishLoadedObjecthkbSetWordVariableCommand,
    cleanupLoadedObjecthkbSetWordVariableCommand,
    getVtablehkbSetWordVariableCommand(),
    sizeof(hkbSetWordVariableCommand));

static const hkInternalClassEnumItem hkbSimulationControlCommandSimulationControlCommandEnumItems[] = {
    {0, "COMMAND_PLAY"},
    {1, "COMMAND_PAUSE"},
    {2, "COMMAND_STEP"},
    {3, "COMMAND_STOP"},
    {4, "COMMAND_ACCUMULATE_MOTION"},
    {5, "COMMAND_DO_NOT_ACCUMULATE_MOTION"},
};

static const hkInternalClassEnum hkbSimulationControlCommandEnums[] = {
    {"SimulationControlCommand", hkbSimulationControlCommandSimulationControlCommandEnumItems, 6, 0, 0},
};

const hkClassEnum *hkbSimulationControlCommandSimulationControlCommandEnum = reinterpret_cast<const hkClassEnum *>(&hkbSimulationControlCommandEnums[0]);

static const hkInternalClassMember hkbSimulationControlCommandClass_Members[] = {
    {"command", 0, hkbSimulationControlCommandSimulationControlCommandEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkbSimulationControlCommand, m_command), 0},
};

const hkClass hkbSimulationControlCommandClass(
    "hkbSimulationControlCommand",
    &hkReferencedObjectClass,
    sizeof(hkbSimulationControlCommand),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbSimulationControlCommandEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbSimulationControlCommandClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbSimulationControlCommand::staticClass() {
    return hkbSimulationControlCommandClass;
}

static void finishLoadedObjecthkbSimulationControlCommand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbSimulationControlCommand(f);
}

static void cleanupLoadedObjecthkbSimulationControlCommand(void *p) {
    static_cast<hkbSimulationControlCommand *>(p)->~hkbSimulationControlCommand();
}

static const void *getVtablehkbSimulationControlCommand() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbSimulationControlCommand)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbSimulationControlCommand(f);
    return u.pointer;
}

const hkTypeInfo hkbSimulationControlCommandTypeInfo(
    "hkbSimulationControlCommand",
    "!hkbSimulationControlCommand",
    finishLoadedObjecthkbSimulationControlCommand,
    cleanupLoadedObjecthkbSimulationControlCommand,
    getVtablehkbSimulationControlCommand(),
    sizeof(hkbSimulationControlCommand));

static const hkInternalClassMember hkbSimulationStateInfoClass_Members[] = {
    {"simulationState", 0, hkbWorldEnumsSimulationStateEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkbSimulationStateInfo, m_simulationState), 0},
};

const hkClass hkbSimulationStateInfoClass(
    "hkbSimulationStateInfo",
    &hkReferencedObjectClass,
    sizeof(hkbSimulationStateInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbSimulationStateInfoClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbSimulationStateInfo::staticClass() {
    return hkbSimulationStateInfoClass;
}

static void finishLoadedObjecthkbSimulationStateInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbSimulationStateInfo(f);
}

static void cleanupLoadedObjecthkbSimulationStateInfo(void *p) {
    static_cast<hkbSimulationStateInfo *>(p)->~hkbSimulationStateInfo();
}

static const void *getVtablehkbSimulationStateInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbSimulationStateInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbSimulationStateInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbSimulationStateInfoTypeInfo(
    "hkbSimulationStateInfo",
    "!hkbSimulationStateInfo",
    finishLoadedObjecthkbSimulationStateInfo,
    cleanupLoadedObjecthkbSimulationStateInfo,
    getVtablehkbSimulationStateInfo(),
    sizeof(hkbSimulationStateInfo));

static const hkInternalClassEnumItem hkbToolNodeTypeNodeTypeEnumItems[] = {
    {0, "NODE_TYPE_UNKNOWN"},
    {1, "NODE_TYPE_STATE_MACHINE"},
    {2, "NODE_TYPE_CLIP"},
    {4, "NODE_TYPE_BLEND"},
    {8, "NODE_TYPE_MODIFIER"},
    {16, "NODE_TYPE_GENERATOR"},
    {32, "NODE_TYPE_MODIFIER_GENERATOR"},
    {64, "NODE_TYPE_TRANSITION_EFFECT"},
    {128, "NODE_TYPE_BEHAVIOR_FILE_REFERENCE"},
};

static const hkInternalClassEnum hkbToolNodeTypeEnums[] = {
    {"NodeType", hkbToolNodeTypeNodeTypeEnumItems, 9, 0, 0},
};

const hkClassEnum *hkbToolNodeTypeNodeTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkbToolNodeTypeEnums[0]);

const hkClass hkbToolNodeTypeClass(
    "hkbToolNodeType",
    0,
    sizeof(hkbToolNodeType),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbToolNodeTypeEnums),
    1,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkbToolNodeType::staticClass() {
    return hkbToolNodeTypeClass;
}

static void cleanupLoadedObjecthkbToolNodeType(void *p) {
    static_cast<hkbToolNodeType *>(p)->~hkbToolNodeType();
}

const hkTypeInfo hkbToolNodeTypeTypeInfo(
    "hkbToolNodeType",
    "!hkbToolNodeType",
    0,
    cleanupLoadedObjecthkbToolNodeType,
    0,
    sizeof(hkbToolNodeType));
