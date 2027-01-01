#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkclassversion1class.local.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"

extern const hkClass hkClassVersion3Class;
extern const hkClass hkClassEnumClass;
extern const hkClassEnum *hkClassMemberVersion3TypeEnum;
extern const hkClassEnum *hkClassMemberVersion3FlagValuesEnum;
extern const hkClass hkCustomAttributesClass;
extern const hkClass hkClassMemberVersion3Class;
extern const hkClassEnum *hkClassVersion3FlagValuesEnum;
extern const hkClass hkClassEnumItemVersion1Class;
extern const hkClass hkClassEnumVersion1Class;
extern hkInternalClassMember hkClassMemberVersion1Class_Members[];
extern const hkClass hkClassMemberVersion1Class;
extern const hkClass hkClassVersion1Class;
extern const hkClassEnum *hkClassMemberVersion1TypeEnum;
extern const hkClass hkClassVersion2Class;

const hkClass hkClassVersion1Class("hkClass", 0, 64, 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkClassVersion1::Members), 7, 0,
    0, 0, 0);

const hkClass hkClassVersion2Class("hkClass", 0, 64, 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkClassVersion2::Members), 7, 0,
    0, 0, 0);

hkInternalClassMember hkClassMemberVersion1Class_Members[] = {
    { "name", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 0, 0 },
    { "class", &hkClassVersion1Class, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE, 8, 0 },
    { "enum", &hkClassEnumVersion1Class, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE, 16, 0 },
    { "type", 0, hkClassMemberVersion1TypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, hkClassMember::FLAGS_NONE, 24, 0 },
    { "subtype", 0, hkClassMemberVersion1TypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, hkClassMember::FLAGS_NONE, 25,
        0 },
    { "cArraySize", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 26, 0 },
    { "flags", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 28, 0 },
    { "offset", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 30, 0 },
};

const hkInternalClassEnumItem hkClassMemberVersion1TypeEnumItems[] = {
    { 0, "TYPE_VOID" },
    { 1, "TYPE_BOOL" },
    { 2, "TYPE_CHAR" },
    { 3, "TYPE_INT8" },
    { 4, "TYPE_UINT8" },
    { 5, "TYPE_INT16" },
    { 6, "TYPE_UINT16" },
    { 7, "TYPE_INT32" },
    { 8, "TYPE_UINT32" },
    { 9, "TYPE_INT64" },
    { 10, "TYPE_UINT64" },
    { 11, "TYPE_REAL" },
    { 12, "TYPE_VECTOR4" },
    { 13, "TYPE_QUATERNION" },
    { 14, "TYPE_MATRIX3" },
    { 15, "TYPE_ROTATION" },
    { 16, "TYPE_QSTRANSFORM" },
    { 17, "TYPE_MATRIX4" },
    { 18, "TYPE_TRANSFORM" },
    { 19, "TYPE_ZERO" },
    { 20, "TYPE_POINTER" },
    { 21, "TYPE_FUNCTIONPOINTER" },
    { 22, "TYPE_ARRAY" },
    { 23, "TYPE_INPLACEARRAY" },
    { 24, "TYPE_ENUM" },
    { 25, "TYPE_STRUCT" },
    { 26, "TYPE_SIMPLEARRAY" },
    { 27, "TYPE_HOMOGENEOUSARRAY" },
    { 28, "TYPE_VARIANT" },
    { 29, "TYPE_CSTRING" },
    { 30, "TYPE_ULONG" },
    { 31, "TYPE_FLAGS" },
    { 32, "TYPE_MAX" },
};

const hkInternalClassEnumItem hkClassMemberVersion1FlagsEnumItems[] = {
    { 1, "POINTER_OPTIONAL" },
    { 2, "POINTER_VOIDSTAR" },
    { 8, "ENUM_8" },
    { 16, "ENUM_16" },
    { 32, "ENUM_32" },
    { 64, "ARRAY_RAWDATA" },
};

const hkInternalClassEnumItem hkClassMemberVersion1RangeEnumItems[] = {
    { 0, "INVALID" },
    { 1, "DEFAULT" },
    { 2, "ABS_MIN" },
    { 4, "ABS_MAX" },
    { 8, "SOFT_MIN" },
    { 16, "SOFT_MAX" },
    { 32, "RANGE_MAX" },
};

const hkInternalClassEnum hkClassMemberVersion1Enums[] = {
    { "Type", hkClassMemberVersion1TypeEnumItems, 33, 0, 0 },
    { "Flags", hkClassMemberVersion1FlagsEnumItems, 6, 0, 0 },
    { "Range", hkClassMemberVersion1RangeEnumItems, 7, 0, 0 },
};

const hkClass hkClassMemberVersion1Class("hkClassMember", 0, 32, 0, 0, reinterpret_cast<const hkClassEnum *>(hkClassMemberVersion1Enums),
    3, reinterpret_cast<const hkClassMember *>(hkClassMemberVersion1Class_Members), 8, 0, 0, 0, 0);

const hkClass hkClassEnumItemVersion1Class("hkClassEnumItem", 0, 16, 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkClassEnumVersion1::Item::Members), 2, 0, 0, 0, 0);

const hkClass hkClassEnumVersion1Class("hkClassEnum", 0, 24, 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkClassEnumVersion1::Members), 2, 0, 0, 0, 0);

const hkInternalClassMember hkClassMemberVersion3::Members[] = {
    { "name", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 0, 0 },
    { "class", &hkClassVersion3Class, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE, 8, 0 },
    { "enum", &hkClassEnumClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE, 16, 0 },
    { "type", 0, hkClassMemberVersion3TypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, hkClassMember::FLAGS_NONE, 24, 0 },
    { "subtype", 0, hkClassMemberVersion3TypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, hkClassMember::FLAGS_NONE, 25,
        0 },
    { "cArraySize", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 26, 0 },
    { "flags", 0, hkClassMemberVersion3FlagValuesEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT16, 0, hkClassMember::FLAGS_NONE,
        28, 0 },
    { "offset", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 30, 0 },
    { "attributes", &hkCustomAttributesClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0,
        hkClassMember::SERIALIZE_IGNORED, 32, 0 },
};

