#include "havok/behavior/behavior/sequence/hkbsequenceddata.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbSequencedDataClass;
extern const hkClass hkbEventSequencedDataClass;
extern const hkClass hkbEventSequencedDataSequencedEventClass;
extern const hkClass hkbRealVariableSequencedDataClass;
extern const hkClass hkbRealVariableSequencedDataSampleClass;
extern const hkClass hkbBoolVariableSequencedDataClass;
extern const hkClass hkbBoolVariableSequencedDataSampleClass;
extern const hkClass hkbIntVariableSequencedDataClass;
extern const hkClass hkbIntVariableSequencedDataSampleClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkTypeInfo hkbBoolVariableSequencedDataSampleTypeInfo;
extern const hkTypeInfo hkbBoolVariableSequencedDataTypeInfo;
extern const hkClass hkbEventClass;
extern const hkTypeInfo hkbEventSequencedDataSequencedEventTypeInfo;
extern const hkTypeInfo hkbEventSequencedDataTypeInfo;
extern const hkTypeInfo hkbIntVariableSequencedDataSampleTypeInfo;
extern const hkTypeInfo hkbIntVariableSequencedDataTypeInfo;
extern const hkTypeInfo hkbRealVariableSequencedDataSampleTypeInfo;
extern const hkTypeInfo hkbRealVariableSequencedDataTypeInfo;
extern const hkClass hkReferencedObjectClass;

static const hkbRoleAttribute hkbBoolVariableSequencedDataSample_time_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute hkbBoolVariableSequencedDataSample_time_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbBoolVariableSequencedDataSample_time_hkDescription = {"The time of this sample."};
static const hkInternalCustomAttributes::Attribute hkbBoolVariableSequencedDataSample_time_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbBoolVariableSequencedDataSample_time_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbBoolVariableSequencedDataSample_time_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbBoolVariableSequencedDataSample_time_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbBoolVariableSequencedDataSample_time_Attributes = {hkbBoolVariableSequencedDataSample_time_AttributesList, 3};

static const hkDescriptionAttribute hkbBoolVariableSequencedDataSample_value_hkDescription = {"The value of the variable at this time."};
static const hkInternalCustomAttributes::Attribute hkbBoolVariableSequencedDataSample_value_AttributesList[] = {
    {"hk.Description", &hkbBoolVariableSequencedDataSample_value_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbBoolVariableSequencedDataSample_value_Attributes = {hkbBoolVariableSequencedDataSample_value_AttributesList, 1};

static const hkInternalClassMember hkbBoolVariableSequencedData_SampleClass_Members[] = {
    {"time", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBoolVariableSequencedData::Sample, m_time), &hkbBoolVariableSequencedDataSample_time_Attributes},
    {"value", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBoolVariableSequencedData::Sample, m_value), &hkbBoolVariableSequencedDataSample_value_Attributes},
};

namespace {
struct hkbBoolVariableSequencedDataSample_DefaultStruct {
    int s_defaultOffsets[2];
};
const hkbBoolVariableSequencedDataSample_DefaultStruct hkbBoolVariableSequencedDataSample_Default = {
    {-2, -2},
};
}  // namespace

const hkClass hkbBoolVariableSequencedDataSampleClass(
    "hkbBoolVariableSequencedDataSample",
    0,
    sizeof(hkbBoolVariableSequencedData::Sample),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBoolVariableSequencedData_SampleClass_Members),
    2,
    &hkbBoolVariableSequencedDataSample_Default,
    0,
    0,
    0);

const hkClass &hkbBoolVariableSequencedData::Sample::staticClass() {
    return hkbBoolVariableSequencedDataSampleClass;
}

static void cleanupLoadedObjecthkbBoolVariableSequencedDataSample(void *p) {
    static_cast<hkbBoolVariableSequencedData::Sample *>(p)->~Sample();
}

const hkTypeInfo hkbBoolVariableSequencedDataSampleTypeInfo(
    "hkbBoolVariableSequencedDataSample",
    "!hkbBoolVariableSequencedData::Sample",
    0,
    cleanupLoadedObjecthkbBoolVariableSequencedDataSample,
    0,
    sizeof(hkbBoolVariableSequencedData::Sample));

