#include "havok/cloth/setup/operator/simulate/hclsimulatesetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclSimulateSetupObjectClass;
extern const hkClass hclSimClothSetupObjectClass;
extern const hkClass hclConstraintSetSetupObjectClass;
extern const hkClass hclOperatorSetupObjectClass;
extern const hkTypeInfo hclSimulateSetupObjectTypeInfo;

const hkInternalClassMember hclSimulateSetupObject::Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimulateSetupObject, m_name), 0},
    {"simClothSetupObject", &hclSimClothSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSimulateSetupObject, m_simClothSetupObject), 0},
    {"numberOfSubsteps", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimulateSetupObject, m_numberOfSubsteps), 0},
    {"numberOfSolveIterations", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimulateSetupObject, m_numberOfSolveIterations), 0},
    {"adaptConstraintStiffness", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimulateSetupObject, m_adaptConstraintStiffness), 0},
    {"explicitConstraintOrder", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimulateSetupObject, m_explicitConstraintOrder), 0},
    {"constraintSetExecutionOrder", &hclConstraintSetSetupObjectClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclSimulateSetupObject, m_constraintSetExecutionOrder), 0},
};

const hkClass hclSimulateSetupObjectClass(
    "hclSimulateSetupObject",
    &hclOperatorSetupObjectClass,
    sizeof(hclSimulateSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimulateSetupObject::Members),
    7,
    0,
    0,
    0,
    3);

const hkClass &hclSimulateSetupObject::staticClass() {
    return hclSimulateSetupObjectClass;
}

static void finishLoadedObjecthclSimulateSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimulateSetupObject(f);
}

static void cleanupLoadedObjecthclSimulateSetupObject(void *p) {
    static_cast<hclSimulateSetupObject *>(p)->~hclSimulateSetupObject();
}

static const void *getVtablehclSimulateSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclSimulateSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclSimulateSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclSimulateSetupObjectTypeInfo(
    "hclSimulateSetupObject",
    "!hclSimulateSetupObject",
    finishLoadedObjecthclSimulateSetupObject,
    cleanupLoadedObjecthclSimulateSetupObject,
    getVtablehclSimulateSetupObject(),
    sizeof(hclSimulateSetupObject));
