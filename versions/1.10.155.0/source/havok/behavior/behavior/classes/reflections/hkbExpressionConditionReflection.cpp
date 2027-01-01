#include "havok/behavior/behavior/condition/expression/hkbexpressioncondition.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbExpressionConditionClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbConditionClass;
extern const hkTypeInfo hkbExpressionConditionTypeInfo;

static const hkDescriptionAttribute hkbExpressionCondition_expression_hkDescription = {"The expression that will be evaluated."};
static const hkInternalCustomAttributes::Attribute hkbExpressionCondition_expression_AttributesList[] = {
    {"hk.Description", &hkbExpressionCondition_expression_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbExpressionCondition_expression_Attributes = {hkbExpressionCondition_expression_AttributesList, 1};

const hkInternalClassMember hkbExpressionCondition::Members[] = {
    {"expression", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExpressionCondition, m_expression), &hkbExpressionCondition_expression_Attributes},
    {"compiledExpressionSet", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbExpressionCondition, m_compiledExpressionSet), 0},
};

const hkClass hkbExpressionConditionClass(
    "hkbExpressionCondition",
    &hkbConditionClass,
    sizeof(hkbExpressionCondition),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbExpressionCondition::Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkbExpressionCondition::staticClass() {
    return hkbExpressionConditionClass;
}

static void finishLoadedObjecthkbExpressionCondition(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbExpressionCondition(f);
}

static void cleanupLoadedObjecthkbExpressionCondition(void *p) {
    static_cast<hkbExpressionCondition *>(p)->~hkbExpressionCondition();
}

static const void *getVtablehkbExpressionCondition() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbExpressionCondition)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbExpressionCondition(f);
    return u.pointer;
}

const hkTypeInfo hkbExpressionConditionTypeInfo(
    "hkbExpressionCondition",
    "!hkbExpressionCondition",
    finishLoadedObjecthkbExpressionCondition,
    cleanupLoadedObjecthkbExpressionCondition,
    getVtablehkbExpressionCondition(),
    sizeof(hkbExpressionCondition));
