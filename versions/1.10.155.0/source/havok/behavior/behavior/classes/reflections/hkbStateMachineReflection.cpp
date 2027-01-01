#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"

extern const hkClass hkbStateMachineClass;
extern const hkClass hkbStateMachineTimeIntervalClass;
extern const hkClass hkbStateMachineTransitionInfoClass;
extern const hkClass hkbStateMachineTransitionInfoReferenceClass;
extern const hkClass hkbStateMachineActiveTransitionInfoClass;
extern const hkClass hkbStateMachineProspectiveTransitionInfoClass;
extern const hkClass hkbStateMachineTransitionInfoArrayClass;
extern const hkClass hkbStateMachineEventPropertyArrayClass;
extern const hkClass hkbStateMachineStateInfoClass;
extern const hkClass hkbStateMachineNestedStateMachineDataClass;
extern const hkClass hkbStateMachineDelayedTransitionInfoClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkTypeInfo hkbStateMachineTimeIntervalTypeInfo;
extern const hkClass hkbTransitionEffectClass;
extern const hkClass hkbConditionClass;
extern const hkTypeInfo hkbStateMachineTransitionInfoTypeInfo;
extern const hkTypeInfo hkbStateMachineTransitionInfoReferenceTypeInfo;
extern const hkClass hkbNodeInternalStateInfoClass;
extern const hkTypeInfo hkbStateMachineActiveTransitionInfoTypeInfo;
extern const hkTypeInfo hkbStateMachineProspectiveTransitionInfoTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbStateMachineTransitionInfoArrayTypeInfo;
extern const hkClass hkbEventPropertyClass;
extern const hkTypeInfo hkbStateMachineEventPropertyArrayTypeInfo;
extern const hkClass hkbStateListenerClass;
extern const hkClass hkbGeneratorClass;
extern const hkClass hkbBindableClass;
extern const hkTypeInfo hkbStateMachineStateInfoTypeInfo;
extern const hkTypeInfo hkbStateMachineNestedStateMachineDataTypeInfo;
extern const hkTypeInfo hkbStateMachineDelayedTransitionInfoTypeInfo;
extern const hkClass hkbEventClass;
extern const hkClass hkbCustomIdSelectorClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClassEnum *hkbStateMachineStartStateModeEnum;
extern const hkClassEnum *hkbStateMachineStateMachineSelfTransitionModeEnum;
extern const hkTypeInfo hkbStateMachineTypeInfo;

static const hkbRoleAttribute hkbStateMachineTimeInterval_enterEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkInternalCustomAttributes::Attribute hkbStateMachineTimeInterval_enterEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbStateMachineTimeInterval_enterEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbStateMachineTimeInterval_enterEventId_Attributes = {hkbStateMachineTimeInterval_enterEventId_AttributesList, 1};

static const hkbRoleAttribute hkbStateMachineTimeInterval_exitEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkInternalCustomAttributes::Attribute hkbStateMachineTimeInterval_exitEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbStateMachineTimeInterval_exitEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbStateMachineTimeInterval_exitEventId_Attributes = {hkbStateMachineTimeInterval_exitEventId_AttributesList, 1};

static const hkbRoleAttribute hkbStateMachineTimeInterval_enterTime_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkInternalCustomAttributes::Attribute hkbStateMachineTimeInterval_enterTime_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbStateMachineTimeInterval_enterTime_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbStateMachineTimeInterval_enterTime_Attributes = {hkbStateMachineTimeInterval_enterTime_AttributesList, 1};

static const hkbRoleAttribute hkbStateMachineTimeInterval_exitTime_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkInternalCustomAttributes::Attribute hkbStateMachineTimeInterval_exitTime_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbStateMachineTimeInterval_exitTime_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbStateMachineTimeInterval_exitTime_Attributes = {hkbStateMachineTimeInterval_exitTime_AttributesList, 1};

