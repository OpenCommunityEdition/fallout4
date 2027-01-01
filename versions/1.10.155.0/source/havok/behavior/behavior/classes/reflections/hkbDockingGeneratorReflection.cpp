#include "havok/behavior/behavior/generator/docking/hkbdockinggenerator.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbDockingGeneratorClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClassEnum *hkbDockingGeneratorBlendTypeEnum;
extern const hkClassEnum *hkbDockingGeneratorDockingFlagBitsEnum;
extern const hkClass hkbGeneratorClass;
extern const hkTypeInfo hkbDockingGeneratorTypeInfo;

static const hkInternalClassEnumItem hkbDockingGeneratorBlendTypeEnumItems[] = {
    {0, "BLEND_TYPE_BLEND_IN"},
    {1, "BLEND_TYPE_FULL_ON"},
};

static const hkInternalClassEnumItem hkbDockingGeneratorDockingFlagBitsEnumItems[] = {
    {0, "FLAG_NONE"},
    {1, "FLAG_DOCK_TO_FUTURE_POSITION"},
    {2, "FLAG_OVERRIDE_MOTION"},
};

static const hkInternalClassEnum hkbDockingGeneratorEnums[] = {
    {"BlendType", hkbDockingGeneratorBlendTypeEnumItems, 2, 0, 0},
    {"DockingFlagBits", hkbDockingGeneratorDockingFlagBitsEnumItems, 3, 0, 0},
};

const hkClassEnum *hkbDockingGeneratorBlendTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkbDockingGeneratorEnums[0]);
const hkClassEnum *hkbDockingGeneratorDockingFlagBitsEnum = reinterpret_cast<const hkClassEnum *>(&hkbDockingGeneratorEnums[1]);

static const hkbRoleAttribute hkbDockingGenerator_dockingBone_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbDockingGenerator_dockingBone_hkUi = {true, true, hkUiAttribute::NONE, "Docking Bone Index", "Docking Bone", "", false, false, false};
static const hkDescriptionAttribute hkbDockingGenerator_dockingBone_hkDescription = {"The bone to align while docking."};
static const hkInternalCustomAttributes::Attribute hkbDockingGenerator_dockingBone_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbDockingGenerator_dockingBone_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbDockingGenerator_dockingBone_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbDockingGenerator_dockingBone_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDockingGenerator_dockingBone_Attributes = {hkbDockingGenerator_dockingBone_AttributesList, 3};

