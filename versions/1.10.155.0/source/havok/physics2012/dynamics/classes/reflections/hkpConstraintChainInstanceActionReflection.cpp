#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/dynamics/constraint/chain/hkpconstraintchaininstanceaction.h"

extern const hkClass hkpConstraintChainInstanceActionClass;
extern const hkClass hkpConstraintChainInstanceClass;
extern const hkClass hkpActionClass;
extern const hkTypeInfo hkpConstraintChainInstanceActionTypeInfo;

static const hkInternalClassMember hkpConstraintChainInstanceActionClass_Members[] = {
    {"constraintInstance", &hkpConstraintChainInstanceClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::NOT_OWNED, HK_OFFSET_OF(hkpConstraintChainInstanceAction, m_constraintInstance), 0},
};

const hkClass hkpConstraintChainInstanceActionClass(
    "hkpConstraintChainInstanceAction",
    &hkpActionClass,
    sizeof(hkpConstraintChainInstanceAction),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpConstraintChainInstanceActionClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpConstraintChainInstanceAction::staticClass() {
    return hkpConstraintChainInstanceActionClass;
}

static void finishLoadedObjecthkpConstraintChainInstanceAction(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpConstraintChainInstanceAction(f);
}

static void cleanupLoadedObjecthkpConstraintChainInstanceAction(void *p) {
    static_cast<hkpConstraintChainInstanceAction *>(p)->~hkpConstraintChainInstanceAction();
}

static const void *getVtablehkpConstraintChainInstanceAction() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpConstraintChainInstanceAction)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpConstraintChainInstanceAction(f);
    return u.pointer;
}

const hkTypeInfo hkpConstraintChainInstanceActionTypeInfo(
    "hkpConstraintChainInstanceAction",
    "!hkpConstraintChainInstanceAction",
    finishLoadedObjecthkpConstraintChainInstanceAction,
    cleanupLoadedObjecthkpConstraintChainInstanceAction,
    getVtablehkpConstraintChainInstanceAction(),
    sizeof(hkpConstraintChainInstanceAction));