static const hkInternalClassMember hkbStateMachine_TimeIntervalClass_Members[] = {
    {"enterEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::TimeInterval, m_enterEventId), &hkbStateMachineTimeInterval_enterEventId_Attributes},
    {"exitEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::TimeInterval, m_exitEventId), &hkbStateMachineTimeInterval_exitEventId_Attributes},
    {"enterTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::TimeInterval, m_enterTime), &hkbStateMachineTimeInterval_enterTime_Attributes},
    {"exitTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::TimeInterval, m_exitTime), &hkbStateMachineTimeInterval_exitTime_Attributes},
};

const hkClass hkbStateMachineTimeIntervalClass(
    "hkbStateMachineTimeInterval",
    0,
    sizeof(hkbStateMachine::TimeInterval),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbStateMachine_TimeIntervalClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkbStateMachine::TimeInterval::staticClass() {
    return hkbStateMachineTimeIntervalClass;
}

static void cleanupLoadedObjecthkbStateMachineTimeInterval(void *p) {
    static_cast<hkbStateMachine::TimeInterval *>(p)->~TimeInterval();
}

const hkTypeInfo hkbStateMachineTimeIntervalTypeInfo(
    "hkbStateMachineTimeInterval",
    "!hkbStateMachine::TimeInterval",
    0,
    cleanupLoadedObjecthkbStateMachineTimeInterval,
    0,
    sizeof(hkbStateMachine::TimeInterval));

static const hkInternalClassEnumItem hkbStateMachineTransitionInfoTransitionFlagsEnumItems[] = {
    {1, "FLAG_USE_TRIGGER_INTERVAL"},
    {2, "FLAG_USE_INITIATE_INTERVAL"},
    {4, "FLAG_UNINTERRUPTIBLE_WHILE_PLAYING"},
    {8, "FLAG_UNINTERRUPTIBLE_WHILE_DELAYED"},
    {16, "FLAG_DELAY_STATE_CHANGE"},
    {32, "FLAG_DISABLED"},
    {64, "FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE"},
    {128, "FLAG_DISALLOW_RANDOM_TRANSITION"},
    {256, "FLAG_DISABLE_CONDITION"},
    {512, "FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE"},
    {1024, "FLAG_IS_GLOBAL_WILDCARD"},
    {2048, "FLAG_IS_LOCAL_WILDCARD"},
    {4096, "FLAG_FROM_NESTED_STATE_ID_IS_VALID"},
    {8192, "FLAG_TO_NESTED_STATE_ID_IS_VALID"},
    {16384, "FLAG_ABUT_AT_END_OF_FROM_GENERATOR"},
};

static const hkInternalClassEnumItem hkbStateMachineTransitionInfoInternalFlagBitsEnumItems[] = {
    {1, "FLAG_INTERNAL_IN_TRIGGER_INTERVAL"},
    {2, "FLAG_INTERNAL_IN_INITIATE_INTERVAL"},
};

static const hkInternalClassEnum hkbStateMachineTransitionInfoEnums[] = {
    {"TransitionFlags", hkbStateMachineTransitionInfoTransitionFlagsEnumItems, 15, 0, 0},
    {"InternalFlagBits", hkbStateMachineTransitionInfoInternalFlagBitsEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbStateMachineTransitionInfoTransitionFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hkbStateMachineTransitionInfoEnums[0]);
const hkClassEnum *hkbStateMachineTransitionInfoInternalFlagBitsEnum = reinterpret_cast<const hkClassEnum *>(&hkbStateMachineTransitionInfoEnums[1]);

static const hkbRoleAttribute hkbStateMachineTransitionInfo_eventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkInternalCustomAttributes::Attribute hkbStateMachineTransitionInfo_eventId_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbStateMachineTransitionInfo_eventId_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbStateMachineTransitionInfo_eventId_Attributes = {hkbStateMachineTransitionInfo_eventId_AttributesList, 1};

static const hkInternalClassMember hkbStateMachine_TransitionInfoClass_Members[] = {
    {"triggerInterval", &hkbStateMachineTimeIntervalClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::TransitionInfo, m_triggerInterval), 0},
    {"initiateInterval", &hkbStateMachineTimeIntervalClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::TransitionInfo, m_initiateInterval), 0},
    {"transition", &hkbTransitionEffectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateMachine::TransitionInfo, m_transition), 0},
    {"condition", &hkbConditionClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateMachine::TransitionInfo, m_condition), 0},
    {"eventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::TransitionInfo, m_eventId), &hkbStateMachineTransitionInfo_eventId_Attributes},
    {"toStateId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::TransitionInfo, m_toStateId), 0},
    {"fromNestedStateId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::TransitionInfo, m_fromNestedStateId), 0},
    {"toNestedStateId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::TransitionInfo, m_toNestedStateId), 0},
    {"priority", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::TransitionInfo, m_priority), 0},
    {"flags", 0, 0, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbStateMachine::TransitionInfo, m_flags), 0},
};

const hkClass hkbStateMachineTransitionInfoClass(
    "hkbStateMachineTransitionInfo",
    0,
    sizeof(hkbStateMachine::TransitionInfo),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbStateMachineTransitionInfoEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkbStateMachine_TransitionInfoClass_Members),
    10,
    0,
    0,
    0,
    1);

const hkClass &hkbStateMachine::TransitionInfo::staticClass() {
    return hkbStateMachineTransitionInfoClass;
}

static void cleanupLoadedObjecthkbStateMachineTransitionInfo(void *p) {
    static_cast<hkbStateMachine::TransitionInfo *>(p)->~TransitionInfo();
}

const hkTypeInfo hkbStateMachineTransitionInfoTypeInfo(
    "hkbStateMachineTransitionInfo",
    "!hkbStateMachine::TransitionInfo",
    0,
    cleanupLoadedObjecthkbStateMachineTransitionInfo,
    0,
    sizeof(hkbStateMachine::TransitionInfo));

static const hkInternalClassMember hkbStateMachine_TransitionInfoReferenceClass_Members[] = {
    {"fromStateIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::TransitionInfoReference, m_fromStateIndex), 0},
    {"transitionIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::TransitionInfoReference, m_transitionIndex), 0},
    {"stateMachineId", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::TransitionInfoReference, m_stateMachineId), 0},
};

const hkClass hkbStateMachineTransitionInfoReferenceClass(
    "hkbStateMachineTransitionInfoReference",
    0,
    sizeof(hkbStateMachine::TransitionInfoReference),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbStateMachine_TransitionInfoReferenceClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkbStateMachine::TransitionInfoReference::staticClass() {
    return hkbStateMachineTransitionInfoReferenceClass;
}

static void finishLoadedObjecthkbStateMachineTransitionInfoReference(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbStateMachine::TransitionInfoReference(f);
}

static void cleanupLoadedObjecthkbStateMachineTransitionInfoReference(void *p) {
    static_cast<hkbStateMachine::TransitionInfoReference *>(p)->~TransitionInfoReference();
}

const hkTypeInfo hkbStateMachineTransitionInfoReferenceTypeInfo(
    "hkbStateMachineTransitionInfoReference",
    "!hkbStateMachine::TransitionInfoReference",
    finishLoadedObjecthkbStateMachineTransitionInfoReference,
    cleanupLoadedObjecthkbStateMachineTransitionInfoReference,
    0,
    sizeof(hkbStateMachine::TransitionInfoReference));

static const hkInternalClassMember hkbStateMachine_ActiveTransitionInfoClass_Members[] = {
    {"transitionEffect", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine::ActiveTransitionInfo, m_transitionEffect), 0},
    {"transitionEffectInternalStateInfo", &hkbNodeInternalStateInfoClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateMachine::ActiveTransitionInfo, m_transitionEffectInternalStateInfo), 0},
    {"transitionInfoReference", &hkbStateMachineTransitionInfoReferenceClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::ActiveTransitionInfo, m_transitionInfoReference), 0},
    {"transitionInfoReferenceForTE", &hkbStateMachineTransitionInfoReferenceClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::ActiveTransitionInfo, m_transitionInfoReferenceForTE), 0},
    {"fromStateId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::ActiveTransitionInfo, m_fromStateId), 0},
    {"toStateId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::ActiveTransitionInfo, m_toStateId), 0},
    {"isReturnToPreviousState", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::ActiveTransitionInfo, m_isReturnToPreviousState), 0},
};

const hkClass hkbStateMachineActiveTransitionInfoClass(
    "hkbStateMachineActiveTransitionInfo",
    0,
    sizeof(hkbStateMachine::ActiveTransitionInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbStateMachine_ActiveTransitionInfoClass_Members),
    7,
    0,
    0,
    0,
    1);

const hkClass &hkbStateMachine::ActiveTransitionInfo::staticClass() {
    return hkbStateMachineActiveTransitionInfoClass;
}

static void finishLoadedObjecthkbStateMachineActiveTransitionInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbStateMachine::ActiveTransitionInfo(f);
}

static void cleanupLoadedObjecthkbStateMachineActiveTransitionInfo(void *p) {
    static_cast<hkbStateMachine::ActiveTransitionInfo *>(p)->~ActiveTransitionInfo();
}

const hkTypeInfo hkbStateMachineActiveTransitionInfoTypeInfo(
    "hkbStateMachineActiveTransitionInfo",
    "!hkbStateMachine::ActiveTransitionInfo",
    finishLoadedObjecthkbStateMachineActiveTransitionInfo,
    cleanupLoadedObjecthkbStateMachineActiveTransitionInfo,
    0,
    sizeof(hkbStateMachine::ActiveTransitionInfo));

static const hkInternalClassMember hkbStateMachine_ProspectiveTransitionInfoClass_Members[] = {
    {"transitionInfoReference", &hkbStateMachineTransitionInfoReferenceClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::ProspectiveTransitionInfo, m_transitionInfoReference), 0},
    {"transitionInfoReferenceForTE", &hkbStateMachineTransitionInfoReferenceClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::ProspectiveTransitionInfo, m_transitionInfoReferenceForTE), 0},
    {"toStateId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::ProspectiveTransitionInfo, m_toStateId), 0},
};

