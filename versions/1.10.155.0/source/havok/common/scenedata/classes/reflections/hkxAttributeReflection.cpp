#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/attributes/hkxattribute.h"

extern const hkClass hkxAttributeClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxAttributeTypeInfo;

static const hkInternalClassEnumItem hkxAttributeHintEnumItems[] = {
    {0, "HINT_NONE"},
    {1, "HINT_IGNORE"},
    {2, "HINT_TRANSFORM"},
    {4, "HINT_SCALE"},
    {6, "HINT_TRANSFORM_AND_SCALE"},
    {8, "HINT_FLIP"},
};

static const hkInternalClassEnum hkxAttributeEnums[] = {
    {"Hint", hkxAttributeHintEnumItems, 6, 0, 0},
};

const hkClassEnum *hkxAttributeHintEnum = reinterpret_cast<const hkClassEnum *>(&hkxAttributeEnums[0]);

static const hkInternalClassMember hkxAttributeClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxAttribute, m_name), 0},
    {"value", &hkReferencedObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxAttribute, m_value), 0},
};

const hkClass hkxAttributeClass(
    "hkxAttribute",
    0,
    sizeof(hkxAttribute),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkxAttributeEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkxAttributeClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkxAttribute::staticClass() {
    return hkxAttributeClass;
}

static void finishLoadedObjecthkxAttribute(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxAttribute(f);
}

static void cleanupLoadedObjecthkxAttribute(void *p) {
    static_cast<hkxAttribute *>(p)->~hkxAttribute();
}

const hkTypeInfo hkxAttributeTypeInfo(
    "hkxAttribute",
    "!hkxAttribute",
    finishLoadedObjecthkxAttribute,
    cleanupLoadedObjecthkxAttribute,
    0,
    sizeof(hkxAttribute));