static const hkDescriptionAttribute hkbBoolVariableSequencedData_samples_hkDescription = {"The time-value pairs that make up the sequence."};
static const hkInternalCustomAttributes::Attribute hkbBoolVariableSequencedData_samples_AttributesList[] = {
    {"hk.Description", &hkbBoolVariableSequencedData_samples_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbBoolVariableSequencedData_samples_Attributes = {hkbBoolVariableSequencedData_samples_AttributesList, 1};

static const hkbRoleAttribute hkbBoolVariableSequencedData_variableIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_VARIABLE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbBoolVariableSequencedData_variableIndex_hkDescription = {"The variable that is being sequenced."};
static const hkInternalCustomAttributes::Attribute hkbBoolVariableSequencedData_variableIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbBoolVariableSequencedData_variableIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbBoolVariableSequencedData_variableIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbBoolVariableSequencedData_variableIndex_Attributes = {hkbBoolVariableSequencedData_variableIndex_AttributesList, 2};

static const hkInternalClassMember hkbBoolVariableSequencedDataClass_Members[] = {
    {"samples", &hkbBoolVariableSequencedDataSampleClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBoolVariableSequencedData, m_samples), &hkbBoolVariableSequencedData_samples_Attributes},
    {"variableIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBoolVariableSequencedData, m_variableIndex), &hkbBoolVariableSequencedData_variableIndex_Attributes},
};

namespace {
struct hkbBoolVariableSequencedData_DefaultStruct {
    int s_defaultOffsets[2];
    int m_variableIndex;
};
const hkbBoolVariableSequencedData_DefaultStruct hkbBoolVariableSequencedData_Default = {
    {-1, HK_OFFSET_OF(hkbBoolVariableSequencedData_DefaultStruct, m_variableIndex)},
    -1,
};
}  // namespace

const hkClass hkbBoolVariableSequencedDataClass(
    "hkbBoolVariableSequencedData",
    &hkbSequencedDataClass,
    sizeof(hkbBoolVariableSequencedData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBoolVariableSequencedDataClass_Members),
    2,
    &hkbBoolVariableSequencedData_Default,
    0,
    0,
    0);

const hkClass &hkbBoolVariableSequencedData::staticClass() {
    return hkbBoolVariableSequencedDataClass;
}

static void finishLoadedObjecthkbBoolVariableSequencedData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBoolVariableSequencedData(f);
}

static void cleanupLoadedObjecthkbBoolVariableSequencedData(void *p) {
    static_cast<hkbBoolVariableSequencedData *>(p)->~hkbBoolVariableSequencedData();
}

static const void *getVtablehkbBoolVariableSequencedData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBoolVariableSequencedData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBoolVariableSequencedData(f);
    return u.pointer;
}

const hkTypeInfo hkbBoolVariableSequencedDataTypeInfo(
    "hkbBoolVariableSequencedData",
    "!hkbBoolVariableSequencedData",
    finishLoadedObjecthkbBoolVariableSequencedData,
    cleanupLoadedObjecthkbBoolVariableSequencedData,
    getVtablehkbBoolVariableSequencedData(),
    sizeof(hkbBoolVariableSequencedData));

