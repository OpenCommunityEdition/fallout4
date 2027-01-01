#include "havok/cloth/cloth/constraint/boneplanes/hclboneplanesconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBonePlanesConstraintSetClass;
extern const hkClass hclBonePlanesConstraintSetBonePlaneClass;
extern const hkTypeInfo hclBonePlanesConstraintSetBonePlaneTypeInfo;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclBonePlanesConstraintSetTypeInfo;

static const hkInternalClassMember hclBonePlanesConstraintSet_BonePlaneClass_Members[] = {
    {"planeEquationBone", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesConstraintSet::BonePlane, m_planeEquationBone), 0},
    {"particleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesConstraintSet::BonePlane, m_particleIndex), 0},
    {"transformIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesConstraintSet::BonePlane, m_transformIndex), 0},
    {"stiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesConstraintSet::BonePlane, m_stiffness), 0},
};

const hkClass hclBonePlanesConstraintSetBonePlaneClass(
    "hclBonePlanesConstraintSetBonePlane",
    0,
    sizeof(hclBonePlanesConstraintSet::BonePlane),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBonePlanesConstraintSet_BonePlaneClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclBonePlanesConstraintSet::BonePlane::staticClass() {
    return hclBonePlanesConstraintSetBonePlaneClass;
}

static void cleanupLoadedObjecthclBonePlanesConstraintSetBonePlane(void *p) {
    static_cast<hclBonePlanesConstraintSet::BonePlane *>(p)->~BonePlane();
}

const hkTypeInfo hclBonePlanesConstraintSetBonePlaneTypeInfo(
    "hclBonePlanesConstraintSetBonePlane",
    "!hclBonePlanesConstraintSet::BonePlane",
    0,
    cleanupLoadedObjecthclBonePlanesConstraintSetBonePlane,
    0,
    sizeof(hclBonePlanesConstraintSet::BonePlane));

static const hkInternalClassMember hclBonePlanesConstraintSetClass_Members[] = {
    {"bonePlanes", &hclBonePlanesConstraintSetBonePlaneClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBonePlanesConstraintSet, m_bonePlanes), 0},
    {"transformSetIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesConstraintSet, m_transformSetIndex), 0},
};

const hkClass hclBonePlanesConstraintSetClass(
    "hclBonePlanesConstraintSet",
    &hclConstraintSetClass,
    sizeof(hclBonePlanesConstraintSet),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBonePlanesConstraintSetClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclBonePlanesConstraintSet::staticClass() {
    return hclBonePlanesConstraintSetClass;
}

static void cleanupLoadedObjecthclBonePlanesConstraintSet(void *p) {
    static_cast<hclBonePlanesConstraintSet *>(p)->~hclBonePlanesConstraintSet();
}

static const void *getVtablehclBonePlanesConstraintSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclBonePlanesConstraintSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclBonePlanesConstraintSet(f);
    return u.pointer;
}

static void finishLoadedObjecthclBonePlanesConstraintSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBonePlanesConstraintSet(f);
}

const hkTypeInfo hclBonePlanesConstraintSetTypeInfo(
    "hclBonePlanesConstraintSet",
    "!hclBonePlanesConstraintSet",
    finishLoadedObjecthclBonePlanesConstraintSet,
    cleanupLoadedObjecthclBonePlanesConstraintSet,
    getVtablehclBonePlanesConstraintSet(),
    sizeof(hclBonePlanesConstraintSet));
