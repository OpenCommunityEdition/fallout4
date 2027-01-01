#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/generator/blender/hkbblendergenerator.h"

extern const hkClass hkbBlenderGeneratorClass;
extern const hkClass hkbBlenderGeneratorChildInternalStateClass;
extern const hkTypeInfo hkbBlenderGeneratorChildInternalStateTypeInfo;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbBlenderGeneratorChildClass;
extern const hkClass hkbGeneratorClass;
extern const hkTypeInfo hkbBlenderGeneratorTypeInfo;

static const hkInternalClassMember hkbBlenderGenerator_ChildInternalStateClass_Members[] = {
    {"isActive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGenerator::ChildInternalState, m_isActive), 0},
    {"syncNextFrame", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGenerator::ChildInternalState, m_syncNextFrame), 0},
};

const hkClass hkbBlenderGeneratorChildInternalStateClass(
    "hkbBlenderGeneratorChildInternalState",
    0,
    sizeof(hkbBlenderGenerator::ChildInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBlenderGenerator_ChildInternalStateClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbBlenderGenerator::ChildInternalState::staticClass() {
    return hkbBlenderGeneratorChildInternalStateClass;
}

static void finishLoadedObjecthkbBlenderGeneratorChildInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBlenderGenerator::ChildInternalState(f);
}

static void cleanupLoadedObjecthkbBlenderGeneratorChildInternalState(void *p) {
    static_cast<hkbBlenderGenerator::ChildInternalState *>(p)->~ChildInternalState();
}

const hkTypeInfo hkbBlenderGeneratorChildInternalStateTypeInfo(
    "hkbBlenderGeneratorChildInternalState",
    "!hkbBlenderGenerator::ChildInternalState",
    finishLoadedObjecthkbBlenderGeneratorChildInternalState,
    cleanupLoadedObjecthkbBlenderGeneratorChildInternalState,
    0,
    sizeof(hkbBlenderGenerator::ChildInternalState));

static const hkInternalClassEnumItem hkbBlenderGeneratorBlenderFlagsEnumItems[] = {
    {1, "FLAG_SYNC"},
    {4, "FLAG_SMOOTH_GENERATOR_WEIGHTS"},
    {8, "FLAG_DONT_DEACTIVATE_CHILDREN_WITH_ZERO_WEIGHTS"},
    {16, "FLAG_PARAMETRIC_BLEND"},
    {32, "FLAG_IS_PARAMETRIC_BLEND_CYCLIC"},
    {64, "FLAG_FORCE_DENSE_POSE"},
    {128, "FLAG_BLEND_MOTION_OF_ADDITIVE_ANIMATIONS"},
    {256, "FLAG_USE_VELOCITY_SYNCHRONIZATION"},
};

static const hkInternalClassEnum hkbBlenderGeneratorEnums[] = {
    {"BlenderFlags", hkbBlenderGeneratorBlenderFlagsEnumItems, 8, 0, 0},
};

const hkClassEnum *hkbBlenderGeneratorBlenderFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hkbBlenderGeneratorEnums[0]);

static const hkbRoleAttribute hkbBlenderGenerator_referencePoseWeightThreshold_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbBlenderGenerator_referencePoseWeightThreshold_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbBlenderGenerator_referencePoseWeightThreshold_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbBlenderGenerator_referencePoseWeightThreshold_Attributes = {hkbBlenderGenerator_referencePoseWeightThreshold_AttributesList, 1};

static const hkbRoleAttribute hkbBlenderGenerator_blendParameter_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbBlenderGenerator_blendParameter_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbBlenderGenerator_blendParameter_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbBlenderGenerator_blendParameter_Attributes = {hkbBlenderGenerator_blendParameter_AttributesList, 1};

static const hkbRoleAttribute hkbBlenderGenerator_minCyclicBlendParameter_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbBlenderGenerator_minCyclicBlendParameter_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbBlenderGenerator_minCyclicBlendParameter_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbBlenderGenerator_minCyclicBlendParameter_Attributes = {hkbBlenderGenerator_minCyclicBlendParameter_AttributesList, 1};

static const hkbRoleAttribute hkbBlenderGenerator_maxCyclicBlendParameter_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbBlenderGenerator_maxCyclicBlendParameter_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbBlenderGenerator_maxCyclicBlendParameter_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbBlenderGenerator_maxCyclicBlendParameter_Attributes = {hkbBlenderGenerator_maxCyclicBlendParameter_AttributesList, 1};

static const hkbRoleAttribute hkbBlenderGenerator_indexOfSyncMasterChild_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbBlenderGenerator_indexOfSyncMasterChild_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbBlenderGenerator_indexOfSyncMasterChild_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbBlenderGenerator_indexOfSyncMasterChild_Attributes = {hkbBlenderGenerator_indexOfSyncMasterChild_AttributesList, 1};

