#include "havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbextrapolatingtransitioneffect.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbExtrapolatingTransitionEffectClass;
extern const hkClass hkbGeneratorSyncInfoClass;
extern const hkClass hkbGeneratorPartitionInfoClass;
extern const hkClass hkbBlendingTransitionEffectClass;
extern const hkTypeInfo hkbExtrapolatingTransitionEffectTypeInfo;

const hkInternalClassMember hkbExtrapolatingTransitionEffect::Members[] = {
    {"fromGeneratorSyncInfo", &hkbGeneratorSyncInfoClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbExtrapolatingTransitionEffect, m_fromGeneratorSyncInfo), 0},
    {"fromGeneratorPartitionInfo", &hkbGeneratorPartitionInfoClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbExtrapolatingTransitionEffect, m_fromGeneratorPartitionInfo), 0},
    {"worldFromModel", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbExtrapolatingTransitionEffect, m_worldFromModel), 0},
    {"motion", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbExtrapolatingTransitionEffect, m_motion), 0},
    {"pose", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbExtrapolatingTransitionEffect, m_pose), 0},
    {"additivePose", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbExtrapolatingTransitionEffect, m_additivePose), 0},
    {"boneWeights", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbExtrapolatingTransitionEffect, m_boneWeights), 0},
    {"toGeneratorDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbExtrapolatingTransitionEffect, m_toGeneratorDuration), 0},
    {"isFromGeneratorActive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbExtrapolatingTransitionEffect, m_isFromGeneratorActive), 0},
    {"gotPose", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbExtrapolatingTransitionEffect, m_gotPose), 0},
    {"gotAdditivePose", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbExtrapolatingTransitionEffect, m_gotAdditivePose), 0},
};

const hkClass hkbExtrapolatingTransitionEffectClass(
    "hkbExtrapolatingTransitionEffect",
    &hkbBlendingTransitionEffectClass,
    sizeof(hkbExtrapolatingTransitionEffect),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbExtrapolatingTransitionEffect::Members),
    11,
    0,
    0,
    0,
    0);

const hkClass &hkbExtrapolatingTransitionEffect::staticClass() {
    return hkbExtrapolatingTransitionEffectClass;
}

static void cleanupLoadedObjecthkbExtrapolatingTransitionEffect(void *p) {
    static_cast<hkbExtrapolatingTransitionEffect *>(p)->~hkbExtrapolatingTransitionEffect();
}

static const void *getVtablehkbExtrapolatingTransitionEffect() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbExtrapolatingTransitionEffect)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbExtrapolatingTransitionEffect(f);
    return u.pointer;
}

static void finishLoadedObjecthkbExtrapolatingTransitionEffect(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbExtrapolatingTransitionEffect(f);
}

const hkTypeInfo hkbExtrapolatingTransitionEffectTypeInfo(
    "hkbExtrapolatingTransitionEffect",
    "!hkbExtrapolatingTransitionEffect",
    finishLoadedObjecthkbExtrapolatingTransitionEffect,
    cleanupLoadedObjecthkbExtrapolatingTransitionEffect,
    getVtablehkbExtrapolatingTransitionEffect(),
    sizeof(hkbExtrapolatingTransitionEffect));
