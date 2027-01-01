#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayergenerator.h"

extern const hkClass hkbLayerGeneratorClass;
extern const hkClass hkbLayerGeneratorLayerInternalStateClass;
extern const hkTypeInfo hkbLayerGeneratorLayerInternalStateTypeInfo;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbLayerClass;
extern const hkClassEnum *hkbLayerGeneratorLayerFlagBitsEnum;
extern const hkClass hkbGeneratorClass;
extern const hkTypeInfo hkbLayerGeneratorTypeInfo;

static const hkInternalClassEnumItem hkbLayerGeneratorLayerInternalStateFadingStateEnumItems[] = {
    {0, "FADING_STATE_NONE"},
    {1, "FADING_STATE_IN"},
    {2, "FADING_STATE_OUT"},
};

static const hkInternalClassEnum hkbLayerGeneratorLayerInternalStateEnums[] = {
    {"FadingState", hkbLayerGeneratorLayerInternalStateFadingStateEnumItems, 3, 0, 0},
};

const hkClassEnum *hkbLayerGeneratorLayerInternalStateFadingStateEnum = reinterpret_cast<const hkClassEnum *>(&hkbLayerGeneratorLayerInternalStateEnums[0]);

static const hkInternalClassMember hkbLayerGenerator_LayerInternalStateClass_Members[] = {
    {"weight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayerGenerator::LayerInternalState, m_weight), 0},
    {"timeElapsed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayerGenerator::LayerInternalState, m_timeElapsed), 0},
    {"onFraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayerGenerator::LayerInternalState, m_onFraction), 0},
    {"fadingState", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbLayerGenerator::LayerInternalState, m_fadingState), 0},
    {"useMotion", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayerGenerator::LayerInternalState, m_useMotion), 0},
    {"syncNextFrame", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayerGenerator::LayerInternalState, m_syncNextFrame), 0},
    {"isActive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayerGenerator::LayerInternalState, m_isActive), 0},
};

const hkClass hkbLayerGeneratorLayerInternalStateClass(
    "hkbLayerGeneratorLayerInternalState",
    0,
    sizeof(hkbLayerGenerator::LayerInternalState),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbLayerGeneratorLayerInternalStateEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbLayerGenerator_LayerInternalStateClass_Members),
    7,
    0,
    0,
    0,
    0);

const hkClass &hkbLayerGenerator::LayerInternalState::staticClass() {
    return hkbLayerGeneratorLayerInternalStateClass;
}

static void finishLoadedObjecthkbLayerGeneratorLayerInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbLayerGenerator::LayerInternalState(f);
}

static void cleanupLoadedObjecthkbLayerGeneratorLayerInternalState(void *p) {
    static_cast<hkbLayerGenerator::LayerInternalState *>(p)->~LayerInternalState();
}

const hkTypeInfo hkbLayerGeneratorLayerInternalStateTypeInfo(
    "hkbLayerGeneratorLayerInternalState",
    "!hkbLayerGenerator::LayerInternalState",
    finishLoadedObjecthkbLayerGeneratorLayerInternalState,
    cleanupLoadedObjecthkbLayerGeneratorLayerInternalState,
    0,
    sizeof(hkbLayerGenerator::LayerInternalState));

static const hkInternalClassEnumItem hkbLayerGeneratorLayerFlagBitsEnumItems[] = {
    {1, "FLAG_SYNC"},
};

static const hkInternalClassEnum hkbLayerGeneratorEnums[] = {
    {"LayerFlagBits", hkbLayerGeneratorLayerFlagBitsEnumItems, 1, 0, 0},
};

const hkClassEnum *hkbLayerGeneratorLayerFlagBitsEnum = reinterpret_cast<const hkClassEnum *>(&hkbLayerGeneratorEnums[0]);

static const hkbRoleAttribute hkbLayerGenerator_layers_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkInternalCustomAttributes::Attribute hkbLayerGenerator_layers_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLayerGenerator_layers_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbLayerGenerator_layers_Attributes = {hkbLayerGenerator_layers_AttributesList, 1};

static const hkbRoleAttribute hkbLayerGenerator_indexOfSyncMasterChild_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbLayerGenerator_indexOfSyncMasterChild_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLayerGenerator_indexOfSyncMasterChild_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbLayerGenerator_indexOfSyncMasterChild_Attributes = {hkbLayerGenerator_indexOfSyncMasterChild_AttributesList, 1};

static const hkbRoleAttribute hkbLayerGenerator_flags_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbLayerGenerator_flags_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLayerGenerator_flags_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbLayerGenerator_flags_Attributes = {hkbLayerGenerator_flags_AttributesList, 1};

const hkInternalClassMember hkbLayerGenerator::Members[] = {
    {"layers", &hkbLayerClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbLayerGenerator, m_layers), &hkbLayerGenerator_layers_Attributes},
    {"indexOfSyncMasterChild", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayerGenerator, m_indexOfSyncMasterChild), &hkbLayerGenerator_indexOfSyncMasterChild_Attributes},
    {"flags", 0, hkbLayerGeneratorLayerFlagBitsEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkbLayerGenerator, m_flags), &hkbLayerGenerator_flags_Attributes},
    {"numActiveLayers", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbLayerGenerator, m_numActiveLayers), 0},
    {"layerInternalStates", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbLayerGenerator, m_layerInternalStates), 0},
    {"initSync", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbLayerGenerator, m_initSync), 0},
};

namespace {
struct hkbLayerGenerator_DefaultStruct {
    int s_defaultOffsets[6];
    short m_indexOfSyncMasterChild;
};
const hkbLayerGenerator_DefaultStruct hkbLayerGenerator_Default = {
    {-1, HK_OFFSET_OF(hkbLayerGenerator_DefaultStruct, m_indexOfSyncMasterChild), -2, -1, -1, -1},
    -1,
};
}  // namespace

const hkClass hkbLayerGeneratorClass(
    "hkbLayerGenerator",
    &hkbGeneratorClass,
    sizeof(hkbLayerGenerator),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbLayerGeneratorEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbLayerGenerator::Members),
    6,
    &hkbLayerGenerator_Default,
    0,
    0,
    0);

const hkClass &hkbLayerGenerator::staticClass() {
    return hkbLayerGeneratorClass;
}

static void finishLoadedObjecthkbLayerGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbLayerGenerator(f);
}

static void cleanupLoadedObjecthkbLayerGenerator(void *p) {
    static_cast<hkbLayerGenerator *>(p)->~hkbLayerGenerator();
}

static const void *getVtablehkbLayerGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbLayerGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbLayerGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbLayerGeneratorTypeInfo(
    "hkbLayerGenerator",
    "!hkbLayerGenerator",
    finishLoadedObjecthkbLayerGenerator,
    cleanupLoadedObjecthkbLayerGenerator,
    getVtablehkbLayerGenerator(),
    sizeof(hkbLayerGenerator));
