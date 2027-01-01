#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/properties/hksimpleproperty.h"

extern const hkClass hkSimplePropertyClass;
extern const hkClass hkSimplePropertyValueClass;
extern const hkTypeInfo hkSimplePropertyTypeInfo;
extern const hkTypeInfo hkSimplePropertyValueTypeInfo;

static const hkInternalClassMember hkSimplePropertyClass_Members[] = {
    {"key", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkSimpleProperty, m_key), 0},
    {"alignmentPadding", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkSimpleProperty, m_alignmentPadding), 0},
    {"value", &hkSimplePropertyValueClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkSimpleProperty, m_value), 0},
};

const hkClass hkSimplePropertyClass(
    "hkSimpleProperty",
    0,
    sizeof(hkSimpleProperty),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkSimplePropertyClass_Members),
    3,
    0,
    0,
    0,
    2);

const hkClass &hkSimpleProperty::staticClass() {
    return hkSimplePropertyClass;
}

static void finishLoadedObjecthkSimpleProperty(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkSimpleProperty(f);
}

static void cleanupLoadedObjecthkSimpleProperty(void *p) {
    static_cast<hkSimpleProperty *>(p)->~hkSimpleProperty();
}

const hkTypeInfo hkSimplePropertyTypeInfo(
    "hkSimpleProperty",
    "!hkSimpleProperty",
    finishLoadedObjecthkSimpleProperty,
    cleanupLoadedObjecthkSimpleProperty,
    0,
    sizeof(hkSimpleProperty));

static const hkInternalClassMember hkSimplePropertyValueClass_Members[] = {
    {"data", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkSimplePropertyValue, m_data), 0},
};

const hkClass hkSimplePropertyValueClass(
    "hkSimplePropertyValue",
    0,
    sizeof(hkSimplePropertyValue),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkSimplePropertyValueClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkSimplePropertyValue::staticClass() {
    return hkSimplePropertyValueClass;
}

static void cleanupLoadedObjecthkSimplePropertyValue(void *p) {
    static_cast<hkSimplePropertyValue *>(p)->~hkSimplePropertyValue();
}

const hkTypeInfo hkSimplePropertyValueTypeInfo(
    "hkSimplePropertyValue",
    "!hkSimplePropertyValue",
    0,
    cleanupLoadedObjecthkSimplePropertyValue,
    0,
    sizeof(hkSimplePropertyValue));
