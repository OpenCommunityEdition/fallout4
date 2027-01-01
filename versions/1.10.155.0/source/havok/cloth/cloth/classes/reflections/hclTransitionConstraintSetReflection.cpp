#include "havok/cloth/cloth/constraint/transition/hcltransitionconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclTransitionConstraintSetClass;
extern const hkClass hclTransitionConstraintSetPerParticleClass;
extern const hkTypeInfo hclTransitionConstraintSetPerParticleTypeInfo;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclTransitionConstraintSetTypeInfo;

static const hkInternalClassMember hclTransitionConstraintSet_PerParticleClass_Members[] = {
    {"particleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionConstraintSet::PerParticle, m_particleIndex), 0},
    {"referenceVertex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionConstraintSet::PerParticle, m_referenceVertex), 0},
    {"toAnimDelay", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionConstraintSet::PerParticle, m_toAnimDelay), 0},
    {"toSimDelay", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionConstraintSet::PerParticle, m_toSimDelay), 0},
    {"toSimMaxDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionConstraintSet::PerParticle, m_toSimMaxDistance), 0},
};

const hkClass hclTransitionConstraintSetPerParticleClass(
    "hclTransitionConstraintSetPerParticle",
    0,
    sizeof(hclTransitionConstraintSet::PerParticle),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclTransitionConstraintSet_PerParticleClass_Members),
    5,
    0,
    0,
    0,
    1);

const hkClass &hclTransitionConstraintSet::PerParticle::staticClass() {
    return hclTransitionConstraintSetPerParticleClass;
}

static void cleanupLoadedObjecthclTransitionConstraintSetPerParticle(void *p) {
    static_cast<hclTransitionConstraintSet::PerParticle *>(p)->~PerParticle();
}

const hkTypeInfo hclTransitionConstraintSetPerParticleTypeInfo(
    "hclTransitionConstraintSetPerParticle",
    "!hclTransitionConstraintSet::PerParticle",
    0,
    cleanupLoadedObjecthclTransitionConstraintSetPerParticle,
    0,
    sizeof(hclTransitionConstraintSet::PerParticle));

static const hkInternalClassMember hclTransitionConstraintSetClass_Members[] = {
    {"perParticleData", &hclTransitionConstraintSetPerParticleClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclTransitionConstraintSet, m_perParticleData), 0},
    {"toAnimPeriod", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionConstraintSet, m_toAnimPeriod), 0},
    {"toAnimPlusDelayPeriod", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionConstraintSet, m_toAnimPlusDelayPeriod), 0},
    {"toSimPeriod", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionConstraintSet, m_toSimPeriod), 0},
    {"toSimPlusDelayPeriod", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionConstraintSet, m_toSimPlusDelayPeriod), 0},
    {"referenceMeshBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionConstraintSet, m_referenceMeshBufferIdx), 0},
};

const hkClass hclTransitionConstraintSetClass(
    "hclTransitionConstraintSet",
    &hclConstraintSetClass,
    sizeof(hclTransitionConstraintSet),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclTransitionConstraintSetClass_Members),
    6,
    0,
    0,
    0,
    1);

const hkClass &hclTransitionConstraintSet::staticClass() {
    return hclTransitionConstraintSetClass;
}

static void cleanupLoadedObjecthclTransitionConstraintSet(void *p) {
    static_cast<hclTransitionConstraintSet *>(p)->~hclTransitionConstraintSet();
}

static const void *getVtablehclTransitionConstraintSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclTransitionConstraintSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclTransitionConstraintSet(f);
    return u.pointer;
}

static void finishLoadedObjecthclTransitionConstraintSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclTransitionConstraintSet(f);
}

const hkTypeInfo hclTransitionConstraintSetTypeInfo(
    "hclTransitionConstraintSet",
    "!hclTransitionConstraintSet",
    finishLoadedObjecthclTransitionConstraintSet,
    cleanupLoadedObjecthclTransitionConstraintSet,
    getVtablehclTransitionConstraintSet(),
    sizeof(hclTransitionConstraintSet));
