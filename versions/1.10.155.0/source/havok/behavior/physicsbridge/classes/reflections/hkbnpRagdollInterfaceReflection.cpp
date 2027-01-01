#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/physicsbridge/ragdoll/hkbnpragdollinterface.h"

extern const hkClass hkbnpRagdollInterfaceClass;
extern const hkClass hkbRagdollInterfaceClass;
extern const hkTypeInfo hkbnpRagdollInterfaceTypeInfo;

const hkInternalClassMember hkbnpRagdollInterface::Members[] = {
    {"physicsInterface", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpRagdollInterface, m_physicsInterface), 0},
    {"ragdoll", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpRagdollInterface, m_ragdoll), 0},
    {"scaledObjects", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpRagdollInterface, m_scaledObjects), 0},
    {"rigidBodyHandles", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpRagdollInterface, m_rigidBodyHandles), 0},
    {"addedToWorld", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpRagdollInterface, m_addedToWorld), 0},
};

const hkClass hkbnpRagdollInterfaceClass(
    "hkbnpRagdollInterface",
    &hkbRagdollInterfaceClass,
    sizeof(hkbnpRagdollInterface),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbnpRagdollInterface::Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hkbnpRagdollInterface::staticClass() {
    return hkbnpRagdollInterfaceClass;
}

static void finishLoadedObjecthkbnpRagdollInterface(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbnpRagdollInterface(f);
}

static void cleanupLoadedObjecthkbnpRagdollInterface(void *p) {
    static_cast<hkbnpRagdollInterface *>(p)->~hkbnpRagdollInterface();
}

static const void *getVtablehkbnpRagdollInterface() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbnpRagdollInterface)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbnpRagdollInterface(f);
    return u.pointer;
}

const hkTypeInfo hkbnpRagdollInterfaceTypeInfo(
    "hkbnpRagdollInterface",
    "!hkbnpRagdollInterface",
    finishLoadedObjecthkbnpRagdollInterface,
    cleanupLoadedObjecthkbnpRagdollInterface,
    getVtablehkbnpRagdollInterface(),
    sizeof(hkbnpRagdollInterface));
