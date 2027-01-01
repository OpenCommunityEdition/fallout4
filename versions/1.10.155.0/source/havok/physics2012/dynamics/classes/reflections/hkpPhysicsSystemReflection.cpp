#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/dynamics/world/hkpphysicssystem.h"

extern const hkClass hkpPhysicsSystemClass;
extern const hkClass hkpRigidBodyClass;
extern const hkClass hkpConstraintInstanceClass;
extern const hkClass hkpActionClass;
extern const hkClass hkpPhantomClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkpPhysicsSystemTypeInfo;

static const hkInternalClassEnumItem hkpPhysicsSystemCloneConstraintModeEnumItems[] = {
    {0, "CLONE_SHALLOW_IF_NOT_CONSTRAINED_TO_WORLD"},
    {1, "CLONE_DEEP_WITH_MOTORS"},
    {2, "CLONE_FORCE_SHALLOW"},
    {0, "CLONE_DEFAULT"},
};

static const hkInternalClassEnum hkpPhysicsSystemEnums[] = {
    {"CloneConstraintMode", hkpPhysicsSystemCloneConstraintModeEnumItems, 4, 0, 0},
};

const hkClassEnum *hkpPhysicsSystemCloneConstraintModeEnum = reinterpret_cast<const hkClassEnum *>(&hkpPhysicsSystemEnums[0]);

const hkInternalClassMember hkpPhysicsSystem::Members[] = {
    {"rigidBodies", &hkpRigidBodyClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkpPhysicsSystem, m_rigidBodies), 0},
    {"constraints", &hkpConstraintInstanceClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkpPhysicsSystem, m_constraints), 0},
    {"actions", &hkpActionClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkpPhysicsSystem, m_actions), 0},
    {"phantoms", &hkpPhantomClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkpPhysicsSystem, m_phantoms), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPhysicsSystem, m_name), 0},
    {"userData", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPhysicsSystem, m_userData), 0},
    {"active", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPhysicsSystem, m_active), 0},
};

namespace {
struct hkpPhysicsSystem_DefaultStruct {
    int s_defaultOffsets[7];
    signed char m_active;
};
const hkpPhysicsSystem_DefaultStruct hkpPhysicsSystem_Default = {
    {-1, -1, -1, -1, -1, -2, HK_OFFSET_OF(hkpPhysicsSystem_DefaultStruct, m_active)},
    1,
};
}  // namespace

const hkClass hkpPhysicsSystemClass(
    "hkpPhysicsSystem",
    &hkReferencedObjectClass,
    sizeof(hkpPhysicsSystem),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpPhysicsSystemEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpPhysicsSystem::Members),
    7,
    &hkpPhysicsSystem_Default,
    0,
    0,
    0);

const hkClass &hkpPhysicsSystem::staticClass() {
    return hkpPhysicsSystemClass;
}

static void finishLoadedObjecthkpPhysicsSystem(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpPhysicsSystem(f);
}

static void cleanupLoadedObjecthkpPhysicsSystem(void *p) {
    static_cast<hkpPhysicsSystem *>(p)->~hkpPhysicsSystem();
}

static const void *getVtablehkpPhysicsSystem() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpPhysicsSystem)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpPhysicsSystem(f);
    return u.pointer;
}

const hkTypeInfo hkpPhysicsSystemTypeInfo(
    "hkpPhysicsSystem",
    "!hkpPhysicsSystem",
    finishLoadedObjecthkpPhysicsSystem,
    cleanupLoadedObjecthkpPhysicsSystem,
    getVtablehkpPhysicsSystem(),
    sizeof(hkpPhysicsSystem));
