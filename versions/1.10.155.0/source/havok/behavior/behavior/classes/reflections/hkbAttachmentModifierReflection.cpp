#include "havok/behavior/behavior/modifier/attachment/hkbattachmentmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbAttachmentModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbAttachmentSetupClass;
extern const hkClass hkbHandleClass;
extern const hkClass hkRangeInt32AttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbAttachmentModifierTypeInfo;

static const hkDescriptionAttribute hkbAttachmentModifier_sendToAttacherOnAttach_hkDescription = {"This event is sent to the attacher when an attachment is formed."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentModifier_sendToAttacherOnAttach_AttributesList[] = {
    {"hk.Description", &hkbAttachmentModifier_sendToAttacherOnAttach_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentModifier_sendToAttacherOnAttach_Attributes = {hkbAttachmentModifier_sendToAttacherOnAttach_AttributesList, 1};

static const hkDescriptionAttribute hkbAttachmentModifier_sendToAttacheeOnAttach_hkDescription = {"This event is sent to the attachee when an attachment is formed."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentModifier_sendToAttacheeOnAttach_AttributesList[] = {
    {"hk.Description", &hkbAttachmentModifier_sendToAttacheeOnAttach_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentModifier_sendToAttacheeOnAttach_Attributes = {hkbAttachmentModifier_sendToAttacheeOnAttach_AttributesList, 1};

static const hkDescriptionAttribute hkbAttachmentModifier_sendToAttacherOnDetach_hkDescription = {"This event is sent to the attacher when an attachment is released."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentModifier_sendToAttacherOnDetach_AttributesList[] = {
    {"hk.Description", &hkbAttachmentModifier_sendToAttacherOnDetach_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentModifier_sendToAttacherOnDetach_Attributes = {hkbAttachmentModifier_sendToAttacherOnDetach_AttributesList, 1};

static const hkDescriptionAttribute hkbAttachmentModifier_sendToAttacheeOnDetach_hkDescription = {"This event is sent to the attachee when an attachment is released."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentModifier_sendToAttacheeOnDetach_AttributesList[] = {
    {"hk.Description", &hkbAttachmentModifier_sendToAttacheeOnDetach_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentModifier_sendToAttacheeOnDetach_Attributes = {hkbAttachmentModifier_sendToAttacheeOnDetach_AttributesList, 1};

static const hkbRoleAttribute hkbAttachmentModifier_attachmentSetup_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkDescriptionAttribute hkbAttachmentModifier_attachmentSetup_hkDescription = {"The setup data required to perform the attachment."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentModifier_attachmentSetup_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbAttachmentModifier_attachmentSetup_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbAttachmentModifier_attachmentSetup_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentModifier_attachmentSetup_Attributes = {hkbAttachmentModifier_attachmentSetup_AttributesList, 2};

static const hkbRoleAttribute hkbAttachmentModifier_attacherHandle_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_CHARACTER_PROPERTY};
static const hkDescriptionAttribute hkbAttachmentModifier_attacherHandle_hkDescription = {"The handle on the attacher where we want to attach."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentModifier_attacherHandle_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbAttachmentModifier_attacherHandle_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbAttachmentModifier_attacherHandle_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentModifier_attacherHandle_Attributes = {hkbAttachmentModifier_attacherHandle_AttributesList, 2};

static const hkbRoleAttribute hkbAttachmentModifier_attacheeHandle_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_CHARACTER_PROPERTY};
static const hkDescriptionAttribute hkbAttachmentModifier_attacheeHandle_hkDescription = {"The handle on the attachee where we want to attach."};
static const hkInternalCustomAttributes::Attribute hkbAttachmentModifier_attacheeHandle_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbAttachmentModifier_attacheeHandle_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbAttachmentModifier_attacheeHandle_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentModifier_attacheeHandle_Attributes = {hkbAttachmentModifier_attacheeHandle_AttributesList, 2};

static const hkDescriptionAttribute hkbAttachmentModifier_attacheeLayer_hkDescription = {"The layer to put the attachee in."};
static const hkRangeInt32Attribute hkbAttachmentModifier_attacheeLayer_hkRangeInt32(-1, 31, -1, 31);
static const hkInternalCustomAttributes::Attribute hkbAttachmentModifier_attacheeLayer_AttributesList[] = {
    {"hk.Description", &hkbAttachmentModifier_attacheeLayer_hkDescription, &hkDescriptionAttributeClass},
    {"hk.RangeInt32", &hkbAttachmentModifier_attacheeLayer_hkRangeInt32, &hkRangeInt32AttributeClass},
};
static const hkInternalCustomAttributes hkbAttachmentModifier_attacheeLayer_Attributes = {hkbAttachmentModifier_attacheeLayer_AttributesList, 2};

const hkInternalClassMember hkbAttachmentModifier::Members[] = {
    {"sendToAttacherOnAttach", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAttachmentModifier, m_sendToAttacherOnAttach), &hkbAttachmentModifier_sendToAttacherOnAttach_Attributes},
    {"sendToAttacheeOnAttach", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAttachmentModifier, m_sendToAttacheeOnAttach), &hkbAttachmentModifier_sendToAttacheeOnAttach_Attributes},
    {"sendToAttacherOnDetach", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAttachmentModifier, m_sendToAttacherOnDetach), &hkbAttachmentModifier_sendToAttacherOnDetach_Attributes},
    {"sendToAttacheeOnDetach", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAttachmentModifier, m_sendToAttacheeOnDetach), &hkbAttachmentModifier_sendToAttacheeOnDetach_Attributes},
    {"attachmentSetup", &hkbAttachmentSetupClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbAttachmentModifier, m_attachmentSetup), &hkbAttachmentModifier_attachmentSetup_Attributes},
    {"attacherHandle", &hkbHandleClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbAttachmentModifier, m_attacherHandle), &hkbAttachmentModifier_attacherHandle_Attributes},
    {"attacheeHandle", &hkbHandleClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbAttachmentModifier, m_attacheeHandle), &hkbAttachmentModifier_attacheeHandle_Attributes},
    {"attacheeLayer", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAttachmentModifier, m_attacheeLayer), &hkbAttachmentModifier_attacheeLayer_Attributes},
    {"attacheeRB", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbAttachmentModifier, m_attacheeRB), 0},
    {"oldMotionType", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbAttachmentModifier, m_oldMotionType), 0},
    {"oldFilterInfo", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbAttachmentModifier, m_oldFilterInfo), 0},
    {"attachment", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbAttachmentModifier, m_attachment), 0},
};

