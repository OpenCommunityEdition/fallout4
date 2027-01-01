#include "havok/behavior/behavior/sequence/hkbsequence.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbSequenceClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventSequencedDataClass;
extern const hkClass hkbRealVariableSequencedDataClass;
extern const hkClass hkbBoolVariableSequencedDataClass;
extern const hkClass hkbIntVariableSequencedDataClass;
extern const hkClass hkbSequenceStringDataClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbSequenceTypeInfo;

static const hkbRoleAttribute hkbSequence_eventSequencedData_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkDescriptionAttribute hkbSequence_eventSequencedData_hkDescription = {"Sequenced events."};
static const hkInternalCustomAttributes::Attribute hkbSequence_eventSequencedData_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbSequence_eventSequencedData_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbSequence_eventSequencedData_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSequence_eventSequencedData_Attributes = {hkbSequence_eventSequencedData_AttributesList, 2};

static const hkbRoleAttribute hkbSequence_realVariableSequencedData_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkDescriptionAttribute hkbSequence_realVariableSequencedData_hkDescription = {"Sequenced real variables."};
static const hkInternalCustomAttributes::Attribute hkbSequence_realVariableSequencedData_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbSequence_realVariableSequencedData_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbSequence_realVariableSequencedData_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSequence_realVariableSequencedData_Attributes = {hkbSequence_realVariableSequencedData_AttributesList, 2};

static const hkbRoleAttribute hkbSequence_boolVariableSequencedData_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkDescriptionAttribute hkbSequence_boolVariableSequencedData_hkDescription = {"Sequenced bool variables."};
static const hkInternalCustomAttributes::Attribute hkbSequence_boolVariableSequencedData_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbSequence_boolVariableSequencedData_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbSequence_boolVariableSequencedData_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSequence_boolVariableSequencedData_Attributes = {hkbSequence_boolVariableSequencedData_AttributesList, 2};

static const hkbRoleAttribute hkbSequence_intVariableSequencedData_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkDescriptionAttribute hkbSequence_intVariableSequencedData_hkDescription = {"Sequenced int variables."};
static const hkInternalCustomAttributes::Attribute hkbSequence_intVariableSequencedData_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbSequence_intVariableSequencedData_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbSequence_intVariableSequencedData_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSequence_intVariableSequencedData_Attributes = {hkbSequence_intVariableSequencedData_AttributesList, 2};

static const hkbRoleAttribute hkbSequence_enableEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbSequence_enableEventId_hkDescription = {"When this event is received the sequence is enabled.  If no event is specified, the sequence is enabled when activated."};
static const hkInternalCustomAttributes::Attribute hkbSequence_enableEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbSequence_enableEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbSequence_enableEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSequence_enableEventId_Attributes = {hkbSequence_enableEventId_AttributesList, 2};

static const hkbRoleAttribute hkbSequence_disableEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbSequence_disableEventId_hkDescription = {"When this event is received the sequence is disabled."};
static const hkInternalCustomAttributes::Attribute hkbSequence_disableEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbSequence_disableEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbSequence_disableEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSequence_disableEventId_Attributes = {hkbSequence_disableEventId_AttributesList, 2};

const hkInternalClassMember hkbSequence::Members[] = {
    {"eventSequencedData", &hkbEventSequencedDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbSequence, m_eventSequencedData), &hkbSequence_eventSequencedData_Attributes},
    {"realVariableSequencedData", &hkbRealVariableSequencedDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbSequence, m_realVariableSequencedData), &hkbSequence_realVariableSequencedData_Attributes},
    {"boolVariableSequencedData", &hkbBoolVariableSequencedDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbSequence, m_boolVariableSequencedData), &hkbSequence_boolVariableSequencedData_Attributes},
    {"intVariableSequencedData", &hkbIntVariableSequencedDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbSequence, m_intVariableSequencedData), &hkbSequence_intVariableSequencedData_Attributes},
    {"enableEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSequence, m_enableEventId), &hkbSequence_enableEventId_Attributes},
    {"disableEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSequence, m_disableEventId), &hkbSequence_disableEventId_Attributes},
    {"stringData", &hkbSequenceStringDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbSequence, m_stringData), 0},
    {"variableIdMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbSequence, m_variableIdMap), 0},
    {"eventIdMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbSequence, m_eventIdMap), 0},
    {"nextSampleEvents", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbSequence, m_nextSampleEvents), 0},
    {"nextSampleReals", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbSequence, m_nextSampleReals), 0},
    {"nextSampleBools", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbSequence, m_nextSampleBools), 0},
    {"nextSampleInts", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbSequence, m_nextSampleInts), 0},
    {"time", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbSequence, m_time), 0},
    {"isEnabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbSequence, m_isEnabled), 0},
};

namespace {
struct hkbSequence_DefaultStruct {
    int s_defaultOffsets[15];
    int m_enableEventId;
    int m_disableEventId;
};
const hkbSequence_DefaultStruct hkbSequence_Default = {
    {
        -1, -1, -1, -1, HK_OFFSET_OF(hkbSequence_DefaultStruct, m_enableEventId), HK_OFFSET_OF(hkbSequence_DefaultStruct,
        m_disableEventId), -1, -1, -1, -1, -1, -1, -1, -1, -1
    },
    -1,
    -1,
};
}  // namespace

const hkClass hkbSequenceClass(
    "hkbSequence",
    &hkbModifierClass,
    sizeof(hkbSequence),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbSequence::Members),
    15,
    &hkbSequence_Default,
    0,
    0,
    0);

const hkClass &hkbSequence::staticClass() {
    return hkbSequenceClass;
}

static void finishLoadedObjecthkbSequence(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbSequence(f);
}

static void cleanupLoadedObjecthkbSequence(void *p) {
    static_cast<hkbSequence *>(p)->~hkbSequence();
}

static const void *getVtablehkbSequence() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbSequence)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbSequence(f);
    return u.pointer;
}

const hkTypeInfo hkbSequenceTypeInfo(
    "hkbSequence",
    "!hkbSequence",
    finishLoadedObjecthkbSequence,
    cleanupLoadedObjecthkbSequence,
    getVtablehkbSequence(),
    sizeof(hkbSequence));
