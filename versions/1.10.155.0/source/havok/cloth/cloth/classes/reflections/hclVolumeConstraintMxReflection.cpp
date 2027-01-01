#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraintmx.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclVolumeConstraintMxClass;
extern const hkClass hclVolumeConstraintMxFrameBatchDataClass;
extern const hkClass hclVolumeConstraintMxFrameSingleDataClass;
extern const hkClass hclVolumeConstraintMxApplyBatchDataClass;
extern const hkClass hclVolumeConstraintMxApplySingleDataClass;
extern const hkTypeInfo hclVolumeConstraintMxFrameBatchDataTypeInfo;
extern const hkTypeInfo hclVolumeConstraintMxFrameSingleDataTypeInfo;
extern const hkTypeInfo hclVolumeConstraintMxApplyBatchDataTypeInfo;
extern const hkTypeInfo hclVolumeConstraintMxApplySingleDataTypeInfo;
extern const hkClass hclConstraintSetClass;

extern const hkTypeInfo hclVolumeConstraintMxTypeInfo;

static const hkInternalClassMember hclVolumeConstraintMx_FrameBatchDataClass_Members[] = {
    {"frameVector", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclVolumeConstraintMx::FrameBatchData, m_frameVector), 0},
    {"particleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclVolumeConstraintMx::FrameBatchData, m_particleIndex), 0},
    {"weight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclVolumeConstraintMx::FrameBatchData, m_weight), 0},
};

const hkClass hclVolumeConstraintMxFrameBatchDataClass(
    "hclVolumeConstraintMxFrameBatchData",
    0,
    sizeof(hclVolumeConstraintMx::FrameBatchData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclVolumeConstraintMx_FrameBatchDataClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclVolumeConstraintMx::FrameBatchData::staticClass() {
    return hclVolumeConstraintMxFrameBatchDataClass;
}

static void cleanupLoadedObjecthclVolumeConstraintMxFrameBatchData(void *p) {
    static_cast<hclVolumeConstraintMx::FrameBatchData *>(p)->~FrameBatchData();
}

const hkTypeInfo hclVolumeConstraintMxFrameBatchDataTypeInfo(
    "hclVolumeConstraintMxFrameBatchData",
    "!hclVolumeConstraintMx::FrameBatchData",
    0,
    cleanupLoadedObjecthclVolumeConstraintMxFrameBatchData,
    0,
    sizeof(hclVolumeConstraintMx::FrameBatchData));

static const hkInternalClassMember hclVolumeConstraintMx_FrameSingleDataClass_Members[] = {
    {"frameVector", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraintMx::FrameSingleData, m_frameVector), 0},
    {"particleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraintMx::FrameSingleData, m_particleIndex), 0},
    {"weight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraintMx::FrameSingleData, m_weight), 0},
};

const hkClass hclVolumeConstraintMxFrameSingleDataClass(
    "hclVolumeConstraintMxFrameSingleData",
    0,
    sizeof(hclVolumeConstraintMx::FrameSingleData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclVolumeConstraintMx_FrameSingleDataClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclVolumeConstraintMx::FrameSingleData::staticClass() {
    return hclVolumeConstraintMxFrameSingleDataClass;
}

static void cleanupLoadedObjecthclVolumeConstraintMxFrameSingleData(void *p) {
    static_cast<hclVolumeConstraintMx::FrameSingleData *>(p)->~FrameSingleData();
}

const hkTypeInfo hclVolumeConstraintMxFrameSingleDataTypeInfo(
    "hclVolumeConstraintMxFrameSingleData",
    "!hclVolumeConstraintMx::FrameSingleData",
    0,
    cleanupLoadedObjecthclVolumeConstraintMxFrameSingleData,
    0,
    sizeof(hclVolumeConstraintMx::FrameSingleData));

static const hkInternalClassMember hclVolumeConstraintMx_ApplyBatchDataClass_Members[] = {
    {"frameVector", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclVolumeConstraintMx::ApplyBatchData, m_frameVector), 0},
    {"particleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclVolumeConstraintMx::ApplyBatchData, m_particleIndex), 0},
    {"stiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclVolumeConstraintMx::ApplyBatchData, m_stiffness), 0},
};

const hkClass hclVolumeConstraintMxApplyBatchDataClass(
    "hclVolumeConstraintMxApplyBatchData",
    0,
    sizeof(hclVolumeConstraintMx::ApplyBatchData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclVolumeConstraintMx_ApplyBatchDataClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclVolumeConstraintMx::ApplyBatchData::staticClass() {
    return hclVolumeConstraintMxApplyBatchDataClass;
}

static void cleanupLoadedObjecthclVolumeConstraintMxApplyBatchData(void *p) {
    static_cast<hclVolumeConstraintMx::ApplyBatchData *>(p)->~ApplyBatchData();
}

const hkTypeInfo hclVolumeConstraintMxApplyBatchDataTypeInfo(
    "hclVolumeConstraintMxApplyBatchData",
    "!hclVolumeConstraintMx::ApplyBatchData",
    0,
    cleanupLoadedObjecthclVolumeConstraintMxApplyBatchData,
    0,
    sizeof(hclVolumeConstraintMx::ApplyBatchData));

static const hkInternalClassMember hclVolumeConstraintMx_ApplySingleDataClass_Members[] = {
    {"frameVector", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraintMx::ApplySingleData, m_frameVector), 0},
    {"particleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraintMx::ApplySingleData, m_particleIndex), 0},
    {"stiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraintMx::ApplySingleData, m_stiffness), 0},
};

const hkClass hclVolumeConstraintMxApplySingleDataClass(
    "hclVolumeConstraintMxApplySingleData",
    0,
    sizeof(hclVolumeConstraintMx::ApplySingleData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclVolumeConstraintMx_ApplySingleDataClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclVolumeConstraintMx::ApplySingleData::staticClass() {
    return hclVolumeConstraintMxApplySingleDataClass;
}

static void cleanupLoadedObjecthclVolumeConstraintMxApplySingleData(void *p) {
    static_cast<hclVolumeConstraintMx::ApplySingleData *>(p)->~ApplySingleData();
}

const hkTypeInfo hclVolumeConstraintMxApplySingleDataTypeInfo(
    "hclVolumeConstraintMxApplySingleData",
    "!hclVolumeConstraintMx::ApplySingleData",
    0,
    cleanupLoadedObjecthclVolumeConstraintMxApplySingleData,
    0,
    sizeof(hclVolumeConstraintMx::ApplySingleData));

static const hkInternalClassMember hclVolumeConstraintMxClass_Members[] = {
    {"frameBatchDatas", &hclVolumeConstraintMxFrameBatchDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclVolumeConstraintMx, m_frameBatchDatas), 0},
    {"frameSingleDatas", &hclVolumeConstraintMxFrameSingleDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclVolumeConstraintMx, m_frameSingleDatas), 0},
    {"applyBatchDatas", &hclVolumeConstraintMxApplyBatchDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclVolumeConstraintMx, m_applyBatchDatas), 0},
    {"applySingleDatas", &hclVolumeConstraintMxApplySingleDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclVolumeConstraintMx, m_applySingleDatas), 0},
};

const hkClass hclVolumeConstraintMxClass(
    "hclVolumeConstraintMx",
    &hclConstraintSetClass,
    sizeof(hclVolumeConstraintMx),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclVolumeConstraintMxClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclVolumeConstraintMx::staticClass() {
    return hclVolumeConstraintMxClass;
}

static void cleanupLoadedObjecthclVolumeConstraintMx(void *p) {
    static_cast<hclVolumeConstraintMx *>(p)->~hclVolumeConstraintMx();
}


