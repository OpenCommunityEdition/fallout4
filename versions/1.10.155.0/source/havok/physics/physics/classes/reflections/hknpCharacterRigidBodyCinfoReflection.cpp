#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodycinfo.h"

extern const hkClass hknpCharacterRigidBodyCinfoClass;
extern const hkClass hkUiAttributeClass;
extern const hkClass hknpShapeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpCharacterRigidBodyCinfoTypeInfo;

static const hkUiAttribute hknpCharacterRigidBodyCinfo_collisionFilterInfo_hkUi = {false, true, hkUiAttribute::NONE, "", "", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_collisionFilterInfo_AttributesList[] = {
    {"hk.Ui", &hknpCharacterRigidBodyCinfo_collisionFilterInfo_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_collisionFilterInfo_Attributes = {hknpCharacterRigidBodyCinfo_collisionFilterInfo_AttributesList, 1};

static const hkUiAttribute hknpCharacterRigidBodyCinfo_shape_hkUi = {false, true, hkUiAttribute::NONE, "", "", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_shape_AttributesList[] = {
    {"hk.Ui", &hknpCharacterRigidBodyCinfo_shape_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_shape_Attributes = {hknpCharacterRigidBodyCinfo_shape_AttributesList, 1};

static const hkUiAttribute hknpCharacterRigidBodyCinfo_world_hkUi = {false, true, hkUiAttribute::NONE, "", "", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_world_AttributesList[] = {
    {"hk.Ui", &hknpCharacterRigidBodyCinfo_world_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_world_Attributes = {hknpCharacterRigidBodyCinfo_world_AttributesList, 1};

static const hkUiAttribute hknpCharacterRigidBodyCinfo_position_hkUi = {false, true, hkUiAttribute::NONE, "", "", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_position_AttributesList[] = {
    {"hk.Ui", &hknpCharacterRigidBodyCinfo_position_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_position_Attributes = {hknpCharacterRigidBodyCinfo_position_AttributesList, 1};

static const hkUiAttribute hknpCharacterRigidBodyCinfo_orientation_hkUi = {false, true, hkUiAttribute::NONE, "", "", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_orientation_AttributesList[] = {
    {"hk.Ui", &hknpCharacterRigidBodyCinfo_orientation_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_orientation_Attributes = {hknpCharacterRigidBodyCinfo_orientation_AttributesList, 1};

static const hkRangeRealAttribute hknpCharacterRigidBodyCinfo_mass_hkRangeReal(0.0f, 1000.0f, 0.0f, 1000.0f);
static const hkDescriptionAttribute hknpCharacterRigidBodyCinfo_mass_hkDescription = {"The character rigid body mass."};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_mass_AttributesList[] = {
    {"hk.RangeReal", &hknpCharacterRigidBodyCinfo_mass_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpCharacterRigidBodyCinfo_mass_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_mass_Attributes = {hknpCharacterRigidBodyCinfo_mass_AttributesList, 2};

static const hkRangeRealAttribute hknpCharacterRigidBodyCinfo_dynamicFriction_hkRangeReal(0.0f, 4.0f, 0.0f, 4.0f);
static const hkDescriptionAttribute hknpCharacterRigidBodyCinfo_dynamicFriction_hkDescription = {"The dynamic friction of the character rigid body."};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_dynamicFriction_AttributesList[] = {
    {"hk.RangeReal", &hknpCharacterRigidBodyCinfo_dynamicFriction_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpCharacterRigidBodyCinfo_dynamicFriction_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_dynamicFriction_Attributes = {hknpCharacterRigidBodyCinfo_dynamicFriction_AttributesList, 2};

static const hkRangeRealAttribute hknpCharacterRigidBodyCinfo_staticFriction_hkRangeReal(0.0f, 4.0f, 0.0f, 4.0f);
static const hkDescriptionAttribute hknpCharacterRigidBodyCinfo_staticFriction_hkDescription = {"The static friction of the character rigid body."};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_staticFriction_AttributesList[] = {
    {"hk.RangeReal", &hknpCharacterRigidBodyCinfo_staticFriction_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpCharacterRigidBodyCinfo_staticFriction_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_staticFriction_Attributes = {hknpCharacterRigidBodyCinfo_staticFriction_AttributesList, 2};

static const hkUiAttribute hknpCharacterRigidBodyCinfo_reservedBodyId_hkUi = {false, true, hkUiAttribute::NONE, "", "", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_reservedBodyId_AttributesList[] = {
    {"hk.Ui", &hknpCharacterRigidBodyCinfo_reservedBodyId_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_reservedBodyId_Attributes = {hknpCharacterRigidBodyCinfo_reservedBodyId_AttributesList, 1};

static const hkUiAttribute hknpCharacterRigidBodyCinfo_up_hkUi = {false, true, hkUiAttribute::NONE, "", "", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_up_AttributesList[] = {
    {"hk.Ui", &hknpCharacterRigidBodyCinfo_up_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_up_Attributes = {hknpCharacterRigidBodyCinfo_up_AttributesList, 1};

static const hkRangeRealAttribute hknpCharacterRigidBodyCinfo_maxSlope_hkRangeReal(0.0f, 1.570796f, 0.0f, 1.570796f);
static const hkDescriptionAttribute hknpCharacterRigidBodyCinfo_maxSlope_hkDescription = {"The maximum slope that the character can walk up. This angle is measured in radians from the horizontal. The default value is pi / 3."};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_maxSlope_AttributesList[] = {
    {"hk.RangeReal", &hknpCharacterRigidBodyCinfo_maxSlope_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpCharacterRigidBodyCinfo_maxSlope_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_maxSlope_Attributes = {hknpCharacterRigidBodyCinfo_maxSlope_AttributesList, 2};

static const hkRangeRealAttribute hknpCharacterRigidBodyCinfo_maxForce_hkRangeReal(0.0f, 100000.0f, 0.0f, 100000.0f);
static const hkDescriptionAttribute hknpCharacterRigidBodyCinfo_maxForce_hkDescription = {" The maximum force of character."};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_maxForce_AttributesList[] = {
    {"hk.RangeReal", &hknpCharacterRigidBodyCinfo_maxForce_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpCharacterRigidBodyCinfo_maxForce_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_maxForce_Attributes = {hknpCharacterRigidBodyCinfo_maxForce_AttributesList, 2};

static const hkRangeRealAttribute hknpCharacterRigidBodyCinfo_maxSpeedForSimplexSolver_hkRangeReal(0.0f, 100.0f, 0.0f, 100.0f);
static const hkDescriptionAttribute hknpCharacterRigidBodyCinfo_maxSpeedForSimplexSolver_hkDescription = {"The maximum speed for the simplex solver."};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_maxSpeedForSimplexSolver_AttributesList[] = {
    {"hk.RangeReal", &hknpCharacterRigidBodyCinfo_maxSpeedForSimplexSolver_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpCharacterRigidBodyCinfo_maxSpeedForSimplexSolver_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_maxSpeedForSimplexSolver_Attributes = {hknpCharacterRigidBodyCinfo_maxSpeedForSimplexSolver_AttributesList, 2};

static const hkRangeRealAttribute hknpCharacterRigidBodyCinfo_supportDistance_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hknpCharacterRigidBodyCinfo_supportDistance_hkDescription = {"A character is considered supported if it is less than this distance above its supporting planes."};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_supportDistance_AttributesList[] = {
    {"hk.RangeReal", &hknpCharacterRigidBodyCinfo_supportDistance_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpCharacterRigidBodyCinfo_supportDistance_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_supportDistance_Attributes = {hknpCharacterRigidBodyCinfo_supportDistance_AttributesList, 2};

static const hkRangeRealAttribute hknpCharacterRigidBodyCinfo_hardSupportDistance_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hknpCharacterRigidBodyCinfo_hardSupportDistance_hkDescription = {"A character should keep falling until it is this distance or less from its supporting planes."};
static const hkInternalCustomAttributes::Attribute hknpCharacterRigidBodyCinfo_hardSupportDistance_AttributesList[] = {
    {"hk.RangeReal", &hknpCharacterRigidBodyCinfo_hardSupportDistance_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpCharacterRigidBodyCinfo_hardSupportDistance_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpCharacterRigidBodyCinfo_hardSupportDistance_Attributes = {hknpCharacterRigidBodyCinfo_hardSupportDistance_AttributesList, 2};

static const hkInternalClassMember hknpCharacterRigidBodyCinfoClass_Members[] = {
    {"collisionFilterInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_collisionFilterInfo), &hknpCharacterRigidBodyCinfo_collisionFilterInfo_Attributes},
    {"shape", &hknpShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_shape), &hknpCharacterRigidBodyCinfo_shape_Attributes},
    {"world", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_world), &hknpCharacterRigidBodyCinfo_world_Attributes},
    {"position", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_position), &hknpCharacterRigidBodyCinfo_position_Attributes},
    {"orientation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_orientation), &hknpCharacterRigidBodyCinfo_orientation_Attributes},
    {"mass", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_mass), &hknpCharacterRigidBodyCinfo_mass_Attributes},
    {"dynamicFriction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_dynamicFriction), &hknpCharacterRigidBodyCinfo_dynamicFriction_Attributes},
    {"staticFriction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_staticFriction), &hknpCharacterRigidBodyCinfo_staticFriction_Attributes},
    {"weldingTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_weldingTolerance), 0},
    {"reservedBodyId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_reservedBodyId), &hknpCharacterRigidBodyCinfo_reservedBodyId_Attributes},
    {"additionMode", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_additionMode), 0},
    {"additionFlags", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_additionFlags), 0},
    {"up", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_up), &hknpCharacterRigidBodyCinfo_up_Attributes},
    {"maxSlope", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_maxSlope), &hknpCharacterRigidBodyCinfo_maxSlope_Attributes},
    {"maxForce", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_maxForce), &hknpCharacterRigidBodyCinfo_maxForce_Attributes},
    {"maxSpeedForSimplexSolver", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_maxSpeedForSimplexSolver), &hknpCharacterRigidBodyCinfo_maxSpeedForSimplexSolver_Attributes},
    {"supportDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_supportDistance), &hknpCharacterRigidBodyCinfo_supportDistance_Attributes},
    {"hardSupportDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo, m_hardSupportDistance), &hknpCharacterRigidBodyCinfo_hardSupportDistance_Attributes},
};

namespace {
struct hknpCharacterRigidBodyCinfo_DefaultStruct {
    int s_defaultOffsets[18];
    float m_mass;
    float m_weldingTolerance;
    unsigned char m_additionMode;
    unsigned char m_additionFlags;
    float m_maxSlope;
    float m_maxForce;
    float m_maxSpeedForSimplexSolver;
    float m_supportDistance;
};
const hknpCharacterRigidBodyCinfo_DefaultStruct hknpCharacterRigidBodyCinfo_Default = {
    {
        -1, -1, -1, -1, -1, HK_OFFSET_OF(hknpCharacterRigidBodyCinfo_DefaultStruct, m_mass), -2, -2,
        HK_OFFSET_OF(hknpCharacterRigidBodyCinfo_DefaultStruct, m_weldingTolerance), -1,
        HK_OFFSET_OF(hknpCharacterRigidBodyCinfo_DefaultStruct, m_additionMode),
        HK_OFFSET_OF(hknpCharacterRigidBodyCinfo_DefaultStruct, m_additionFlags), -1,
        HK_OFFSET_OF(hknpCharacterRigidBodyCinfo_DefaultStruct, m_maxSlope),
        HK_OFFSET_OF(hknpCharacterRigidBodyCinfo_DefaultStruct, m_maxForce),
        HK_OFFSET_OF(hknpCharacterRigidBodyCinfo_DefaultStruct, m_maxSpeedForSimplexSolver),
        HK_OFFSET_OF(hknpCharacterRigidBodyCinfo_DefaultStruct, m_supportDistance), -2
    },
    100.0f,
    0.1f,
    2,
    0,
    1.0471976f,
    1000.0f,
    10.0f,
    0.1f,
};
}  // namespace

const hkClass hknpCharacterRigidBodyCinfoClass(
    "hknpCharacterRigidBodyCinfo",
    &hkReferencedObjectClass,
    sizeof(hknpCharacterRigidBodyCinfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpCharacterRigidBodyCinfoClass_Members),
    18,
    &hknpCharacterRigidBodyCinfo_Default,
    0,
    0,
    2);

const hkClass &hknpCharacterRigidBodyCinfo::staticClass() {
    return hknpCharacterRigidBodyCinfoClass;
}

static void finishLoadedObjecthknpCharacterRigidBodyCinfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpCharacterRigidBodyCinfo(f);
}

static void cleanupLoadedObjecthknpCharacterRigidBodyCinfo(void *p) {
    static_cast<hknpCharacterRigidBodyCinfo *>(p)->~hknpCharacterRigidBodyCinfo();
}

static const void *getVtablehknpCharacterRigidBodyCinfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpCharacterRigidBodyCinfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpCharacterRigidBodyCinfo(f);
    return u.pointer;
}

const hkTypeInfo hknpCharacterRigidBodyCinfoTypeInfo(
    "hknpCharacterRigidBodyCinfo",
    "!hknpCharacterRigidBodyCinfo",
    finishLoadedObjecthknpCharacterRigidBodyCinfo,
    cleanupLoadedObjecthknpCharacterRigidBodyCinfo,
    getVtablehknpCharacterRigidBodyCinfo(),
    sizeof(hknpCharacterRigidBodyCinfo));
