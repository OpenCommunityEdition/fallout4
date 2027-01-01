#include "havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpragdollkeyframehierarchyutility.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hknpRagdollKeyFrameHierarchyUtilityControlDataClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkTypeInfo hknpRagdollKeyFrameHierarchyUtilityControlDataTypeInfo;

static const hkRangeRealAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_hierarchyGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_hierarchyGain_hkDescription = {"This parameter blends the desired target for a bone between model space: zero, or local space: one. Usually the controller will be much stiffer and more stable when driving to model space. However local space targeting can look more natural."};
static const hkInternalCustomAttributes::Attribute hknpRagdollKeyFrameHierarchyUtilityControlData_hierarchyGain_AttributesList[] = {
    {"hk.RangeReal", &hknpRagdollKeyFrameHierarchyUtilityControlData_hierarchyGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpRagdollKeyFrameHierarchyUtilityControlData_hierarchyGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpRagdollKeyFrameHierarchyUtilityControlData_hierarchyGain_Attributes = {hknpRagdollKeyFrameHierarchyUtilityControlData_hierarchyGain_AttributesList, 2};

static const hkRangeRealAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_velocityDamping_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_velocityDamping_hkDescription = {"This gain dampens the velocities of the bodies. The current velocity of the body is scaled by this parameter on every frame before the controller is applied. It is applied every step and is generally more aggressive than standard linear or angular damping. A value of 0 means no damping."};
static const hkInternalCustomAttributes::Attribute hknpRagdollKeyFrameHierarchyUtilityControlData_velocityDamping_AttributesList[] = {
    {"hk.RangeReal", &hknpRagdollKeyFrameHierarchyUtilityControlData_velocityDamping_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpRagdollKeyFrameHierarchyUtilityControlData_velocityDamping_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpRagdollKeyFrameHierarchyUtilityControlData_velocityDamping_Attributes = {hknpRagdollKeyFrameHierarchyUtilityControlData_velocityDamping_AttributesList, 2};

static const hkRangeRealAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_accelerationGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_accelerationGain_hkDescription = {"This gain controls the proportion of the difference in acceleration that is applied to the bodies. It dampens the effects of the velocity control."};
static const hkInternalCustomAttributes::Attribute hknpRagdollKeyFrameHierarchyUtilityControlData_accelerationGain_AttributesList[] = {
    {"hk.RangeReal", &hknpRagdollKeyFrameHierarchyUtilityControlData_accelerationGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpRagdollKeyFrameHierarchyUtilityControlData_accelerationGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpRagdollKeyFrameHierarchyUtilityControlData_accelerationGain_Attributes = {hknpRagdollKeyFrameHierarchyUtilityControlData_accelerationGain_AttributesList, 2};

static const hkRangeRealAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_velocityGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_velocityGain_hkDescription = {"This gain controls the proportion of the difference in velocity that is applied to the bodies. It dampens the effects of the position control."};
static const hkInternalCustomAttributes::Attribute hknpRagdollKeyFrameHierarchyUtilityControlData_velocityGain_AttributesList[] = {
    {"hk.RangeReal", &hknpRagdollKeyFrameHierarchyUtilityControlData_velocityGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpRagdollKeyFrameHierarchyUtilityControlData_velocityGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpRagdollKeyFrameHierarchyUtilityControlData_velocityGain_Attributes = {hknpRagdollKeyFrameHierarchyUtilityControlData_velocityGain_AttributesList, 2};

static const hkRangeRealAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_positionGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_positionGain_hkDescription = {"This gain controls the proportion of the difference in position that is applied to the bodies. It has the most immediate effect. High gain values make the controller very stiff. Once the controller is too stiff it will tend to overshoot. The velocity gain can help control this."};
static const hkInternalCustomAttributes::Attribute hknpRagdollKeyFrameHierarchyUtilityControlData_positionGain_AttributesList[] = {
    {"hk.RangeReal", &hknpRagdollKeyFrameHierarchyUtilityControlData_positionGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpRagdollKeyFrameHierarchyUtilityControlData_positionGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpRagdollKeyFrameHierarchyUtilityControlData_positionGain_Attributes = {hknpRagdollKeyFrameHierarchyUtilityControlData_positionGain_AttributesList, 2};

static const hkRangeRealAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxLinearVelocity_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxLinearVelocity_hkDescription = {"The position difference is scaled by the inverse delta time to compute a velocity to be applied to the rigid body. The velocity is first clamped to this limit before it is applied."};
static const hkInternalCustomAttributes::Attribute hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxLinearVelocity_AttributesList[] = {
    {"hk.RangeReal", &hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxLinearVelocity_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxLinearVelocity_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxLinearVelocity_Attributes = {hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxLinearVelocity_AttributesList, 2};

static const hkRangeRealAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxAngularVelocity_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxAngularVelocity_hkDescription = {"The orientation difference is scaled by the inverse delta time to compute an angular velocity to be applied to the rigid body. The velocity is first clamped to this limit before it is applied."};
static const hkInternalCustomAttributes::Attribute hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxAngularVelocity_AttributesList[] = {
    {"hk.RangeReal", &hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxAngularVelocity_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxAngularVelocity_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxAngularVelocity_Attributes = {hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxAngularVelocity_AttributesList, 2};

static const hkRangeRealAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapGain_hkDescription = {"This gain allows for precise matching between keyframes and the current position. It works like the m_positionGain: it calculates an optimal deltaVelocity, scales it by m_snapGain, clips it against m_snapMaxXXXVelocity and scales it down if the implied positional difference is larger than m_snapMaxXXXXDistance."};
static const hkInternalCustomAttributes::Attribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapGain_AttributesList[] = {
    {"hk.RangeReal", &hknpRagdollKeyFrameHierarchyUtilityControlData_snapGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpRagdollKeyFrameHierarchyUtilityControlData_snapGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpRagdollKeyFrameHierarchyUtilityControlData_snapGain_Attributes = {hknpRagdollKeyFrameHierarchyUtilityControlData_snapGain_AttributesList, 2};

static const hkRangeRealAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearVelocity_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearVelocity_hkDescription = {"See m_snapGain. The linear velocity calculated from the snapGain is clamped to this limit before being applied."};
static const hkInternalCustomAttributes::Attribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearVelocity_AttributesList[] = {
    {"hk.RangeReal", &hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearVelocity_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearVelocity_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearVelocity_Attributes = {hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearVelocity_AttributesList, 2};

static const hkRangeRealAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularVelocity_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularVelocity_hkDescription = {"See m_snapGain. The angular velocity calculated from the snapGain is clamped to this limit before being applied."};
static const hkInternalCustomAttributes::Attribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularVelocity_AttributesList[] = {
    {"hk.RangeReal", &hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularVelocity_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularVelocity_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularVelocity_Attributes = {hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularVelocity_AttributesList, 2};

static const hkRangeRealAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearDistance_hkRangeReal(0.0f, 10.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearDistance_hkDescription = {"This sets the max linear distance for the snap gain to work at full strength. The strength of the controller peaks at this distance."};
static const hkInternalCustomAttributes::Attribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearDistance_AttributesList[] = {
    {"hk.RangeReal", &hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearDistance_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearDistance_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearDistance_Attributes = {hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearDistance_AttributesList, 2};

static const hkRangeRealAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularDistance_hkRangeReal(0.0f, 10.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularDistance_hkDescription = {"This sets the max angular distance for the snap gain to work at full strength. The strength of the controller peaks at this distance."};
static const hkInternalCustomAttributes::Attribute hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularDistance_AttributesList[] = {
    {"hk.RangeReal", &hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularDistance_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularDistance_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularDistance_Attributes = {hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularDistance_AttributesList, 2};

static const hkInternalClassMember hknpRagdollKeyFrameHierarchyUtility_ControlDataClass_Members[] = {
    {"hierarchyGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtility::ControlData, m_hierarchyGain), &hknpRagdollKeyFrameHierarchyUtilityControlData_hierarchyGain_Attributes},
    {"velocityDamping", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtility::ControlData, m_velocityDamping), &hknpRagdollKeyFrameHierarchyUtilityControlData_velocityDamping_Attributes},
    {"accelerationGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtility::ControlData, m_accelerationGain), &hknpRagdollKeyFrameHierarchyUtilityControlData_accelerationGain_Attributes},
    {"velocityGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtility::ControlData, m_velocityGain), &hknpRagdollKeyFrameHierarchyUtilityControlData_velocityGain_Attributes},
    {"positionGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtility::ControlData, m_positionGain), &hknpRagdollKeyFrameHierarchyUtilityControlData_positionGain_Attributes},
    {"positionMaxLinearVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtility::ControlData, m_positionMaxLinearVelocity), &hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxLinearVelocity_Attributes},
    {"positionMaxAngularVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtility::ControlData, m_positionMaxAngularVelocity), &hknpRagdollKeyFrameHierarchyUtilityControlData_positionMaxAngularVelocity_Attributes},
    {"snapGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtility::ControlData, m_snapGain), &hknpRagdollKeyFrameHierarchyUtilityControlData_snapGain_Attributes},
    {"snapMaxLinearVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtility::ControlData, m_snapMaxLinearVelocity), &hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearVelocity_Attributes},
    {"snapMaxAngularVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtility::ControlData, m_snapMaxAngularVelocity), &hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularVelocity_Attributes},
    {"snapMaxLinearDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtility::ControlData, m_snapMaxLinearDistance), &hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxLinearDistance_Attributes},
    {"snapMaxAngularDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtility::ControlData, m_snapMaxAngularDistance), &hknpRagdollKeyFrameHierarchyUtilityControlData_snapMaxAngularDistance_Attributes},
};

namespace {
struct hknpRagdollKeyFrameHierarchyUtilityControlData_DefaultStruct {
    int s_defaultOffsets[12];
    float m_hierarchyGain;
    float m_accelerationGain;
    float m_velocityGain;
    float m_positionGain;
    float m_positionMaxLinearVelocity;
    float m_positionMaxAngularVelocity;
    float m_snapGain;
    float m_snapMaxLinearVelocity;
    float m_snapMaxAngularVelocity;
    float m_snapMaxLinearDistance;
    float m_snapMaxAngularDistance;
};
const hknpRagdollKeyFrameHierarchyUtilityControlData_DefaultStruct hknpRagdollKeyFrameHierarchyUtilityControlData_Default = {
    {
        HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtilityControlData_DefaultStruct, m_hierarchyGain), -2,
        HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtilityControlData_DefaultStruct, m_accelerationGain),
        HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtilityControlData_DefaultStruct, m_velocityGain),
        HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtilityControlData_DefaultStruct, m_positionGain),
        HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtilityControlData_DefaultStruct, m_positionMaxLinearVelocity),
        HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtilityControlData_DefaultStruct, m_positionMaxAngularVelocity),
        HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtilityControlData_DefaultStruct, m_snapGain),
        HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtilityControlData_DefaultStruct, m_snapMaxLinearVelocity),
        HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtilityControlData_DefaultStruct, m_snapMaxAngularVelocity),
        HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtilityControlData_DefaultStruct, m_snapMaxLinearDistance),
        HK_OFFSET_OF(hknpRagdollKeyFrameHierarchyUtilityControlData_DefaultStruct, m_snapMaxAngularDistance)
    },
    0.17f,
    1.0f,
    0.6f,
    0.05f,
    1.4f,
    1.8f,
    0.1f,
    0.3f,
    0.3f,
    0.03f,
    0.1f,
};
}  // namespace

const hkClass hknpRagdollKeyFrameHierarchyUtilityControlDataClass(
    "hknpRagdollKeyFrameHierarchyUtilityControlData",
    0,
    sizeof(hknpRagdollKeyFrameHierarchyUtility::ControlData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpRagdollKeyFrameHierarchyUtility_ControlDataClass_Members),
    12,
    &hknpRagdollKeyFrameHierarchyUtilityControlData_Default,
    0,
    0,
    0);

const hkClass &hknpRagdollKeyFrameHierarchyUtility::ControlData::staticClass() {
    return hknpRagdollKeyFrameHierarchyUtilityControlDataClass;
}

static void finishLoadedObjecthknpRagdollKeyFrameHierarchyUtilityControlData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpRagdollKeyFrameHierarchyUtility::ControlData(f);
}

static void cleanupLoadedObjecthknpRagdollKeyFrameHierarchyUtilityControlData(void *p) {
    static_cast<hknpRagdollKeyFrameHierarchyUtility::ControlData *>(p)->~ControlData();
}

const hkTypeInfo hknpRagdollKeyFrameHierarchyUtilityControlDataTypeInfo(
    "hknpRagdollKeyFrameHierarchyUtilityControlData",
    "!hknpRagdollKeyFrameHierarchyUtility::ControlData",
    finishLoadedObjecthknpRagdollKeyFrameHierarchyUtilityControlData,
    cleanupLoadedObjecthknpRagdollKeyFrameHierarchyUtilityControlData,
    0,
    sizeof(hknpRagdollKeyFrameHierarchyUtility::ControlData));
