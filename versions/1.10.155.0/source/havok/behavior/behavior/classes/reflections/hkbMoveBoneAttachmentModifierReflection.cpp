#include "havok/behavior/behavior/modifier/attachment/hkbmoveboneattachmentmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbMoveBoneAttachmentModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbMoveBoneAttachmentModifierTypeInfo;

static const hkbRoleAttribute hkbMoveBoneAttachmentModifier_activateEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbMoveBoneAttachmentModifier_activateEventId_hkDescription = {"Event that triggers the modifier to move the bone attachment."};
static const hkInternalCustomAttributes::Attribute hkbMoveBoneAttachmentModifier_activateEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbMoveBoneAttachmentModifier_activateEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbMoveBoneAttachmentModifier_activateEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbMoveBoneAttachmentModifier_activateEventId_Attributes = {hkbMoveBoneAttachmentModifier_activateEventId_AttributesList, 2};

static const hkbRoleAttribute hkbMoveBoneAttachmentModifier_attachment_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_ATTACHMENT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbMoveBoneAttachmentModifier_attachment_hkDescription = {"The name of the attachment on the character to be modified."};
static const hkInternalCustomAttributes::Attribute hkbMoveBoneAttachmentModifier_attachment_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbMoveBoneAttachmentModifier_attachment_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbMoveBoneAttachmentModifier_attachment_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbMoveBoneAttachmentModifier_attachment_Attributes = {hkbMoveBoneAttachmentModifier_attachment_AttributesList, 2};

static const hkbRoleAttribute hkbMoveBoneAttachmentModifier_localFrame_hkbRoleAttribute = {hkbRoleAttribute::ROLE_LOCAL_FRAME, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbMoveBoneAttachmentModifier_localFrame_hkDescription = {"The local frame that will become the new parent bone of the attachment."};
static const hkInternalCustomAttributes::Attribute hkbMoveBoneAttachmentModifier_localFrame_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbMoveBoneAttachmentModifier_localFrame_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbMoveBoneAttachmentModifier_localFrame_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbMoveBoneAttachmentModifier_localFrame_Attributes = {hkbMoveBoneAttachmentModifier_localFrame_AttributesList, 2};

static const hkInternalClassMember hkbMoveBoneAttachmentModifierClass_Members[] = {
    {"activateEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbMoveBoneAttachmentModifier, m_activateEventId), &hkbMoveBoneAttachmentModifier_activateEventId_Attributes},
    {"attachment", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbMoveBoneAttachmentModifier, m_attachment), &hkbMoveBoneAttachmentModifier_attachment_Attributes},
    {"localFrame", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbMoveBoneAttachmentModifier, m_localFrame), &hkbMoveBoneAttachmentModifier_localFrame_Attributes},
};

namespace {
struct hkbMoveBoneAttachmentModifier_DefaultStruct {
    int s_defaultOffsets[3];
    int m_activateEventId;
};
const hkbMoveBoneAttachmentModifier_DefaultStruct hkbMoveBoneAttachmentModifier_Default = {
    {HK_OFFSET_OF(hkbMoveBoneAttachmentModifier_DefaultStruct, m_activateEventId), -1, -1},
    -1,
};
}  // namespace

const hkClass hkbMoveBoneAttachmentModifierClass(
    "hkbMoveBoneAttachmentModifier",
    &hkbModifierClass,
    sizeof(hkbMoveBoneAttachmentModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbMoveBoneAttachmentModifierClass_Members),
    3,
    &hkbMoveBoneAttachmentModifier_Default,
    0,
    0,
    0);

const hkClass &hkbMoveBoneAttachmentModifier::staticClass() {
    return hkbMoveBoneAttachmentModifierClass;
}

static void finishLoadedObjecthkbMoveBoneAttachmentModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbMoveBoneAttachmentModifier(f);
}

static void cleanupLoadedObjecthkbMoveBoneAttachmentModifier(void *p) {
    static_cast<hkbMoveBoneAttachmentModifier *>(p)->~hkbMoveBoneAttachmentModifier();
}

static const void *getVtablehkbMoveBoneAttachmentModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbMoveBoneAttachmentModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbMoveBoneAttachmentModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbMoveBoneAttachmentModifierTypeInfo(
    "hkbMoveBoneAttachmentModifier",
    "!hkbMoveBoneAttachmentModifier",
    finishLoadedObjecthkbMoveBoneAttachmentModifier,
    cleanupLoadedObjecthkbMoveBoneAttachmentModifier,
    getVtablehkbMoveBoneAttachmentModifier(),
    sizeof(hkbMoveBoneAttachmentModifier));
