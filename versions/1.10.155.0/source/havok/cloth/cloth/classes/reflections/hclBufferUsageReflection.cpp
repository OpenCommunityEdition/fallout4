#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"

extern const hkClass hclBufferUsageClass;
extern const hkTypeInfo hclBufferUsageTypeInfo;

static const hkInternalClassEnumItem hclBufferUsageComponentEnumItems[] = {
    {0, "COMPONENT_POSITION"},
    {1, "COMPONENT_NORMAL"},
    {2, "COMPONENT_TANGENT"},
    {3, "COMPONENT_BITANGENT"},
};

static const hkInternalClassEnumItem hclBufferUsageInternalFlagsEnumItems[] = {
    {0, "USAGE_NONE"},
    {1, "USAGE_READ"},
    {2, "USAGE_WRITE"},
    {4, "USAGE_FULL_WRITE"},
    {8, "USAGE_READ_BEFORE_WRITE"},
};

static const hkInternalClassEnum hclBufferUsageEnums[] = {
    {"Component", hclBufferUsageComponentEnumItems, 4, 0, 0},
    {"InternalFlags", hclBufferUsageInternalFlagsEnumItems, 5, 0, 0},
};

const hkClassEnum *hclBufferUsageComponentEnum = reinterpret_cast<const hkClassEnum *>(&hclBufferUsageEnums[0]);
const hkClassEnum *hclBufferUsageInternalFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hclBufferUsageEnums[1]);

static const hkInternalClassMember hclBufferUsageClass_Members[] = {
    {"perComponentFlags", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hclBufferUsage, m_perComponentFlags), 0},
    {"trianglesRead", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBufferUsage, m_trianglesRead), 0},
};

const hkClass hclBufferUsageClass(
    "hclBufferUsage",
    0,
    sizeof(hclBufferUsage),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclBufferUsageEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hclBufferUsageClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclBufferUsage::staticClass() {
    return hclBufferUsageClass;
}

static void cleanupLoadedObjecthclBufferUsage(void *p) {
    static_cast<hclBufferUsage *>(p)->~hclBufferUsage();
}

const hkTypeInfo hclBufferUsageTypeInfo(
    "hclBufferUsage",
    "!hclBufferUsage",
    0,
    cleanupLoadedObjecthclBufferUsage,
    0,
    sizeof(hclBufferUsage));
