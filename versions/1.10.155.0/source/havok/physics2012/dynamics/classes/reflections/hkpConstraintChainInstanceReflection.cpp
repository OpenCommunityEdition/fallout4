#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/dynamics/constraint/chain/hkpconstraintchaininstance.h"

extern const hkClass hkpConstraintChainInstanceClass;
extern const hkClass hkpEntityClass;
extern const hkClass hkpConstraintChainInstanceActionClass;
extern const hkClass hkpConstraintInstanceClass;
extern const hkTypeInfo hkpConstraintChainInstanceTypeInfo;

static const hkInternalClassMember hkpConstraintChainInstanceClass_Members[] = {
    {"chainedEntities", &hkpEntityClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkpConstraintChainInstance, m_chainedEntities), 0},
    {"action", &hkpConstraintChainInstanceActionClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpConstraintChainInstance, m_action), 0},
    {"chainConnectedness", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConstraintChainInstance, m_chainConnectedness), 0},
};

const hkClass hkpConstraintChainInstanceClass(
    "hkpConstraintChainInstance",
    &hkpConstraintInstanceClass,
    sizeof(hkpConstraintChainInstance),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpConstraintChainInstanceClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkpConstraintChainInstance::staticClass() {
    return hkpConstraintChainInstanceClass;
}

static void cleanupLoadedObjecthkpConstraintChainInstance(void *p) {
    static_cast<hkpConstraintChainInstance *>(p)->~hkpConstraintChainInstance();
}

static const void *getVtablehkpConstraintChainInstance() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpConstraintChainInstance)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpConstraintChainInstance(f);
    return u.pointer;
}

static void finishLoadedObjecthkpConstraintChainInstance(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpConstraintChainInstance(f);
}

const hkTypeInfo hkpConstraintChainInstanceTypeInfo(
    "hkpConstraintChainInstance",
    "!hkpConstraintChainInstance",
    finishLoadedObjecthkpConstraintChainInstance,
    cleanupLoadedObjecthkpConstraintChainInstance,
    getVtablehkpConstraintChainInstance(),
    sizeof(hkpConstraintChainInstance));
