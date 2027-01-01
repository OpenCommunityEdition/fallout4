#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/dynamics/entity/hkprigidbody.h"

extern const hkClass hkpRigidBodyClass;
extern const hkClass hkpEntityClass;
extern const hkTypeInfo hkpRigidBodyTypeInfo;

const hkClass hkpRigidBodyClass(
    "hkpRigidBody",
    &hkpEntityClass,
    sizeof(hkpRigidBody),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkpRigidBody::staticClass() {
    return hkpRigidBodyClass;
}

static void finishLoadedObjecthkpRigidBody(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpRigidBody(f);
}

static void cleanupLoadedObjecthkpRigidBody(void *p) {
    static_cast<hkpRigidBody *>(p)->~hkpRigidBody();
}

static const void *getVtablehkpRigidBody() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpRigidBody)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpRigidBody(f);
    return u.pointer;
}

const hkTypeInfo hkpRigidBodyTypeInfo(
    "hkpRigidBody",
    "!hkpRigidBody",
    finishLoadedObjecthkpRigidBody,
    cleanupLoadedObjecthkpRigidBody,
    getVtablehkpRigidBody(),
    sizeof(hkpRigidBody));
