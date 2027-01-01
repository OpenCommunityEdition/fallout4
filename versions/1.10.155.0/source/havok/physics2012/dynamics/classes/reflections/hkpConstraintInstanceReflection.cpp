#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"

extern const hkClass hkpConstraintInstanceSmallArraySerializeOverrideTypeClass;
extern const hkClass hkpConstraintInstanceClass;
extern const hkTypeInfo hkpConstraintInstanceSmallArraySerializeOverrideTypeTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkClass hkpModifierConstraintAtomClass;
extern const hkClass hkpEntityClass;
extern const hkClassEnum *hkpConstraintInstanceConstraintPriorityEnum;
extern const hkClassEnum *hkpConstraintInstanceOnDestructionRemapInfoEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkpConstraintInstanceTypeInfo;

static const hkInternalClassMember hkpConstraintInstance_SmallArraySerializeOverrideTypeClass_Members[] = {
    {"data", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpConstraintInstance::SmallArraySerializeOverrideType, m_data), 0},
    {"size", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConstraintInstance::SmallArraySerializeOverrideType, m_size), 0},
    {"capacityAndFlags", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConstraintInstance::SmallArraySerializeOverrideType, m_capacityAndFlags), 0},
};

const hkClass hkpConstraintInstanceSmallArraySerializeOverrideTypeClass(
    "hkpConstraintInstanceSmallArraySerializeOverrideType",
    0,
    sizeof(hkpConstraintInstance::SmallArraySerializeOverrideType),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpConstraintInstance_SmallArraySerializeOverrideTypeClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkpConstraintInstance::SmallArraySerializeOverrideType::staticClass() {
    return hkpConstraintInstanceSmallArraySerializeOverrideTypeClass;
}

static void cleanupLoadedObjecthkpConstraintInstanceSmallArraySerializeOverrideType(void *p) {
    static_cast<hkpConstraintInstance::SmallArraySerializeOverrideType *>(p)->~SmallArraySerializeOverrideType();
}

const hkTypeInfo hkpConstraintInstanceSmallArraySerializeOverrideTypeTypeInfo(
    "hkpConstraintInstanceSmallArraySerializeOverrideType",
    "!hkpConstraintInstance::SmallArraySerializeOverrideType",
    0,
    cleanupLoadedObjecthkpConstraintInstanceSmallArraySerializeOverrideType,
    0,
    sizeof(hkpConstraintInstance::SmallArraySerializeOverrideType));

static const hkInternalClassEnumItem hkpConstraintInstanceConstraintPriorityEnumItems[] = {
    {0, "PRIORITY_INVALID"},
    {1, "PRIORITY_PSI"},
    {2, "PRIORITY_SIMPLIFIED_TOI_UNUSED"},
    {3, "PRIORITY_TOI"},
    {4, "PRIORITY_TOI_HIGHER"},
    {5, "PRIORITY_TOI_FORCED"},
    {6, "NUM_PRIORITIES"},
};

static const hkInternalClassEnumItem hkpConstraintInstanceInstanceTypeEnumItems[] = {
    {0, "TYPE_NORMAL"},
    {1, "TYPE_CHAIN"},
    {2, "TYPE_DISABLE_SPU"},
};

static const hkInternalClassEnumItem hkpConstraintInstanceAddReferencesEnumItems[] = {
    {0, "DO_NOT_ADD_REFERENCES"},
    {1, "DO_ADD_REFERENCES"},
};

static const hkInternalClassEnumItem hkpConstraintInstanceCloningModeEnumItems[] = {
    {0, "CLONE_SHALLOW_IF_NOT_CONSTRAINED_TO_WORLD"},
    {1, "CLONE_DATAS_WITH_MOTORS"},
    {2, "CLONE_FORCE_SHALLOW"},
};

static const hkInternalClassEnumItem hkpConstraintInstanceOnDestructionRemapInfoEnumItems[] = {
    {0, "ON_DESTRUCTION_REMAP"},
    {1, "ON_DESTRUCTION_REMOVE"},
    {2, "ON_DESTRUCTION_RESET_REMOVE"},
};

static const hkInternalClassEnum hkpConstraintInstanceEnums[] = {
    {"ConstraintPriority", hkpConstraintInstanceConstraintPriorityEnumItems, 7, 0, 0},
    {"InstanceType", hkpConstraintInstanceInstanceTypeEnumItems, 3, 0, 0},
    {"AddReferences", hkpConstraintInstanceAddReferencesEnumItems, 2, 0, 0},
    {"CloningMode", hkpConstraintInstanceCloningModeEnumItems, 3, 0, 0},
    {"OnDestructionRemapInfo", hkpConstraintInstanceOnDestructionRemapInfoEnumItems, 3, 0, 0},
};

const hkClassEnum *hkpConstraintInstanceConstraintPriorityEnum = reinterpret_cast<const hkClassEnum *>(&hkpConstraintInstanceEnums[0]);
const hkClassEnum *hkpConstraintInstanceInstanceTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpConstraintInstanceEnums[1]);
const hkClassEnum *hkpConstraintInstanceAddReferencesEnum = reinterpret_cast<const hkClassEnum *>(&hkpConstraintInstanceEnums[2]);
const hkClassEnum *hkpConstraintInstanceCloningModeEnum = reinterpret_cast<const hkClassEnum *>(&hkpConstraintInstanceEnums[3]);
const hkClassEnum *hkpConstraintInstanceOnDestructionRemapInfoEnum = reinterpret_cast<const hkClassEnum *>(&hkpConstraintInstanceEnums[4]);

