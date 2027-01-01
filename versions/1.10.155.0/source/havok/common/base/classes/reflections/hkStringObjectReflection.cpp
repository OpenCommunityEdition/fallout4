#include "havok/common/base/container/string/hkstringobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkStringObjectClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkStringObjectTypeInfo;

static const hkInternalClassMember hkStringObjectClass_Members[] = {
    {"string", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkStringObject, m_string), 0},
};

const hkClass hkStringObjectClass(
    "hkStringObject",
    &hkReferencedObjectClass,
    sizeof(hkStringObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkStringObjectClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkStringObject::staticClass() {
    return hkStringObjectClass;
}

static void finishLoadedObjecthkStringObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkStringObject(f);
}

static void cleanupLoadedObjecthkStringObject(void *p) {
    static_cast<hkStringObject *>(p)->~hkStringObject();
}

static const void *getVtablehkStringObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkStringObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkStringObject(f);
    return u.pointer;
}

const hkTypeInfo hkStringObjectTypeInfo(
    "hkStringObject",
    "!hkStringObject",
    finishLoadedObjecthkStringObject,
    cleanupLoadedObjecthkStringObject,
    getVtablehkStringObject(),
    sizeof(hkStringObject));