static const hkDescriptionAttribute hkbDockingGenerator_translationOffset_hkDescription = {"The translational offset applied to the docking target."};
static const hkInternalCustomAttributes::Attribute hkbDockingGenerator_translationOffset_AttributesList[] = {
    {"hk.Description", &hkbDockingGenerator_translationOffset_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDockingGenerator_translationOffset_Attributes = {hkbDockingGenerator_translationOffset_AttributesList, 1};

static const hkDescriptionAttribute hkbDockingGenerator_rotationOffset_hkDescription = {"The rotational offset applied to the docking target."};
static const hkInternalCustomAttributes::Attribute hkbDockingGenerator_rotationOffset_AttributesList[] = {
    {"hk.Description", &hkbDockingGenerator_rotationOffset_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDockingGenerator_rotationOffset_Attributes = {hkbDockingGenerator_rotationOffset_AttributesList, 1};

static const hkDescriptionAttribute hkbDockingGenerator_blendType_hkDescription = {"The blend type determines how the docking correction is blended."};
static const hkInternalCustomAttributes::Attribute hkbDockingGenerator_blendType_AttributesList[] = {
    {"hk.Description", &hkbDockingGenerator_blendType_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDockingGenerator_blendType_Attributes = {hkbDockingGenerator_blendType_AttributesList, 1};

static const hkDescriptionAttribute hkbDockingGenerator_flags_hkDescription = {"Flags that modify the behavior of the docking generator."};
static const hkInternalCustomAttributes::Attribute hkbDockingGenerator_flags_AttributesList[] = {
    {"hk.Description", &hkbDockingGenerator_flags_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDockingGenerator_flags_Attributes = {hkbDockingGenerator_flags_AttributesList, 1};

static const hkDescriptionAttribute hkbDockingGenerator_child_hkDescription = {"The underlying generator that plays while docking happens."};
static const hkInternalCustomAttributes::Attribute hkbDockingGenerator_child_AttributesList[] = {
    {"hk.Description", &hkbDockingGenerator_child_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDockingGenerator_child_Attributes = {hkbDockingGenerator_child_AttributesList, 1};

static const hkbRoleAttribute hkbDockingGenerator_intervalStart_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbDockingGenerator_intervalStart_hkDescription = {"Event which optionally defines the start of the docking interval.  This must be specified in a child clip generator."};
static const hkInternalCustomAttributes::Attribute hkbDockingGenerator_intervalStart_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbDockingGenerator_intervalStart_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbDockingGenerator_intervalStart_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDockingGenerator_intervalStart_Attributes = {hkbDockingGenerator_intervalStart_AttributesList, 2};

static const hkbRoleAttribute hkbDockingGenerator_intervalEnd_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbDockingGenerator_intervalEnd_hkDescription = {"Event which optionally defines the end of the docking interval.  This must be specified in a child clip generator."};
static const hkInternalCustomAttributes::Attribute hkbDockingGenerator_intervalEnd_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbDockingGenerator_intervalEnd_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbDockingGenerator_intervalEnd_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDockingGenerator_intervalEnd_Attributes = {hkbDockingGenerator_intervalEnd_AttributesList, 2};

const hkInternalClassMember hkbDockingGenerator::Members[] = {
    {"dockingBone", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDockingGenerator, m_dockingBone), &hkbDockingGenerator_dockingBone_Attributes},
    {"translationOffset", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDockingGenerator, m_translationOffset), &hkbDockingGenerator_translationOffset_Attributes},
    {"rotationOffset", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDockingGenerator, m_rotationOffset), &hkbDockingGenerator_rotationOffset_Attributes},
    {"blendType", 0, hkbDockingGeneratorBlendTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbDockingGenerator, m_blendType), &hkbDockingGenerator_blendType_Attributes},
    {"flags", 0, hkbDockingGeneratorDockingFlagBitsEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkbDockingGenerator, m_flags), &hkbDockingGenerator_flags_Attributes},
    {"child", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbDockingGenerator, m_child), &hkbDockingGenerator_child_Attributes},
    {"intervalStart", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDockingGenerator, m_intervalStart), &hkbDockingGenerator_intervalStart_Attributes},
    {"intervalEnd", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDockingGenerator, m_intervalEnd), &hkbDockingGenerator_intervalEnd_Attributes},
    {"localTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbDockingGenerator, m_localTime), 0},
    {"previousLocalTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbDockingGenerator, m_previousLocalTime), 0},
    {"intervalStartLocalTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbDockingGenerator, m_intervalStartLocalTime), 0},
    {"intervalEndLocalTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbDockingGenerator, m_intervalEndLocalTime), 0},
};

namespace {
struct hkbDockingGenerator_DefaultStruct {
    int s_defaultOffsets[12];
    short m_dockingBone;
    unsigned short m_flags;
    int m_intervalStart;
    int m_intervalEnd;
};
const hkbDockingGenerator_DefaultStruct hkbDockingGenerator_Default = {
    {
        HK_OFFSET_OF(hkbDockingGenerator_DefaultStruct, m_dockingBone), -1, -1, -1, HK_OFFSET_OF(hkbDockingGenerator_DefaultStruct,
        m_flags), -1, HK_OFFSET_OF(hkbDockingGenerator_DefaultStruct, m_intervalStart),
        HK_OFFSET_OF(hkbDockingGenerator_DefaultStruct, m_intervalEnd), -1, -1, -1, -1
    },
    -1,
    0,
    -1,
    -1,
};
}  // namespace

const hkClass hkbDockingGeneratorClass(
    "hkbDockingGenerator",
    &hkbGeneratorClass,
    sizeof(hkbDockingGenerator),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbDockingGeneratorEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkbDockingGenerator::Members),
    12,
    &hkbDockingGenerator_Default,
    0,
    0,
    1);

const hkClass &hkbDockingGenerator::staticClass() {
    return hkbDockingGeneratorClass;
}

static void finishLoadedObjecthkbDockingGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbDockingGenerator(f);
}

static void cleanupLoadedObjecthkbDockingGenerator(void *p) {
    static_cast<hkbDockingGenerator *>(p)->~hkbDockingGenerator();
}

static const void *getVtablehkbDockingGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbDockingGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbDockingGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbDockingGeneratorTypeInfo(
    "hkbDockingGenerator",
    "!hkbDockingGenerator",
    finishLoadedObjecthkbDockingGenerator,
    cleanupLoadedObjecthkbDockingGenerator,
    getVtablehkbDockingGenerator(),
    sizeof(hkbDockingGenerator));
