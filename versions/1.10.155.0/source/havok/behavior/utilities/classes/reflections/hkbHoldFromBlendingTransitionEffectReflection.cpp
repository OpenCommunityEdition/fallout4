#include "havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbholdfromblendingtransitioneffect.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbHoldFromBlendingTransitionEffectClass;
extern const hkClass hkbBlendingTransitionEffectClass;
extern const hkTypeInfo hkbHoldFromBlendingTransitionEffectTypeInfo;

const hkInternalClassMember hkbHoldFromBlendingTransitionEffect::Members[] = {
    {"heldFromPose", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbHoldFromBlendingTransitionEffect, m_heldFromPose), 0},
    {"heldFromPoseSize", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbHoldFromBlendingTransitionEffect, m_heldFromPoseSize), 0},
    {"heldWorldFromModel", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbHoldFromBlendingTransitionEffect, m_heldWorldFromModel), 0},
    {"heldFromSkeleton", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbHoldFromBlendingTransitionEffect, m_heldFromSkeleton), 0},
};

namespace {
struct hkbHoldFromBlendingTransitionEffect_DefaultStruct {
    int s_defaultOffsets[4];
};
const hkbHoldFromBlendingTransitionEffect_DefaultStruct hkbHoldFromBlendingTransitionEffect_Default = {
    {-2, -2, -1, -2},
};
}  // namespace

const hkClass hkbHoldFromBlendingTransitionEffectClass(
    "hkbHoldFromBlendingTransitionEffect",
    &hkbBlendingTransitionEffectClass,
    sizeof(hkbHoldFromBlendingTransitionEffect),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbHoldFromBlendingTransitionEffect::Members),
    4,
    &hkbHoldFromBlendingTransitionEffect_Default,
    0,
    0,
    0);

const hkClass &hkbHoldFromBlendingTransitionEffect::staticClass() {
    return hkbHoldFromBlendingTransitionEffectClass;
}

static void finishLoadedObjecthkbHoldFromBlendingTransitionEffect(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbHoldFromBlendingTransitionEffect(f);
}

static void cleanupLoadedObjecthkbHoldFromBlendingTransitionEffect(void *p) {
    static_cast<hkbHoldFromBlendingTransitionEffect *>(p)->~hkbHoldFromBlendingTransitionEffect();
}

static const void *getVtablehkbHoldFromBlendingTransitionEffect() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbHoldFromBlendingTransitionEffect)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbHoldFromBlendingTransitionEffect(f);
    return u.pointer;
}

const hkTypeInfo hkbHoldFromBlendingTransitionEffectTypeInfo(
    "hkbHoldFromBlendingTransitionEffect",
    "!hkbHoldFromBlendingTransitionEffect",
    finishLoadedObjecthkbHoldFromBlendingTransitionEffect,
    cleanupLoadedObjecthkbHoldFromBlendingTransitionEffect,
    getVtablehkbHoldFromBlendingTransitionEffect(),
    sizeof(hkbHoldFromBlendingTransitionEffect));
