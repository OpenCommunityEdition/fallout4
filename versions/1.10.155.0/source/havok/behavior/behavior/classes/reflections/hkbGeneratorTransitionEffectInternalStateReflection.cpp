#include "havok/behavior/behavior/transitioneffect/generator/hkbgeneratortransitioneffectinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbGeneratorTransitionEffectInternalStateClass;
extern const hkClassEnum *hkbGeneratorTransitionEffectToGeneratorStateEnum;
extern const hkClassEnum *hkbTransitionEffectSelfTransitionModeEnum;
extern const hkClassEnum *hkbGeneratorTransitionEffectStageEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbGeneratorTransitionEffectInternalStateTypeInfo;

static const hkInternalClassMember hkbGeneratorTransitionEffectInternalStateClass_Members[] = {
    {"timeInTransition", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorTransitionEffectInternalState, m_timeInTransition), 0},
    {"duration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorTransitionEffectInternalState, m_duration), 0},
    {"effectiveBlendInDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorTransitionEffectInternalState, m_effectiveBlendInDuration), 0},
    {"effectiveBlendOutDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorTransitionEffectInternalState, m_effectiveBlendOutDuration), 0},
    {"toGeneratorState", 0, hkbGeneratorTransitionEffectToGeneratorStateEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbGeneratorTransitionEffectInternalState, m_toGeneratorState), 0},
    {"echoTransitionGenerator", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorTransitionEffectInternalState, m_echoTransitionGenerator), 0},
    {"toGeneratorSelfTransitionMode", 0, hkbTransitionEffectSelfTransitionModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbGeneratorTransitionEffectInternalState, m_toGeneratorSelfTransitionMode), 0},
    {"justActivated", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorTransitionEffectInternalState, m_justActivated), 0},
    {"updateActiveNodes", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorTransitionEffectInternalState, m_updateActiveNodes), 0},
    {"stage", 0, hkbGeneratorTransitionEffectStageEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbGeneratorTransitionEffectInternalState, m_stage), 0},
};

const hkClass hkbGeneratorTransitionEffectInternalStateClass(
    "hkbGeneratorTransitionEffectInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbGeneratorTransitionEffectInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbGeneratorTransitionEffectInternalStateClass_Members),
    10,
    0,
    0,
    0,
    1);

const hkClass &hkbGeneratorTransitionEffectInternalState::staticClass() {
    return hkbGeneratorTransitionEffectInternalStateClass;
}

static void finishLoadedObjecthkbGeneratorTransitionEffectInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbGeneratorTransitionEffectInternalState(f);
}

static void cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState(void *p) {
    static_cast<hkbGeneratorTransitionEffectInternalState *>(p)->~hkbGeneratorTransitionEffectInternalState();
}

static const void *getVtablehkbGeneratorTransitionEffectInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbGeneratorTransitionEffectInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbGeneratorTransitionEffectInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbGeneratorTransitionEffectInternalStateTypeInfo(
    "hkbGeneratorTransitionEffectInternalState",
    "!hkbGeneratorTransitionEffectInternalState",
    finishLoadedObjecthkbGeneratorTransitionEffectInternalState,
    cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState,
    getVtablehkbGeneratorTransitionEffectInternalState(),
    sizeof(hkbGeneratorTransitionEffectInternalState));
