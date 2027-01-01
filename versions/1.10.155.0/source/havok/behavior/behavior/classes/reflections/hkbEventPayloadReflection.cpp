#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"

extern const hkClass hkbEventPayloadClass;
extern const hkClass hkbRealEventPayloadClass;
extern const hkClass hkbIntEventPayloadClass;
extern const hkClass hkbStringEventPayloadClass;
extern const hkClass hkbNamedEventPayloadClass;
extern const hkClass hkbNamedRealEventPayloadClass;
extern const hkClass hkbNamedIntEventPayloadClass;
extern const hkClass hkbNamedStringEventPayloadClass;
extern const hkClass hkbEventPayloadListClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbEventPayloadTypeInfo;
extern const hkClass hkDescriptionAttributeClass;
extern const hkTypeInfo hkbEventPayloadListTypeInfo;
extern const hkTypeInfo hkbIntEventPayloadTypeInfo;
extern const hkTypeInfo hkbNamedEventPayloadTypeInfo;
extern const hkTypeInfo hkbNamedIntEventPayloadTypeInfo;
extern const hkTypeInfo hkbNamedRealEventPayloadTypeInfo;
extern const hkTypeInfo hkbNamedStringEventPayloadTypeInfo;
extern const hkTypeInfo hkbRealEventPayloadTypeInfo;
extern const hkTypeInfo hkbStringEventPayloadTypeInfo;

const hkClass hkbEventPayloadClass(
    "hkbEventPayload",
    &hkReferencedObjectClass,
    sizeof(hkbEventPayload),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkbEventPayload::staticClass() {
    return hkbEventPayloadClass;
}

static void finishLoadedObjecthkbEventPayload(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEventPayload(f);
}

static void cleanupLoadedObjecthkbEventPayload(void *p) {
    static_cast<hkbEventPayload *>(p)->~hkbEventPayload();
}

static const void *getVtablehkbEventPayload() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbEventPayload)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbEventPayload(f);
    return u.pointer;
}

const hkTypeInfo hkbEventPayloadTypeInfo(
    "hkbEventPayload",
    "!hkbEventPayload",
    finishLoadedObjecthkbEventPayload,
    cleanupLoadedObjecthkbEventPayload,
    getVtablehkbEventPayload(),
    sizeof(hkbEventPayload));

static const hkDescriptionAttribute hkbEventPayloadList_payloads_hkDescription = {"The nested payloads."};
static const hkInternalCustomAttributes::Attribute hkbEventPayloadList_payloads_AttributesList[] = {
    {"hk.Description", &hkbEventPayloadList_payloads_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEventPayloadList_payloads_Attributes = {hkbEventPayloadList_payloads_AttributesList, 1};

static const hkInternalClassMember hkbEventPayloadListClass_Members[] = {
    {"payloads", &hkbEventPayloadClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbEventPayloadList, m_payloads), &hkbEventPayloadList_payloads_Attributes},
};

const hkClass hkbEventPayloadListClass(
    "hkbEventPayloadList",
    &hkbEventPayloadClass,
    sizeof(hkbEventPayloadList),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbEventPayloadListClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbEventPayloadList::staticClass() {
    return hkbEventPayloadListClass;
}

static void finishLoadedObjecthkbEventPayloadList(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEventPayloadList(f);
}

static void cleanupLoadedObjecthkbEventPayloadList(void *p) {
    static_cast<hkbEventPayloadList *>(p)->~hkbEventPayloadList();
}

static const void *getVtablehkbEventPayloadList() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbEventPayloadList)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbEventPayloadList(f);
    return u.pointer;
}

const hkTypeInfo hkbEventPayloadListTypeInfo(
    "hkbEventPayloadList",
    "!hkbEventPayloadList",
    finishLoadedObjecthkbEventPayloadList,
    cleanupLoadedObjecthkbEventPayloadList,
    getVtablehkbEventPayloadList(),
    sizeof(hkbEventPayloadList));

