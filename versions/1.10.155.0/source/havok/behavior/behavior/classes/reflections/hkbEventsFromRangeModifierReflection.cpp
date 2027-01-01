#include "havok/behavior/behavior/modifier/eventsfromrange/hkbeventsfromrangemodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbEventRangeDataClass;
extern const hkClass hkbEventRangeDataArrayClass;
extern const hkClass hkbEventsFromRangeModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClassEnum *hkbEventRangeDataEventRangeModeEnum;
extern const hkTypeInfo hkbEventRangeDataTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbEventRangeDataArrayTypeInfo;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbEventsFromRangeModifierTypeInfo;

static const hkInternalClassEnumItem hkbEventRangeDataEventRangeModeEnumItems[] = {
    {0, "EVENT_MODE_SEND_ON_ENTER_RANGE"},
    {1, "EVENT_MODE_SEND_WHEN_IN_RANGE"},
};

static const hkInternalClassEnum hkbEventRangeDataEnums[] = {
    {"EventRangeMode", hkbEventRangeDataEventRangeModeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbEventRangeDataEventRangeModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbEventRangeDataEnums[0]);

static const hkbRoleAttribute hkbEventRangeData_upperBound_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkDescriptionAttribute hkbEventRangeData_upperBound_hkDescription = {"The highest value in this range.  The lowest value of this range is the upperBound from the previous range."};
static const hkInternalCustomAttributes::Attribute hkbEventRangeData_upperBound_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbEventRangeData_upperBound_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbEventRangeData_upperBound_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEventRangeData_upperBound_Attributes = {hkbEventRangeData_upperBound_AttributesList, 2};

static const hkDescriptionAttribute hkbEventRangeData_event_hkDescription = {"The event to send when this range is entered."};
static const hkInternalCustomAttributes::Attribute hkbEventRangeData_event_AttributesList[] = {
    {"hk.Description", &hkbEventRangeData_event_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEventRangeData_event_Attributes = {hkbEventRangeData_event_AttributesList, 1};

static const hkDescriptionAttribute hkbEventRangeData_eventMode_hkDescription = {"Under what circumstances to send the event."};
static const hkInternalCustomAttributes::Attribute hkbEventRangeData_eventMode_AttributesList[] = {
    {"hk.Description", &hkbEventRangeData_eventMode_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEventRangeData_eventMode_Attributes = {hkbEventRangeData_eventMode_AttributesList, 1};

static const hkInternalClassMember hkbEventRangeDataClass_Members[] = {
    {"upperBound", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventRangeData, m_upperBound), &hkbEventRangeData_upperBound_Attributes},
    {"event", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventRangeData, m_event), &hkbEventRangeData_event_Attributes},
    {"eventMode", 0, hkbEventRangeDataEventRangeModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbEventRangeData, m_eventMode), &hkbEventRangeData_eventMode_Attributes},
};

namespace {
struct hkbEventRangeData_DefaultStruct {
    int s_defaultOffsets[3];
    signed char m_eventMode;
};
const hkbEventRangeData_DefaultStruct hkbEventRangeData_Default = {
    {-1, -1, HK_OFFSET_OF(hkbEventRangeData_DefaultStruct, m_eventMode)},
    0,
};
}  // namespace

const hkClass hkbEventRangeDataClass(
    "hkbEventRangeData",
    0,
    sizeof(hkbEventRangeData),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbEventRangeDataEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbEventRangeDataClass_Members),
    3,
    &hkbEventRangeData_Default,
    0,
    0,
    0);

const hkClass &hkbEventRangeData::staticClass() {
    return hkbEventRangeDataClass;
}

static void finishLoadedObjecthkbEventRangeData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEventRangeData(f);
}

static void cleanupLoadedObjecthkbEventRangeData(void *p) {
    static_cast<hkbEventRangeData *>(p)->~hkbEventRangeData();
}

const hkTypeInfo hkbEventRangeDataTypeInfo(
    "hkbEventRangeData",
    "!hkbEventRangeData",
    finishLoadedObjecthkbEventRangeData,
    cleanupLoadedObjecthkbEventRangeData,
    0,
    sizeof(hkbEventRangeData));

