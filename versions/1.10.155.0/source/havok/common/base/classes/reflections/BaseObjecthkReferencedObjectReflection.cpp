#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkReferencedObjectClass;
extern const hkClass hkBaseObjectClass;
extern const hkTypeInfo hkReferencedObjectTypeInfo;

const hkInternalClassMember hkReferencedObject::Members[] = {
    {"memSizeAndRefCount", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkReferencedObject, m_memSizeAndRefCount), 0},
};

const hkClass hkReferencedObjectClass(
    "hkReferencedObject",
    &hkBaseObjectClass,
    sizeof(hkReferencedObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkReferencedObject::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkReferencedObject::staticClass() {
    return hkReferencedObjectClass;
}

static void finishLoadedObjecthkReferencedObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkReferencedObject(f);
}

static void cleanupLoadedObjecthkReferencedObject(void *p) {
    static_cast<hkReferencedObject *>(p)->~hkReferencedObject();
}

static const void *getVtablehkReferencedObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkReferencedObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkReferencedObject(f);
    return u.pointer;
}

const hkTypeInfo hkReferencedObjectTypeInfo(
    "hkReferencedObject",
    "!hkReferencedObject",
    finishLoadedObjecthkReferencedObject,
    cleanupLoadedObjecthkReferencedObject,
    getVtablehkReferencedObject(),
    sizeof(hkReferencedObject));
