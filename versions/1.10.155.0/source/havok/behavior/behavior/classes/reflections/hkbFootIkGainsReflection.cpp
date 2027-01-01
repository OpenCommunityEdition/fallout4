#include "havok/behavior/behavior/modifier/footik/hkbfootikgains.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbFootIkGainsClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkTypeInfo hkbFootIkGainsTypeInfo;

static const hkRangeRealAttribute hkbFootIkGains_onOffGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkGains_onOffGain_hkDescription = {"Gain used when foot IK is turned on or off."};
static const hkInternalCustomAttributes::Attribute hkbFootIkGains_onOffGain_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkGains_onOffGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkGains_onOffGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkGains_onOffGain_Attributes = {hkbFootIkGains_onOffGain_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkGains_groundAscendingGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkGains_groundAscendingGain_hkDescription = {"Gain used when the ground height is increasing."};
static const hkInternalCustomAttributes::Attribute hkbFootIkGains_groundAscendingGain_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkGains_groundAscendingGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkGains_groundAscendingGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkGains_groundAscendingGain_Attributes = {hkbFootIkGains_groundAscendingGain_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkGains_groundDescendingGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkGains_groundDescendingGain_hkDescription = {"Gain used when the ground height is decreasing."};
static const hkInternalCustomAttributes::Attribute hkbFootIkGains_groundDescendingGain_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkGains_groundDescendingGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkGains_groundDescendingGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkGains_groundDescendingGain_Attributes = {hkbFootIkGains_groundDescendingGain_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkGains_footPlantedGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkGains_footPlantedGain_hkDescription = {"Gain used when the foot is fully planted. Depending on the height of the ankle, a value is interpolated between m_footPlantedGain and m_footRaisedGain and then multiplied by the ascending/descending gain to give the final gain used."};
static const hkInternalCustomAttributes::Attribute hkbFootIkGains_footPlantedGain_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkGains_footPlantedGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkGains_footPlantedGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkGains_footPlantedGain_Attributes = {hkbFootIkGains_footPlantedGain_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkGains_footRaisedGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkGains_footRaisedGain_hkDescription = {"Gain used when the foot is fully raised. Depending on the height of the ankle, a value is interpolated between m_footPlantedGain and m_footRaisedGain and then multiplied by the ascending/descending gain to give the final gain used."};
static const hkInternalCustomAttributes::Attribute hkbFootIkGains_footRaisedGain_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkGains_footRaisedGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkGains_footRaisedGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkGains_footRaisedGain_Attributes = {hkbFootIkGains_footRaisedGain_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkGains_footLockingGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkGains_footLockingGain_hkDescription = {"Gain used when the foot becomes unlocked or locked.  When the foot changes between locked and unlocked states, there can be a gap between the previous foot position and the desired position. This gain is used to smoothly transition to the new foot position.  This gain only affects the horizontal component of the position, since the other gains take care of vertical smoothing."};
static const hkInternalCustomAttributes::Attribute hkbFootIkGains_footLockingGain_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkGains_footLockingGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkGains_footLockingGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkGains_footLockingGain_Attributes = {hkbFootIkGains_footLockingGain_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkGains_worldFromModelFeedbackGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkGains_worldFromModelFeedbackGain_hkDescription = {"Gain used to move the character up and down depending on how far the ground is."};
static const hkInternalCustomAttributes::Attribute hkbFootIkGains_worldFromModelFeedbackGain_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkGains_worldFromModelFeedbackGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkGains_worldFromModelFeedbackGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkGains_worldFromModelFeedbackGain_Attributes = {hkbFootIkGains_worldFromModelFeedbackGain_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkGains_errorUpDownBias_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkGains_errorUpDownBias_hkDescription = {"Use this to bias the error toward moving the character up to avoid compressing the legs 0, or down to avoid stretching the legs 1. A value below 0.5 biases upward, and above 0.5 biases downward."};
static const hkInternalCustomAttributes::Attribute hkbFootIkGains_errorUpDownBias_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkGains_errorUpDownBias_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkGains_errorUpDownBias_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkGains_errorUpDownBias_Attributes = {hkbFootIkGains_errorUpDownBias_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkGains_alignWorldFromModelGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkGains_alignWorldFromModelGain_hkDescription = {"Gain used to align the character's world-from-model up-vector with the floor normal. The floor normal is approximated from the raycasts done for each foot. If the number of legs is less than 3 then this property is ignored since 3 raycasts are required to approximate the floor normal."};
static const hkInternalCustomAttributes::Attribute hkbFootIkGains_alignWorldFromModelGain_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkGains_alignWorldFromModelGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkGains_alignWorldFromModelGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkGains_alignWorldFromModelGain_Attributes = {hkbFootIkGains_alignWorldFromModelGain_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkGains_hipOrientationGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkGains_hipOrientationGain_hkDescription = {"Gain used to rotate the hips to compensate for the rotation of the character's world-from-model. This makes the legs point toward the ground. The hip rotation is done on the input pose before applying IK."};
static const hkInternalCustomAttributes::Attribute hkbFootIkGains_hipOrientationGain_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkGains_hipOrientationGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkGains_hipOrientationGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkGains_hipOrientationGain_Attributes = {hkbFootIkGains_hipOrientationGain_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkGains_maxKneeAngleDifference_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute hkbFootIkGains_maxKneeAngleDifference_hkDescription = {"Limit for angle difference used to rotate the knee."};
static const hkInternalCustomAttributes::Attribute hkbFootIkGains_maxKneeAngleDifference_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkGains_maxKneeAngleDifference_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkGains_maxKneeAngleDifference_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkGains_maxKneeAngleDifference_Attributes = {hkbFootIkGains_maxKneeAngleDifference_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkGains_ankleOrientationGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkGains_ankleOrientationGain_hkDescription = {"Gain used to rotate the ankle."};
static const hkInternalCustomAttributes::Attribute hkbFootIkGains_ankleOrientationGain_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkGains_ankleOrientationGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkGains_ankleOrientationGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkGains_ankleOrientationGain_Attributes = {hkbFootIkGains_ankleOrientationGain_AttributesList, 2};

static const hkInternalClassMember hkbFootIkGainsClass_Members[] = {
    {"onOffGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkGains, m_onOffGain), &hkbFootIkGains_onOffGain_Attributes},
    {"groundAscendingGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkGains, m_groundAscendingGain), &hkbFootIkGains_groundAscendingGain_Attributes},
    {"groundDescendingGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkGains, m_groundDescendingGain), &hkbFootIkGains_groundDescendingGain_Attributes},
    {"footPlantedGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkGains, m_footPlantedGain), &hkbFootIkGains_footPlantedGain_Attributes},
    {"footRaisedGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkGains, m_footRaisedGain), &hkbFootIkGains_footRaisedGain_Attributes},
    {"footLockingGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkGains, m_footLockingGain), &hkbFootIkGains_footLockingGain_Attributes},
    {"worldFromModelFeedbackGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkGains, m_worldFromModelFeedbackGain), &hkbFootIkGains_worldFromModelFeedbackGain_Attributes},
    {"errorUpDownBias", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkGains, m_errorUpDownBias), &hkbFootIkGains_errorUpDownBias_Attributes},
    {"alignWorldFromModelGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkGains, m_alignWorldFromModelGain), &hkbFootIkGains_alignWorldFromModelGain_Attributes},
    {"hipOrientationGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkGains, m_hipOrientationGain), &hkbFootIkGains_hipOrientationGain_Attributes},
    {"maxKneeAngleDifference", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkGains, m_maxKneeAngleDifference), &hkbFootIkGains_maxKneeAngleDifference_Attributes},
    {"ankleOrientationGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkGains, m_ankleOrientationGain), &hkbFootIkGains_ankleOrientationGain_Attributes},
};

namespace {
struct hkbFootIkGains_DefaultStruct {
    int s_defaultOffsets[12];
    float m_onOffGain;
    float m_groundAscendingGain;
    float m_groundDescendingGain;
    float m_footPlantedGain;
    float m_footRaisedGain;
    float m_footLockingGain;
    float m_errorUpDownBias;
    float m_ankleOrientationGain;
};
const hkbFootIkGains_DefaultStruct hkbFootIkGains_Default = {
    {
        HK_OFFSET_OF(hkbFootIkGains_DefaultStruct, m_onOffGain), HK_OFFSET_OF(hkbFootIkGains_DefaultStruct, m_groundAscendingGain),
        HK_OFFSET_OF(hkbFootIkGains_DefaultStruct, m_groundDescendingGain), HK_OFFSET_OF(hkbFootIkGains_DefaultStruct,
        m_footPlantedGain), HK_OFFSET_OF(hkbFootIkGains_DefaultStruct, m_footRaisedGain),
        HK_OFFSET_OF(hkbFootIkGains_DefaultStruct, m_footLockingGain), -2, HK_OFFSET_OF(hkbFootIkGains_DefaultStruct,
        m_errorUpDownBias), -2, -2, -2, HK_OFFSET_OF(hkbFootIkGains_DefaultStruct, m_ankleOrientationGain)
    },
    0.2f,
    1.0f,
    1.0f,
    1.0f,
    1.0f,
    1.0f,
    1.0f,
    0.5f,
};
}  // namespace

const hkClass hkbFootIkGainsClass(
    "hkbFootIkGains",
    0,
    sizeof(hkbFootIkGains),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbFootIkGainsClass_Members),
    12,
    &hkbFootIkGains_Default,
    0,
    0,
    1);

const hkClass &hkbFootIkGains::staticClass() {
    return hkbFootIkGainsClass;
}

static void finishLoadedObjecthkbFootIkGains(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbFootIkGains(f);
}

static void cleanupLoadedObjecthkbFootIkGains(void *p) {
    static_cast<hkbFootIkGains *>(p)->~hkbFootIkGains();
}

const hkTypeInfo hkbFootIkGainsTypeInfo(
    "hkbFootIkGains",
    "!hkbFootIkGains",
    finishLoadedObjecthkbFootIkGains,
    cleanupLoadedObjecthkbFootIkGains,
    0,
    sizeof(hkbFootIkGains));