static const hkbRoleAttribute hkbBlenderGenerator_flags_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbBlenderGenerator_flags_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbBlenderGenerator_flags_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbBlenderGenerator_flags_Attributes = {hkbBlenderGenerator_flags_AttributesList, 1};

static const hkbRoleAttribute hkbBlenderGenerator_subtractLastChild_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbBlenderGenerator_subtractLastChild_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbBlenderGenerator_subtractLastChild_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbBlenderGenerator_subtractLastChild_Attributes = {hkbBlenderGenerator_subtractLastChild_AttributesList, 1};

static const hkbRoleAttribute hkbBlenderGenerator_children_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkInternalCustomAttributes::Attribute hkbBlenderGenerator_children_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbBlenderGenerator_children_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbBlenderGenerator_children_Attributes = {hkbBlenderGenerator_children_AttributesList, 1};

const hkInternalClassMember hkbBlenderGenerator::Members[] = {
    {"referencePoseWeightThreshold", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGenerator, m_referencePoseWeightThreshold), &hkbBlenderGenerator_referencePoseWeightThreshold_Attributes},
    {"blendParameter", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGenerator, m_blendParameter), &hkbBlenderGenerator_blendParameter_Attributes},
    {"minCyclicBlendParameter", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGenerator, m_minCyclicBlendParameter), &hkbBlenderGenerator_minCyclicBlendParameter_Attributes},
    {"maxCyclicBlendParameter", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGenerator, m_maxCyclicBlendParameter), &hkbBlenderGenerator_maxCyclicBlendParameter_Attributes},
    {"indexOfSyncMasterChild", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGenerator, m_indexOfSyncMasterChild), &hkbBlenderGenerator_indexOfSyncMasterChild_Attributes},
    {"flags", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGenerator, m_flags), &hkbBlenderGenerator_flags_Attributes},
    {"subtractLastChild", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlenderGenerator, m_subtractLastChild), &hkbBlenderGenerator_subtractLastChild_Attributes},
    {"children", &hkbBlenderGeneratorChildClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbBlenderGenerator, m_children), &hkbBlenderGenerator_children_Attributes},
    {"childrenInternalStates", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlenderGenerator, m_childrenInternalStates), 0},
    {"sortedChildren", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlenderGenerator, m_sortedChildren), 0},
    {"endIntervalWeight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlenderGenerator, m_endIntervalWeight), 0},
    {"numActiveChildren", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlenderGenerator, m_numActiveChildren), 0},
    {"beginIntervalIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlenderGenerator, m_beginIntervalIndex), 0},
    {"endIntervalIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlenderGenerator, m_endIntervalIndex), 0},
    {"initSync", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlenderGenerator, m_initSync), 0},
    {"doSubtractiveBlend", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlenderGenerator, m_doSubtractiveBlend), 0},
};

namespace {
struct hkbBlenderGenerator_DefaultStruct {
    int s_defaultOffsets[16];
    float m_maxCyclicBlendParameter;
    short m_indexOfSyncMasterChild;
};
const hkbBlenderGenerator_DefaultStruct hkbBlenderGenerator_Default = {
    {
        -2, -2, -2, HK_OFFSET_OF(hkbBlenderGenerator_DefaultStruct, m_maxCyclicBlendParameter),
        HK_OFFSET_OF(hkbBlenderGenerator_DefaultStruct, m_indexOfSyncMasterChild), -2, -2, -1, -1, -1, -1, -1, -1, -1, -1, -1
    },
    1.0f,
    -1,
};
}  // namespace

const hkClass hkbBlenderGeneratorClass(
    "hkbBlenderGenerator",
    &hkbGeneratorClass,
    sizeof(hkbBlenderGenerator),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbBlenderGeneratorEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbBlenderGenerator::Members),
    16,
    &hkbBlenderGenerator_Default,
    0,
    0,
    1);

const hkClass &hkbBlenderGenerator::staticClass() {
    return hkbBlenderGeneratorClass;
}

static void finishLoadedObjecthkbBlenderGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBlenderGenerator(f);
}

static void cleanupLoadedObjecthkbBlenderGenerator(void *p) {
    static_cast<hkbBlenderGenerator *>(p)->~hkbBlenderGenerator();
}

static const void *getVtablehkbBlenderGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBlenderGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBlenderGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbBlenderGeneratorTypeInfo(
    "hkbBlenderGenerator",
    "!hkbBlenderGenerator",
    finishLoadedObjecthkbBlenderGenerator,
    cleanupLoadedObjecthkbBlenderGenerator,
    getVtablehkbBlenderGenerator(),
    sizeof(hkbBlenderGenerator));
