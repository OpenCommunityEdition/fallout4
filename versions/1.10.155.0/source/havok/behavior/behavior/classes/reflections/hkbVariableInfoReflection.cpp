#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"

extern const hkClass hkbVariableInfoClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClassEnum *hkbVariableInfoVariableTypeEnum;
extern const hkTypeInfo hkbVariableInfoTypeInfo;

static const hkInternalClassEnumItem hkbVariableInfoVariableTypeEnumItems[] = {
    {-1, "VARIABLE_TYPE_INVALID"},
    {0, "VARIABLE_TYPE_BOOL"},
    {1, "VARIABLE_TYPE_INT8"},
    {2, "VARIABLE_TYPE_INT16"},
    {3, "VARIABLE_TYPE_INT32"},
    {4, "VARIABLE_TYPE_REAL"},
    {5, "VARIABLE_TYPE_POINTER"},
    {6, "VARIABLE_TYPE_VECTOR3"},
    {7, "VARIABLE_TYPE_VECTOR4"},
    {8, "VARIABLE_TYPE_QUATERNION"},
};

static const hkInternalClassEnum hkbVariableInfoEnums[] = {
    {"VariableType", hkbVariableInfoVariableTypeEnumItems, 10, 0, 0},
};

const hkClassEnum *hkbVariableInfoVariableTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkbVariableInfoEnums[0]);

static const hkInternalClassMember hkbVariableInfoClass_Members[] = {
    {"role", &hkbRoleAttributeClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbVariableInfo, m_role), 0},
    {"type", 0, hkbVariableInfoVariableTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbVariableInfo, m_type), 0},
};

const hkClass hkbVariableInfoClass(
    "hkbVariableInfo",
    0,
    sizeof(hkbVariableInfo),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbVariableInfoEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbVariableInfoClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkbVariableInfo::staticClass() {
    return hkbVariableInfoClass;
}

static void cleanupLoadedObjecthkbVariableInfo(void *p) {
    static_cast<hkbVariableInfo *>(p)->~hkbVariableInfo();
}

const hkTypeInfo hkbVariableInfoTypeInfo(
    "hkbVariableInfo",
    "!hkbVariableInfo",
    0,
    cleanupLoadedObjecthkbVariableInfo,
    0,
    sizeof(hkbVariableInfo));
