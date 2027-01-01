#include "havok/behavior/behavior/statemachine/hkbstatemachineinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbStateMachineInternalStateClass;
extern const hkClass hkbStateMachineActiveTransitionInfoClass;
extern const hkClass hkbStateMachineDelayedTransitionInfoClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbStateMachineInternalStateTypeInfo;

static const hkInternalClassMember hkbStateMachineInternalStateClass_Members[] = {
    {"activeTransitions", &hkbStateMachineActiveTransitionInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateMachineInternalState, m_activeTransitions), 0},
    {"transitionFlags", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkbStateMachineInternalState, m_transitionFlags), 0},
    {"wildcardTransitionFlags", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkbStateMachineInternalState, m_wildcardTransitionFlags), 0},
    {"delayedTransitions", &hkbStateMachineDelayedTransitionInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateMachineInternalState, m_delayedTransitions), 0},
    {"timeInState", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachineInternalState, m_timeInState), 0},
    {"lastLocalTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachineInternalState, m_lastLocalTime), 0},
    {"currentStateId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachineInternalState, m_currentStateId), 0},
    {"previousStateId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachineInternalState, m_previousStateId), 0},
    {"nextStartStateIndexOverride", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachineInternalState, m_nextStartStateIndexOverride), 0},
    {"stateOrTransitionChanged", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachineInternalState, m_stateOrTransitionChanged), 0},
    {"echoNextUpdate", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachineInternalState, m_echoNextUpdate), 0},
    {"hasEventlessWildcardTransitions", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachineInternalState, m_hasEventlessWildcardTransitions), 0},
};

const hkClass hkbStateMachineInternalStateClass(
    "hkbStateMachineInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbStateMachineInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbStateMachineInternalStateClass_Members),
    12,
    0,
    0,
    0,
    0);

const hkClass &hkbStateMachineInternalState::staticClass() {
    return hkbStateMachineInternalStateClass;
}

static void finishLoadedObjecthkbStateMachineInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbStateMachineInternalState(f);
}

static void cleanupLoadedObjecthkbStateMachineInternalState(void *p) {
    static_cast<hkbStateMachineInternalState *>(p)->~hkbStateMachineInternalState();
}

static const void *getVtablehkbStateMachineInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbStateMachineInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbStateMachineInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbStateMachineInternalStateTypeInfo(
    "hkbStateMachineInternalState",
    "!hkbStateMachineInternalState",
    finishLoadedObjecthkbStateMachineInternalState,
    cleanupLoadedObjecthkbStateMachineInternalState,
    getVtablehkbStateMachineInternalState(),
    sizeof(hkbStateMachineInternalState));
