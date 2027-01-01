#include "havok/behavior/utilities/variables/hkvariabletweakinghelper.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkVariableTweakingHelperClass;
extern const hkClass hkVariableTweakingHelperBoolVariableInfoClass;
extern const hkClass hkVariableTweakingHelperIntVariableInfoClass;
extern const hkClass hkVariableTweakingHelperRealVariableInfoClass;
extern const hkClass hkVariableTweakingHelperVector4VariableInfoClass;
extern const hkTypeInfo hkVariableTweakingHelperBoolVariableInfoTypeInfo;
extern const hkTypeInfo hkVariableTweakingHelperIntVariableInfoTypeInfo;
extern const hkTypeInfo hkVariableTweakingHelperRealVariableInfoTypeInfo;
extern const hkTypeInfo hkVariableTweakingHelperVector4VariableInfoTypeInfo;
extern const hkTypeInfo hkVariableTweakingHelperTypeInfo;

static const hkInternalClassMember hkVariableTweakingHelper_BoolVariableInfoClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::BoolVariableInfo, m_name), 0},
    {"value", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::BoolVariableInfo, m_value), 0},
    {"tweakOn", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::BoolVariableInfo, m_tweakOn), 0},
};

const hkClass hkVariableTweakingHelperBoolVariableInfoClass(
    "hkVariableTweakingHelperBoolVariableInfo",
    0,
    sizeof(hkVariableTweakingHelper::BoolVariableInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkVariableTweakingHelper_BoolVariableInfoClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkVariableTweakingHelper::BoolVariableInfo::staticClass() {
    return hkVariableTweakingHelperBoolVariableInfoClass;
}

static void finishLoadedObjecthkVariableTweakingHelperBoolVariableInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkVariableTweakingHelper::BoolVariableInfo(f);
}

static void cleanupLoadedObjecthkVariableTweakingHelperBoolVariableInfo(void *p) {
    static_cast<hkVariableTweakingHelper::BoolVariableInfo *>(p)->~BoolVariableInfo();
}

const hkTypeInfo hkVariableTweakingHelperBoolVariableInfoTypeInfo(
    "hkVariableTweakingHelperBoolVariableInfo",
    "!hkVariableTweakingHelper::BoolVariableInfo",
    finishLoadedObjecthkVariableTweakingHelperBoolVariableInfo,
    cleanupLoadedObjecthkVariableTweakingHelperBoolVariableInfo,
    0,
    sizeof(hkVariableTweakingHelper::BoolVariableInfo));

static const hkInternalClassMember hkVariableTweakingHelper_IntVariableInfoClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::IntVariableInfo, m_name), 0},
    {"value", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::IntVariableInfo, m_value), 0},
    {"tweakOn", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::IntVariableInfo, m_tweakOn), 0},
};

const hkClass hkVariableTweakingHelperIntVariableInfoClass(
    "hkVariableTweakingHelperIntVariableInfo",
    0,
    sizeof(hkVariableTweakingHelper::IntVariableInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkVariableTweakingHelper_IntVariableInfoClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkVariableTweakingHelper::IntVariableInfo::staticClass() {
    return hkVariableTweakingHelperIntVariableInfoClass;
}

static void finishLoadedObjecthkVariableTweakingHelperIntVariableInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkVariableTweakingHelper::IntVariableInfo(f);
}

static void cleanupLoadedObjecthkVariableTweakingHelperIntVariableInfo(void *p) {
    static_cast<hkVariableTweakingHelper::IntVariableInfo *>(p)->~IntVariableInfo();
}

const hkTypeInfo hkVariableTweakingHelperIntVariableInfoTypeInfo(
    "hkVariableTweakingHelperIntVariableInfo",
    "!hkVariableTweakingHelper::IntVariableInfo",
    finishLoadedObjecthkVariableTweakingHelperIntVariableInfo,
    cleanupLoadedObjecthkVariableTweakingHelperIntVariableInfo,
    0,
    sizeof(hkVariableTweakingHelper::IntVariableInfo));

static const hkInternalClassMember hkVariableTweakingHelper_RealVariableInfoClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::RealVariableInfo, m_name), 0},
    {"value", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::RealVariableInfo, m_value), 0},
    {"tweakOn", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::RealVariableInfo, m_tweakOn), 0},
};