const hkClass hkbStateMachineProspectiveTransitionInfoClass(
    "hkbStateMachineProspectiveTransitionInfo",
    0,
    sizeof(hkbStateMachine::ProspectiveTransitionInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbStateMachine_ProspectiveTransitionInfoClass_Members),
    3,
    0,
    0,
    0,
    2);

const hkClass &hkbStateMachine::ProspectiveTransitionInfo::staticClass() {
    return hkbStateMachineProspectiveTransitionInfoClass;
}

static void finishLoadedObjecthkbStateMachineProspectiveTransitionInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbStateMachine::ProspectiveTransitionInfo(f);
}

static void cleanupLoadedObjecthkbStateMachineProspectiveTransitionInfo(void *p) {
    static_cast<hkbStateMachine::ProspectiveTransitionInfo *>(p)->~ProspectiveTransitionInfo();
}

const hkTypeInfo hkbStateMachineProspectiveTransitionInfoTypeInfo(
    "hkbStateMachineProspectiveTransitionInfo",
    "!hkbStateMachine::ProspectiveTransitionInfo",
    finishLoadedObjecthkbStateMachineProspectiveTransitionInfo,
    cleanupLoadedObjecthkbStateMachineProspectiveTransitionInfo,
    0,
    sizeof(hkbStateMachine::ProspectiveTransitionInfo));

