#include "havok/behavior/behavior/attachment/hkbattachmentsetup.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbAttachmentSetupClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClassEnum *hkbAttachmentSetupAttachmentTypeEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbAttachmentSetupTypeInfo;

static const hkInternalClassEnumItem hkbAttachmentSetupAttachmentTypeEnumItems[] = {
    {0, "ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY"},
    {1, "ATTACHMENT_TYPE_BALL_SOCKET_CONSTRAINT"},
    {2, "ATTACHMENT_TYPE_RAGDOLL_CONSTRAINT"},
    {3, "ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL"},
    {4, "ATTACHMENT_TYPE_NONE"},
};

static const hkInternalClassEnum hkbAttachmentSetupEnums[] = {
    {"AttachmentType", hkbAttachmentSetupAttachmentTypeEnumItems, 5, 0, 0},
};

const hkClassEnum *hkbAttachmentSetupAttachmentTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkbAttachmentSetupEnums[0]);

static const hkbRoleAttribute hkbAttachmentSetup_blendInTime_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbAttachmentSetup_blendInTime_hkDescription = {"The attachment is blended in over this many seconds. This is only used with ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY or ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentSetup_blendInTime_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbAttachmentSetup_blendInTime_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbAttachmentSetup_blendInTime_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentSetup_blendInTime_Attributes = {hkbAttachmentSetup_blendInTime_AttributesList, 2};

static const hkRangeRealAttribute hkbAttachmentSetup_moveAttacherFraction_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbAttachmentSetup_moveAttacherFraction_hkDescription = {"How much to move the attacher instead of the attachee. During the blend time, when the attacher and the attachee are being moved into registration, you can choose how much to move each one. Normally, you'll want this set to the default of zero so that the attachee is moved to the attacher.  But for dual character interactions, you may want to set this to 0.5 so that both characters move equally. Note that this is only used when using ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentSetup_moveAttacherFraction_AttributesList[] = {
    {"hk.RangeReal", &hkbAttachmentSetup_moveAttacherFraction_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbAttachmentSetup_moveAttacherFraction_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentSetup_moveAttacherFraction_Attributes = {hkbAttachmentSetup_moveAttacherFraction_AttributesList, 2};

static const hkRangeRealAttribute hkbAttachmentSetup_gain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbAttachmentSetup_gain_hkDescription = {"Of the motion that is required to enforce the constraint, only this fraction will be applied at each frame.  This is after the initial blend in period. During the blend, whatever fraction is implied by m_blendInTime is used. Note the values larger than the default of 0.3 can cause oscillations. This is only used when using ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL, in which case it must be non-zero."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentSetup_gain_AttributesList[] = {
    {"hk.RangeReal", &hkbAttachmentSetup_gain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbAttachmentSetup_gain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentSetup_gain_Attributes = {hkbAttachmentSetup_gain_AttributesList, 2};

static const hkDescriptionAttribute hkbAttachmentSetup_extrapolationTimeStep_hkDescription = {"If the attacher or the attachee has a corresponding rigid body, then extrapolation can be used to estimate the configuration of the rigid body after the physics step by setting this to the simulation timestep. This is only used when using ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentSetup_extrapolationTimeStep_AttributesList[] = {
    {"hk.Description", &hkbAttachmentSetup_extrapolationTimeStep_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentSetup_extrapolationTimeStep_Attributes = {hkbAttachmentSetup_extrapolationTimeStep_AttributesList, 1};

static const hkRangeRealAttribute hkbAttachmentSetup_fixUpGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbAttachmentSetup_fixUpGain_hkDescription = {"When doing attachment fixup we use this gain."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentSetup_fixUpGain_AttributesList[] = {
    {"hk.RangeReal", &hkbAttachmentSetup_fixUpGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbAttachmentSetup_fixUpGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentSetup_fixUpGain_Attributes = {hkbAttachmentSetup_fixUpGain_AttributesList, 2};

static const hkDescriptionAttribute hkbAttachmentSetup_maxLinearDistance_hkDescription = {"The maximum linear distance between the attacher and the attachee cannot be more than m_maxLinearDistance. This is used only during fixup and only when using ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentSetup_maxLinearDistance_AttributesList[] = {
    {"hk.Description", &hkbAttachmentSetup_maxLinearDistance_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentSetup_maxLinearDistance_Attributes = {hkbAttachmentSetup_maxLinearDistance_AttributesList, 1};

static const hkRangeRealAttribute hkbAttachmentSetup_maxAngularDistance_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute hkbAttachmentSetup_maxAngularDistance_hkDescription = {"The maximum angular distance between the attacher and the attachee cannot be more than m_maxAngularDistance. This is used only during fixup and only when using ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentSetup_maxAngularDistance_AttributesList[] = {
    {"hk.RangeReal", &hkbAttachmentSetup_maxAngularDistance_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbAttachmentSetup_maxAngularDistance_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentSetup_maxAngularDistance_Attributes = {hkbAttachmentSetup_maxAngularDistance_AttributesList, 2};

static const hkDescriptionAttribute hkbAttachmentSetup_attachmentType_hkDescription = {"How to enforce the attachment."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentSetup_attachmentType_AttributesList[] = {
    {"hk.Description", &hkbAttachmentSetup_attachmentType_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentSetup_attachmentType_Attributes = {hkbAttachmentSetup_attachmentType_AttributesList, 1};

static const hkInternalClassMember hkbAttachmentSetupClass_Members[] = {
    {"blendInTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAttachmentSetup, m_blendInTime), &hkbAttachmentSetup_blendInTime_Attributes},
    {"moveAttacherFraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAttachmentSetup, m_moveAttacherFraction), &hkbAttachmentSetup_moveAttacherFraction_Attributes},
    {"gain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAttachmentSetup, m_gain), &hkbAttachmentSetup_gain_Attributes},
    {"extrapolationTimeStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAttachmentSetup, m_extrapolationTimeStep), &hkbAttachmentSetup_extrapolationTimeStep_Attributes},
    {"fixUpGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAttachmentSetup, m_fixUpGain), &hkbAttachmentSetup_fixUpGain_Attributes},
    {"maxLinearDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAttachmentSetup, m_maxLinearDistance), &hkbAttachmentSetup_maxLinearDistance_Attributes},
    {"maxAngularDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAttachmentSetup, m_maxAngularDistance), &hkbAttachmentSetup_maxAngularDistance_Attributes},
    {"attachmentType", 0, hkbAttachmentSetupAttachmentTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbAttachmentSetup, m_attachmentType), &hkbAttachmentSetup_attachmentType_Attributes},
};

namespace {
struct hkbAttachmentSetup_DefaultStruct {
    int s_defaultOffsets[8];
    float m_gain;
    float m_maxLinearDistance;
    float m_maxAngularDistance;
    signed char m_attachmentType;
};
const hkbAttachmentSetup_DefaultStruct hkbAttachmentSetup_Default = {
    {
        -2, -2, HK_OFFSET_OF(hkbAttachmentSetup_DefaultStruct, m_gain), -2, -2, HK_OFFSET_OF(hkbAttachmentSetup_DefaultStruct,
        m_maxLinearDistance), HK_OFFSET_OF(hkbAttachmentSetup_DefaultStruct, m_maxAngularDistance),
        HK_OFFSET_OF(hkbAttachmentSetup_DefaultStruct, m_attachmentType)
    },
    0.3f,
    1.0f,
    180.0f,
    0,
};
}  // namespace

const hkClass hkbAttachmentSetupClass(
    "hkbAttachmentSetup",
    &hkReferencedObjectClass,
    sizeof(hkbAttachmentSetup),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbAttachmentSetupEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbAttachmentSetupClass_Members),
    8,
    &hkbAttachmentSetup_Default,
    0,
    0,
    2);

const hkClass &hkbAttachmentSetup::staticClass() {
    return hkbAttachmentSetupClass;
}

static void finishLoadedObjecthkbAttachmentSetup(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbAttachmentSetup(f);
}

static void cleanupLoadedObjecthkbAttachmentSetup(void *p) {
    static_cast<hkbAttachmentSetup *>(p)->~hkbAttachmentSetup();
}

static const void *getVtablehkbAttachmentSetup() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbAttachmentSetup)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbAttachmentSetup(f);
    return u.pointer;
}

const hkTypeInfo hkbAttachmentSetupTypeInfo(
    "hkbAttachmentSetup",
    "!hkbAttachmentSetup",
    finishLoadedObjecthkbAttachmentSetup,
    cleanupLoadedObjecthkbAttachmentSetup,
    getVtablehkbAttachmentSetup(),
    sizeof(hkbAttachmentSetup));
