#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayer.h"

extern const hkClass hkbLayerClass;
extern const hkClass hkbGeneratorClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbBoneWeightArrayClass;
extern const hkClass hkbBindableClass;
extern const hkTypeInfo hkbLayerTypeInfo;

static const hkbRoleAttribute hkbLayer_weight_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute hkbLayer_weight_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbLayer_weight_hkDescription = {"The blend weight for this layer."};
static const hkInternalCustomAttributes::Attribute hkbLayer_weight_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLayer_weight_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbLayer_weight_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbLayer_weight_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLayer_weight_Attributes = {hkbLayer_weight_AttributesList, 3};

static const hkbRoleAttribute hkbLayer_boneWeights_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkInternalCustomAttributes::Attribute hkbLayer_boneWeights_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLayer_boneWeights_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbLayer_boneWeights_Attributes = {hkbLayer_boneWeights_AttributesList, 1};

static const hkbRoleAttribute hkbLayer_fadeInDuration_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute hkbLayer_fadeInDuration_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbLayer_fadeInDuration_hkDescription = {"Set the fadeInDuration if the layer needs to be gradually introduced when switching on the layer."};
static const hkInternalCustomAttributes::Attribute hkbLayer_fadeInDuration_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLayer_fadeInDuration_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbLayer_fadeInDuration_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbLayer_fadeInDuration_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLayer_fadeInDuration_Attributes = {hkbLayer_fadeInDuration_AttributesList, 3};

static const hkbRoleAttribute hkbLayer_fadeOutDuration_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute hkbLayer_fadeOutDuration_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbLayer_fadeOutDuration_hkDescription = {"Set the fadeOutDuration if the layer needs to be gradually removed when switching off the layer.."};
static const hkInternalCustomAttributes::Attribute hkbLayer_fadeOutDuration_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLayer_fadeOutDuration_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbLayer_fadeOutDuration_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbLayer_fadeOutDuration_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLayer_fadeOutDuration_Attributes = {hkbLayer_fadeOutDuration_AttributesList, 3};

static const hkbRoleAttribute hkbLayer_onEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbLayer_onEventId_hkDescription = {"Event used to switch on the layer."};
static const hkInternalCustomAttributes::Attribute hkbLayer_onEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLayer_onEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbLayer_onEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLayer_onEventId_Attributes = {hkbLayer_onEventId_AttributesList, 2};

static const hkbRoleAttribute hkbLayer_offEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbLayer_offEventId_hkDescription = {"Event used to switch off the layer."};
static const hkInternalCustomAttributes::Attribute hkbLayer_offEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLayer_offEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbLayer_offEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLayer_offEventId_Attributes = {hkbLayer_offEventId_AttributesList, 2};

static const hkDescriptionAttribute hkbLayer_onByDefault_hkDescription = {"If the layer needs to be on when the hkbLayerGenerator is activated set this to true."};
static const hkInternalCustomAttributes::Attribute hkbLayer_onByDefault_AttributesList[] = {
    {"hk.Description", &hkbLayer_onByDefault_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLayer_onByDefault_Attributes = {hkbLayer_onByDefault_AttributesList, 1};

static const hkDescriptionAttribute hkbLayer_useMotion_hkDescription = {"Set this to true if you want to include the world from model from this layer, false otherwise."};
static const hkInternalCustomAttributes::Attribute hkbLayer_useMotion_AttributesList[] = {
    {"hk.Description", &hkbLayer_useMotion_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLayer_useMotion_Attributes = {hkbLayer_useMotion_AttributesList, 1};

static const hkDescriptionAttribute hkbLayer_forceFullFadeDurations_hkDescription = {"When enabled, forces the entire duration of the fade to play even when interrupting a currently active fade.  Otherwise, it will start the new fade from the point where the currently active fade left off."};
static const hkInternalCustomAttributes::Attribute hkbLayer_forceFullFadeDurations_AttributesList[] = {
    {"hk.Description", &hkbLayer_forceFullFadeDurations_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLayer_forceFullFadeDurations_Attributes = {hkbLayer_forceFullFadeDurations_AttributesList, 1};

static const hkInternalClassMember hkbLayerClass_Members[] = {
    {"generator", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkbLayer, m_generator), 0},
    {"weight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayer, m_weight), &hkbLayer_weight_Attributes},
    {"boneWeights", &hkbBoneWeightArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbLayer, m_boneWeights), &hkbLayer_boneWeights_Attributes},
    {"fadeInDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayer, m_fadeInDuration), &hkbLayer_fadeInDuration_Attributes},
    {"fadeOutDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayer, m_fadeOutDuration), &hkbLayer_fadeOutDuration_Attributes},
    {"onEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayer, m_onEventId), &hkbLayer_onEventId_Attributes},
    {"offEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayer, m_offEventId), &hkbLayer_offEventId_Attributes},
    {"onByDefault", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayer, m_onByDefault), &hkbLayer_onByDefault_Attributes},
    {"useMotion", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayer, m_useMotion), &hkbLayer_useMotion_Attributes},
    {"forceFullFadeDurations", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayer, m_forceFullFadeDurations), &hkbLayer_forceFullFadeDurations_Attributes},
};

namespace {
struct hkbLayer_DefaultStruct {
    int s_defaultOffsets[10];
    float m_weight;
    int m_onEventId;
    int m_offEventId;
    signed char m_useMotion;
};
const hkbLayer_DefaultStruct hkbLayer_Default = {
    {
        -1, HK_OFFSET_OF(hkbLayer_DefaultStruct, m_weight), -1, -2, -2, HK_OFFSET_OF(hkbLayer_DefaultStruct, m_onEventId),
        HK_OFFSET_OF(hkbLayer_DefaultStruct, m_offEventId), -2, HK_OFFSET_OF(hkbLayer_DefaultStruct, m_useMotion), -2
    },
    1.0f,
    -1,
    -1,
    1,
};
}  // namespace

const hkClass hkbLayerClass(
    "hkbLayer",
    &hkbBindableClass,
    sizeof(hkbLayer),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbLayerClass_Members),
    10,
    &hkbLayer_Default,
    0,
    0,
    1);

const hkClass &hkbLayer::staticClass() {
    return hkbLayerClass;
}

static void finishLoadedObjecthkbLayer(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbLayer(f);
}

static void cleanupLoadedObjecthkbLayer(void *p) {
    static_cast<hkbLayer *>(p)->~hkbLayer();
}

static const void *getVtablehkbLayer() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbLayer)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbLayer(f);
    return u.pointer;
}

const hkTypeInfo hkbLayerTypeInfo(
    "hkbLayer",
    "!hkbLayer",
    finishLoadedObjecthkbLayer,
    cleanupLoadedObjecthkbLayer,
    getVtablehkbLayer(),
    sizeof(hkbLayer));