static const hkInternalClassMember hkbStateMachine_TransitionInfoArrayClass_Members[] = {
    {"transitions", &hkbStateMachineTransitionInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateMachine::TransitionInfoArray, m_transitions), 0},
    {"hasEventlessTransitions", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine::TransitionInfoArray, m_hasEventlessTransitions), 0},
    {"hasTimeBoundedTransitions", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine::TransitionInfoArray, m_hasTimeBoundedTransitions), 0},
};

const hkClass hkbStateMachineTransitionInfoArrayClass(
    "hkbStateMachineTransitionInfoArray",
    &hkReferencedObjectClass,
    sizeof(hkbStateMachine::TransitionInfoArray),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbStateMachine_TransitionInfoArrayClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbStateMachine::TransitionInfoArray::staticClass() {
    return hkbStateMachineTransitionInfoArrayClass;
}

static void finishLoadedObjecthkbStateMachineTransitionInfoArray(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbStateMachine::TransitionInfoArray(f);
}

static void cleanupLoadedObjecthkbStateMachineTransitionInfoArray(void *p) {
    static_cast<hkbStateMachine::TransitionInfoArray *>(p)->~TransitionInfoArray();
}

static const void *getVtablehkbStateMachineTransitionInfoArray() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbStateMachine::TransitionInfoArray)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbStateMachine::TransitionInfoArray(f);
    return u.pointer;
}