static const hkDescriptionAttribute hkbEventSequencedDataSequencedEvent_event_hkDescription = {"The event to send."};
static const hkInternalCustomAttributes::Attribute hkbEventSequencedDataSequencedEvent_event_AttributesList[] = {
    {"hk.Description", &hkbEventSequencedDataSequencedEvent_event_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEventSequencedDataSequencedEvent_event_Attributes = {hkbEventSequencedDataSequencedEvent_event_AttributesList, 1};

static const hkbRoleAttribute hkbEventSequencedDataSequencedEvent_time_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute hkbEventSequencedDataSequencedEvent_time_hkRangeReal(0.0f, 1000.0f, 0.0f, 1000.0f);
static const hkDescriptionAttribute hkbEventSequencedDataSequencedEvent_time_hkDescription = {"The time at which to send an event."};
static const hkInternalCustomAttributes::Attribute hkbEventSequencedDataSequencedEvent_time_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbEventSequencedDataSequencedEvent_time_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbEventSequencedDataSequencedEvent_time_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbEventSequencedDataSequencedEvent_time_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEventSequencedDataSequencedEvent_time_Attributes = {hkbEventSequencedDataSequencedEvent_time_AttributesList, 3};

static const hkInternalClassMember hkbEventSequencedData_SequencedEventClass_Members[] = {
    {"event", &hkbEventClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventSequencedData::SequencedEvent, m_event), &hkbEventSequencedDataSequencedEvent_event_Attributes},
    {"time", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventSequencedData::SequencedEvent, m_time), &hkbEventSequencedDataSequencedEvent_time_Attributes},
};

namespace {
struct hkbEventSequencedDataSequencedEvent_DefaultStruct {
    int s_defaultOffsets[2];
};
const hkbEventSequencedDataSequencedEvent_DefaultStruct hkbEventSequencedDataSequencedEvent_Default = {
    {-1, -2},
};
}  // namespace

const hkClass hkbEventSequencedDataSequencedEventClass(
    "hkbEventSequencedDataSequencedEvent",
    0,
    sizeof(hkbEventSequencedData::SequencedEvent),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbEventSequencedData_SequencedEventClass_Members),
    2,
    &hkbEventSequencedDataSequencedEvent_Default,
    0,
    0,
    0);

const hkClass &hkbEventSequencedData::SequencedEvent::staticClass() {
    return hkbEventSequencedDataSequencedEventClass;
}

static void finishLoadedObjecthkbEventSequencedDataSequencedEvent(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEventSequencedData::SequencedEvent(f);
}

static void cleanupLoadedObjecthkbEventSequencedDataSequencedEvent(void *p) {
    static_cast<hkbEventSequencedData::SequencedEvent *>(p)->~SequencedEvent();
}

const hkTypeInfo hkbEventSequencedDataSequencedEventTypeInfo(
    "hkbEventSequencedDataSequencedEvent",
    "!hkbEventSequencedData::SequencedEvent",
    finishLoadedObjecthkbEventSequencedDataSequencedEvent,
    cleanupLoadedObjecthkbEventSequencedDataSequencedEvent,
    0,
    sizeof(hkbEventSequencedData::SequencedEvent));

