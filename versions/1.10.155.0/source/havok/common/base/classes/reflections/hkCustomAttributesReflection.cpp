#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkcustomattributes.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkCustomAttributesClass;
extern const hkClass hkCustomAttributesAttributeClass;
extern const hkTypeInfo hkCustomAttributesAttributeTypeInfo;
extern const hkTypeInfo hkCustomAttributesTypeInfo;

static const hkInternalClassMember hkCustomAttributes_AttributeClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkCustomAttributes::Attribute, m_name), 0},
    {"value", 0, 0, hkClassMember::TYPE_VARIANT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkCustomAttributes::Attribute, m_value), 0},
};

const hkClass hkCustomAttributesAttributeClass(
    "hkCustomAttributesAttribute",
    0,
    sizeof(hkCustomAttributes::Attribute),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkCustomAttributes_AttributeClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkCustomAttributes::Attribute::staticClass() {
    return hkCustomAttributesAttributeClass;
}

static void cleanupLoadedObjecthkCustomAttributesAttribute(void *p) {
    static_cast<hkCustomAttributes::Attribute *>(p)->~Attribute();
}

const hkTypeInfo hkCustomAttributesAttributeTypeInfo(
    "hkCustomAttributesAttribute",
    "!hkCustomAttributes::Attribute",
    0,
    cleanupLoadedObjecthkCustomAttributesAttribute,
    0,
    sizeof(hkCustomAttributes::Attribute));

const hkInternalClassMember hkCustomAttributes::Members[] = {
    {"attributes", &hkCustomAttributesAttributeClass, 0, hkClassMember::TYPE_SIMPLEARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkCustomAttributes, m_attributes), 0},
};

const hkClass hkCustomAttributesClass(
    "hkCustomAttributes",
    0,
    sizeof(hkCustomAttributes),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkCustomAttributes::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkCustomAttributes::staticClass() {
    return hkCustomAttributesClass;
}

static void cleanupLoadedObjecthkCustomAttributes(void *p) {
    static_cast<hkCustomAttributes *>(p)->~hkCustomAttributes();
}

const hkTypeInfo hkCustomAttributesTypeInfo(
    "hkCustomAttributes",
    "!hkCustomAttributes",
    0,
    cleanupLoadedObjecthkCustomAttributes,
    0,
    sizeof(hkCustomAttributes));