const hkTypeInfo hkbStateMachineTransitionInfoArrayTypeInfo(
    "hkbStateMachineTransitionInfoArray",
    "!hkbStateMachine::TransitionInfoArray",
    finishLoadedObjecthkbStateMachineTransitionInfoArray,
    cleanupLoadedObjecthkbStateMachineTransitionInfoArray,
    getVtablehkbStateMachineTransitionInfoArray(),
    sizeof(hkbStateMachine::TransitionInfoArray));

static const hkInternalClassMember hkbStateMachine_EventPropertyArrayClass_Members[] = {
    {"events", &hkbEventPropertyClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateMachine::EventPropertyArray, m_events), 0},
};

const hkClass hkbStateMachineEventPropertyArrayClass(
    "hkbStateMachineEventPropertyArray",
    &hkReferencedObjectClass,
    sizeof(hkbStateMachine::EventPropertyArray),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbStateMachine_EventPropertyArrayClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbStateMachine::EventPropertyArray::staticClass() {
    return hkbStateMachineEventPropertyArrayClass;
}

static void finishLoadedObjecthkbStateMachineEventPropertyArray(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbStateMachine::EventPropertyArray(f);
}

static void cleanupLoadedObjecthkbStateMachineEventPropertyArray(void *p) {
    static_cast<hkbStateMachine::EventPropertyArray *>(p)->~EventPropertyArray();
}

static const void *getVtablehkbStateMachineEventPropertyArray() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbStateMachine::EventPropertyArray)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbStateMachine::EventPropertyArray(f);
    return u.pointer;
}

const hkTypeInfo hkbStateMachineEventPropertyArrayTypeInfo(
    "hkbStateMachineEventPropertyArray",
    "!hkbStateMachine::EventPropertyArray",
    finishLoadedObjecthkbStateMachineEventPropertyArray,
    cleanupLoadedObjecthkbStateMachineEventPropertyArray,
    getVtablehkbStateMachineEventPropertyArray(),
    sizeof(hkbStateMachine::EventPropertyArray));

const hkInternalClassMember hkbStateMachine::StateInfo::Members[] = {
    {"listeners", &hkbStateListenerClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbStateMachine::StateInfo, m_listeners), 0},
    {"enterNotifyEvents", &hkbStateMachineEventPropertyArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateMachine::StateInfo, m_enterNotifyEvents), 0},
    {"exitNotifyEvents", &hkbStateMachineEventPropertyArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateMachine::StateInfo, m_exitNotifyEvents), 0},
    {"transitions", &hkbStateMachineTransitionInfoArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateMachine::StateInfo, m_transitions), 0},
    {"generator", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateMachine::StateInfo, m_generator), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::StateInfo, m_name), 0},
    {"stateId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::StateInfo, m_stateId), 0},
    {"probability", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::StateInfo, m_probability), 0},
    {"enable", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::StateInfo, m_enable), 0},
    {"hasEventlessTransitions", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine::StateInfo, m_hasEventlessTransitions), 0},
};

namespace {
struct hkbStateMachineStateInfo_DefaultStruct {
    int s_defaultOffsets[10];
    float m_probability;
    signed char m_enable;
};
const hkbStateMachineStateInfo_DefaultStruct hkbStateMachineStateInfo_Default = {
    {
        -1, -1, -1, -1, -1, -1, -1, HK_OFFSET_OF(hkbStateMachineStateInfo_DefaultStruct, m_probability),
        HK_OFFSET_OF(hkbStateMachineStateInfo_DefaultStruct, m_enable), -1
    },
    1.0f,
    1,
};
}  // namespace