namespace {
struct hkbAttachmentModifier_DefaultStruct {
    int s_defaultOffsets[12];
    int m_attacheeLayer;
};
const hkbAttachmentModifier_DefaultStruct hkbAttachmentModifier_Default = {
    {-1, -1, -1, -1, -1, -2, -2, HK_OFFSET_OF(hkbAttachmentModifier_DefaultStruct, m_attacheeLayer), -2, -1, -2, -2},
    -1,
};
}  // namespace

const hkClass hkbAttachmentModifierClass(
    "hkbAttachmentModifier",
    &hkbModifierClass,
    sizeof(hkbAttachmentModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbAttachmentModifier::Members),
    12,
    &hkbAttachmentModifier_Default,
    0,
    0,
    1);

const hkClass &hkbAttachmentModifier::staticClass() {
    return hkbAttachmentModifierClass;
}

static void finishLoadedObjecthkbAttachmentModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbAttachmentModifier(f);
}

static void cleanupLoadedObjecthkbAttachmentModifier(void *p) {
    static_cast<hkbAttachmentModifier *>(p)->~hkbAttachmentModifier();
}

static const void *getVtablehkbAttachmentModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbAttachmentModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbAttachmentModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbAttachmentModifierTypeInfo(
    "hkbAttachmentModifier",
    "!hkbAttachmentModifier",
    finishLoadedObjecthkbAttachmentModifier,
    cleanupLoadedObjecthkbAttachmentModifier,
    getVtablehkbAttachmentModifier(),
    sizeof(hkbAttachmentModifier));