const hkInternalClassMember hkpConstraintInstance::Members[] = {
    {"owner", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpConstraintInstance, m_owner), 0},
    {"data", &hkpConstraintDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpConstraintInstance, m_data), 0},
    {"constraintModifiers", &hkpModifierConstraintAtomClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpConstraintInstance, m_constraintModifiers), 0},
    {"entities", &hkpEntityClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 2, 0, HK_OFFSET_OF(hkpConstraintInstance, m_entities), 0},
    {"priority", 0, hkpConstraintInstanceConstraintPriorityEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkpConstraintInstance, m_priority), 0},
    {"wantRuntime", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConstraintInstance, m_wantRuntime), 0},
    {"destructionRemapInfo", 0, hkpConstraintInstanceOnDestructionRemapInfoEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkpConstraintInstance, m_destructionRemapInfo), 0},
    {"listeners", &hkpConstraintInstanceSmallArraySerializeOverrideTypeClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpConstraintInstance, m_listeners), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConstraintInstance, m_name), 0},
    {"userData", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConstraintInstance, m_userData), 0},
    {"internal", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpConstraintInstance, m_internal), 0},
    {"uid", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpConstraintInstance, m_uid), 0},
};

namespace {
struct hkpConstraintInstance_DefaultStruct {
    int s_defaultOffsets[12];
};
const hkpConstraintInstance_DefaultStruct hkpConstraintInstance_Default = {
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -2, -1, -1},
};
}  // namespace

const hkClass hkpConstraintInstanceClass(
    "hkpConstraintInstance",
    &hkReferencedObjectClass,
    sizeof(hkpConstraintInstance),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpConstraintInstanceEnums),
    5,
    reinterpret_cast<const hkClassMember *>(hkpConstraintInstance::Members),
    12,
    &hkpConstraintInstance_Default,
    0,
    0,
    1);

const hkClass &hkpConstraintInstance::staticClass() {
    return hkpConstraintInstanceClass;
}

static void cleanupLoadedObjecthkpConstraintInstance(void *p) {
    static_cast<hkpConstraintInstance *>(p)->~hkpConstraintInstance();
}

static const void *getVtablehkpConstraintInstance() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpConstraintInstance)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpConstraintInstance(f);
    return u.pointer;
}

static void finishLoadedObjecthkpConstraintInstance(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpConstraintInstance(f);
}

const hkTypeInfo hkpConstraintInstanceTypeInfo(
    "hkpConstraintInstance",
    "!hkpConstraintInstance",
    finishLoadedObjecthkpConstraintInstance,
    cleanupLoadedObjecthkpConstraintInstance,
    getVtablehkpConstraintInstance(),
    sizeof(hkpConstraintInstance));
