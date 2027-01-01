#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/physicsbridge/hkbnpphysicsinterface.h"

extern const hkClass hkMultiThreadCheckClass;
extern const hkClass hkbPhysicsInterfaceClass;
extern const hkClass hkbnpPhysicsInterfaceClass;
extern const hkTypeInfo hkbnpPhysicsInterfaceTypeInfo;

const hkInternalClassMember hkbnpPhysicsInterface::Members[] = {
    {"world", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpPhysicsInterface, m_world), 0},
    {"taskQueue", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpPhysicsInterface, m_taskQueue), 0},
    {"threadPool", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpPhysicsInterface, m_threadPool), 0},
    {"stepLocalAllocator", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpPhysicsInterface, m_stepLocalAllocator), 0},
    {"multiThreadCheck", &hkMultiThreadCheckClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpPhysicsInterface, m_multiThreadCheck), 0},
    {"criticalSection", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpPhysicsInterface, m_criticalSection), 0},
    {"newRbHandles", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpPhysicsInterface, m_newRbHandles), 0},
    {"newConstraintHandles", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpPhysicsInterface, m_newConstraintHandles), 0},
    {"referencedRbHandles", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpPhysicsInterface, m_referencedRbHandles), 0},
    {"referencedConstraintHandles", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpPhysicsInterface, m_referencedConstraintHandles), 0},
    {"referencedBodiesLocalFrames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbnpPhysicsInterface, m_referencedBodiesLocalFrames), 0},
};

const hkClass hkbnpPhysicsInterfaceClass(
    "hkbnpPhysicsInterface",
    &hkbPhysicsInterfaceClass,
    sizeof(hkbnpPhysicsInterface),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbnpPhysicsInterface::Members),
    11,
    0,
    0,
    0,
    0);

const hkClass &hkbnpPhysicsInterface::staticClass() {
    return hkbnpPhysicsInterfaceClass;
}

static void finishLoadedObjecthkbnpPhysicsInterface(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbnpPhysicsInterface(f);
}

static void cleanupLoadedObjecthkbnpPhysicsInterface(void *p) {
    static_cast<hkbnpPhysicsInterface *>(p)->~hkbnpPhysicsInterface();
}

static const void *getVtablehkbnpPhysicsInterface() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbnpPhysicsInterface)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbnpPhysicsInterface(f);
    return u.pointer;
}

const hkTypeInfo hkbnpPhysicsInterfaceTypeInfo(
    "hkbnpPhysicsInterface",
    "!hkbnpPhysicsInterface",
    finishLoadedObjecthkbnpPhysicsInterface,
    cleanupLoadedObjecthkbnpPhysicsInterface,
    getVtablehkbnpPhysicsInterface(),
    sizeof(hkbnpPhysicsInterface));
