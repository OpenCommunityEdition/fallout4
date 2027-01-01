#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/dynamics/motion/rigid/hkpkeyframedrigidmotion.h"

extern const hkClass hkpKeyframedRigidMotionClass;
extern const hkClass hkpMaxSizeMotionClass;
extern const hkClass hkpMotionClass;
extern const hkTypeInfo hkpKeyframedRigidMotionTypeInfo;
extern const hkTypeInfo hkpMaxSizeMotionTypeInfo;

const hkClass hkpKeyframedRigidMotionClass(
    "hkpKeyframedRigidMotion",
    &hkpMotionClass,
    sizeof(hkpKeyframedRigidMotion),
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

const hkClass &hkpKeyframedRigidMotion::staticClass() {
    return hkpKeyframedRigidMotionClass;
}

static void cleanupLoadedObjecthkpKeyframedRigidMotion(void *p) {
    static_cast<hkpKeyframedRigidMotion *>(p)->~hkpKeyframedRigidMotion();
}

static const void *getVtablehkpKeyframedRigidMotion() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpKeyframedRigidMotion)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpKeyframedRigidMotion(f);
    return u.pointer;
}

static void finishLoadedObjecthkpKeyframedRigidMotion(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpKeyframedRigidMotion(f);
}

const hkTypeInfo hkpKeyframedRigidMotionTypeInfo(
    "hkpKeyframedRigidMotion",
    "!hkpKeyframedRigidMotion",
    finishLoadedObjecthkpKeyframedRigidMotion,
    cleanupLoadedObjecthkpKeyframedRigidMotion,
    getVtablehkpKeyframedRigidMotion(),
    sizeof(hkpKeyframedRigidMotion));

const hkClass hkpMaxSizeMotionClass(
    "hkpMaxSizeMotion",
    &hkpKeyframedRigidMotionClass,
    sizeof(hkpMaxSizeMotion),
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

const hkClass &hkpMaxSizeMotion::staticClass() {
    return hkpMaxSizeMotionClass;
}

static void cleanupLoadedObjecthkpMaxSizeMotion(void *p) {
    static_cast<hkpMaxSizeMotion *>(p)->~hkpMaxSizeMotion();
}

static void finishLoadedObjecthkpMaxSizeMotion(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpMaxSizeMotion(f);
}

static const void *getVtablehkpMaxSizeMotion() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpMaxSizeMotion)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpMaxSizeMotion(f);
    return u.pointer;
}

const hkTypeInfo hkpMaxSizeMotionTypeInfo(
    "hkpMaxSizeMotion",
    "!hkpMaxSizeMotion",
    finishLoadedObjecthkpMaxSizeMotion,
    cleanupLoadedObjecthkpMaxSizeMotion,
    getVtablehkpMaxSizeMotion(),
    sizeof(hkpMaxSizeMotion));
