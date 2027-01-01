#include "havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbNodeInternalStateInfoClass;
extern const hkClass hkbBehaviorGraphInternalStateClass;
extern const hkClass hkbVariableValueSetClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbBehaviorGraphInternalStateTypeInfo;
extern const hkClass hkbReferencedGeneratorSyncInfoClass;
extern const hkTypeInfo hkbNodeInternalStateInfoTypeInfo;

static const hkInternalClassMember hkbBehaviorGraphInternalStateClass_Members[] = {
    {"nodeInternalStateInfos", &hkbNodeInternalStateInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphInternalState, m_nodeInternalStateInfos), 0},
    {"variableValueSet", &hkbVariableValueSetClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphInternalState, m_variableValueSet), 0},
};

const hkClass hkbBehaviorGraphInternalStateClass(
    "hkbBehaviorGraphInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbBehaviorGraphInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBehaviorGraphInternalStateClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbBehaviorGraphInternalState::staticClass() {
    return hkbBehaviorGraphInternalStateClass;
}

static void finishLoadedObjecthkbBehaviorGraphInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBehaviorGraphInternalState(f);
}

static void cleanupLoadedObjecthkbBehaviorGraphInternalState(void *p) {
    static_cast<hkbBehaviorGraphInternalState *>(p)->~hkbBehaviorGraphInternalState();
}

static const void *getVtablehkbBehaviorGraphInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBehaviorGraphInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBehaviorGraphInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbBehaviorGraphInternalStateTypeInfo(
    "hkbBehaviorGraphInternalState",
    "!hkbBehaviorGraphInternalState",
    finishLoadedObjecthkbBehaviorGraphInternalState,
    cleanupLoadedObjecthkbBehaviorGraphInternalState,
    getVtablehkbBehaviorGraphInternalState(),
    sizeof(hkbBehaviorGraphInternalState));

static const hkInternalClassMember hkbNodeInternalStateInfoClass_Members[] = {
    {"syncInfo", &hkbReferencedGeneratorSyncInfoClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbNodeInternalStateInfo, m_syncInfo), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbNodeInternalStateInfo, m_name), 0},
    {"internalState", &hkReferencedObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbNodeInternalStateInfo, m_internalState), 0},
    {"nodeId", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbNodeInternalStateInfo, m_nodeId), 0},
    {"hasActivateBeenCalled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbNodeInternalStateInfo, m_hasActivateBeenCalled), 0},
    {"isModifierEnabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbNodeInternalStateInfo, m_isModifierEnabled), 0},
};

const hkClass hkbNodeInternalStateInfoClass(
    "hkbNodeInternalStateInfo",
    &hkReferencedObjectClass,
    sizeof(hkbNodeInternalStateInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbNodeInternalStateInfoClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hkbNodeInternalStateInfo::staticClass() {
    return hkbNodeInternalStateInfoClass;
}

static void finishLoadedObjecthkbNodeInternalStateInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbNodeInternalStateInfo(f);
}

static void cleanupLoadedObjecthkbNodeInternalStateInfo(void *p) {
    static_cast<hkbNodeInternalStateInfo *>(p)->~hkbNodeInternalStateInfo();
}

static const void *getVtablehkbNodeInternalStateInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbNodeInternalStateInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbNodeInternalStateInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbNodeInternalStateInfoTypeInfo(
    "hkbNodeInternalStateInfo",
    "!hkbNodeInternalStateInfo",
    finishLoadedObjecthkbNodeInternalStateInfo,
    cleanupLoadedObjecthkbNodeInternalStateInfo,
    getVtablehkbNodeInternalStateInfo(),
    sizeof(hkbNodeInternalStateInfo));