const hkClass hkbStateMachineStateInfoClass(
    "hkbStateMachineStateInfo",
    &hkbBindableClass,
    sizeof(hkbStateMachine::StateInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbStateMachine::StateInfo::Members),
    10,
    &hkbStateMachineStateInfo_Default,
    0,
    0,
    4);

const hkClass &hkbStateMachine::StateInfo::staticClass() {
    return hkbStateMachineStateInfoClass;
}

static void cleanupLoadedObjecthkbStateMachineStateInfo(void *p) {
    static_cast<hkbStateMachine::StateInfo *>(p)->~StateInfo();
}

static const void *getVtablehkbStateMachineStateInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbStateMachine::StateInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbStateMachine::StateInfo(f);
    return u.pointer;
}

static void finishLoadedObjecthkbStateMachineStateInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbStateMachine::StateInfo(f);
}

const hkTypeInfo hkbStateMachineStateInfoTypeInfo(
    "hkbStateMachineStateInfo",
    "!hkbStateMachine::StateInfo",
    finishLoadedObjecthkbStateMachineStateInfo,
    cleanupLoadedObjecthkbStateMachineStateInfo,
    getVtablehkbStateMachineStateInfo(),
    sizeof(hkbStateMachine::StateInfo));

static const hkInternalClassMember hkbStateMachine_NestedStateMachineDataClass_Members[] = {
    {"nestedStateMachine", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine::NestedStateMachineData, m_nestedStateMachine), 0},
    {"eventIdMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine::NestedStateMachineData, m_eventIdMap), 0},
};

const hkClass hkbStateMachineNestedStateMachineDataClass(
    "hkbStateMachineNestedStateMachineData",
    0,
    sizeof(hkbStateMachine::NestedStateMachineData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbStateMachine_NestedStateMachineDataClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbStateMachine::NestedStateMachineData::staticClass() {
    return hkbStateMachineNestedStateMachineDataClass;
}

static void cleanupLoadedObjecthkbStateMachineNestedStateMachineData(void *p) {
    static_cast<hkbStateMachine::NestedStateMachineData *>(p)->~NestedStateMachineData();
}

const hkTypeInfo hkbStateMachineNestedStateMachineDataTypeInfo(
    "hkbStateMachineNestedStateMachineData",
    "!hkbStateMachine::NestedStateMachineData",
    0,
    cleanupLoadedObjecthkbStateMachineNestedStateMachineData,
    0,
    sizeof(hkbStateMachine::NestedStateMachineData));

static const hkInternalClassMember hkbStateMachine_DelayedTransitionInfoClass_Members[] = {
    {"delayedTransition", &hkbStateMachineProspectiveTransitionInfoClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::DelayedTransitionInfo, m_delayedTransition), 0},
    {"timeDelayed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::DelayedTransitionInfo, m_timeDelayed), 0},
    {"isDelayedTransitionReturnToPreviousState", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::DelayedTransitionInfo, m_isDelayedTransitionReturnToPreviousState), 0},
    {"wasInAbutRangeLastFrame", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine::DelayedTransitionInfo, m_wasInAbutRangeLastFrame), 0},
};

const hkClass hkbStateMachineDelayedTransitionInfoClass(
    "hkbStateMachineDelayedTransitionInfo",
    0,
    sizeof(hkbStateMachine::DelayedTransitionInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbStateMachine_DelayedTransitionInfoClass_Members),
    4,
    0,
    0,
    0,
    1);

const hkClass &hkbStateMachine::DelayedTransitionInfo::staticClass() {
    return hkbStateMachineDelayedTransitionInfoClass;
}

static void finishLoadedObjecthkbStateMachineDelayedTransitionInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbStateMachine::DelayedTransitionInfo(f);
}

static void cleanupLoadedObjecthkbStateMachineDelayedTransitionInfo(void *p) {
    static_cast<hkbStateMachine::DelayedTransitionInfo *>(p)->~DelayedTransitionInfo();
}

