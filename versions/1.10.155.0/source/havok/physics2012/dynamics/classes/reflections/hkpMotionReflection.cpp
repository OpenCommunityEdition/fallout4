#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"

extern const hkClass hkpMotionClass;
extern const hkClassEnum *hkpMotionMotionTypeEnum;
extern const hkClass hkMotionStateClass;
extern const hkClass hkDataObjectTypeAttributeClass;
extern const hkClass hkpMaxSizeMotionClass;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hkpMotionMotionTypeEnumItems[] = {
    {0, "MOTION_INVALID"},
    {1, "MOTION_DYNAMIC"},
    {2, "MOTION_SPHERE_INERTIA"},
    {3, "MOTION_BOX_INERTIA"},
    {4, "MOTION_KEYFRAMED"},
    {5, "MOTION_FIXED"},
    {6, "MOTION_THIN_BOX_INERTIA"},
    {7, "MOTION_CHARACTER"},
    {8, "MOTION_MAX_ID"},
};

static const hkInternalClassEnum hkpMotionEnums[] = {
    {"MotionType", hkpMotionMotionTypeEnumItems, 9, 0, 0},
};

const hkClassEnum *hkpMotionMotionTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpMotionEnums[0]);

static const hkDataObjectTypeAttribute hkpMotion_savedMotion_hkDataObjectType = {"hkpMotion"};
static const hkInternalCustomAttributes::Attribute hkpMotion_savedMotion_AttributesList[] = {
    {"hk.DataObjectType", &hkpMotion_savedMotion_hkDataObjectType, &hkDataObjectTypeAttributeClass},
};
static const hkInternalCustomAttributes hkpMotion_savedMotion_Attributes = {hkpMotion_savedMotion_AttributesList, 1};

static const hkInternalClassMember hkpMotionClass_Members[] = {
    {"type", 0, hkpMotionMotionTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkpMotion, m_type), 0},
    {"deactivationIntegrateCounter", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpMotion, m_deactivationIntegrateCounter), 0},
    {"deactivationNumInactiveFrames", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 2, 0, HK_OFFSET_OF(hkpMotion, m_deactivationNumInactiveFrames), 0},
    {"motionState", &hkMotionStateClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpMotion, m_motionState), 0},
    {"inertiaAndMassInv", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpMotion, m_inertiaAndMassInv), 0},
    {"linearVelocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpMotion, m_linearVelocity), 0},
    {"angularVelocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpMotion, m_angularVelocity), 0},
    {"deactivationRefPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 2, 0, HK_OFFSET_OF(hkpMotion, m_deactivationRefPosition), 0},
    {"deactivationRefOrientation", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 2, 0, HK_OFFSET_OF(hkpMotion, m_deactivationRefOrientation), 0},
    {"savedMotion", &hkpMaxSizeMotionClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpMotion, m_savedMotion), &hkpMotion_savedMotion_Attributes},
    {"savedQualityTypeIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpMotion, m_savedQualityTypeIndex), 0},
    {"gravityFactor", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpMotion, m_gravityFactor), 0},
};

const hkClass hkpMotionClass(
    "hkpMotion",
    &hkReferencedObjectClass,
    sizeof(hkpMotion),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpMotionEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpMotionClass_Members),
    12,
    0,
    0,
    0,
    3);

const hkClass &hkpMotion::staticClass() {
    return hkpMotionClass;
}
