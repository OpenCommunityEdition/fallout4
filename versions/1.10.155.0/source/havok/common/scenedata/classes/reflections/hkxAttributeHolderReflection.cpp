#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/attributes/hkxattributeholder.h"

extern const hkClass hkxAttributeHolderClass;
extern const hkClass hkxAttributeGroupClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxAttributeHolderTypeInfo;

static const hkInternalClassMember hkxAttributeHolderClass_Members[] = {
    {"attributeGroups", &hkxAttributeGroupClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxAttributeHolder, m_attributeGroups), 0},
};

const hkClass hkxAttributeHolderClass(
    "hkxAttributeHolder",
    &hkReferencedObjectClass,
    sizeof(hkxAttributeHolder),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxAttributeHolderClass_Members),
    1,
    0,
    0,
    0,
    2);

const hkClass &hkxAttributeHolder::staticClass() {
    return hkxAttributeHolderClass;
}

static void finishLoadedObjecthkxAttributeHolder(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxAttributeHolder(f);
}

static void cleanupLoadedObjecthkxAttributeHolder(void *p) {
    static_cast<hkxAttributeHolder *>(p)->~hkxAttributeHolder();
}

static const void *getVtablehkxAttributeHolder() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxAttributeHolder)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxAttributeHolder(f);
    return u.pointer;
}

const hkTypeInfo hkxAttributeHolderTypeInfo(
    "hkxAttributeHolder",
    "!hkxAttributeHolder",
    finishLoadedObjecthkxAttributeHolder,
    cleanupLoadedObjecthkxAttributeHolder,
    getVtablehkxAttributeHolder(),
    sizeof(hkxAttributeHolder));
