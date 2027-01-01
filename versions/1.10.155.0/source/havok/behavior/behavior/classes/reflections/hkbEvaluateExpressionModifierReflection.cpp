#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/modifier/evaluateexpression/hkbevaluateexpressionmodifier.h"

extern const hkClass hkbExpressionDataClass;
extern const hkClass hkbExpressionDataArrayClass;
extern const hkClass hkbEvaluateExpressionModifierClass;
extern const hkClass hkbEvaluateExpressionModifierInternalExpressionDataClass;
extern const hkTypeInfo hkbEvaluateExpressionModifierInternalExpressionDataTypeInfo;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbEvaluateExpressionModifierTypeInfo;
extern const hkClassEnum *hkbExpressionDataExpressionEventModeEnum;
extern const hkTypeInfo hkbExpressionDataTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbExpressionDataArrayTypeInfo;

static const hkInternalClassMember hkbEvaluateExpressionModifier_InternalExpressionDataClass_Members[] = {
    {"raisedEvent", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEvaluateExpressionModifier::InternalExpressionData, m_raisedEvent), 0},
    {"wasTrueInPreviousFrame", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEvaluateExpressionModifier::InternalExpressionData, m_wasTrueInPreviousFrame), 0},
};

const hkClass hkbEvaluateExpressionModifierInternalExpressionDataClass(
    "hkbEvaluateExpressionModifierInternalExpressionData",
    0,
    sizeof(hkbEvaluateExpressionModifier::InternalExpressionData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbEvaluateExpressionModifier_InternalExpressionDataClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbEvaluateExpressionModifier::InternalExpressionData::staticClass() {
    return hkbEvaluateExpressionModifierInternalExpressionDataClass;
}

static void finishLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEvaluateExpressionModifier::InternalExpressionData(f);
}

static void cleanupLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData(void *p) {
    static_cast<hkbEvaluateExpressionModifier::InternalExpressionData *>(p)->~InternalExpressionData();
}

const hkTypeInfo hkbEvaluateExpressionModifierInternalExpressionDataTypeInfo(
    "hkbEvaluateExpressionModifierInternalExpressionData",
    "!hkbEvaluateExpressionModifier::InternalExpressionData",
    finishLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData,
    cleanupLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData,
    0,
    sizeof(hkbEvaluateExpressionModifier::InternalExpressionData));

static const hkbRoleAttribute hkbEvaluateExpressionModifier_expressions_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkDescriptionAttribute hkbEvaluateExpressionModifier_expressions_hkDescription = {"A set of expressions to be evaluated."};
static const hkInternalCustomAttributes::Attribute hkbEvaluateExpressionModifier_expressions_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbEvaluateExpressionModifier_expressions_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbEvaluateExpressionModifier_expressions_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEvaluateExpressionModifier_expressions_Attributes = {hkbEvaluateExpressionModifier_expressions_AttributesList, 2};

const hkInternalClassMember hkbEvaluateExpressionModifier::Members[] = {
    {"expressions", &hkbExpressionDataArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbEvaluateExpressionModifier, m_expressions), &hkbEvaluateExpressionModifier_expressions_Attributes},
    {"compiledExpressionSet", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbEvaluateExpressionModifier, m_compiledExpressionSet), 0},
    {"internalExpressionsData", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbEvaluateExpressionModifier, m_internalExpressionsData), 0},
};

const hkClass hkbEvaluateExpressionModifierClass(
    "hkbEvaluateExpressionModifier",
    &hkbModifierClass,
    sizeof(hkbEvaluateExpressionModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbEvaluateExpressionModifier::Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkbEvaluateExpressionModifier::staticClass() {
    return hkbEvaluateExpressionModifierClass;
}

static void finishLoadedObjecthkbEvaluateExpressionModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEvaluateExpressionModifier(f);
}

static void cleanupLoadedObjecthkbEvaluateExpressionModifier(void *p) {
    static_cast<hkbEvaluateExpressionModifier *>(p)->~hkbEvaluateExpressionModifier();
}

static const void *getVtablehkbEvaluateExpressionModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbEvaluateExpressionModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbEvaluateExpressionModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbEvaluateExpressionModifierTypeInfo(
    "hkbEvaluateExpressionModifier",
    "!hkbEvaluateExpressionModifier",
    finishLoadedObjecthkbEvaluateExpressionModifier,
    cleanupLoadedObjecthkbEvaluateExpressionModifier,
    getVtablehkbEvaluateExpressionModifier(),
    sizeof(hkbEvaluateExpressionModifier));

static const hkInternalClassEnumItem hkbExpressionDataExpressionEventModeEnumItems[] = {
    {0, "EVENT_MODE_SEND_ONCE"},
    {1, "EVENT_MODE_SEND_ON_TRUE"},
    {2, "EVENT_MODE_SEND_ON_FALSE_TO_TRUE"},
    {3, "EVENT_MODE_SEND_EVERY_FRAME_ONCE_TRUE"},
};

static const hkInternalClassEnum hkbExpressionDataEnums[] = {
    {"ExpressionEventMode", hkbExpressionDataExpressionEventModeEnumItems, 4, 0, 0},
};

const hkClassEnum *hkbExpressionDataExpressionEventModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbExpressionDataEnums[0]);

