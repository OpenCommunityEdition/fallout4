#include "havok/behavior/utilities/visualdebugger/client/hkbbehaviorclient.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbClientCharacterStateClass;
extern const hkClass hkbAuxiliaryNodeInfoClass;
extern const hkClass hkbBehaviorGraphDataClass;
extern const hkClass hkbBehaviorGraphInternalStateClass;
extern const hkClass hkaSkeletonClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbClientCharacterStateTypeInfo;

static const hkInternalClassMember hkbClientCharacterStateClass_Members[] = {
    {"deformableSkinIds", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT64, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_deformableSkinIds), 0},
    {"rigidSkinIds", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT64, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_rigidSkinIds), 0},
    {"externalEventIds", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_externalEventIds), 0},
    {"auxiliaryInfo", &hkbAuxiliaryNodeInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_auxiliaryInfo), 0},
    {"activeEventIds", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_activeEventIds), 0},
    {"activeVariableIds", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_activeVariableIds), 0},
    {"characterId", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_characterId), 0},
    {"instanceName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_instanceName), 0},
    {"templateName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_templateName), 0},
    {"fullPathToProject", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_fullPathToProject), 0},
    {"localScriptsPath", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_localScriptsPath), 0},
    {"remoteScriptsPath", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_remoteScriptsPath), 0},
    {"behaviorData", &hkbBehaviorGraphDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_behaviorData), 0},
    {"behaviorInternalState", &hkbBehaviorGraphInternalStateClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_behaviorInternalState), 0},
    {"nodeIdToInternalStateMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClientCharacterState, m_nodeIdToInternalStateMap), 0},
    {"visible", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_visible), 0},
    {"elapsedSimulationTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_elapsedSimulationTime), 0},
    {"skeleton", &hkaSkeletonClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_skeleton), 0},
    {"worldFromModel", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_worldFromModel), 0},
    {"poseModelSpace", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_QSTRANSFORM, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_poseModelSpace), 0},
    {"rigidAttachmentTransforms", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_QSTRANSFORM, 0, 0, HK_OFFSET_OF(hkbClientCharacterState, m_rigidAttachmentTransforms), 0},
};

const hkClass hkbClientCharacterStateClass(
    "hkbClientCharacterState",
    &hkReferencedObjectClass,
    sizeof(hkbClientCharacterState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbClientCharacterStateClass_Members),
    21,
    0,
    0,
    0,
    2);

const hkClass &hkbClientCharacterState::staticClass() {
    return hkbClientCharacterStateClass;
}

static void finishLoadedObjecthkbClientCharacterState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbClientCharacterState(f);
}

static void cleanupLoadedObjecthkbClientCharacterState(void *p) {
    static_cast<hkbClientCharacterState *>(p)->~hkbClientCharacterState();
}

static const void *getVtablehkbClientCharacterState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbClientCharacterState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbClientCharacterState(f);
    return u.pointer;
}

const hkTypeInfo hkbClientCharacterStateTypeInfo(
    "hkbClientCharacterState",
    "!hkbClientCharacterState",
    finishLoadedObjecthkbClientCharacterState,
    cleanupLoadedObjecthkbClientCharacterState,
    getVtablehkbClientCharacterState(),
    sizeof(hkbClientCharacterState));