static const hkDescriptionAttribute hkbEventRangeDataArray_eventData_hkDescription = {"A series of intervals, each of which has an event associated with it. Note that these must be in increasing order."};
static const hkInternalCustomAttributes::Attribute hkbEventRangeDataArray_eventData_AttributesList[] = {
    {"hk.Description", &hkbEventRangeDataArray_eventData_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEventRangeDataArray_eventData_Attributes = {hkbEventRangeDataArray_eventData_AttributesList, 1};

static const hkInternalClassMember hkbEventRangeDataArrayClass_Members[] = {
    {"eventData", &hkbEventRangeDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbEventRangeDataArray, m_eventData), &hkbEventRangeDataArray_eventData_Attributes},
};

const hkClass hkbEventRangeDataArrayClass(
    "hkbEventRangeDataArray",
    &hkReferencedObjectClass,
    sizeof(hkbEventRangeDataArray),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbEventRangeDataArrayClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbEventRangeDataArray::staticClass() {
    return hkbEventRangeDataArrayClass;
}

static void finishLoadedObjecthkbEventRangeDataArray(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEventRangeDataArray(f);
}

static void cleanupLoadedObjecthkbEventRangeDataArray(void *p) {
    static_cast<hkbEventRangeDataArray *>(p)->~hkbEventRangeDataArray();
}

static const void *getVtablehkbEventRangeDataArray() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbEventRangeDataArray)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbEventRangeDataArray(f);
    return u.pointer;
}

const hkTypeInfo hkbEventRangeDataArrayTypeInfo(
    "hkbEventRangeDataArray",
    "!hkbEventRangeDataArray",
    finishLoadedObjecthkbEventRangeDataArray,
    cleanupLoadedObjecthkbEventRangeDataArray,
    getVtablehkbEventRangeDataArray(),
    sizeof(hkbEventRangeDataArray));

static const hkDescriptionAttribute hkbEventsFromRangeModifier_inputValue_hkDescription = {"The value that is checked against the ranges to decide which events should be sent."};
static const hkInternalCustomAttributes::Attribute hkbEventsFromRangeModifier_inputValue_AttributesList[] = {
    {"hk.Description", &hkbEventsFromRangeModifier_inputValue_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEventsFromRangeModifier_inputValue_Attributes = {hkbEventsFromRangeModifier_inputValue_AttributesList, 1};

static const hkbRoleAttribute hkbEventsFromRangeModifier_lowerBound_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkDescriptionAttribute hkbEventsFromRangeModifier_lowerBound_hkDescription = {"A lower bound of all of the range intervals."};
static const hkInternalCustomAttributes::Attribute hkbEventsFromRangeModifier_lowerBound_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbEventsFromRangeModifier_lowerBound_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbEventsFromRangeModifier_lowerBound_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEventsFromRangeModifier_lowerBound_Attributes = {hkbEventsFromRangeModifier_lowerBound_AttributesList, 2};

static const hkbRoleAttribute hkbEventsFromRangeModifier_eventRanges_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkDescriptionAttribute hkbEventsFromRangeModifier_eventRanges_hkDescription = {"A series of intervals, each of which has an event associated with it. Note that these must be in increasing order."};
static const hkInternalCustomAttributes::Attribute hkbEventsFromRangeModifier_eventRanges_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbEventsFromRangeModifier_eventRanges_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbEventsFromRangeModifier_eventRanges_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEventsFromRangeModifier_eventRanges_Attributes = {hkbEventsFromRangeModifier_eventRanges_AttributesList, 2};

const hkInternalClassMember hkbEventsFromRangeModifier::Members[] = {
    {"inputValue", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventsFromRangeModifier, m_inputValue), &hkbEventsFromRangeModifier_inputValue_Attributes},
    {"lowerBound", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventsFromRangeModifier, m_lowerBound), &hkbEventsFromRangeModifier_lowerBound_Attributes},
    {"eventRanges", &hkbEventRangeDataArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbEventsFromRangeModifier, m_eventRanges), &hkbEventsFromRangeModifier_eventRanges_Attributes},
    {"wasActiveInPreviousFrame", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbEventsFromRangeModifier, m_wasActiveInPreviousFrame), 0},
};

const hkClass hkbEventsFromRangeModifierClass(
    "hkbEventsFromRangeModifier",
    &hkbModifierClass,
    sizeof(hkbEventsFromRangeModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbEventsFromRangeModifier::Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkbEventsFromRangeModifier::staticClass() {
    return hkbEventsFromRangeModifierClass;
}

static void finishLoadedObjecthkbEventsFromRangeModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEventsFromRangeModifier(f);
}

static void cleanupLoadedObjecthkbEventsFromRangeModifier(void *p) {
    static_cast<hkbEventsFromRangeModifier *>(p)->~hkbEventsFromRangeModifier();
}

static const void *getVtablehkbEventsFromRangeModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbEventsFromRangeModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbEventsFromRangeModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbEventsFromRangeModifierTypeInfo(
    "hkbEventsFromRangeModifier",
    "!hkbEventsFromRangeModifier",
    finishLoadedObjecthkbEventsFromRangeModifier,
    cleanupLoadedObjecthkbEventsFromRangeModifier,
    getVtablehkbEventsFromRangeModifier(),
    sizeof(hkbEventsFromRangeModifier));
