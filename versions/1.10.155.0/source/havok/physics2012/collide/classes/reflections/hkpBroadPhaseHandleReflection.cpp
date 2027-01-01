#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/broadphase/hkpbroadphasehandle.h"

extern const hkClass hkpBroadPhaseHandleClass;
extern const hkTypeInfo hkpBroadPhaseHandleTypeInfo;

static const hkInternalClassMember hkpBroadPhaseHandleClass_Members[] = {
    {"id", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpBroadPhaseHandle, m_id), 0},
};

const hkClass hkpBroadPhaseHandleClass(
    "hkpBroadPhaseHandle",
    0,
    sizeof(hkpBroadPhaseHandle),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpBroadPhaseHandleClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpBroadPhaseHandle::staticClass() {
    return hkpBroadPhaseHandleClass;
}

static void finishLoadedObjecthkpBroadPhaseHandle(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpBroadPhaseHandle(f);
}

static void cleanupLoadedObjecthkpBroadPhaseHandle(void *p) {
    static_cast<hkpBroadPhaseHandle *>(p)->~hkpBroadPhaseHandle();
}

const hkTypeInfo hkpBroadPhaseHandleTypeInfo(
    "hkpBroadPhaseHandle",
    "!hkpBroadPhaseHandle",
    finishLoadedObjecthkpBroadPhaseHandle,
    cleanupLoadedObjecthkpBroadPhaseHandle,
    0,
    sizeof(hkpBroadPhaseHandle));
