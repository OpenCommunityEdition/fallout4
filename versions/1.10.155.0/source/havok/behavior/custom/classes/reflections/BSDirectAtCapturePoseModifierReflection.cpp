#include "havok/behavior/custom/modifier/bsdirectatcapturepose/bsdirectatcaptureposemodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass BSDirectAtCapturePoseModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSDirectAtCapturePoseModifierTypeInfo;

static const hkbRoleAttribute BSDirectAtCapturePoseModifier_capturePoseEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSDirectAtCapturePoseModifier_capturePoseEventId_hkDescription = {"The modifier will capture the pose when this event is raised."};
static const hkInternalCustomAttributes::Attribute BSDirectAtCapturePoseModifier_capturePoseEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDirectAtCapturePoseModifier_capturePoseEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDirectAtCapturePoseModifier_capturePoseEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtCapturePoseModifier_capturePoseEventId_Attributes = {BSDirectAtCapturePoseModifier_capturePoseEventId_AttributesList, 2};

static const hkDescriptionAttribute BSDirectAtCapturePoseModifier_capturePoseOnActivate_hkDescription = {"Whether or not to capture the pose when the modifier is activated."};
static const hkInternalCustomAttributes::Attribute BSDirectAtCapturePoseModifier_capturePoseOnActivate_AttributesList[] = {
    {"hk.Description", &BSDirectAtCapturePoseModifier_capturePoseOnActivate_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtCapturePoseModifier_capturePoseOnActivate_Attributes = {BSDirectAtCapturePoseModifier_capturePoseOnActivate_AttributesList, 1};

const hkInternalClassMember BSDirectAtCapturePoseModifier::Members[] = {
    {"capturePoseEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtCapturePoseModifier, m_capturePoseEventId), &BSDirectAtCapturePoseModifier_capturePoseEventId_Attributes},
    {"capturePoseOnActivate", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtCapturePoseModifier, m_capturePoseOnActivate), &BSDirectAtCapturePoseModifier_capturePoseOnActivate_Attributes},
    {"capturePose", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtCapturePoseModifier, m_capturePose), 0},
};

namespace {
struct BSDirectAtCapturePoseModifier_DefaultStruct {
    int s_defaultOffsets[3];
    int m_capturePoseEventId;
};
const BSDirectAtCapturePoseModifier_DefaultStruct BSDirectAtCapturePoseModifier_Default = {
    {HK_OFFSET_OF(BSDirectAtCapturePoseModifier_DefaultStruct, m_capturePoseEventId), -2, -1},
    -1,
};
}  // namespace

const hkClass BSDirectAtCapturePoseModifierClass(
    "BSDirectAtCapturePoseModifier",
    &hkbModifierClass,
    sizeof(BSDirectAtCapturePoseModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSDirectAtCapturePoseModifier::Members),
    3,
    &BSDirectAtCapturePoseModifier_Default,
    0,
    0,
    0);

const hkClass &BSDirectAtCapturePoseModifier::staticClass() {
    return BSDirectAtCapturePoseModifierClass;
}

static void finishLoadedObjectBSDirectAtCapturePoseModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSDirectAtCapturePoseModifier(f);
}

static void cleanupLoadedObjectBSDirectAtCapturePoseModifier(void *p) {
    static_cast<BSDirectAtCapturePoseModifier *>(p)->~BSDirectAtCapturePoseModifier();
}

static const void *getVtableBSDirectAtCapturePoseModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSDirectAtCapturePoseModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSDirectAtCapturePoseModifier(f);
    return u.pointer;
}

const hkTypeInfo BSDirectAtCapturePoseModifierTypeInfo(
    "BSDirectAtCapturePoseModifier",
    "!BSDirectAtCapturePoseModifier",
    finishLoadedObjectBSDirectAtCapturePoseModifier,
    cleanupLoadedObjectBSDirectAtCapturePoseModifier,
    getVtableBSDirectAtCapturePoseModifier(),
    sizeof(BSDirectAtCapturePoseModifier));