static const hkDescriptionAttribute hkbIntEventPayload_data_hkDescription = {"The integer contents of the payload."};
static const hkInternalCustomAttributes::Attribute hkbIntEventPayload_data_AttributesList[] = {
    {"hk.Description", &hkbIntEventPayload_data_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbIntEventPayload_data_Attributes = {hkbIntEventPayload_data_AttributesList, 1};

static const hkInternalClassMember hkbIntEventPayloadClass_Members[] = {
    {"data", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbIntEventPayload, m_data), &hkbIntEventPayload_data_Attributes},
};

const hkClass hkbIntEventPayloadClass(
    "hkbIntEventPayload",
    &hkbEventPayloadClass,
    sizeof(hkbIntEventPayload),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbIntEventPayloadClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbIntEventPayload::staticClass() {
    return hkbIntEventPayloadClass;
}

static void finishLoadedObjecthkbIntEventPayload(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbIntEventPayload(f);
}

static void cleanupLoadedObjecthkbIntEventPayload(void *p) {
    static_cast<hkbIntEventPayload *>(p)->~hkbIntEventPayload();
}

static const void *getVtablehkbIntEventPayload() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbIntEventPayload)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbIntEventPayload(f);
    return u.pointer;
}

const hkTypeInfo hkbIntEventPayloadTypeInfo(
    "hkbIntEventPayload",
    "!hkbIntEventPayload",
    finishLoadedObjecthkbIntEventPayload,
    cleanupLoadedObjecthkbIntEventPayload,
    getVtablehkbIntEventPayload(),
    sizeof(hkbIntEventPayload));

static const hkDescriptionAttribute hkbNamedEventPayload_name_hkDescription = {"The name of the payload."};
static const hkInternalCustomAttributes::Attribute hkbNamedEventPayload_name_AttributesList[] = {
    {"hk.Description", &hkbNamedEventPayload_name_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbNamedEventPayload_name_Attributes = {hkbNamedEventPayload_name_AttributesList, 1};

static const hkInternalClassMember hkbNamedEventPayloadClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbNamedEventPayload, m_name), &hkbNamedEventPayload_name_Attributes},
};

const hkClass hkbNamedEventPayloadClass(
    "hkbNamedEventPayload",
    &hkbEventPayloadClass,
    sizeof(hkbNamedEventPayload),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbNamedEventPayloadClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbNamedEventPayload::staticClass() {
    return hkbNamedEventPayloadClass;
}

static void finishLoadedObjecthkbNamedEventPayload(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbNamedEventPayload(f);
}

static void cleanupLoadedObjecthkbNamedEventPayload(void *p) {
    static_cast<hkbNamedEventPayload *>(p)->~hkbNamedEventPayload();
}

static const void *getVtablehkbNamedEventPayload() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbNamedEventPayload)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbNamedEventPayload(f);
    return u.pointer;
}

const hkTypeInfo hkbNamedEventPayloadTypeInfo(
    "hkbNamedEventPayload",
    "!hkbNamedEventPayload",
    finishLoadedObjecthkbNamedEventPayload,
    cleanupLoadedObjecthkbNamedEventPayload,
    getVtablehkbNamedEventPayload(),
    sizeof(hkbNamedEventPayload));

static const hkDescriptionAttribute hkbNamedIntEventPayload_data_hkDescription = {"The integer contents of the payload."};
static const hkInternalCustomAttributes::Attribute hkbNamedIntEventPayload_data_AttributesList[] = {
    {"hk.Description", &hkbNamedIntEventPayload_data_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbNamedIntEventPayload_data_Attributes = {hkbNamedIntEventPayload_data_AttributesList, 1};

static const hkInternalClassMember hkbNamedIntEventPayloadClass_Members[] = {
    {"data", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbNamedIntEventPayload, m_data), &hkbNamedIntEventPayload_data_Attributes},
};

const hkClass hkbNamedIntEventPayloadClass(
    "hkbNamedIntEventPayload",
    &hkbNamedEventPayloadClass,
    sizeof(hkbNamedIntEventPayload),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbNamedIntEventPayloadClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbNamedIntEventPayload::staticClass() {
    return hkbNamedIntEventPayloadClass;
}

static void finishLoadedObjecthkbNamedIntEventPayload(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbNamedIntEventPayload(f);
}

static void cleanupLoadedObjecthkbNamedIntEventPayload(void *p) {
    static_cast<hkbNamedIntEventPayload *>(p)->~hkbNamedIntEventPayload();
}

static const void *getVtablehkbNamedIntEventPayload() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbNamedIntEventPayload)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbNamedIntEventPayload(f);
    return u.pointer;
}