const hkTypeInfo hkbStateMachineDelayedTransitionInfoTypeInfo(
    "hkbStateMachineDelayedTransitionInfo",
    "!hkbStateMachine::DelayedTransitionInfo",
    finishLoadedObjecthkbStateMachineDelayedTransitionInfo,
    cleanupLoadedObjecthkbStateMachineDelayedTransitionInfo,
    0,
    sizeof(hkbStateMachine::DelayedTransitionInfo));

static const hkInternalClassEnumItem hkbStateMachineStartStateModeEnumItems[] = {
    {0, "START_STATE_MODE_DEFAULT"},
    {1, "START_STATE_MODE_SYNC"},
    {2, "START_STATE_MODE_RANDOM"},
    {3, "START_STATE_MODE_CHOOSER"},
};

static const hkInternalClassEnumItem hkbStateMachineStateMachineSelfTransitionModeEnumItems[] = {
    {0, "SELF_TRANSITION_MODE_NO_TRANSITION"},
    {1, "SELF_TRANSITION_MODE_TRANSITION_TO_START_STATE"},
    {2, "SELF_TRANSITION_MODE_FORCE_TRANSITION_TO_START_STATE"},
};

static const hkInternalClassEnum hkbStateMachineEnums[] = {
    {"StartStateMode", hkbStateMachineStartStateModeEnumItems, 4, 0, 0},
    {"StateMachineSelfTransitionMode", hkbStateMachineStateMachineSelfTransitionModeEnumItems, 3, 0, 0},
};

const hkClassEnum *hkbStateMachineStartStateModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbStateMachineEnums[0]);
const hkClassEnum *hkbStateMachineStateMachineSelfTransitionModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbStateMachineEnums[1]);

static const hkbRoleAttribute hkbStateMachine_eventToSendWhenStateOrTransitionChanges_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbStateMachine_eventToSendWhenStateOrTransitionChanges_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbStateMachine_eventToSendWhenStateOrTransitionChanges_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbStateMachine_eventToSendWhenStateOrTransitionChanges_Attributes = {hkbStateMachine_eventToSendWhenStateOrTransitionChanges_AttributesList, 1};

static const hkbRoleAttribute hkbStateMachine_currentStateId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbStateMachine_currentStateId_hkDescription = {"The id of the current state."};
static const hkInternalCustomAttributes::Attribute hkbStateMachine_currentStateId_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbStateMachine_currentStateId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbStateMachine_currentStateId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbStateMachine_currentStateId_Attributes = {hkbStateMachine_currentStateId_AttributesList, 2};

