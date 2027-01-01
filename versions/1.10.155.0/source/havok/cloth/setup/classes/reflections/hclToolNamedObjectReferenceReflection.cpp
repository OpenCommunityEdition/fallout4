#include "havok/cloth/setup/types/hcltoolnamedobjectreference.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclToolNamedObjectReferenceClass;
extern const hkTypeInfo hclToolNamedObjectReferenceTypeInfo;

static const hkInternalClassMember hclToolNamedObjectReferenceClass_Members[] = {
    {"pluginName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclToolNamedObjectReference, m_pluginName), 0},
    {"objectName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclToolNamedObjectReference, m_objectName), 0},
    {"hash", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclToolNamedObjectReference, m_hash), 0},
};

const hkClass hclToolNamedObjectReferenceClass(
    "hclToolNamedObjectReference",
    0,
    sizeof(hclToolNamedObjectReference),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclToolNamedObjectReferenceClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclToolNamedObjectReference::staticClass() {
    return hclToolNamedObjectReferenceClass;
}

static void finishLoadedObjecthclToolNamedObjectReference(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclToolNamedObjectReference(f);
}

static void cleanupLoadedObjecthclToolNamedObjectReference(void *p) {
    static_cast<hclToolNamedObjectReference *>(p)->~hclToolNamedObjectReference();
}

const hkTypeInfo hclToolNamedObjectReferenceTypeInfo(
    "hclToolNamedObjectReference",
    "!hclToolNamedObjectReference",
    finishLoadedObjecthclToolNamedObjectReference,
    cleanupLoadedObjecthclToolNamedObjectReference,
    0,
    sizeof(hclToolNamedObjectReference));