const hkInternalClassEnumItem hkClassMemberVersion3TypeEnumItems[] = {
    { 0, "TYPE_VOID" },
    { 1, "TYPE_BOOL" },
    { 2, "TYPE_CHAR" },
    { 3, "TYPE_INT8" },
    { 4, "TYPE_UINT8" },
    { 5, "TYPE_INT16" },
    { 6, "TYPE_UINT16" },
    { 7, "TYPE_INT32" },
    { 8, "TYPE_UINT32" },
    { 9, "TYPE_INT64" },
    { 10, "TYPE_UINT64" },
    { 11, "TYPE_REAL" },
    { 12, "TYPE_VECTOR4" },
    { 13, "TYPE_QUATERNION" },
    { 14, "TYPE_MATRIX3" },
    { 15, "TYPE_ROTATION" },
    { 16, "TYPE_QSTRANSFORM" },
    { 17, "TYPE_MATRIX4" },
    { 18, "TYPE_TRANSFORM" },
    { 19, "TYPE_ZERO" },
    { 20, "TYPE_POINTER" },
    { 21, "TYPE_FUNCTIONPOINTER" },
    { 22, "TYPE_ARRAY" },
    { 23, "TYPE_INPLACEARRAY" },
    { 24, "TYPE_ENUM" },
    { 25, "TYPE_STRUCT" },
    { 26, "TYPE_SIMPLEARRAY" },
    { 27, "TYPE_HOMOGENEOUSARRAY" },
    { 28, "TYPE_VARIANT" },
    { 29, "TYPE_CSTRING" },
    { 30, "TYPE_ULONG" },
    { 31, "TYPE_FLAGS" },
    { 32, "TYPE_HALF" },
    { 33, "TYPE_STRINGPTR" },
    { 34, "TYPE_MAX" },
};

const hkInternalClassEnumItem hkClassMemberVersion3FlagValuesEnumItems[] = {
    { 0, "FLAGS_NONE" },
    { 128, "ALIGN_8" },
    { 256, "ALIGN_16" },
    { 512, "NOT_OWNED" },
    { 1024, "SERIALIZE_IGNORED" },
};

const hkInternalClassEnumItem hkClassMemberVersion3DeprecatedFlagValuesEnumItems[] = {
    { 8, "DEPRECATED_SIZE_8" },
    { 8, "DEPRECATED_ENUM_8" },
    { 16, "DEPRECATED_SIZE_16" },
    { 16, "DEPRECATED_ENUM_16" },
    { 32, "DEPRECATED_SIZE_32" },
    { 32, "DEPRECATED_ENUM_32" },
};

const hkInternalClassEnum hkClassMemberVersion3Enums[] = {
    { "Type", hkClassMemberVersion3TypeEnumItems, 35, 0, 0 },
    { "FlagValues", hkClassMemberVersion3FlagValuesEnumItems, 5, 0, 0 },
    { "DeprecatedFlagValues", hkClassMemberVersion3DeprecatedFlagValuesEnumItems, 6, 0, 0 },
};

const hkClass hkClassMemberVersion3Class("hkClassMember", 0, sizeof(hkClassMember), 0, 0,
    reinterpret_cast<const hkClassEnum *>(hkClassMemberVersion3Enums), 3,
    reinterpret_cast<const hkClassMember *>(hkClassMemberVersion3::Members), 9, 0, 0, 0, 0);

const hkInternalClassMember hkClassVersion3::Members[] = {
    { "name", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 0, 0 },
    { "parent", &hkClassVersion3Class, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE, 8, 0 },
    { "objectSize", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 16, 0 },
    { "numImplementedInterfaces", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 20, 0 },
    { "declaredEnums", &hkClassEnumClass, 0, hkClassMember::TYPE_SIMPLEARRAY, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE, 24,
        0 },
    { "declaredMembers", &hkClassMemberVersion3Class, 0, hkClassMember::TYPE_SIMPLEARRAY, hkClassMember::TYPE_STRUCT, 0,
        hkClassMember::FLAGS_NONE, 40, 0 },
    { "defaults", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, 56, 0 },
    { "attributes", &hkCustomAttributesClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0,
        hkClassMember::SERIALIZE_IGNORED, 64, 0 },
    { "flags", 0, hkClassVersion3FlagValuesEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT32, 0, hkClassMember::FLAGS_NONE, 72,
        0 },
    { "describedVersion", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 76, 0 },
};

const hkInternalClassEnumItem hkClassVersion3SignatureFlagsEnumItems[] = {
    { 1, "SIGNATURE_LOCAL" },
};

const hkInternalClassEnumItem hkClassVersion3FlagValuesEnumItems[] = {
    { 0, "FLAGS_NONE" },
    { 1, "FLAGS_NOT_SERIALIZABLE" },
};

const hkInternalClassEnum hkClassVersion3Enums[] = {
    { "SignatureFlags", hkClassVersion3SignatureFlagsEnumItems, 1, 0, 0 },
    { "FlagValues", hkClassVersion3FlagValuesEnumItems, 2, 0, 0 },
};

const hkClass hkClassVersion3Class("hkClass", 0, sizeof(hkClass), 0, 0, reinterpret_cast<const hkClassEnum *>(hkClassVersion3Enums), 2,
    reinterpret_cast<const hkClassMember *>(hkClassVersion3::Members), 10, 0, 0, 0, 0);
