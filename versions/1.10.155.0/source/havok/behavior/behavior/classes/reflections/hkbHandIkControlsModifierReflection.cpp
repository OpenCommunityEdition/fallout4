#include "havok/behavior/behavior/modifier/handik/hkbhandikcontrolsmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbHandIkControlsModifierClass;
extern const hkClass hkbHandIkControlsModifierHandClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbHandIkControlDataClass;
extern const hkClass hkRangeInt32AttributeClass;
extern const hkTypeInfo hkbHandIkControlsModifierHandTypeInfo;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbHandIkControlsModifierTypeInfo;

static const hkDescriptionAttribute hkbHandIkControlsModifierHand_controlData_hkDescription = {"The control data for this hand."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlsModifierHand_controlData_AttributesList[] = {
    {"hk.Description", &hkbHandIkControlsModifierHand_controlData_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlsModifierHand_controlData_Attributes = {hkbHandIkControlsModifierHand_controlData_AttributesList, 1};

static const hkDescriptionAttribute hkbHandIkControlsModifierHand_handIndex_hkDescription = {"The index of the hand.  This is an index into the array of hands defined in the Hand IK properties of the character."};
static const hkRangeInt32Attribute hkbHandIkControlsModifierHand_handIndex_hkRangeInt32(0, 3, 0, 3);
static const hkInternalCustomAttributes::Attribute hkbHandIkControlsModifierHand_handIndex_AttributesList[] = {
    {"hk.Description", &hkbHandIkControlsModifierHand_handIndex_hkDescription, &hkDescriptionAttributeClass},
    {"hk.RangeInt32", &hkbHandIkControlsModifierHand_handIndex_hkRangeInt32, &hkRangeInt32AttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlsModifierHand_handIndex_Attributes = {hkbHandIkControlsModifierHand_handIndex_AttributesList, 2};

static const hkDescriptionAttribute hkbHandIkControlsModifierHand_enable_hkDescription = {"Enable this hand for IK."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlsModifierHand_enable_AttributesList[] = {
    {"hk.Description", &hkbHandIkControlsModifierHand_enable_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlsModifierHand_enable_Attributes = {hkbHandIkControlsModifierHand_enable_AttributesList, 1};

static const hkInternalClassMember hkbHandIkControlsModifier_HandClass_Members[] = {
    {"controlData", &hkbHandIkControlDataClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkControlsModifier::Hand, m_controlData), &hkbHandIkControlsModifierHand_controlData_Attributes},
    {"handIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkControlsModifier::Hand, m_handIndex), &hkbHandIkControlsModifierHand_handIndex_Attributes},
    {"enable", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkControlsModifier::Hand, m_enable), &hkbHandIkControlsModifierHand_enable_Attributes},
};

namespace {
struct hkbHandIkControlsModifierHand_DefaultStruct {
    int s_defaultOffsets[3];
};
const hkbHandIkControlsModifierHand_DefaultStruct hkbHandIkControlsModifierHand_Default = {
    {-1, -2, -2},
};
}  // namespace

const hkClass hkbHandIkControlsModifierHandClass(
    "hkbHandIkControlsModifierHand",
    0,
    sizeof(hkbHandIkControlsModifier::Hand),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbHandIkControlsModifier_HandClass_Members),
    3,
    &hkbHandIkControlsModifierHand_Default,
    0,
    0,
    0);

const hkClass &hkbHandIkControlsModifier::Hand::staticClass() {
    return hkbHandIkControlsModifierHandClass;
}

static void finishLoadedObjecthkbHandIkControlsModifierHand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbHandIkControlsModifier::Hand(f);
}

static void cleanupLoadedObjecthkbHandIkControlsModifierHand(void *p) {
    static_cast<hkbHandIkControlsModifier::Hand *>(p)->~Hand();
}

const hkTypeInfo hkbHandIkControlsModifierHandTypeInfo(
    "hkbHandIkControlsModifierHand",
    "!hkbHandIkControlsModifier::Hand",
    finishLoadedObjecthkbHandIkControlsModifierHand,
    cleanupLoadedObjecthkbHandIkControlsModifierHand,
    0,
    sizeof(hkbHandIkControlsModifier::Hand));

static const hkDescriptionAttribute hkbHandIkControlsModifier_hands_hkDescription = {"The array of control data for each hand."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlsModifier_hands_AttributesList[] = {
    {"hk.Description", &hkbHandIkControlsModifier_hands_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlsModifier_hands_Attributes = {hkbHandIkControlsModifier_hands_AttributesList, 1};

static const hkInternalClassMember hkbHandIkControlsModifierClass_Members[] = {
    {"hands", &hkbHandIkControlsModifierHandClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbHandIkControlsModifier, m_hands), &hkbHandIkControlsModifier_hands_Attributes},
};

const hkClass hkbHandIkControlsModifierClass(
    "hkbHandIkControlsModifier",
    &hkbModifierClass,
    sizeof(hkbHandIkControlsModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbHandIkControlsModifierClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbHandIkControlsModifier::staticClass() {
    return hkbHandIkControlsModifierClass;
}

static void finishLoadedObjecthkbHandIkControlsModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbHandIkControlsModifier(f);
}

static void cleanupLoadedObjecthkbHandIkControlsModifier(void *p) {
    static_cast<hkbHandIkControlsModifier *>(p)->~hkbHandIkControlsModifier();
}

static const void *getVtablehkbHandIkControlsModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbHandIkControlsModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbHandIkControlsModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbHandIkControlsModifierTypeInfo(
    "hkbHandIkControlsModifier",
    "!hkbHandIkControlsModifier",
    finishLoadedObjecthkbHandIkControlsModifier,
    cleanupLoadedObjecthkbHandIkControlsModifier,
    getVtablehkbHandIkControlsModifier(),
    sizeof(hkbHandIkControlsModifier));
