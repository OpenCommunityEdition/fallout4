#include "havok/behavior/utilities/physics/nullphysicsinterface/hkbnullphysicsinterface.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbNullPhysicsInterfaceClass;
extern const hkClass hkbPhysicsInterfaceClass;
extern const hkTypeInfo hkbNullPhysicsInterfaceTypeInfo;

const hkClass hkbNullPhysicsInterfaceClass(
    "hkbNullPhysicsInterface",
    &hkbPhysicsInterfaceClass,
    sizeof(hkbNullPhysicsInterface),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    1,
    0);

const hkClass &hkbNullPhysicsInterface::staticClass() {
    return hkbNullPhysicsInterfaceClass;
}

static void finishLoadedObjecthkbNullPhysicsInterface(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbNullPhysicsInterface(f);
}

static void cleanupLoadedObjecthkbNullPhysicsInterface(void *p) {
    static_cast<hkbNullPhysicsInterface *>(p)->~hkbNullPhysicsInterface();
}

static const void *getVtablehkbNullPhysicsInterface() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbNullPhysicsInterface)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbNullPhysicsInterface(f);
    return u.pointer;
}

const hkTypeInfo hkbNullPhysicsInterfaceTypeInfo(
    "hkbNullPhysicsInterface",
    "!hkbNullPhysicsInterface",
    finishLoadedObjecthkbNullPhysicsInterface,
    cleanupLoadedObjecthkbNullPhysicsInterface,
    getVtablehkbNullPhysicsInterface(),
    sizeof(hkbNullPhysicsInterface));
