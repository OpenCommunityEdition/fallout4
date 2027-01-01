#include "havok/cloth/cloth/constraint/localrange/hcllocalrangeconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclLocalRangeConstraintSetClass;
extern const hkClass hclLocalRangeConstraintSetLocalConstraintClass;
extern const hkTypeInfo hclLocalRangeConstraintSetLocalConstraintTypeInfo;
extern const hkClassEnum *hclLocalRangeConstraintSetShapeTypeEnum;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclLocalRangeConstraintSetTypeInfo;

static const hkInternalClassMember hclLocalRangeConstraintSet_LocalConstraintClass_Members[] = {
    {"particleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeConstraintSet::LocalConstraint, m_particleIndex), 0},
    {"referenceVertex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeConstraintSet::LocalConstraint, m_referenceVertex), 0},
    {"maximumDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeConstraintSet::LocalConstraint, m_maximumDistance), 0},
    {"maxNormalDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeConstraintSet::LocalConstraint, m_maxNormalDistance), 0},
    {"minNormalDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeConstraintSet::LocalConstraint, m_minNormalDistance), 0},
};

const hkClass hclLocalRangeConstraintSetLocalConstraintClass(
    "hclLocalRangeConstraintSetLocalConstraint",
    0,
    sizeof(hclLocalRangeConstraintSet::LocalConstraint),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclLocalRangeConstraintSet_LocalConstraintClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hclLocalRangeConstraintSet::LocalConstraint::staticClass() {
    return hclLocalRangeConstraintSetLocalConstraintClass;
}

static void cleanupLoadedObjecthclLocalRangeConstraintSetLocalConstraint(void *p) {
    static_cast<hclLocalRangeConstraintSet::LocalConstraint *>(p)->~LocalConstraint();
}

const hkTypeInfo hclLocalRangeConstraintSetLocalConstraintTypeInfo(
    "hclLocalRangeConstraintSetLocalConstraint",
    "!hclLocalRangeConstraintSet::LocalConstraint",
    0,
    cleanupLoadedObjecthclLocalRangeConstraintSetLocalConstraint,
    0,
    sizeof(hclLocalRangeConstraintSet::LocalConstraint));

static const hkInternalClassEnumItem hclLocalRangeConstraintSetShapeTypeEnumItems[] = {
    {0, "SHAPE_SPHERE"},
    {1, "SHAPE_CYLINDER"},
};

static const hkInternalClassEnumItem hclLocalRangeConstraintSetForceUpgrade6EnumItems[] = {
    {0, "HCL_FORCE_UPGRADE6"},
};

static const hkInternalClassEnum hclLocalRangeConstraintSetEnums[] = {
    {"ShapeType", hclLocalRangeConstraintSetShapeTypeEnumItems, 2, 0, 0},
    {"ForceUpgrade6", hclLocalRangeConstraintSetForceUpgrade6EnumItems, 1, 0, 0},
};

const hkClassEnum *hclLocalRangeConstraintSetShapeTypeEnum = reinterpret_cast<const hkClassEnum *>(&hclLocalRangeConstraintSetEnums[0]);
const hkClassEnum *hclLocalRangeConstraintSetForceUpgrade6Enum = reinterpret_cast<const hkClassEnum *>(&hclLocalRangeConstraintSetEnums[1]);

static const hkInternalClassMember hclLocalRangeConstraintSetClass_Members[] = {
    {"localConstraints", &hclLocalRangeConstraintSetLocalConstraintClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclLocalRangeConstraintSet, m_localConstraints), 0},
    {"referenceMeshBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeConstraintSet, m_referenceMeshBufferIdx), 0},
    {"stiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeConstraintSet, m_stiffness), 0},
    {"shapeType", 0, hclLocalRangeConstraintSetShapeTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclLocalRangeConstraintSet, m_shapeType), 0},
    {"applyNormalComponent", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeConstraintSet, m_applyNormalComponent), 0},
};

const hkClass hclLocalRangeConstraintSetClass(
    "hclLocalRangeConstraintSet",
    &hclConstraintSetClass,
    sizeof(hclLocalRangeConstraintSet),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclLocalRangeConstraintSetEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hclLocalRangeConstraintSetClass_Members),
    5,
    0,
    0,
    0,
    3);

const hkClass &hclLocalRangeConstraintSet::staticClass() {
    return hclLocalRangeConstraintSetClass;
}

static void cleanupLoadedObjecthclLocalRangeConstraintSet(void *p) {
    static_cast<hclLocalRangeConstraintSet *>(p)->~hclLocalRangeConstraintSet();
}

static const void *getVtablehclLocalRangeConstraintSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclLocalRangeConstraintSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclLocalRangeConstraintSet(f);
    return u.pointer;
}

static void finishLoadedObjecthclLocalRangeConstraintSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclLocalRangeConstraintSet(f);
}

const hkTypeInfo hclLocalRangeConstraintSetTypeInfo(
    "hclLocalRangeConstraintSet",
    "!hclLocalRangeConstraintSet",
    finishLoadedObjecthclLocalRangeConstraintSet,
    cleanupLoadedObjecthclLocalRangeConstraintSet,
    getVtablehclLocalRangeConstraintSet(),
    sizeof(hclLocalRangeConstraintSet));