static const hkDescriptionAttribute hkbExpressionData_expression_hkDescription = {"Expression of the form 'variablename = expression' or 'eventname = boolean expression'."};
static const hkInternalCustomAttributes::Attribute hkbExpressionData_expression_AttributesList[] = {
    {"hk.Description", &hkbExpressionData_expression_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbExpressionData_expression_Attributes = {hkbExpressionData_expression_AttributesList, 1};

static const hkbRoleAttribute hkbExpressionData_assignmentVariableIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbExpressionData_assignmentVariableIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbExpressionData_assignmentVariableIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbExpressionData_assignmentVariableIndex_Attributes = {hkbExpressionData_assignmentVariableIndex_AttributesList, 1};

static const hkbRoleAttribute hkbExpressionData_assignmentEventIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbExpressionData_assignmentEventIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbExpressionData_assignmentEventIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbExpressionData_assignmentEventIndex_Attributes = {hkbExpressionData_assignmentEventIndex_AttributesList, 1};

static const hkDescriptionAttribute hkbExpressionData_eventMode_hkDescription = {"Under what circumstances to send the event."};
static const hkInternalCustomAttributes::Attribute hkbExpressionData_eventMode_AttributesList[] = {
    {"hk.Description", &hkbExpressionData_eventMode_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbExpressionData_eventMode_Attributes = {hkbExpressionData_eventMode_AttributesList, 1};

static const hkInternalClassMember hkbExpressionDataClass_Members[] = {
    {"expression", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExpressionData, m_expression), &hkbExpressionData_expression_Attributes},
    {"assignmentVariableIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExpressionData, m_assignmentVariableIndex), &hkbExpressionData_assignmentVariableIndex_Attributes},
    {"assignmentEventIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExpressionData, m_assignmentEventIndex), &hkbExpressionData_assignmentEventIndex_Attributes},
    {"eventMode", 0, hkbExpressionDataExpressionEventModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbExpressionData, m_eventMode), &hkbExpressionData_eventMode_Attributes},
    {"raisedEvent", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbExpressionData, m_raisedEvent), 0},
    {"wasTrueInPreviousFrame", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbExpressionData, m_wasTrueInPreviousFrame), 0},
};

namespace {
struct hkbExpressionData_DefaultStruct {
    int s_defaultOffsets[6];
    signed char m_eventMode;
};
const hkbExpressionData_DefaultStruct hkbExpressionData_Default = {
    {-1, -1, -1, HK_OFFSET_OF(hkbExpressionData_DefaultStruct, m_eventMode), -1, -1},
    0,
};
}  // namespace

const hkClass hkbExpressionDataClass(
    "hkbExpressionData",
    0,
    sizeof(hkbExpressionData),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbExpressionDataEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbExpressionDataClass_Members),
    6,
    &hkbExpressionData_Default,
    0,
    0,
    0);

const hkClass &hkbExpressionData::staticClass() {
    return hkbExpressionDataClass;
}

static void finishLoadedObjecthkbExpressionData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbExpressionData(f);
}

static void cleanupLoadedObjecthkbExpressionData(void *p) {
    static_cast<hkbExpressionData *>(p)->~hkbExpressionData();
}

const hkTypeInfo hkbExpressionDataTypeInfo(
    "hkbExpressionData",
    "!hkbExpressionData",
    finishLoadedObjecthkbExpressionData,
    cleanupLoadedObjecthkbExpressionData,
    0,
    sizeof(hkbExpressionData));

static const hkDescriptionAttribute hkbExpressionDataArray_expressionsData_hkDescription = {"The list of expressions to be evaluated."};
static const hkInternalCustomAttributes::Attribute hkbExpressionDataArray_expressionsData_AttributesList[] = {
    {"hk.Description", &hkbExpressionDataArray_expressionsData_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbExpressionDataArray_expressionsData_Attributes = {hkbExpressionDataArray_expressionsData_AttributesList, 1};

static const hkInternalClassMember hkbExpressionDataArrayClass_Members[] = {
    {"expressionsData", &hkbExpressionDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbExpressionDataArray, m_expressionsData), &hkbExpressionDataArray_expressionsData_Attributes},
};

const hkClass hkbExpressionDataArrayClass(
    "hkbExpressionDataArray",
    &hkReferencedObjectClass,
    sizeof(hkbExpressionDataArray),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbExpressionDataArrayClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbExpressionDataArray::staticClass() {
    return hkbExpressionDataArrayClass;
}

static void finishLoadedObjecthkbExpressionDataArray(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbExpressionDataArray(f);
}

static void cleanupLoadedObjecthkbExpressionDataArray(void *p) {
    static_cast<hkbExpressionDataArray *>(p)->~hkbExpressionDataArray();
}

static const void *getVtablehkbExpressionDataArray() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbExpressionDataArray)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbExpressionDataArray(f);
    return u.pointer;
}

const hkTypeInfo hkbExpressionDataArrayTypeInfo(
    "hkbExpressionDataArray",
    "!hkbExpressionDataArray",
    finishLoadedObjecthkbExpressionDataArray,
    cleanupLoadedObjecthkbExpressionDataArray,
    getVtablehkbExpressionDataArray(),
    sizeof(hkbExpressionDataArray));
