#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/setup/transformset/named/hclnamedtransformsetsetupobject.h"

extern const hkClass hclNamedTransformSetSetupObjectClass;
extern const hkClass hclTransformSetSetupObjectClass;
extern const hkTypeInfo hclNamedTransformSetSetupObjectTypeInfo;

const hkInternalClassMember hclNamedTransformSetSetupObject::Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclNamedTransformSetSetupObject, m_name), 0},
    {"skelName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclNamedTransformSetSetupObject, m_skelName), 0},
    {"transformSet", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hclNamedTransformSetSetupObject, m_transformSet), 0},
};

const hkClass hclNamedTransformSetSetupObjectClass(
    "hclNamedTransformSetSetupObject",
    &hclTransformSetSetupObjectClass,
    sizeof(hclNamedTransformSetSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclNamedTransformSetSetupObject::Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclNamedTransformSetSetupObject::staticClass() {
    return hclNamedTransformSetSetupObjectClass;
}

static void cleanupLoadedObjecthclNamedTransformSetSetupObject(void *p) {
    static_cast<hclNamedTransformSetSetupObject *>(p)->~hclNamedTransformSetSetupObject();
}

static const void *getVtablehclNamedTransformSetSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclNamedTransformSetSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclNamedTransformSetSetupObject(f);
    return u.pointer;
}

static void finishLoadedObjecthclNamedTransformSetSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclNamedTransformSetSetupObject(f);
}

const hkTypeInfo hclNamedTransformSetSetupObjectTypeInfo(
    "hclNamedTransformSetSetupObject",
    "!hclNamedTransformSetSetupObject",
    finishLoadedObjecthclNamedTransformSetSetupObject,
    cleanupLoadedObjecthclNamedTransformSetSetupObject,
    getVtablehclNamedTransformSetSetupObject(),
    sizeof(hclNamedTransformSetSetupObject));
