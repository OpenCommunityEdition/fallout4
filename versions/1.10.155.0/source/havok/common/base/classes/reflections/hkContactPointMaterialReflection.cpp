#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpointmaterial.h"

extern const hkClass hkContactPointMaterialClass;
extern const hkClass hkUFloat8Class;
extern const hkTypeInfo hkContactPointMaterialTypeInfo;

static const hkInternalClassEnumItem hkContactPointMaterialFlagEnumEnumItems[] = {
    {1, "CONTACT_IS_NEW"},
    {2, "CONTACT_USES_SOLVER_PATH2"},
    {4, "CONTACT_BREAKOFF_OBJECT_ID_SMALLER"},
    {8, "CONTACT_IS_DISABLED"},
};

static const hkInternalClassEnum hkContactPointMaterialEnums[] = {
    {"FlagEnum", hkContactPointMaterialFlagEnumEnumItems, 4, 0, 0},
};

const hkClassEnum *hkContactPointMaterialFlagEnumEnum = reinterpret_cast<const hkClassEnum *>(&hkContactPointMaterialEnums[0]);

const hkInternalClassMember hkContactPointMaterial::Members[] = {
    {"userData", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkContactPointMaterial, m_userData), 0},
    {"friction", &hkUFloat8Class, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkContactPointMaterial, m_friction), 0},
    {"restitution", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkContactPointMaterial, m_restitution), 0},
    {"maxImpulse", &hkUFloat8Class, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkContactPointMaterial, m_maxImpulse), 0},
    {"flags", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkContactPointMaterial, m_flags), 0},
};

namespace {
struct hkContactPointMaterial_DefaultStruct {
    int s_defaultOffsets[5];
};
const hkContactPointMaterial_DefaultStruct hkContactPointMaterial_Default = {
    {-2, -1, -1, -1, -1},
};
}  // namespace

const hkClass hkContactPointMaterialClass(
    "hkContactPointMaterial",
    0,
    sizeof(hkContactPointMaterial),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkContactPointMaterialEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkContactPointMaterial::Members),
    5,
    &hkContactPointMaterial_Default,
    0,
    0,
    1);

const hkClass &hkContactPointMaterial::staticClass() {
    return hkContactPointMaterialClass;
}

static void cleanupLoadedObjecthkContactPointMaterial(void *p) {
    static_cast<hkContactPointMaterial *>(p)->~hkContactPointMaterial();
}

const hkTypeInfo hkContactPointMaterialTypeInfo(
    "hkContactPointMaterial",
    "!hkContactPointMaterial",
    0,
    cleanupLoadedObjecthkContactPointMaterial,
    0,
    sizeof(hkContactPointMaterial));