static const hkDescriptionAttribute hkbEventSequencedData_events_hkDescription = {"The events and their times."};
static const hkInternalCustomAttributes::Attribute hkbEventSequencedData_events_AttributesList[] = {
    {"hk.Description", &hkbEventSequencedData_events_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEventSequencedData_events_Attributes = {hkbEventSequencedData_events_AttributesList, 1};

static const hkInternalClassMember hkbEventSequencedDataClass_Members[] = {
    {"events", &hkbEventSequencedDataSequencedEventClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbEventSequencedData, m_events), &hkbEventSequencedData_events_Attributes},
};

const hkClass hkbEventSequencedDataClass(
    "hkbEventSequencedData",
    &hkbSequencedDataClass,
    sizeof(hkbEventSequencedData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbEventSequencedDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbEventSequencedData::staticClass() {
    return hkbEventSequencedDataClass;
}

static void finishLoadedObjecthkbEventSequencedData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEventSequencedData(f);
}

static void cleanupLoadedObjecthkbEventSequencedData(void *p) {
    static_cast<hkbEventSequencedData *>(p)->~hkbEventSequencedData();
}

static const void *getVtablehkbEventSequencedData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbEventSequencedData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbEventSequencedData(f);
    return u.pointer;
}

const hkTypeInfo hkbEventSequencedDataTypeInfo(
    "hkbEventSequencedData",
    "!hkbEventSequencedData",
    finishLoadedObjecthkbEventSequencedData,
    cleanupLoadedObjecthkbEventSequencedData,
    getVtablehkbEventSequencedData(),
    sizeof(hkbEventSequencedData));

static const hkbRoleAttribute hkbIntVariableSequencedDataSample_time_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute hkbIntVariableSequencedDataSample_time_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbIntVariableSequencedDataSample_time_hkDescription = {"The time of this sample."};
static const hkInternalCustomAttributes::Attribute hkbIntVariableSequencedDataSample_time_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbIntVariableSequencedDataSample_time_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbIntVariableSequencedDataSample_time_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbIntVariableSequencedDataSample_time_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbIntVariableSequencedDataSample_time_Attributes = {hkbIntVariableSequencedDataSample_time_AttributesList, 3};

static const hkDescriptionAttribute hkbIntVariableSequencedDataSample_value_hkDescription = {"The value of the variable at this time."};
static const hkInternalCustomAttributes::Attribute hkbIntVariableSequencedDataSample_value_AttributesList[] = {
    {"hk.Description", &hkbIntVariableSequencedDataSample_value_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbIntVariableSequencedDataSample_value_Attributes = {hkbIntVariableSequencedDataSample_value_AttributesList, 1};

static const hkInternalClassMember hkbIntVariableSequencedData_SampleClass_Members[] = {
    {"time", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbIntVariableSequencedData::Sample, m_time), &hkbIntVariableSequencedDataSample_time_Attributes},
    {"value", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbIntVariableSequencedData::Sample, m_value), &hkbIntVariableSequencedDataSample_value_Attributes},
};

namespace {
struct hkbIntVariableSequencedDataSample_DefaultStruct {
    int s_defaultOffsets[2];
};
const hkbIntVariableSequencedDataSample_DefaultStruct hkbIntVariableSequencedDataSample_Default = {
    {-2, -2},
};
}  // namespace

const hkClass hkbIntVariableSequencedDataSampleClass(
    "hkbIntVariableSequencedDataSample",
    0,
    sizeof(hkbIntVariableSequencedData::Sample),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbIntVariableSequencedData_SampleClass_Members),
    2,
    &hkbIntVariableSequencedDataSample_Default,
    0,
    0,
    0);

const hkClass &hkbIntVariableSequencedData::Sample::staticClass() {
    return hkbIntVariableSequencedDataSampleClass;
}

static void cleanupLoadedObjecthkbIntVariableSequencedDataSample(void *p) {
    static_cast<hkbIntVariableSequencedData::Sample *>(p)->~Sample();
}

const hkTypeInfo hkbIntVariableSequencedDataSampleTypeInfo(
    "hkbIntVariableSequencedDataSample",
    "!hkbIntVariableSequencedData::Sample",
    0,
    cleanupLoadedObjecthkbIntVariableSequencedDataSample,
    0,
    sizeof(hkbIntVariableSequencedData::Sample));

