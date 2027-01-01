#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/operator/simulate/hclsimulateoperator.h"

extern const hkClass hclSimulateOperatorClass;
extern const hkClass hclOperatorClass;
extern const hkTypeInfo hclSimulateOperatorTypeInfo;

static const hkInternalClassMember hclSimulateOperatorClass_Members[] = {
    {"simClothIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimulateOperator, m_simClothIndex), 0},
    {"subSteps", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimulateOperator, m_subSteps), 0},
    {"numberOfSolveIterations", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimulateOperator, m_numberOfSolveIterations), 0},
    {"constraintExecution", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hclSimulateOperator, m_constraintExecution), 0},
    {"adaptConstraintStiffness", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimulateOperator, m_adaptConstraintStiffness), 0},
};

const hkClass hclSimulateOperatorClass(
    "hclSimulateOperator",
    &hclOperatorClass,
    sizeof(hclSimulateOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimulateOperatorClass_Members),
    5,
    0,
    0,
    0,
    3);

const hkClass &hclSimulateOperator::staticClass() {
    return hclSimulateOperatorClass;
}

static void cleanupLoadedObjecthclSimulateOperator(void *p) {
    static_cast<hclSimulateOperator *>(p)->~hclSimulateOperator();
}

static const void *getVtablehclSimulateOperator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclSimulateOperator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclSimulateOperator(f);
    return u.pointer;
}

static void finishLoadedObjecthclSimulateOperator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimulateOperator(f);
}

const hkTypeInfo hclSimulateOperatorTypeInfo(
    "hclSimulateOperator",
    "!hclSimulateOperator",
    finishLoadedObjecthclSimulateOperator,
    cleanupLoadedObjecthclSimulateOperator,
    getVtablehclSimulateOperator(),
    sizeof(hclSimulateOperator));
