#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/setup/cloth/hclclothsetupobject.h"

extern const hkClass hclClothSetupObjectClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkClass hclTransformSetSetupObjectClass;
extern const hkClass hclSimClothSetupObjectClass;
extern const hkClass hclOperatorSetupObjectClass;
extern const hkClass hclClothStateSetupObjectClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hclClothSetupObjectTypeInfo;

const hkInternalClassMember hclClothSetupObject::Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclClothSetupObject, m_name), 0},
    {"bufferSetupObjects", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothSetupObject, m_bufferSetupObjects), 0},
    {"transformSetSetupObjects", &hclTransformSetSetupObjectClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothSetupObject, m_transformSetSetupObjects), 0},
    {"simClothSetupObjects", &hclSimClothSetupObjectClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothSetupObject, m_simClothSetupObjects), 0},
    {"operatorSetupObjects", &hclOperatorSetupObjectClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothSetupObject, m_operatorSetupObjects), 0},
    {"clothStateSetupObjects", &hclClothStateSetupObjectClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothSetupObject, m_clothStateSetupObjects), 0},
};

const hkClass hclClothSetupObjectClass(
    "hclClothSetupObject",
    &hkReferencedObjectClass,
    sizeof(hclClothSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclClothSetupObject::Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hclClothSetupObject::staticClass() {
    return hclClothSetupObjectClass;
}

static void finishLoadedObjecthclClothSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclClothSetupObject(f);
}

static void cleanupLoadedObjecthclClothSetupObject(void *p) {
    static_cast<hclClothSetupObject *>(p)->~hclClothSetupObject();
}

static const void *getVtablehclClothSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclClothSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclClothSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclClothSetupObjectTypeInfo(
    "hclClothSetupObject",
    "!hclClothSetupObject",
    finishLoadedObjecthclClothSetupObject,
    cleanupLoadedObjecthclClothSetupObject,
    getVtablehclClothSetupObject(),
    sizeof(hclClothSetupObject));
