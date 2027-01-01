#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraint.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclVolumeConstraintClass;
extern const hkClass hclVolumeConstraintFrameDataClass;
extern const hkClass hclVolumeConstraintApplyDataClass;
extern const hkTypeInfo hclVolumeConstraintFrameDataTypeInfo;
extern const hkTypeInfo hclVolumeConstraintApplyDataTypeInfo;
extern const hkClass hclConstraintSetClass;
extern const hkTypeInfo hclVolumeConstraintTypeInfo;

static const hkInternalClassMember hclVolumeConstraint_FrameDataClass_Members[] = {
    {"frameVector", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraint::FrameData, m_frameVector), 0},
    {"particleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraint::FrameData, m_particleIndex), 0},
    {"weight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraint::FrameData, m_weight), 0},
};

const hkClass hclVolumeConstraintFrameDataClass(
    "hclVolumeConstraintFrameData",
    0,
    sizeof(hclVolumeConstraint::FrameData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclVolumeConstraint_FrameDataClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclVolumeConstraint::FrameData::staticClass() {
    return hclVolumeConstraintFrameDataClass;
}

static void cleanupLoadedObjecthclVolumeConstraintFrameData(void *p) {
    static_cast<hclVolumeConstraint::FrameData *>(p)->~FrameData();
}

const hkTypeInfo hclVolumeConstraintFrameDataTypeInfo(
    "hclVolumeConstraintFrameData",
    "!hclVolumeConstraint::FrameData",
    0,
    cleanupLoadedObjecthclVolumeConstraintFrameData,
    0,
    sizeof(hclVolumeConstraint::FrameData));

static const hkInternalClassMember hclVolumeConstraint_ApplyDataClass_Members[] = {
    {"frameVector", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraint::ApplyData, m_frameVector), 0},
    {"particleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraint::ApplyData, m_particleIndex), 0},
    {"stiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraint::ApplyData, m_stiffness), 0},
};

const hkClass hclVolumeConstraintApplyDataClass(
    "hclVolumeConstraintApplyData",
    0,
    sizeof(hclVolumeConstraint::ApplyData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclVolumeConstraint_ApplyDataClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclVolumeConstraint::ApplyData::staticClass() {
    return hclVolumeConstraintApplyDataClass;
}

static void cleanupLoadedObjecthclVolumeConstraintApplyData(void *p) {
    static_cast<hclVolumeConstraint::ApplyData *>(p)->~ApplyData();
}

const hkTypeInfo hclVolumeConstraintApplyDataTypeInfo(
    "hclVolumeConstraintApplyData",
    "!hclVolumeConstraint::ApplyData",
    0,
    cleanupLoadedObjecthclVolumeConstraintApplyData,
    0,
    sizeof(hclVolumeConstraint::ApplyData));

static const hkInternalClassMember hclVolumeConstraintClass_Members[] = {
    {"frameDatas", &hclVolumeConstraintFrameDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclVolumeConstraint, m_frameDatas), 0},
    {"applyDatas", &hclVolumeConstraintApplyDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclVolumeConstraint, m_applyDatas), 0},
};

const hkClass hclVolumeConstraintClass(
    "hclVolumeConstraint",
    &hclConstraintSetClass,
    sizeof(hclVolumeConstraint),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclVolumeConstraintClass_Members),
    2,
    0,
    0,
    0,
    2);

const hkClass &hclVolumeConstraint::staticClass() {
    return hclVolumeConstraintClass;
}

static void cleanupLoadedObjecthclVolumeConstraint(void *p) {
    static_cast<hclVolumeConstraint *>(p)->~hclVolumeConstraint();
}

static const void *getVtablehclVolumeConstraint() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclVolumeConstraint)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclVolumeConstraint(f);
    return u.pointer;
}

static void finishLoadedObjecthclVolumeConstraint(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclVolumeConstraint(f);
}

const hkTypeInfo hclVolumeConstraintTypeInfo(
    "hclVolumeConstraint",
    "!hclVolumeConstraint",
    finishLoadedObjecthclVolumeConstraint,
    cleanupLoadedObjecthclVolumeConstraint,
    getVtablehclVolumeConstraint(),
    sizeof(hclVolumeConstraint));