const hkTypeInfo hkbNamedIntEventPayloadTypeInfo(
    "hkbNamedIntEventPayload",
    "!hkbNamedIntEventPayload",
    finishLoadedObjecthkbNamedIntEventPayload,
    cleanupLoadedObjecthkbNamedIntEventPayload,
    getVtablehkbNamedIntEventPayload(),
    sizeof(hkbNamedIntEventPayload));

static const hkDescriptionAttribute hkbNamedRealEventPayload_data_hkDescription = {"The hkReal contents of the payload."};
static const hkInternalCustomAttributes::Attribute hkbNamedRealEventPayload_data_AttributesList[] = {
    {"hk.Description", &hkbNamedRealEventPayload_data_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbNamedRealEventPayload_data_Attributes = {hkbNamedRealEventPayload_data_AttributesList, 1};

static const hkInternalClassMember hkbNamedRealEventPayloadClass_Members[] = {
    {"data", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbNamedRealEventPayload, m_data), &hkbNamedRealEventPayload_data_Attributes},
};

const hkClass hkbNamedRealEventPayloadClass(
    "hkbNamedRealEventPayload",
    &hkbNamedEventPayloadClass,
    sizeof(hkbNamedRealEventPayload),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbNamedRealEventPayloadClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbNamedRealEventPayload::staticClass() {
    return hkbNamedRealEventPayloadClass;
}

static void finishLoadedObjecthkbNamedRealEventPayload(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbNamedRealEventPayload(f);
}

static void cleanupLoadedObjecthkbNamedRealEventPayload(void *p) {
    static_cast<hkbNamedRealEventPayload *>(p)->~hkbNamedRealEventPayload();
}

static const void *getVtablehkbNamedRealEventPayload() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbNamedRealEventPayload)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbNamedRealEventPayload(f);
    return u.pointer;
}

const hkTypeInfo hkbNamedRealEventPayloadTypeInfo(
    "hkbNamedRealEventPayload",
    "!hkbNamedRealEventPayload",
    finishLoadedObjecthkbNamedRealEventPayload,
    cleanupLoadedObjecthkbNamedRealEventPayload,
    getVtablehkbNamedRealEventPayload(),
    sizeof(hkbNamedRealEventPayload));

static const hkDescriptionAttribute hkbNamedStringEventPayload_data_hkDescription = {"The string contents of the payload."};
static const hkInternalCustomAttributes::Attribute hkbNamedStringEventPayload_data_AttributesList[] = {
    {"hk.Description", &hkbNamedStringEventPayload_data_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbNamedStringEventPayload_data_Attributes = {hkbNamedStringEventPayload_data_AttributesList, 1};

static const hkInternalClassMember hkbNamedStringEventPayloadClass_Members[] = {
    {"data", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbNamedStringEventPayload, m_data), &hkbNamedStringEventPayload_data_Attributes},
};

const hkClass hkbNamedStringEventPayloadClass(
    "hkbNamedStringEventPayload",
    &hkbNamedEventPayloadClass,
    sizeof(hkbNamedStringEventPayload),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbNamedStringEventPayloadClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbNamedStringEventPayload::staticClass() {
    return hkbNamedStringEventPayloadClass;
}

static void finishLoadedObjecthkbNamedStringEventPayload(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbNamedStringEventPayload(f);
}

static void cleanupLoadedObjecthkbNamedStringEventPayload(void *p) {
    static_cast<hkbNamedStringEventPayload *>(p)->~hkbNamedStringEventPayload();
}

static const void *getVtablehkbNamedStringEventPayload() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbNamedStringEventPayload)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbNamedStringEventPayload(f);
    return u.pointer;
}

