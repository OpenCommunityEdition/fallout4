#include "havok/behavior/behavior/modifier/evaluateexpression/hkbevaluateexpressionmodifierinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbEvaluateExpressionModifierInternalStateClass;
extern const hkClass hkbEvaluateExpressionModifierInternalExpressionDataClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbEvaluateExpressionModifierInternalStateTypeInfo;

static const hkInternalClassMember hkbEvaluateExpressionModifierInternalStateClass_Members[] = {
    {"internalExpressionsData", &hkbEvaluateExpressionModifierInternalExpressionDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbEvaluateExpressionModifierInternalState, m_internalExpressionsData), 0},
};

const hkClass hkbEvaluateExpressionModifierInternalStateClass(
    "hkbEvaluateExpressionModifierInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbEvaluateExpressionModifierInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbEvaluateExpressionModifierInternalStateClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbEvaluateExpressionModifierInternalState::staticClass() {
    return hkbEvaluateExpressionModifierInternalStateClass;
}

static void finishLoadedObjecthkbEvaluateExpressionModifierInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEvaluateExpressionModifierInternalState(f);
}

static void cleanupLoadedObjecthkbEvaluateExpressionModifierInternalState(void *p) {
    static_cast<hkbEvaluateExpressionModifierInternalState *>(p)->~hkbEvaluateExpressionModifierInternalState();
}

static const void *getVtablehkbEvaluateExpressionModifierInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbEvaluateExpressionModifierInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbEvaluateExpressionModifierInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbEvaluateExpressionModifierInternalStateTypeInfo(
    "hkbEvaluateExpressionModifierInternalState",
    "!hkbEvaluateExpressionModifierInternalState",
    finishLoadedObjecthkbEvaluateExpressionModifierInternalState,
    cleanupLoadedObjecthkbEvaluateExpressionModifierInternalState,
    getVtablehkbEvaluateExpressionModifierInternalState(),
    sizeof(hkbEvaluateExpressionModifierInternalState));
