#include "havok/cloth/setup/buffer/simcloth/hclsimclothbuffersetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclSimClothBufferSetupObjectClass;
extern const hkClassEnum *hclSimClothBufferSetupObjectTypeEnum;
extern const hkClass hclSimClothSetupObjectClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkTypeInfo hclSimClothBufferSetupObjectTypeInfo;

static const hkInternalClassEnumItem hclSimClothBufferSetupObjectTypeEnumItems[] = {
    {0, "SIM_CLOTH_MESH_CURRENT_POSITIONS"},
    {1, "SIM_CLOTH_MESH_PREVIOUS_POSITIONS"},
    {2, "SIM_CLOTH_MESH_ORIGINAL_POSE"},
};

static const hkInternalClassEnum hclSimClothBufferSetupObjectEnums[] = {
    {"Type", hclSimClothBufferSetupObjectTypeEnumItems, 3, 0, 0},
};

const hkClassEnum *hclSimClothBufferSetupObjectTypeEnum = reinterpret_cast<const hkClassEnum *>(&hclSimClothBufferSetupObjectEnums[0]);

static const hkInternalClassMember hclSimClothBufferSetupObjectClass_Members[] = {
    {"type", 0, hclSimClothBufferSetupObjectTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclSimClothBufferSetupObject, m_type), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothBufferSetupObject, m_name), 0},
    {"simClothSetupObject", &hclSimClothSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSimClothBufferSetupObject, m_simClothSetupObject), 0},
};

const hkClass hclSimClothBufferSetupObjectClass(
    "hclSimClothBufferSetupObject",
    &hclBufferSetupObjectClass,
    sizeof(hclSimClothBufferSetupObject),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclSimClothBufferSetupObjectEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclSimClothBufferSetupObjectClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclSimClothBufferSetupObject::staticClass() {
    return hclSimClothBufferSetupObjectClass;
}

static void finishLoadedObjecthclSimClothBufferSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimClothBufferSetupObject(f);
}

static void cleanupLoadedObjecthclSimClothBufferSetupObject(void *p) {
    static_cast<hclSimClothBufferSetupObject *>(p)->~hclSimClothBufferSetupObject();
}

static const void *getVtablehclSimClothBufferSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclSimClothBufferSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclSimClothBufferSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclSimClothBufferSetupObjectTypeInfo(
    "hclSimClothBufferSetupObject",
    "!hclSimClothBufferSetupObject",
    finishLoadedObjecthclSimClothBufferSetupObject,
    cleanupLoadedObjecthclSimClothBufferSetupObject,
    getVtablehclSimClothBufferSetupObject(),
    sizeof(hclSimClothBufferSetupObject));
