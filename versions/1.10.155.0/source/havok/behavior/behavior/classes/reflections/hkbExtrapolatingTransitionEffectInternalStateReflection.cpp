#include "havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbextrapolatingtransitioneffectinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbExtrapolatingTransitionEffectInternalStateClass;
extern const hkClass hkbGeneratorSyncInfoClass;
extern const hkClass hkbGeneratorPartitionInfoClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbExtrapolatingTransitionEffectInternalStateTypeInfo;

static const hkInternalClassMember hkbExtrapolatingTransitionEffectInternalStateClass_Members[] = {
    {"fromGeneratorSyncInfo", &hkbGeneratorSyncInfoClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExtrapolatingTransitionEffectInternalState, m_fromGeneratorSyncInfo), 0},
    {"fromGeneratorPartitionInfo", &hkbGeneratorPartitionInfoClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExtrapolatingTransitionEffectInternalState, m_fromGeneratorPartitionInfo), 0},
    {"worldFromModel", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExtrapolatingTransitionEffectInternalState, m_worldFromModel), 0},
    {"motion", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExtrapolatingTransitionEffectInternalState, m_motion), 0},
    {"pose", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_QSTRANSFORM, 0, 0, HK_OFFSET_OF(hkbExtrapolatingTransitionEffectInternalState, m_pose), 0},
    {"additivePose", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_QSTRANSFORM, 0, 0, HK_OFFSET_OF(hkbExtrapolatingTransitionEffectInternalState, m_additivePose), 0},
    {"boneWeights", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkbExtrapolatingTransitionEffectInternalState, m_boneWeights), 0},
    {"toGeneratorDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExtrapolatingTransitionEffectInternalState, m_toGeneratorDuration), 0},
    {"isFromGeneratorActive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExtrapolatingTransitionEffectInternalState, m_isFromGeneratorActive), 0},
    {"gotPose", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExtrapolatingTransitionEffectInternalState, m_gotPose), 0},
    {"gotAdditivePose", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExtrapolatingTransitionEffectInternalState, m_gotAdditivePose), 0},
};

const hkClass hkbExtrapolatingTransitionEffectInternalStateClass(
    "hkbExtrapolatingTransitionEffectInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbExtrapolatingTransitionEffectInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbExtrapolatingTransitionEffectInternalStateClass_Members),
    11,
    0,
    0,
    0,
    1);

const hkClass &hkbExtrapolatingTransitionEffectInternalState::staticClass() {
    return hkbExtrapolatingTransitionEffectInternalStateClass;
}

static void finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbExtrapolatingTransitionEffectInternalState(f);
}

static void cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState(void *p) {
    static_cast<hkbExtrapolatingTransitionEffectInternalState *>(p)->~hkbExtrapolatingTransitionEffectInternalState();
}

static const void *getVtablehkbExtrapolatingTransitionEffectInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbExtrapolatingTransitionEffectInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbExtrapolatingTransitionEffectInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbExtrapolatingTransitionEffectInternalStateTypeInfo(
    "hkbExtrapolatingTransitionEffectInternalState",
    "!hkbExtrapolatingTransitionEffectInternalState",
    finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState,
    cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState,
    getVtablehkbExtrapolatingTransitionEffectInternalState(),
    sizeof(hkbExtrapolatingTransitionEffectInternalState));
