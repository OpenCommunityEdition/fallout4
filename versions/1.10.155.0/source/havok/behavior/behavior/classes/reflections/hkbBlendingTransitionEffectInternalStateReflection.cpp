#include "havok/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffectinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbBlendingTransitionEffectInternalStateClass;
extern const hkClassEnum *hkbTransitionEffectSelfTransitionModeEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbBlendingTransitionEffectInternalStateTypeInfo;

static const hkInternalClassMember hkbBlendingTransitionEffectInternalStateClass_Members[] = {
    {"fromPos", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffectInternalState, m_fromPos), 0},
    {"fromRot", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffectInternalState, m_fromRot), 0},
    {"toPos", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffectInternalState, m_toPos), 0},
    {"toRot", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffectInternalState, m_toRot), 0},
    {"lastPos", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffectInternalState, m_lastPos), 0},
    {"lastRot", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffectInternalState, m_lastRot), 0},
    {"characterPoseAtBeginningOfTransition", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_QSTRANSFORM, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffectInternalState, m_characterPoseAtBeginningOfTransition), 0},
    {"timeRemaining", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffectInternalState, m_timeRemaining), 0},
    {"timeInTransition", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffectInternalState, m_timeInTransition), 0},
    {"toGeneratorSelfTranstitionMode", 0, hkbTransitionEffectSelfTransitionModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffectInternalState, m_toGeneratorSelfTranstitionMode), 0},
    {"initializeCharacterPose", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffectInternalState, m_initializeCharacterPose), 0},
    {"alignThisFrame", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffectInternalState, m_alignThisFrame), 0},
    {"alignmentFinished", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffectInternalState, m_alignmentFinished), 0},
};

const hkClass hkbBlendingTransitionEffectInternalStateClass(
    "hkbBlendingTransitionEffectInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbBlendingTransitionEffectInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBlendingTransitionEffectInternalStateClass_Members),
    13,
    0,
    0,
    0,
    2);

const hkClass &hkbBlendingTransitionEffectInternalState::staticClass() {
    return hkbBlendingTransitionEffectInternalStateClass;
}

static void finishLoadedObjecthkbBlendingTransitionEffectInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBlendingTransitionEffectInternalState(f);
}

static void cleanupLoadedObjecthkbBlendingTransitionEffectInternalState(void *p) {
    static_cast<hkbBlendingTransitionEffectInternalState *>(p)->~hkbBlendingTransitionEffectInternalState();
}

static const void *getVtablehkbBlendingTransitionEffectInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBlendingTransitionEffectInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBlendingTransitionEffectInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbBlendingTransitionEffectInternalStateTypeInfo(
    "hkbBlendingTransitionEffectInternalState",
    "!hkbBlendingTransitionEffectInternalState",
    finishLoadedObjecthkbBlendingTransitionEffectInternalState,
    cleanupLoadedObjecthkbBlendingTransitionEffectInternalState,
    getVtablehkbBlendingTransitionEffectInternalState(),
    sizeof(hkbBlendingTransitionEffectInternalState));
