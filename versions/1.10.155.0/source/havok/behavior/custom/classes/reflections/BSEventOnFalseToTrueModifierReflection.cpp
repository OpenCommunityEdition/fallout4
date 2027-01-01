#include "havok/behavior/custom/modifier/bseventonfalsetotrue/bseventonfalsetotruemodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass BSEventOnFalseToTrueModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSEventOnFalseToTrueModifierTypeInfo;

static const hkDescriptionAttribute BSEventOnFalseToTrueModifier_bEnableEvent1_hkDescription = {"Determine if we should be checking the variable below to send the event."};
static const hkInternalCustomAttributes::Attribute BSEventOnFalseToTrueModifier_bEnableEvent1_AttributesList[] = {
    {"hk.Description", &BSEventOnFalseToTrueModifier_bEnableEvent1_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventOnFalseToTrueModifier_bEnableEvent1_Attributes = {BSEventOnFalseToTrueModifier_bEnableEvent1_AttributesList, 1};

static const hkDescriptionAttribute BSEventOnFalseToTrueModifier_bVariableToTest1_hkDescription = {"If active and this variable becomes true, send the event."};
static const hkInternalCustomAttributes::Attribute BSEventOnFalseToTrueModifier_bVariableToTest1_AttributesList[] = {
    {"hk.Description", &BSEventOnFalseToTrueModifier_bVariableToTest1_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventOnFalseToTrueModifier_bVariableToTest1_Attributes = {BSEventOnFalseToTrueModifier_bVariableToTest1_AttributesList, 1};

static const hkDescriptionAttribute BSEventOnFalseToTrueModifier_EventToSend1_hkDescription = {"Event to send if we are enabled and variableToTest1 goes from false to true."};
static const hkInternalCustomAttributes::Attribute BSEventOnFalseToTrueModifier_EventToSend1_AttributesList[] = {
    {"hk.Description", &BSEventOnFalseToTrueModifier_EventToSend1_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventOnFalseToTrueModifier_EventToSend1_Attributes = {BSEventOnFalseToTrueModifier_EventToSend1_AttributesList, 1};

static const hkDescriptionAttribute BSEventOnFalseToTrueModifier_bEnableEvent2_hkDescription = {"Determine if we should be checking the variable below to send the event."};
static const hkInternalCustomAttributes::Attribute BSEventOnFalseToTrueModifier_bEnableEvent2_AttributesList[] = {
    {"hk.Description", &BSEventOnFalseToTrueModifier_bEnableEvent2_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventOnFalseToTrueModifier_bEnableEvent2_Attributes = {BSEventOnFalseToTrueModifier_bEnableEvent2_AttributesList, 1};

static const hkDescriptionAttribute BSEventOnFalseToTrueModifier_bVariableToTest2_hkDescription = {"If active and this variable becomes true, send the event."};
static const hkInternalCustomAttributes::Attribute BSEventOnFalseToTrueModifier_bVariableToTest2_AttributesList[] = {
    {"hk.Description", &BSEventOnFalseToTrueModifier_bVariableToTest2_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventOnFalseToTrueModifier_bVariableToTest2_Attributes = {BSEventOnFalseToTrueModifier_bVariableToTest2_AttributesList, 1};

static const hkDescriptionAttribute BSEventOnFalseToTrueModifier_EventToSend2_hkDescription = {"Event to send if we are enabled and variableToTest1 goes from false to true."};
static const hkInternalCustomAttributes::Attribute BSEventOnFalseToTrueModifier_EventToSend2_AttributesList[] = {
    {"hk.Description", &BSEventOnFalseToTrueModifier_EventToSend2_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventOnFalseToTrueModifier_EventToSend2_Attributes = {BSEventOnFalseToTrueModifier_EventToSend2_AttributesList, 1};

static const hkDescriptionAttribute BSEventOnFalseToTrueModifier_bEnableEvent3_hkDescription = {"Determine if we should be checking the variable below to send the event."};
static const hkInternalCustomAttributes::Attribute BSEventOnFalseToTrueModifier_bEnableEvent3_AttributesList[] = {
    {"hk.Description", &BSEventOnFalseToTrueModifier_bEnableEvent3_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventOnFalseToTrueModifier_bEnableEvent3_Attributes = {BSEventOnFalseToTrueModifier_bEnableEvent3_AttributesList, 1};

static const hkDescriptionAttribute BSEventOnFalseToTrueModifier_bVariableToTest3_hkDescription = {"If active and this variable becomes true, send the event."};
static const hkInternalCustomAttributes::Attribute BSEventOnFalseToTrueModifier_bVariableToTest3_AttributesList[] = {
    {"hk.Description", &BSEventOnFalseToTrueModifier_bVariableToTest3_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventOnFalseToTrueModifier_bVariableToTest3_Attributes = {BSEventOnFalseToTrueModifier_bVariableToTest3_AttributesList, 1};

static const hkDescriptionAttribute BSEventOnFalseToTrueModifier_EventToSend3_hkDescription = {"Event to send if we are enabled and variableToTest1 goes from false to true."};
static const hkInternalCustomAttributes::Attribute BSEventOnFalseToTrueModifier_EventToSend3_AttributesList[] = {
    {"hk.Description", &BSEventOnFalseToTrueModifier_EventToSend3_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventOnFalseToTrueModifier_EventToSend3_Attributes = {BSEventOnFalseToTrueModifier_EventToSend3_AttributesList, 1};

const hkInternalClassMember BSEventOnFalseToTrueModifier::Members[] = {
    {"bEnableEvent1", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventOnFalseToTrueModifier, m_bEnableEvent1), &BSEventOnFalseToTrueModifier_bEnableEvent1_Attributes},
    {"bVariableToTest1", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventOnFalseToTrueModifier, m_bVariableToTest1), &BSEventOnFalseToTrueModifier_bVariableToTest1_Attributes},
    {"EventToSend1", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventOnFalseToTrueModifier, m_EventToSend1), &BSEventOnFalseToTrueModifier_EventToSend1_Attributes},
    {"bEnableEvent2", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventOnFalseToTrueModifier, m_bEnableEvent2), &BSEventOnFalseToTrueModifier_bEnableEvent2_Attributes},
    {"bVariableToTest2", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventOnFalseToTrueModifier, m_bVariableToTest2), &BSEventOnFalseToTrueModifier_bVariableToTest2_Attributes},
    {"EventToSend2", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventOnFalseToTrueModifier, m_EventToSend2), &BSEventOnFalseToTrueModifier_EventToSend2_Attributes},
    {"bEnableEvent3", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventOnFalseToTrueModifier, m_bEnableEvent3), &BSEventOnFalseToTrueModifier_bEnableEvent3_Attributes},
    {"bVariableToTest3", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventOnFalseToTrueModifier, m_bVariableToTest3), &BSEventOnFalseToTrueModifier_bVariableToTest3_Attributes},
    {"EventToSend3", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventOnFalseToTrueModifier, m_EventToSend3), &BSEventOnFalseToTrueModifier_EventToSend3_Attributes},
    {"bSlot1ActivatedLastFrame", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSEventOnFalseToTrueModifier, m_bSlot1ActivatedLastFrame), 0},
    {"bSlot2ActivatedLastFrame", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSEventOnFalseToTrueModifier, m_bSlot2ActivatedLastFrame), 0},
    {"bSlot3ActivatedLastFrame", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSEventOnFalseToTrueModifier, m_bSlot3ActivatedLastFrame), 0},
};

namespace {
struct BSEventOnFalseToTrueModifier_DefaultStruct {
    int s_defaultOffsets[12];
};
const BSEventOnFalseToTrueModifier_DefaultStruct BSEventOnFalseToTrueModifier_Default = {
    {-2, -2, -1, -2, -2, -1, -2, -2, -1, -1, -1, -1},
};
}  // namespace

const hkClass BSEventOnFalseToTrueModifierClass(
    "BSEventOnFalseToTrueModifier",
    &hkbModifierClass,
    sizeof(BSEventOnFalseToTrueModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSEventOnFalseToTrueModifier::Members),
    12,
    &BSEventOnFalseToTrueModifier_Default,
    0,
    0,
    1);

const hkClass &BSEventOnFalseToTrueModifier::staticClass() {
    return BSEventOnFalseToTrueModifierClass;
}

static void finishLoadedObjectBSEventOnFalseToTrueModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSEventOnFalseToTrueModifier(f);
}

static void cleanupLoadedObjectBSEventOnFalseToTrueModifier(void *p) {
    static_cast<BSEventOnFalseToTrueModifier *>(p)->~BSEventOnFalseToTrueModifier();
}

static const void *getVtableBSEventOnFalseToTrueModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSEventOnFalseToTrueModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSEventOnFalseToTrueModifier(f);
    return u.pointer;
}

const hkTypeInfo BSEventOnFalseToTrueModifierTypeInfo(
    "BSEventOnFalseToTrueModifier",
    "!BSEventOnFalseToTrueModifier",
    finishLoadedObjectBSEventOnFalseToTrueModifier,
    cleanupLoadedObjectBSEventOnFalseToTrueModifier,
    getVtableBSEventOnFalseToTrueModifier(),
    sizeof(BSEventOnFalseToTrueModifier));
