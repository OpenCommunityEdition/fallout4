#include "havok/behavior/custom/modifier/bseventondeactivate/bseventondeactivatemodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass BSEventOnDeactivateModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSEventOnDeactivateModifierTypeInfo;

static const hkDescriptionAttribute BSEventOnDeactivateModifier_event_hkDescription = {"Event to be raised when this modifier deactivates."};
static const hkInternalCustomAttributes::Attribute BSEventOnDeactivateModifier_event_AttributesList[] = {
    {"hk.Description", &BSEventOnDeactivateModifier_event_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventOnDeactivateModifier_event_Attributes = {BSEventOnDeactivateModifier_event_AttributesList, 1};

static const hkInternalClassMember BSEventOnDeactivateModifierClass_Members[] = {
    {"event", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventOnDeactivateModifier, m_event), &BSEventOnDeactivateModifier_event_Attributes},
};

const hkClass BSEventOnDeactivateModifierClass(
    "BSEventOnDeactivateModifier",
    &hkbModifierClass,
    sizeof(BSEventOnDeactivateModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSEventOnDeactivateModifierClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &BSEventOnDeactivateModifier::staticClass() {
    return BSEventOnDeactivateModifierClass;
}

static void finishLoadedObjectBSEventOnDeactivateModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSEventOnDeactivateModifier(f);
}

static void cleanupLoadedObjectBSEventOnDeactivateModifier(void *p) {
    static_cast<BSEventOnDeactivateModifier *>(p)->~BSEventOnDeactivateModifier();
}

static const void *getVtableBSEventOnDeactivateModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSEventOnDeactivateModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSEventOnDeactivateModifier(f);
    return u.pointer;
}

const hkTypeInfo BSEventOnDeactivateModifierTypeInfo(
    "BSEventOnDeactivateModifier",
    "!BSEventOnDeactivateModifier",
    finishLoadedObjectBSEventOnDeactivateModifier,
    cleanupLoadedObjectBSEventOnDeactivateModifier,
    getVtableBSEventOnDeactivateModifier(),
    sizeof(BSEventOnDeactivateModifier));
