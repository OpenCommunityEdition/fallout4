#include "havok/behavior/custom/modifier/bseventeverynevents/bseventeveryneventsmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass BSEventEveryNEventsModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSEventEveryNEventsModifierTypeInfo;

static const hkDescriptionAttribute BSEventEveryNEventsModifier_eventToCheckFor_hkDescription = {"Event to check for to total to m_numberOfEventsToSend before sending m_eventToSend."};
static const hkInternalCustomAttributes::Attribute BSEventEveryNEventsModifier_eventToCheckFor_AttributesList[] = {
    {"hk.Description", &BSEventEveryNEventsModifier_eventToCheckFor_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventEveryNEventsModifier_eventToCheckFor_Attributes = {BSEventEveryNEventsModifier_eventToCheckFor_AttributesList, 1};

static const hkDescriptionAttribute BSEventEveryNEventsModifier_eventToSend_hkDescription = {"Event to send once m_numberOfEventsBeforeSend has been achieved."};
static const hkInternalCustomAttributes::Attribute BSEventEveryNEventsModifier_eventToSend_AttributesList[] = {
    {"hk.Description", &BSEventEveryNEventsModifier_eventToSend_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventEveryNEventsModifier_eventToSend_Attributes = {BSEventEveryNEventsModifier_eventToSend_AttributesList, 1};

static const hkDescriptionAttribute BSEventEveryNEventsModifier_numberOfEventsBeforeSend_hkDescription = {"Number of times to get m_eventToCheckFor before sending m_eventToSend."};
static const hkInternalCustomAttributes::Attribute BSEventEveryNEventsModifier_numberOfEventsBeforeSend_AttributesList[] = {
    {"hk.Description", &BSEventEveryNEventsModifier_numberOfEventsBeforeSend_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventEveryNEventsModifier_numberOfEventsBeforeSend_Attributes = {BSEventEveryNEventsModifier_numberOfEventsBeforeSend_AttributesList, 1};

static const hkDescriptionAttribute BSEventEveryNEventsModifier_minimumNumberOfEventsBeforeSend_hkDescription = {"If Randomize is selected, this allows you to set a minimum number for the randomization.."};
static const hkInternalCustomAttributes::Attribute BSEventEveryNEventsModifier_minimumNumberOfEventsBeforeSend_AttributesList[] = {
    {"hk.Description", &BSEventEveryNEventsModifier_minimumNumberOfEventsBeforeSend_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventEveryNEventsModifier_minimumNumberOfEventsBeforeSend_Attributes = {BSEventEveryNEventsModifier_minimumNumberOfEventsBeforeSend_AttributesList, 1};

static const hkDescriptionAttribute BSEventEveryNEventsModifier_randomizeNumberOfEvents_hkDescription = {"Randomize m_numberOfEventsBeforeSend on activation between m_numberOfEventsBeforeSend & m_numberOfEventsBeforeSend"};
static const hkInternalCustomAttributes::Attribute BSEventEveryNEventsModifier_randomizeNumberOfEvents_AttributesList[] = {
    {"hk.Description", &BSEventEveryNEventsModifier_randomizeNumberOfEvents_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSEventEveryNEventsModifier_randomizeNumberOfEvents_Attributes = {BSEventEveryNEventsModifier_randomizeNumberOfEvents_AttributesList, 1};

const hkInternalClassMember BSEventEveryNEventsModifier::Members[] = {
    {"eventToCheckFor", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventEveryNEventsModifier, m_eventToCheckFor), &BSEventEveryNEventsModifier_eventToCheckFor_Attributes},
    {"eventToSend", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventEveryNEventsModifier, m_eventToSend), &BSEventEveryNEventsModifier_eventToSend_Attributes},
    {"numberOfEventsBeforeSend", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventEveryNEventsModifier, m_numberOfEventsBeforeSend), &BSEventEveryNEventsModifier_numberOfEventsBeforeSend_Attributes},
    {"minimumNumberOfEventsBeforeSend", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventEveryNEventsModifier, m_minimumNumberOfEventsBeforeSend), &BSEventEveryNEventsModifier_minimumNumberOfEventsBeforeSend_Attributes},
    {"randomizeNumberOfEvents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSEventEveryNEventsModifier, m_randomizeNumberOfEvents), &BSEventEveryNEventsModifier_randomizeNumberOfEvents_Attributes},
    {"numberOfEventsSeen", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSEventEveryNEventsModifier, m_numberOfEventsSeen), 0},
    {"calculatedNumberOfEventsBeforeSend", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSEventEveryNEventsModifier, m_calculatedNumberOfEventsBeforeSend), 0},
};

namespace {
struct BSEventEveryNEventsModifier_DefaultStruct {
    int s_defaultOffsets[7];
    signed char m_numberOfEventsBeforeSend;
    signed char m_minimumNumberOfEventsBeforeSend;
};
const BSEventEveryNEventsModifier_DefaultStruct BSEventEveryNEventsModifier_Default = {
    {
        -1, -1, HK_OFFSET_OF(BSEventEveryNEventsModifier_DefaultStruct, m_numberOfEventsBeforeSend),
        HK_OFFSET_OF(BSEventEveryNEventsModifier_DefaultStruct, m_minimumNumberOfEventsBeforeSend), -2, -1, -1
    },
    1,
    1,
};
}  // namespace

const hkClass BSEventEveryNEventsModifierClass(
    "BSEventEveryNEventsModifier",
    &hkbModifierClass,
    sizeof(BSEventEveryNEventsModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSEventEveryNEventsModifier::Members),
    7,
    &BSEventEveryNEventsModifier_Default,
    0,
    0,
    1);

const hkClass &BSEventEveryNEventsModifier::staticClass() {
    return BSEventEveryNEventsModifierClass;
}

static void finishLoadedObjectBSEventEveryNEventsModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSEventEveryNEventsModifier(f);
}

static void cleanupLoadedObjectBSEventEveryNEventsModifier(void *p) {
    static_cast<BSEventEveryNEventsModifier *>(p)->~BSEventEveryNEventsModifier();
}

static const void *getVtableBSEventEveryNEventsModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSEventEveryNEventsModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSEventEveryNEventsModifier(f);
    return u.pointer;
}

const hkTypeInfo BSEventEveryNEventsModifierTypeInfo(
    "BSEventEveryNEventsModifier",
    "!BSEventEveryNEventsModifier",
    finishLoadedObjectBSEventEveryNEventsModifier,
    cleanupLoadedObjectBSEventEveryNEventsModifier,
    getVtableBSEventEveryNEventsModifier(),
    sizeof(BSEventEveryNEventsModifier));