const hkClass hkVariableTweakingHelperRealVariableInfoClass(
    "hkVariableTweakingHelperRealVariableInfo",
    0,
    sizeof(hkVariableTweakingHelper::RealVariableInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkVariableTweakingHelper_RealVariableInfoClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkVariableTweakingHelper::RealVariableInfo::staticClass() {
    return hkVariableTweakingHelperRealVariableInfoClass;
}

static void finishLoadedObjecthkVariableTweakingHelperRealVariableInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkVariableTweakingHelper::RealVariableInfo(f);
}

static void cleanupLoadedObjecthkVariableTweakingHelperRealVariableInfo(void *p) {
    static_cast<hkVariableTweakingHelper::RealVariableInfo *>(p)->~RealVariableInfo();
}

const hkTypeInfo hkVariableTweakingHelperRealVariableInfoTypeInfo(
    "hkVariableTweakingHelperRealVariableInfo",
    "!hkVariableTweakingHelper::RealVariableInfo",
    finishLoadedObjecthkVariableTweakingHelperRealVariableInfo,
    cleanupLoadedObjecthkVariableTweakingHelperRealVariableInfo,
    0,
    sizeof(hkVariableTweakingHelper::RealVariableInfo));

static const hkInternalClassMember hkVariableTweakingHelper_Vector4VariableInfoClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::Vector4VariableInfo, m_name), 0},
    {"x", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::Vector4VariableInfo, m_x), 0},
    {"y", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::Vector4VariableInfo, m_y), 0},
    {"z", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::Vector4VariableInfo, m_z), 0},
    {"w", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::Vector4VariableInfo, m_w), 0},
    {"tweakOn", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper::Vector4VariableInfo, m_tweakOn), 0},
};

const hkClass hkVariableTweakingHelperVector4VariableInfoClass(
    "hkVariableTweakingHelperVector4VariableInfo",
    0,
    sizeof(hkVariableTweakingHelper::Vector4VariableInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkVariableTweakingHelper_Vector4VariableInfoClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hkVariableTweakingHelper::Vector4VariableInfo::staticClass() {
    return hkVariableTweakingHelperVector4VariableInfoClass;
}

static void finishLoadedObjecthkVariableTweakingHelperVector4VariableInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkVariableTweakingHelper::Vector4VariableInfo(f);
}

static void cleanupLoadedObjecthkVariableTweakingHelperVector4VariableInfo(void *p) {
    static_cast<hkVariableTweakingHelper::Vector4VariableInfo *>(p)->~Vector4VariableInfo();
}

const hkTypeInfo hkVariableTweakingHelperVector4VariableInfoTypeInfo(
    "hkVariableTweakingHelperVector4VariableInfo",
    "!hkVariableTweakingHelper::Vector4VariableInfo",
    finishLoadedObjecthkVariableTweakingHelperVector4VariableInfo,
    cleanupLoadedObjecthkVariableTweakingHelperVector4VariableInfo,
    0,
    sizeof(hkVariableTweakingHelper::Vector4VariableInfo));

const hkInternalClassMember hkVariableTweakingHelper::Members[] = {
    {"boolVariableInfo", &hkVariableTweakingHelperBoolVariableInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper, m_boolVariableInfo), 0},
    {"intVariableInfo", &hkVariableTweakingHelperIntVariableInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper, m_intVariableInfo), 0},
    {"realVariableInfo", &hkVariableTweakingHelperRealVariableInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper, m_realVariableInfo), 0},
    {"vector4VariableInfo", &hkVariableTweakingHelperVector4VariableInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkVariableTweakingHelper, m_vector4VariableInfo), 0},
    {"behavior", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkVariableTweakingHelper, m_behavior), 0},
    {"boolIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkVariableTweakingHelper, m_boolIndices), 0},
    {"intIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkVariableTweakingHelper, m_intIndices), 0},
    {"realIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkVariableTweakingHelper, m_realIndices), 0},
    {"vector4Indices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkVariableTweakingHelper, m_vector4Indices), 0},
};

const hkClass hkVariableTweakingHelperClass(
    "hkVariableTweakingHelper",
    0,
    sizeof(hkVariableTweakingHelper),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkVariableTweakingHelper::Members),
    9,
    0,
    0,
    0,
    0);

const hkClass &hkVariableTweakingHelper::staticClass() {
    return hkVariableTweakingHelperClass;
}

static void finishLoadedObjecthkVariableTweakingHelper(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkVariableTweakingHelper(f);
}

static void cleanupLoadedObjecthkVariableTweakingHelper(void *p) {
    static_cast<hkVariableTweakingHelper *>(p)->~hkVariableTweakingHelper();
}

const hkTypeInfo hkVariableTweakingHelperTypeInfo(
    "hkVariableTweakingHelper",
    "!hkVariableTweakingHelper",
    finishLoadedObjecthkVariableTweakingHelper,
    cleanupLoadedObjecthkVariableTweakingHelper,
    0,
    sizeof(hkVariableTweakingHelper));
