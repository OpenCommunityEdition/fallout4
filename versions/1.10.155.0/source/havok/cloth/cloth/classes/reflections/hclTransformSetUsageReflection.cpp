#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/transformset/usage/hcltransformsetusage.h"

extern const hkClass hclTransformSetUsageClass;
extern const hkClass hclTransformSetUsageTransformTrackerClass;
extern const hkClass hkBitFieldClass;
extern const hkTypeInfo hclTransformSetUsageTransformTrackerTypeInfo;
extern const hkTypeInfo hclTransformSetUsageTypeInfo;

static const hkInternalClassMember hclTransformSetUsage_TransformTrackerClass_Members[] = {
    {"read", &hkBitFieldClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransformSetUsage::TransformTracker, m_read), 0},
    {"readBeforeWrite", &hkBitFieldClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransformSetUsage::TransformTracker, m_readBeforeWrite), 0},
    {"written", &hkBitFieldClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransformSetUsage::TransformTracker, m_written), 0},
};

const hkClass hclTransformSetUsageTransformTrackerClass(
    "hclTransformSetUsageTransformTracker",
    0,
    sizeof(hclTransformSetUsage::TransformTracker),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclTransformSetUsage_TransformTrackerClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclTransformSetUsage::TransformTracker::staticClass() {
    return hclTransformSetUsageTransformTrackerClass;
}

static void finishLoadedObjecthclTransformSetUsageTransformTracker(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclTransformSetUsage::TransformTracker(f);
}

static void cleanupLoadedObjecthclTransformSetUsageTransformTracker(void *p) {
    static_cast<hclTransformSetUsage::TransformTracker *>(p)->~TransformTracker();
}

const hkTypeInfo hclTransformSetUsageTransformTrackerTypeInfo(
    "hclTransformSetUsageTransformTracker",
    "!hclTransformSetUsage::TransformTracker",
    finishLoadedObjecthclTransformSetUsageTransformTracker,
    cleanupLoadedObjecthclTransformSetUsageTransformTracker,
    0,
    sizeof(hclTransformSetUsage::TransformTracker));

static const hkInternalClassEnumItem hclTransformSetUsageComponentEnumItems[] = {
    {0, "COMPONENT_TRANSFORM"},
    {1, "COMPONENT_INVTRANSPOSE"},
    {2, "NUM_COMPONENTS"},
};

static const hkInternalClassEnumItem hclTransformSetUsageInternalFlagsEnumItems[] = {
    {0, "USAGE_NONE"},
    {1, "USAGE_READ"},
    {2, "USAGE_WRITE"},
    {4, "USAGE_FULL_WRITE"},
    {8, "USAGE_READ_BEFORE_WRITE"},
};

static const hkInternalClassEnum hclTransformSetUsageEnums[] = {
    {"Component", hclTransformSetUsageComponentEnumItems, 3, 0, 0},
    {"InternalFlags", hclTransformSetUsageInternalFlagsEnumItems, 5, 0, 0},
};

const hkClassEnum *hclTransformSetUsageComponentEnum = reinterpret_cast<const hkClassEnum *>(&hclTransformSetUsageEnums[0]);
const hkClassEnum *hclTransformSetUsageInternalFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hclTransformSetUsageEnums[1]);

static const hkInternalClassMember hclTransformSetUsageClass_Members[] = {
    {"perComponentFlags", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 2, 0, HK_OFFSET_OF(hclTransformSetUsage, m_perComponentFlags), 0},
    {"perComponentTransformTrackers", &hclTransformSetUsageTransformTrackerClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclTransformSetUsage, m_perComponentTransformTrackers), 0},
};

const hkClass hclTransformSetUsageClass(
    "hclTransformSetUsage",
    0,
    sizeof(hclTransformSetUsage),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclTransformSetUsageEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hclTransformSetUsageClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclTransformSetUsage::staticClass() {
    return hclTransformSetUsageClass;
}

static void finishLoadedObjecthclTransformSetUsage(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclTransformSetUsage(f);
}

static void cleanupLoadedObjecthclTransformSetUsage(void *p) {
    static_cast<hclTransformSetUsage *>(p)->~hclTransformSetUsage();
}

const hkTypeInfo hclTransformSetUsageTypeInfo(
    "hclTransformSetUsage",
    "!hclTransformSetUsage",
    finishLoadedObjecthclTransformSetUsage,
    cleanupLoadedObjecthclTransformSetUsage,
    0,
    sizeof(hclTransformSetUsage));