static const hkDescriptionAttribute hkbIntVariableSequencedData_samples_hkDescription = {"The time-value pairs that make up the sequence."};
static const hkInternalCustomAttributes::Attribute hkbIntVariableSequencedData_samples_AttributesList[] = {
    {"hk.Description", &hkbIntVariableSequencedData_samples_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbIntVariableSequencedData_samples_Attributes = {hkbIntVariableSequencedData_samples_AttributesList, 1};

static const hkbRoleAttribute hkbIntVariableSequencedData_variableIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_VARIABLE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbIntVariableSequencedData_variableIndex_hkDescription = {"The variable that is being sequenced."};
static const hkInternalCustomAttributes::Attribute hkbIntVariableSequencedData_variableIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbIntVariableSequencedData_variableIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbIntVariableSequencedData_variableIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbIntVariableSequencedData_variableIndex_Attributes = {hkbIntVariableSequencedData_variableIndex_AttributesList, 2};

static const hkInternalClassMember hkbIntVariableSequencedDataClass_Members[] = {
    {"samples", &hkbIntVariableSequencedDataSampleClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbIntVariableSequencedData, m_samples), &hkbIntVariableSequencedData_samples_Attributes},
    {"variableIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbIntVariableSequencedData, m_variableIndex), &hkbIntVariableSequencedData_variableIndex_Attributes},
};

namespace {
struct hkbIntVariableSequencedData_DefaultStruct {
    int s_defaultOffsets[2];
    int m_variableIndex;
};
const hkbIntVariableSequencedData_DefaultStruct hkbIntVariableSequencedData_Default = {
    {-1, HK_OFFSET_OF(hkbIntVariableSequencedData_DefaultStruct, m_variableIndex)},
    -1,
};
}  // namespace

const hkClass hkbIntVariableSequencedDataClass(
    "hkbIntVariableSequencedData",
    &hkbSequencedDataClass,
    sizeof(hkbIntVariableSequencedData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbIntVariableSequencedDataClass_Members),
    2,
    &hkbIntVariableSequencedData_Default,
    0,
    0,
    0);

const hkClass &hkbIntVariableSequencedData::staticClass() {
    return hkbIntVariableSequencedDataClass;
}

static void finishLoadedObjecthkbIntVariableSequencedData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbIntVariableSequencedData(f);
}

static void cleanupLoadedObjecthkbIntVariableSequencedData(void *p) {
    static_cast<hkbIntVariableSequencedData *>(p)->~hkbIntVariableSequencedData();
}

static const void *getVtablehkbIntVariableSequencedData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbIntVariableSequencedData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbIntVariableSequencedData(f);
    return u.pointer;
}

const hkTypeInfo hkbIntVariableSequencedDataTypeInfo(
    "hkbIntVariableSequencedData",
    "!hkbIntVariableSequencedData",
    finishLoadedObjecthkbIntVariableSequencedData,
    cleanupLoadedObjecthkbIntVariableSequencedData,
    getVtablehkbIntVariableSequencedData(),
    sizeof(hkbIntVariableSequencedData));

static const hkbRoleAttribute hkbRealVariableSequencedDataSample_time_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute hkbRealVariableSequencedDataSample_time_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbRealVariableSequencedDataSample_time_hkDescription = {"The time of this sample."};
static const hkInternalCustomAttributes::Attribute hkbRealVariableSequencedDataSample_time_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbRealVariableSequencedDataSample_time_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbRealVariableSequencedDataSample_time_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbRealVariableSequencedDataSample_time_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbRealVariableSequencedDataSample_time_Attributes = {hkbRealVariableSequencedDataSample_time_AttributesList, 3};

static const hkDescriptionAttribute hkbRealVariableSequencedDataSample_value_hkDescription = {"The value of the variable at this time."};
static const hkInternalCustomAttributes::Attribute hkbRealVariableSequencedDataSample_value_AttributesList[] = {
    {"hk.Description", &hkbRealVariableSequencedDataSample_value_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbRealVariableSequencedDataSample_value_Attributes = {hkbRealVariableSequencedDataSample_value_AttributesList, 1};

static const hkInternalClassMember hkbRealVariableSequencedData_SampleClass_Members[] = {
    {"time", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRealVariableSequencedData::Sample, m_time), &hkbRealVariableSequencedDataSample_time_Attributes},
    {"value", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRealVariableSequencedData::Sample, m_value), &hkbRealVariableSequencedDataSample_value_Attributes},
};

namespace {
struct hkbRealVariableSequencedDataSample_DefaultStruct {
    int s_defaultOffsets[2];
};
const hkbRealVariableSequencedDataSample_DefaultStruct hkbRealVariableSequencedDataSample_Default = {
    {-2, -2},
};
}  // namespace

const hkClass hkbRealVariableSequencedDataSampleClass(
    "hkbRealVariableSequencedDataSample",
    0,
    sizeof(hkbRealVariableSequencedData::Sample),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbRealVariableSequencedData_SampleClass_Members),
    2,
    &hkbRealVariableSequencedDataSample_Default,
    0,
    0,
    0);

const hkClass &hkbRealVariableSequencedData::Sample::staticClass() {
    return hkbRealVariableSequencedDataSampleClass;
}

