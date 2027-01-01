#include "havok/cloth/setup/state/hclclothstatesetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclClothStateSetupObjectClass;
extern const hkClass hclOperatorSetupObjectClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hclClothStateSetupObjectTypeInfo;

const hkInternalClassMember hclClothStateSetupObject::Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclClothStateSetupObject, m_name), 0},
    {"operatorSetupObjects", &hclOperatorSetupObjectClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothStateSetupObject, m_operatorSetupObjects), 0},
};

const hkClass hclClothStateSetupObjectClass(
    "hclClothStateSetupObject",
    &hkReferencedObjectClass,
    sizeof(hclClothStateSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclClothStateSetupObject::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclClothStateSetupObject::staticClass() {
    return hclClothStateSetupObjectClass;
}

static void finishLoadedObjecthclClothStateSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclClothStateSetupObject(f);
}

static void cleanupLoadedObjecthclClothStateSetupObject(void *p) {
    static_cast<hclClothStateSetupObject *>(p)->~hclClothStateSetupObject();
}

static const void *getVtablehclClothStateSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclClothStateSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclClothStateSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclClothStateSetupObjectTypeInfo(
    "hclClothStateSetupObject",
    "!hclClothStateSetupObject",
    finishLoadedObjecthclClothStateSetupObject,
    cleanupLoadedObjecthclClothStateSetupObject,
    getVtablehclClothStateSetupObject(),
    sizeof(hclClothStateSetupObject));
