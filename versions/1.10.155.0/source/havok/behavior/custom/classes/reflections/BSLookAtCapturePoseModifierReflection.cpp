#include "havok/behavior/custom/modifier/bslookatcapturepose/bslookatcaptureposemodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass BSLookAtCapturePoseModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSLookAtCapturePoseModifierTypeInfo;

static const hkbRoleAttribute BSLookAtCapturePoseModifier_capturePoseEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSLookAtCapturePoseModifier_capturePoseEventId_hkDescription = {"The modifier will capture the pose when this event is raised."};
static const hkInternalCustomAttributes::Attribute BSLookAtCapturePoseModifier_capturePoseEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &BSLookAtCapturePoseModifier_capturePoseEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSLookAtCapturePoseModifier_capturePoseEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtCapturePoseModifier_capturePoseEventId_Attributes = {BSLookAtCapturePoseModifier_capturePoseEventId_AttributesList, 2};

static const hkDescriptionAttribute BSLookAtCapturePoseModifier_capturePoseOnActivate_hkDescription = {"Whether or not to capture the pose when the modifier is activated."};
static const hkInternalCustomAttributes::Attribute BSLookAtCapturePoseModifier_capturePoseOnActivate_AttributesList[] = {
    {"hk.Description", &BSLookAtCapturePoseModifier_capturePoseOnActivate_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtCapturePoseModifier_capturePoseOnActivate_Attributes = {BSLookAtCapturePoseModifier_capturePoseOnActivate_AttributesList, 1};

const hkInternalClassMember BSLookAtCapturePoseModifier::Members[] = {
    {"capturePoseEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtCapturePoseModifier, m_capturePoseEventId), &BSLookAtCapturePoseModifier_capturePoseEventId_Attributes},
    {"capturePoseOnActivate", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtCapturePoseModifier, m_capturePoseOnActivate), &BSLookAtCapturePoseModifier_capturePoseOnActivate_Attributes},
    {"capturePose", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtCapturePoseModifier, m_capturePose), 0},
};

namespace {
struct BSLookAtCapturePoseModifier_DefaultStruct {
    int s_defaultOffsets[3];
    int m_capturePoseEventId;
};
const BSLookAtCapturePoseModifier_DefaultStruct BSLookAtCapturePoseModifier_Default = {
    {HK_OFFSET_OF(BSLookAtCapturePoseModifier_DefaultStruct, m_capturePoseEventId), -2, -1},
    -1,
};
}  // namespace

const hkClass BSLookAtCapturePoseModifierClass(
    "BSLookAtCapturePoseModifier",
    &hkbModifierClass,
    sizeof(BSLookAtCapturePoseModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSLookAtCapturePoseModifier::Members),
    3,
    &BSLookAtCapturePoseModifier_Default,
    0,
    0,
    0);

const hkClass &BSLookAtCapturePoseModifier::staticClass() {
    return BSLookAtCapturePoseModifierClass;
}

static void finishLoadedObjectBSLookAtCapturePoseModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSLookAtCapturePoseModifier(f);
}

static void cleanupLoadedObjectBSLookAtCapturePoseModifier(void *p) {
    static_cast<BSLookAtCapturePoseModifier *>(p)->~BSLookAtCapturePoseModifier();
}

static const void *getVtableBSLookAtCapturePoseModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSLookAtCapturePoseModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSLookAtCapturePoseModifier(f);
    return u.pointer;
}

const hkTypeInfo BSLookAtCapturePoseModifierTypeInfo(
    "BSLookAtCapturePoseModifier",
    "!BSLookAtCapturePoseModifier",
    finishLoadedObjectBSLookAtCapturePoseModifier,
    cleanupLoadedObjectBSLookAtCapturePoseModifier,
    getVtableBSLookAtCapturePoseModifier(),
    sizeof(BSLookAtCapturePoseModifier));
