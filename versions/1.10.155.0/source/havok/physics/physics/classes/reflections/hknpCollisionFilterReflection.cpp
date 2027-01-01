#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics/physics/collide/filter/hknpcollisionfilter.h"

extern const hkClass hknpCollisionFilterClass;
extern const hkClassEnum *hknpCollisionFilterTypeEnum;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hknpCollisionFilterTypeEnumItems[] = {
    {0, "TYPE_UNKNOWN"},
    {1, "TYPE_CONSTRAINT"},
    {2, "TYPE_GROUP"},
    {3, "TYPE_PAIR"},
    {4, "TYPE_USER"},
};

static const hkInternalClassEnum hknpCollisionFilterEnums[] = {
    {"Type", hknpCollisionFilterTypeEnumItems, 5, 0, 0},
};

const hkClassEnum *hknpCollisionFilterTypeEnum = reinterpret_cast<const hkClassEnum *>(&hknpCollisionFilterEnums[0]);

static const hkInternalClassMember hknpCollisionFilterClass_Members[] = {
    {"type", 0, hknpCollisionFilterTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpCollisionFilter, m_type), 0},
};

const hkClass hknpCollisionFilterClass(
    "hknpCollisionFilter",
    &hkReferencedObjectClass,
    sizeof(hknpCollisionFilter),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpCollisionFilterEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hknpCollisionFilterClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpCollisionFilter::staticClass() {
    return hknpCollisionFilterClass;
}