static const hkDescriptionAttribute hkbStateMachine_selfTransitionMode_hkDescription = {"Whether to transition to the start state during self-transition."};
static const hkInternalCustomAttributes::Attribute hkbStateMachine_selfTransitionMode_AttributesList[] = {
    {"hk.Description", &hkbStateMachine_selfTransitionMode_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbStateMachine_selfTransitionMode_Attributes = {hkbStateMachine_selfTransitionMode_AttributesList, 1};

static const hkbRoleAttribute hkbStateMachine_isActive_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbStateMachine_isActive_hkDescription = {"Whether or not the state machine is active."};
static const hkInternalCustomAttributes::Attribute hkbStateMachine_isActive_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbStateMachine_isActive_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbStateMachine_isActive_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbStateMachine_isActive_Attributes = {hkbStateMachine_isActive_AttributesList, 2};

const hkInternalClassMember hkbStateMachine::Members[] = {
    {"eventToSendWhenStateOrTransitionChanges", &hkbEventClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine, m_eventToSendWhenStateOrTransitionChanges), &hkbStateMachine_eventToSendWhenStateOrTransitionChanges_Attributes},
    {"startStateIdSelector", &hkbCustomIdSelectorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateMachine, m_startStateIdSelector), 0},
    {"startStateId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine, m_startStateId), 0},
    {"returnToPreviousStateEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine, m_returnToPreviousStateEventId), 0},
    {"randomTransitionEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine, m_randomTransitionEventId), 0},
    {"transitionToNextHigherStateEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine, m_transitionToNextHigherStateEventId), 0},
    {"transitionToNextLowerStateEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine, m_transitionToNextLowerStateEventId), 0},
    {"syncVariableIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine, m_syncVariableIndex), 0},
    {"currentStateId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_currentStateId), &hkbStateMachine_currentStateId_Attributes},
    {"wrapAroundStateId", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine, m_wrapAroundStateId), 0},
    {"maxSimultaneousTransitions", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStateMachine, m_maxSimultaneousTransitions), 0},
    {"startStateMode", 0, hkbStateMachineStartStateModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbStateMachine, m_startStateMode), 0},
    {"selfTransitionMode", 0, hkbStateMachineStateMachineSelfTransitionModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbStateMachine, m_selfTransitionMode), &hkbStateMachine_selfTransitionMode_Attributes},
    {"isActive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_isActive), &hkbStateMachine_isActive_Attributes},
    {"states", &hkbStateMachineStateInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbStateMachine, m_states), 0},
    {"wildcardTransitions", &hkbStateMachineTransitionInfoArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbStateMachine, m_wildcardTransitions), 0},
    {"stateIdToIndexMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_stateIdToIndexMap), 0},
    {"activeTransitions", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_activeTransitions), 0},
    {"transitionFlags", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_transitionFlags), 0},
    {"wildcardTransitionFlags", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_wildcardTransitionFlags), 0},
    {"delayedTransitions", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_delayedTransitions), 0},
    {"timeInState", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_timeInState), 0},
    {"lastLocalTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_lastLocalTime), 0},
    {"previousStateId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_previousStateId), 0},
    {"nextStartStateIndexOverride", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_nextStartStateIndexOverride), 0},
    {"stateOrTransitionChanged", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_stateOrTransitionChanged), 0},
    {"echoNextUpdate", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_echoNextUpdate), 0},
    {"hasEventlessWildcardTransitions", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_hasEventlessWildcardTransitions), 0},
    {"sCurrentStateIndexAndEntered", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbStateMachine, m_sCurrentStateIndexAndEntered), 0},
};

namespace {
struct hkbStateMachine_DefaultStruct {
    int s_defaultOffsets[29];
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    signed char m_wrapAroundStateId;
    signed char m_maxSimultaneousTransitions;
    signed char m_selfTransitionMode;
};
const hkbStateMachine_DefaultStruct hkbStateMachine_Default = {
    {
        -1, -1, -1, -1, -1, HK_OFFSET_OF(hkbStateMachine_DefaultStruct, m_transitionToNextHigherStateEventId),
        HK_OFFSET_OF(hkbStateMachine_DefaultStruct, m_transitionToNextLowerStateEventId),
        HK_OFFSET_OF(hkbStateMachine_DefaultStruct, m_syncVariableIndex), -1, HK_OFFSET_OF(hkbStateMachine_DefaultStruct,
        m_wrapAroundStateId), HK_OFFSET_OF(hkbStateMachine_DefaultStruct, m_maxSimultaneousTransitions), -1,
        HK_OFFSET_OF(hkbStateMachine_DefaultStruct, m_selfTransitionMode), -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1
    },
    -1,
    -1,
    -1,
    1,
    32,
    2,
};
}  // namespace

const hkClass hkbStateMachineClass(
    "hkbStateMachine",
    &hkbGeneratorClass,
    sizeof(hkbStateMachine),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbStateMachineEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkbStateMachine::Members),
    29,
    &hkbStateMachine_Default,
    0,
    0,
    5);

const hkClass &hkbStateMachine::staticClass() {
    return hkbStateMachineClass;
}

static void finishLoadedObjecthkbStateMachine(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbStateMachine(f);
}

static void cleanupLoadedObjecthkbStateMachine(void *p) {
    static_cast<hkbStateMachine *>(p)->~hkbStateMachine();
}

static const void *getVtablehkbStateMachine() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbStateMachine)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbStateMachine(f);
    return u.pointer;
}

const hkTypeInfo hkbStateMachineTypeInfo(
    "hkbStateMachine",
    "!hkbStateMachine",
    finishLoadedObjecthkbStateMachine,
    cleanupLoadedObjecthkbStateMachine,
    getVtablehkbStateMachine(),
    sizeof(hkbStateMachine));
