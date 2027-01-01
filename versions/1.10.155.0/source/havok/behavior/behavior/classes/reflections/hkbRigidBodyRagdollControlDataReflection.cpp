#include "havok/behavior/behavior/modifier/ragdoll/hkbrigidbodyragdollcontroldata.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbKeyFrameControlDataClass;
extern const hkClass hkbRigidBodyRagdollControlDataClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkTypeInfo hkbKeyFrameControlDataTypeInfo;
extern const hkTypeInfo hkbRigidBodyRagdollControlDataTypeInfo;

static const hkRangeRealAttribute hkbKeyFrameControlData_hierarchyGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbKeyFrameControlData_hierarchyGain_hkDescription = {"This parameter blends the desired target for a bone between model space: zero, or local space: one. Usually the controller will be much stiffer and more stable when driving to model space. However local space targeting can look more natural."};
static const hkInternalCustomAttributes::Attribute hkbKeyFrameControlData_hierarchyGain_AttributesList[] = {
    {"hk.RangeReal", &hkbKeyFrameControlData_hierarchyGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbKeyFrameControlData_hierarchyGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyFrameControlData_hierarchyGain_Attributes = {hkbKeyFrameControlData_hierarchyGain_AttributesList, 2};

static const hkRangeRealAttribute hkbKeyFrameControlData_velocityDamping_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbKeyFrameControlData_velocityDamping_hkDescription = {"This gain dampens the velocities of the bodies. The current velocity of the body is scaled by this parameter on every frame before the controller is applied. It is applied every step and is generally more aggressive than standard linear or angular damping. A value of 0 means no damping."};
static const hkInternalCustomAttributes::Attribute hkbKeyFrameControlData_velocityDamping_AttributesList[] = {
    {"hk.RangeReal", &hkbKeyFrameControlData_velocityDamping_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbKeyFrameControlData_velocityDamping_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyFrameControlData_velocityDamping_Attributes = {hkbKeyFrameControlData_velocityDamping_AttributesList, 2};

static const hkRangeRealAttribute hkbKeyFrameControlData_accelerationGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbKeyFrameControlData_accelerationGain_hkDescription = {"This gain controls the proportion of the difference in acceleration that is applied to the bodies. It dampens the effects of the velocity control."};
static const hkInternalCustomAttributes::Attribute hkbKeyFrameControlData_accelerationGain_AttributesList[] = {
    {"hk.RangeReal", &hkbKeyFrameControlData_accelerationGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbKeyFrameControlData_accelerationGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyFrameControlData_accelerationGain_Attributes = {hkbKeyFrameControlData_accelerationGain_AttributesList, 2};

static const hkRangeRealAttribute hkbKeyFrameControlData_velocityGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbKeyFrameControlData_velocityGain_hkDescription = {"This gain controls the proportion of the difference in velocity that is applied to the bodies. It dampens the effects of the position control."};
static const hkInternalCustomAttributes::Attribute hkbKeyFrameControlData_velocityGain_AttributesList[] = {
    {"hk.RangeReal", &hkbKeyFrameControlData_velocityGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbKeyFrameControlData_velocityGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyFrameControlData_velocityGain_Attributes = {hkbKeyFrameControlData_velocityGain_AttributesList, 2};

static const hkRangeRealAttribute hkbKeyFrameControlData_positionGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbKeyFrameControlData_positionGain_hkDescription = {"This gain controls the proportion of the difference in position that is applied to the bodies. It has the most immediate effect. High gain values make the controller very stiff. Once the controller is too stiff it will tend to overshoot. The velocity gain can help control this."};
static const hkInternalCustomAttributes::Attribute hkbKeyFrameControlData_positionGain_AttributesList[] = {
    {"hk.RangeReal", &hkbKeyFrameControlData_positionGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbKeyFrameControlData_positionGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyFrameControlData_positionGain_Attributes = {hkbKeyFrameControlData_positionGain_AttributesList, 2};

static const hkRangeRealAttribute hkbKeyFrameControlData_positionMaxLinearVelocity_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbKeyFrameControlData_positionMaxLinearVelocity_hkDescription = {"The position difference is scaled by the inverse delta time to compute a velocity to be applied to the rigid body. The velocity is first clamped to this limit before it is applied."};
static const hkInternalCustomAttributes::Attribute hkbKeyFrameControlData_positionMaxLinearVelocity_AttributesList[] = {
    {"hk.RangeReal", &hkbKeyFrameControlData_positionMaxLinearVelocity_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbKeyFrameControlData_positionMaxLinearVelocity_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyFrameControlData_positionMaxLinearVelocity_Attributes = {hkbKeyFrameControlData_positionMaxLinearVelocity_AttributesList, 2};

static const hkRangeRealAttribute hkbKeyFrameControlData_positionMaxAngularVelocity_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbKeyFrameControlData_positionMaxAngularVelocity_hkDescription = {"The orientation difference is scaled by the inverse delta time to compute an angular velocity to be applied to the rigid body. The velocity is first clamped to this limit before it is applied."};
static const hkInternalCustomAttributes::Attribute hkbKeyFrameControlData_positionMaxAngularVelocity_AttributesList[] = {
    {"hk.RangeReal", &hkbKeyFrameControlData_positionMaxAngularVelocity_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbKeyFrameControlData_positionMaxAngularVelocity_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyFrameControlData_positionMaxAngularVelocity_Attributes = {hkbKeyFrameControlData_positionMaxAngularVelocity_AttributesList, 2};

static const hkRangeRealAttribute hkbKeyFrameControlData_snapGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbKeyFrameControlData_snapGain_hkDescription = {"This gain allows for precise matching between keyframes and the current position. It works like the m_positionGain: it calculates an optimal deltaVelocity, scales it by m_snapGain, clips it against m_snapMaxXXXVelocity and scales it down if the implied positional difference is larger than m_snapMaxXXXXDistance."};
static const hkInternalCustomAttributes::Attribute hkbKeyFrameControlData_snapGain_AttributesList[] = {
    {"hk.RangeReal", &hkbKeyFrameControlData_snapGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbKeyFrameControlData_snapGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyFrameControlData_snapGain_Attributes = {hkbKeyFrameControlData_snapGain_AttributesList, 2};

static const hkRangeRealAttribute hkbKeyFrameControlData_snapMaxLinearVelocity_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbKeyFrameControlData_snapMaxLinearVelocity_hkDescription = {"See m_snapGain. The linear velocity calculated from the snapGain is clamped to this limit before being applied."};
static const hkInternalCustomAttributes::Attribute hkbKeyFrameControlData_snapMaxLinearVelocity_AttributesList[] = {
    {"hk.RangeReal", &hkbKeyFrameControlData_snapMaxLinearVelocity_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbKeyFrameControlData_snapMaxLinearVelocity_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyFrameControlData_snapMaxLinearVelocity_Attributes = {hkbKeyFrameControlData_snapMaxLinearVelocity_AttributesList, 2};

static const hkRangeRealAttribute hkbKeyFrameControlData_snapMaxAngularVelocity_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbKeyFrameControlData_snapMaxAngularVelocity_hkDescription = {"See m_snapGain. The angular velocity calculated from the snapGain is clamped to this limit before being applied."};
static const hkInternalCustomAttributes::Attribute hkbKeyFrameControlData_snapMaxAngularVelocity_AttributesList[] = {
    {"hk.RangeReal", &hkbKeyFrameControlData_snapMaxAngularVelocity_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbKeyFrameControlData_snapMaxAngularVelocity_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyFrameControlData_snapMaxAngularVelocity_Attributes = {hkbKeyFrameControlData_snapMaxAngularVelocity_AttributesList, 2};

static const hkRangeRealAttribute hkbKeyFrameControlData_snapMaxLinearDistance_hkRangeReal(0.0f, 10.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbKeyFrameControlData_snapMaxLinearDistance_hkDescription = {"This sets the max linear distance for the snap gain to work at full strength. The strength of the controller peaks at this distance."};
static const hkInternalCustomAttributes::Attribute hkbKeyFrameControlData_snapMaxLinearDistance_AttributesList[] = {
    {"hk.RangeReal", &hkbKeyFrameControlData_snapMaxLinearDistance_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbKeyFrameControlData_snapMaxLinearDistance_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyFrameControlData_snapMaxLinearDistance_Attributes = {hkbKeyFrameControlData_snapMaxLinearDistance_AttributesList, 2};

static const hkRangeRealAttribute hkbKeyFrameControlData_snapMaxAngularDistance_hkRangeReal(0.0f, 10.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbKeyFrameControlData_snapMaxAngularDistance_hkDescription = {"This sets the max angular distance for the snap gain to work at full strength. The strength of the controller peaks at this distance."};
static const hkInternalCustomAttributes::Attribute hkbKeyFrameControlData_snapMaxAngularDistance_AttributesList[] = {
    {"hk.RangeReal", &hkbKeyFrameControlData_snapMaxAngularDistance_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbKeyFrameControlData_snapMaxAngularDistance_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyFrameControlData_snapMaxAngularDistance_Attributes = {hkbKeyFrameControlData_snapMaxAngularDistance_AttributesList, 2};

static const hkInternalClassMember hkbKeyFrameControlDataClass_Members[] = {
    {"hierarchyGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyFrameControlData, m_hierarchyGain), &hkbKeyFrameControlData_hierarchyGain_Attributes},
    {"velocityDamping", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyFrameControlData, m_velocityDamping), &hkbKeyFrameControlData_velocityDamping_Attributes},
    {"accelerationGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyFrameControlData, m_accelerationGain), &hkbKeyFrameControlData_accelerationGain_Attributes},
    {"velocityGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyFrameControlData, m_velocityGain), &hkbKeyFrameControlData_velocityGain_Attributes},
    {"positionGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyFrameControlData, m_positionGain), &hkbKeyFrameControlData_positionGain_Attributes},
    {"positionMaxLinearVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyFrameControlData, m_positionMaxLinearVelocity), &hkbKeyFrameControlData_positionMaxLinearVelocity_Attributes},
    {"positionMaxAngularVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyFrameControlData, m_positionMaxAngularVelocity), &hkbKeyFrameControlData_positionMaxAngularVelocity_Attributes},
    {"snapGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyFrameControlData, m_snapGain), &hkbKeyFrameControlData_snapGain_Attributes},
    {"snapMaxLinearVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyFrameControlData, m_snapMaxLinearVelocity), &hkbKeyFrameControlData_snapMaxLinearVelocity_Attributes},
    {"snapMaxAngularVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyFrameControlData, m_snapMaxAngularVelocity), &hkbKeyFrameControlData_snapMaxAngularVelocity_Attributes},
    {"snapMaxLinearDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyFrameControlData, m_snapMaxLinearDistance), &hkbKeyFrameControlData_snapMaxLinearDistance_Attributes},
    {"snapMaxAngularDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyFrameControlData, m_snapMaxAngularDistance), &hkbKeyFrameControlData_snapMaxAngularDistance_Attributes},
};

namespace {
struct hkbKeyFrameControlData_DefaultStruct {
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
const hkbKeyFrameControlData_DefaultStruct hkbKeyFrameControlData_Default = {
    {
        HK_OFFSET_OF(hkbKeyFrameControlData_DefaultStruct, m_hierarchyGain), -2, HK_OFFSET_OF(hkbKeyFrameControlData_DefaultStruct,
        m_accelerationGain), HK_OFFSET_OF(hkbKeyFrameControlData_DefaultStruct, m_velocityGain),
        HK_OFFSET_OF(hkbKeyFrameControlData_DefaultStruct, m_positionGain), HK_OFFSET_OF(hkbKeyFrameControlData_DefaultStruct,
        m_positionMaxLinearVelocity), HK_OFFSET_OF(hkbKeyFrameControlData_DefaultStruct, m_positionMaxAngularVelocity),
        HK_OFFSET_OF(hkbKeyFrameControlData_DefaultStruct, m_snapGain), HK_OFFSET_OF(hkbKeyFrameControlData_DefaultStruct,
        m_snapMaxLinearVelocity), HK_OFFSET_OF(hkbKeyFrameControlData_DefaultStruct, m_snapMaxAngularVelocity),
        HK_OFFSET_OF(hkbKeyFrameControlData_DefaultStruct, m_snapMaxLinearDistance),
        HK_OFFSET_OF(hkbKeyFrameControlData_DefaultStruct, m_snapMaxAngularDistance)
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

const hkClass hkbKeyFrameControlDataClass(
    "hkbKeyFrameControlData",
    0,
    sizeof(hkbKeyFrameControlData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbKeyFrameControlDataClass_Members),
    12,
    &hkbKeyFrameControlData_Default,
    0,
    0,
    0);

const hkClass &hkbKeyFrameControlData::staticClass() {
    return hkbKeyFrameControlDataClass;
}

static void finishLoadedObjecthkbKeyFrameControlData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbKeyFrameControlData(f);
}

static void cleanupLoadedObjecthkbKeyFrameControlData(void *p) {
    static_cast<hkbKeyFrameControlData *>(p)->~hkbKeyFrameControlData();
}

const hkTypeInfo hkbKeyFrameControlDataTypeInfo(
    "hkbKeyFrameControlData",
    "!hkbKeyFrameControlData",
    finishLoadedObjecthkbKeyFrameControlData,
    cleanupLoadedObjecthkbKeyFrameControlData,
    0,
    sizeof(hkbKeyFrameControlData));

const hkClass &hkbRigidBodyRagdollControlData::staticClass() {
    return hkbRigidBodyRagdollControlDataClass;
}

static void finishLoadedObjecthkbRigidBodyRagdollControlData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbRigidBodyRagdollControlData(f);
}

static void cleanupLoadedObjecthkbRigidBodyRagdollControlData(void *p) {
    static_cast<hkbRigidBodyRagdollControlData *>(p)->~hkbRigidBodyRagdollControlData();
}

const hkTypeInfo hkbRigidBodyRagdollControlDataTypeInfo(
    "hkbRigidBodyRagdollControlData",
    "!hkbRigidBodyRagdollControlData",
    finishLoadedObjecthkbRigidBodyRagdollControlData,
    cleanupLoadedObjecthkbRigidBodyRagdollControlData,
    0,
    sizeof(hkbRigidBodyRagdollControlData));
