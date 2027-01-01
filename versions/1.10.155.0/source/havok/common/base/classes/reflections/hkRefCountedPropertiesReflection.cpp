#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/properties/hkrefcountedproperties.h"

extern const hkClass hkRefCountedPropertiesEntryClass;
extern const hkClass hkRefCountedPropertiesClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkRefCountedPropertiesEntryTypeInfo;
extern const hkTypeInfo hkRefCountedPropertiesTypeInfo;

static const hkInternalClassMember hkRefCountedProperties_EntryClass_Members[] = {
    {"object", &hkReferencedObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkRefCountedProperties::Entry, m_object), 0},
    {"key", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkRefCountedProperties::Entry, m_key), 0},
    {"flags", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkRefCountedProperties::Entry, m_flags), 0},
};

const hkClass hkRefCountedPropertiesEntryClass(
    "hkRefCountedPropertiesEntry",
    0,
    sizeof(hkRefCountedProperties::Entry),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkRefCountedProperties_EntryClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkRefCountedProperties::Entry::staticClass() {
    return hkRefCountedPropertiesEntryClass;
}

static void finishLoadedObjecthkRefCountedPropertiesEntry(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkRefCountedProperties::Entry(f);
}

static void cleanupLoadedObjecthkRefCountedPropertiesEntry(void *p) {
    static_cast<hkRefCountedProperties::Entry *>(p)->~Entry();
}

const hkTypeInfo hkRefCountedPropertiesEntryTypeInfo(
    "hkRefCountedPropertiesEntry",
    "!hkRefCountedProperties::Entry",
    finishLoadedObjecthkRefCountedPropertiesEntry,
    cleanupLoadedObjecthkRefCountedPropertiesEntry,
    0,
    sizeof(hkRefCountedProperties::Entry));

static const hkInternalClassEnumItem hkRefCountedPropertiesReferenceCountHandlingEnumItems[] = {
    {0, "REFERENCE_COUNT_INCREMENT"},
    {1, "REFERENCE_COUNT_IGNORE"},
};

static const hkInternalClassEnum hkRefCountedPropertiesEnums[] = {
    {"ReferenceCountHandling", hkRefCountedPropertiesReferenceCountHandlingEnumItems, 2, 0, 0},
};

const hkClassEnum *hkRefCountedPropertiesReferenceCountHandlingEnum = reinterpret_cast<const hkClassEnum *>(&hkRefCountedPropertiesEnums[0]);

const hkInternalClassMember hkRefCountedProperties::Members[] = {
    {"entries", &hkRefCountedPropertiesEntryClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkRefCountedProperties, m_entries), 0},
};

const hkClass hkRefCountedPropertiesClass(
    "hkRefCountedProperties",
    0,
    sizeof(hkRefCountedProperties),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkRefCountedPropertiesEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkRefCountedProperties::Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkRefCountedProperties::staticClass() {
    return hkRefCountedPropertiesClass;
}

static void finishLoadedObjecthkRefCountedProperties(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkRefCountedProperties(f);
}

static void cleanupLoadedObjecthkRefCountedProperties(void *p) {
    static_cast<hkRefCountedProperties *>(p)->~hkRefCountedProperties();
}

const hkTypeInfo hkRefCountedPropertiesTypeInfo(
    "hkRefCountedProperties",
    "!hkRefCountedProperties",
    finishLoadedObjecthkRefCountedProperties,
    cleanupLoadedObjecthkRefCountedProperties,
    0,
    sizeof(hkRefCountedProperties));