static void finishLoadedObjecthkbRealVariableSequencedDataSample(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbRealVariableSequencedData::Sample(f);
}

static void cleanupLoadedObjecthkbRealVariableSequencedDataSample(void *p) {
    static_cast<hkbRealVariableSequencedData::Sample *>(p)->~Sample();
}

const hkTypeInfo hkbRealVariableSequencedDataSampleTypeInfo(
    "hkbRealVariableSequencedDataSample",
    "!hkbRealVariableSequencedData::Sample",
    finishLoadedObjecthkbRealVariableSequencedDataSample,
    cleanupLoadedObjecthkbRealVariableSequencedDataSample,
    0,
    sizeof(hkbRealVariableSequencedData::Sample));

static const hkDescriptionAttribute hkbRealVariableSequencedData_samples_hkDescription = {"The time-value pairs that make up the sequence."};
static const hkInternalCustomAttributes::Attribute hkbRealVariableSequencedData_samples_AttributesList[] = {
    {"hk.Description", &hkbRealVariableSequencedData_samples_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbRealVariableSequencedData_samples_Attributes = {hkbRealVariableSequencedData_samples_AttributesList, 1};

static const hkbRoleAttribute hkbRealVariableSequencedData_variableIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_VARIABLE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbRealVariableSequencedData_variableIndex_hkDescription = {"The variable that is being sequenced."};
static const hkInternalCustomAttributes::Attribute hkbRealVariableSequencedData_variableIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbRealVariableSequencedData_variableIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbRealVariableSequencedData_variableIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbRealVariableSequencedData_variableIndex_Attributes = {hkbRealVariableSequencedData_variableIndex_AttributesList, 2};

static const hkInternalClassMember hkbRealVariableSequencedDataClass_Members[] = {
    {"samples", &hkbRealVariableSequencedDataSampleClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbRealVariableSequencedData, m_samples), &hkbRealVariableSequencedData_samples_Attributes},
    {"variableIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRealVariableSequencedData, m_variableIndex), &hkbRealVariableSequencedData_variableIndex_Attributes},
};

namespace {
struct hkbRealVariableSequencedData_DefaultStruct {
    int s_defaultOffsets[2];
    int m_variableIndex;
};
const hkbRealVariableSequencedData_DefaultStruct hkbRealVariableSequencedData_Default = {
    {-1, HK_OFFSET_OF(hkbRealVariableSequencedData_DefaultStruct, m_variableIndex)},
    -1,
};
}  // namespace

const hkClass hkbRealVariableSequencedDataClass(
    "hkbRealVariableSequencedData",
    &hkbSequencedDataClass,
    sizeof(hkbRealVariableSequencedData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbRealVariableSequencedDataClass_Members),
    2,
    &hkbRealVariableSequencedData_Default,
    0,
    0,
    0);

const hkClass &hkbRealVariableSequencedData::staticClass() {
    return hkbRealVariableSequencedDataClass;
}

static void finishLoadedObjecthkbRealVariableSequencedData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbRealVariableSequencedData(f);
}

static void cleanupLoadedObjecthkbRealVariableSequencedData(void *p) {
    static_cast<hkbRealVariableSequencedData *>(p)->~hkbRealVariableSequencedData();
}

static const void *getVtablehkbRealVariableSequencedData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbRealVariableSequencedData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbRealVariableSequencedData(f);
    return u.pointer;
}

const hkTypeInfo hkbRealVariableSequencedDataTypeInfo(
    "hkbRealVariableSequencedData",
    "!hkbRealVariableSequencedData",
    finishLoadedObjecthkbRealVariableSequencedData,
    cleanupLoadedObjecthkbRealVariableSequencedData,
    getVtablehkbRealVariableSequencedData(),
    sizeof(hkbRealVariableSequencedData));

const hkClass hkbSequencedDataClass(
    "hkbSequencedData",
    &hkReferencedObjectClass,
    sizeof(hkbSequencedData),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkbSequencedData::staticClass() {
    return hkbSequencedDataClass;
}
