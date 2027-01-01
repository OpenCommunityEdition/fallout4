#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkClassEnumItemClass;
extern const hkClass hkClassEnumClass;
extern const hkTypeInfo hkClassEnumItemTypeInfo;
extern const hkClass hkCustomAttributesClass;
extern const hkClassEnum *hkClassEnumFlagValuesEnum;
extern const hkTypeInfo hkClassEnumTypeInfo;

const hkInternalClassMember hkClassEnum::Item::Members[] = {
    {"value", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkClassEnum::Item, m_value), 0},
    {"name", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkClassEnum::Item, m_name), 0},
};

const hkClass hkClassEnumItemClass(
    "hkClassEnumItem",
    0,
    sizeof(hkClassEnum::Item),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkClassEnum::Item::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkClassEnum::Item::staticClass() {
    return hkClassEnumItemClass;
}

static void cleanupLoadedObjecthkClassEnumItem(void *p) {
    static_cast<hkClassEnum::Item *>(p)->~Item();
}

const hkTypeInfo hkClassEnumItemTypeInfo(
    "hkClassEnumItem",
    "!hkClassEnum::Item",
    0,
    cleanupLoadedObjecthkClassEnumItem,
    0,
    sizeof(hkClassEnum::Item));

static const hkInternalClassEnumItem hkClassEnumFlagValuesEnumItems[] = {
    {0, "FLAGS_NONE"},
};

static const hkInternalClassEnum hkClassEnumEnums[] = {
    {"FlagValues", hkClassEnumFlagValuesEnumItems, 1, 0, 0},
};

const hkClassEnum *hkClassEnumFlagValuesEnum = reinterpret_cast<const hkClassEnum *>(&hkClassEnumEnums[0]);

const hkInternalClassMember hkClassEnum::Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkClassEnum, m_name), 0},
    {"items", &hkClassEnumItemClass, 0, hkClassMember::TYPE_SIMPLEARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkClassEnum, m_items), 0},
    {"attributes", &hkCustomAttributesClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkClassEnum, m_attributes), 0},
    {"flags", 0, hkClassEnumFlagValuesEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkClassEnum, m_flags), 0},
};

const hkClass hkClassEnumClass(
    "hkClassEnum",
    0,
    sizeof(hkClassEnum),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkClassEnumEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkClassEnum::Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkClassEnum::staticClass() {
    return hkClassEnumClass;
}

static void cleanupLoadedObjecthkClassEnum(void *p) {
    static_cast<hkClassEnum *>(p)->~hkClassEnum();
}

const hkTypeInfo hkClassEnumTypeInfo(
    "hkClassEnum",
    "!hkClassEnum",
    0,
    cleanupLoadedObjecthkClassEnum,
    0,
    sizeof(hkClassEnum));