const hkTypeInfo hkbNamedStringEventPayloadTypeInfo(
    "hkbNamedStringEventPayload",
    "!hkbNamedStringEventPayload",
    finishLoadedObjecthkbNamedStringEventPayload,
    cleanupLoadedObjecthkbNamedStringEventPayload,
    getVtablehkbNamedStringEventPayload(),
    sizeof(hkbNamedStringEventPayload));

static const hkDescriptionAttribute hkbRealEventPayload_data_hkDescription = {"The hkReal contents of the payload."};
static const hkInternalCustomAttributes::Attribute hkbRealEventPayload_data_AttributesList[] = {
    {"hk.Description", &hkbRealEventPayload_data_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbRealEventPayload_data_Attributes = {hkbRealEventPayload_data_AttributesList, 1};

static const hkInternalClassMember hkbRealEventPayloadClass_Members[] = {
    {"data", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRealEventPayload, m_data), &hkbRealEventPayload_data_Attributes},
};

const hkClass hkbRealEventPayloadClass(
    "hkbRealEventPayload",
    &hkbEventPayloadClass,
    sizeof(hkbRealEventPayload),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbRealEventPayloadClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbRealEventPayload::staticClass() {
    return hkbRealEventPayloadClass;
}

static void finishLoadedObjecthkbRealEventPayload(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbRealEventPayload(f);
}

static void cleanupLoadedObjecthkbRealEventPayload(void *p) {
    static_cast<hkbRealEventPayload *>(p)->~hkbRealEventPayload();
}

static const void *getVtablehkbRealEventPayload() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbRealEventPayload)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbRealEventPayload(f);
    return u.pointer;
}

const hkTypeInfo hkbRealEventPayloadTypeInfo(
    "hkbRealEventPayload",
    "!hkbRealEventPayload",
    finishLoadedObjecthkbRealEventPayload,
    cleanupLoadedObjecthkbRealEventPayload,
    getVtablehkbRealEventPayload(),
    sizeof(hkbRealEventPayload));

static const hkDescriptionAttribute hkbStringEventPayload_data_hkDescription = {"The string contents of the payload."};
static const hkInternalCustomAttributes::Attribute hkbStringEventPayload_data_AttributesList[] = {
    {"hk.Description", &hkbStringEventPayload_data_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbStringEventPayload_data_Attributes = {hkbStringEventPayload_data_AttributesList, 1};

static const hkInternalClassMember hkbStringEventPayloadClass_Members[] = {
    {"data", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStringEventPayload, m_data), &hkbStringEventPayload_data_Attributes},
};

const hkClass hkbStringEventPayloadClass(
    "hkbStringEventPayload",
    &hkbEventPayloadClass,
    sizeof(hkbStringEventPayload),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbStringEventPayloadClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbStringEventPayload::staticClass() {
    return hkbStringEventPayloadClass;
}

static void finishLoadedObjecthkbStringEventPayload(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbStringEventPayload(f);
}

static void cleanupLoadedObjecthkbStringEventPayload(void *p) {
    static_cast<hkbStringEventPayload *>(p)->~hkbStringEventPayload();
}

static const void *getVtablehkbStringEventPayload() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbStringEventPayload)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbStringEventPayload(f);
    return u.pointer;
}

const hkTypeInfo hkbStringEventPayloadTypeInfo(
    "hkbStringEventPayload",
    "!hkbStringEventPayload",
    finishLoadedObjecthkbStringEventPayload,
    cleanupLoadedObjecthkbStringEventPayload,
    getVtablehkbStringEventPayload(),
    sizeof(hkbStringEventPayload));
