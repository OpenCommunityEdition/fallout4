#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/camera/hkxcamera.h"

extern const hkClass hkxCameraClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxCameraTypeInfo;

static const hkInternalClassMember hkxCameraClass_Members[] = {
    {"from", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxCamera, m_from), 0},
    {"focus", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxCamera, m_focus), 0},
    {"up", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxCamera, m_up), 0},
    {"fov", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxCamera, m_fov), 0},
    {"far", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxCamera, m_far), 0},
    {"near", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxCamera, m_near), 0},
    {"leftHanded", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxCamera, m_leftHanded), 0},
};

const hkClass hkxCameraClass(
    "hkxCamera",
    &hkReferencedObjectClass,
    sizeof(hkxCamera),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxCameraClass_Members),
    7,
    0,
    0,
    0,
    1);

const hkClass &hkxCamera::staticClass() {
    return hkxCameraClass;
}

static void finishLoadedObjecthkxCamera(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxCamera(f);
}

static void cleanupLoadedObjecthkxCamera(void *p) {
    static_cast<hkxCamera *>(p)->~hkxCamera();
}

static const void *getVtablehkxCamera() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxCamera)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxCamera(f);
    return u.pointer;
}

const hkTypeInfo hkxCameraTypeInfo(
    "hkxCamera",
    "!hkxCamera",
    finishLoadedObjecthkxCamera,
    cleanupLoadedObjecthkxCamera,
    getVtablehkxCamera(),
    sizeof(hkxCamera));
