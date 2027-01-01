#include "havok/cloth/cloth/constraint/antipinch/hclantipinchconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclAntiPinchConstraintSetClass;
extern const hkClass hclAntiPinchConstraintSetPerParticleClass;
extern const hkTypeInfo hclAntiPinchConstraintSetPerParticleTypeInfo;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclAntiPinchConstraintSetTypeInfo;

static const hkInternalClassMember hclAntiPinchConstraintSet_PerParticleClass_Members[] = {
    {"particleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclAntiPinchConstraintSet::PerParticle, m_particleIndex), 0},
    {"referenceVertex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclAntiPinchConstraintSet::PerParticle, m_referenceVertex), 0},
};

const hkClass hclAntiPinchConstraintSetPerParticleClass(
    "hclAntiPinchConstraintSetPerParticle",
    0,
    sizeof(hclAntiPinchConstraintSet::PerParticle),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclAntiPinchConstraintSet_PerParticleClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclAntiPinchConstraintSet::PerParticle::staticClass() {
    return hclAntiPinchConstraintSetPerParticleClass;
}

static void cleanupLoadedObjecthclAntiPinchConstraintSetPerParticle(void *p) {
    static_cast<hclAntiPinchConstraintSet::PerParticle *>(p)->~PerParticle();
}

const hkTypeInfo hclAntiPinchConstraintSetPerParticleTypeInfo(
    "hclAntiPinchConstraintSetPerParticle",
    "!hclAntiPinchConstraintSet::PerParticle",
    0,
    cleanupLoadedObjecthclAntiPinchConstraintSetPerParticle,
    0,
    sizeof(hclAntiPinchConstraintSet::PerParticle));

static const hkInternalClassMember hclAntiPinchConstraintSetClass_Members[] = {
    {"perParticleData", &hclAntiPinchConstraintSetPerParticleClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclAntiPinchConstraintSet, m_perParticleData), 0},
    {"toAnimPeriod", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclAntiPinchConstraintSet, m_toAnimPeriod), 0},
    {"toSimPeriod", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclAntiPinchConstraintSet, m_toSimPeriod), 0},
    {"toSimMaxDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclAntiPinchConstraintSet, m_toSimMaxDistance), 0},
    {"referenceMeshBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclAntiPinchConstraintSet, m_referenceMeshBufferIdx), 0},
};

const hkClass hclAntiPinchConstraintSetClass(
    "hclAntiPinchConstraintSet",
    &hclConstraintSetClass,
    sizeof(hclAntiPinchConstraintSet),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclAntiPinchConstraintSetClass_Members),
    5,
    0,
    0,
    0,
    1);

const hkClass &hclAntiPinchConstraintSet::staticClass() {
    return hclAntiPinchConstraintSetClass;
}

static void cleanupLoadedObjecthclAntiPinchConstraintSet(void *p) {
    static_cast<hclAntiPinchConstraintSet *>(p)->~hclAntiPinchConstraintSet();
}

static const void *getVtablehclAntiPinchConstraintSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclAntiPinchConstraintSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclAntiPinchConstraintSet(f);
    return u.pointer;
}

static void finishLoadedObjecthclAntiPinchConstraintSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclAntiPinchConstraintSet(f);
}

const hkTypeInfo hclAntiPinchConstraintSetTypeInfo(
    "hclAntiPinchConstraintSet",
    "!hclAntiPinchConstraintSet",
    finishLoadedObjecthclAntiPinchConstraintSet,
    cleanupLoadedObjecthclAntiPinchConstraintSet,
    getVtablehclAntiPinchConstraintSet(),
    sizeof(hclAntiPinchConstraintSet));
