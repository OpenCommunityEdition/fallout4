#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbRoleAttributeClass;
extern const hkClassEnum *hkbRoleAttributeRoleEnum;
extern const hkClassEnum *hkbRoleAttributeRoleFlagsEnum;
extern const hkTypeInfo hkbRoleAttributeTypeInfo;

static const hkInternalClassEnumItem hkbRoleAttributeRoleEnumItems[] = {
    {0, "ROLE_DEFAULT"},
    {1, "ROLE_FILE_NAME"},
    {2, "ROLE_BONE_INDEX"},
    {3, "ROLE_EVENT_ID"},
    {4, "ROLE_VARIABLE_INDEX"},
    {5, "ROLE_ATTRIBUTE_INDEX"},
    {6, "ROLE_TIME"},
    {7, "ROLE_SCRIPT"},
    {8, "ROLE_LOCAL_FRAME"},
    {9, "ROLE_BONE_ATTACHMENT"},
};

static const hkInternalClassEnumItem hkbRoleAttributeRoleFlagsEnumItems[] = {
    {0, "FLAG_NONE"},
    {1, "FLAG_RAGDOLL"},
    {2, "FLAG_NORMALIZED"},
    {4, "FLAG_NOT_VARIABLE"},
    {8, "FLAG_HIDDEN"},
    {16, "FLAG_OUTPUT"},
    {32, "FLAG_NOT_CHARACTER_PROPERTY"},
    {64, "FLAG_CHAIN"},
};

static const hkInternalClassEnum hkbRoleAttributeEnums[] = {
    {"Role", hkbRoleAttributeRoleEnumItems, 10, 0, 0},
    {"RoleFlags", hkbRoleAttributeRoleFlagsEnumItems, 8, 0, 0},
};

const hkClassEnum *hkbRoleAttributeRoleEnum = reinterpret_cast<const hkClassEnum *>(&hkbRoleAttributeEnums[0]);
const hkClassEnum *hkbRoleAttributeRoleFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hkbRoleAttributeEnums[1]);

static const hkInternalClassMember hkbRoleAttributeClass_Members[] = {
    {"role", 0, hkbRoleAttributeRoleEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbRoleAttribute, m_role), 0},
    {"flags", 0, hkbRoleAttributeRoleFlagsEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbRoleAttribute, m_flags), 0},
};

const hkClass hkbRoleAttributeClass(
    "hkbRoleAttribute",
    0,
    sizeof(hkbRoleAttribute),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbRoleAttributeEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkbRoleAttributeClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbRoleAttribute::staticClass() {
    return hkbRoleAttributeClass;
}

static void cleanupLoadedObjecthkbRoleAttribute(void *p) {
    static_cast<hkbRoleAttribute *>(p)->~hkbRoleAttribute();
}

const hkTypeInfo hkbRoleAttributeTypeInfo(
    "hkbRoleAttribute",
    "!hkbRoleAttribute",
    0,
    cleanupLoadedObjecthkbRoleAttribute,
    0,
    sizeof(hkbRoleAttribute));
