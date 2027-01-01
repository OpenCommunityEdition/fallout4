#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/dispatch/broadphase/hkptypedbroadphasehandle.h"

extern const hkClass hkpTypedBroadPhaseHandleClass;
extern const hkClass hkpBroadPhaseHandleClass;
extern const hkTypeInfo hkpTypedBroadPhaseHandleTypeInfo;

const hkInternalClassMember hkpTypedBroadPhaseHandle::Members[] = {
    {"type", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTypedBroadPhaseHandle, m_type), 0},
    {"ownerOffset", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpTypedBroadPhaseHandle, m_ownerOffset), 0},
    {"objectQualityType", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTypedBroadPhaseHandle, m_objectQualityType), 0},
    {"collisionFilterInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTypedBroadPhaseHandle, m_collisionFilterInfo), 0},
};

const hkClass hkpTypedBroadPhaseHandleClass(
    "hkpTypedBroadPhaseHandle",
    &hkpBroadPhaseHandleClass,
    sizeof(hkpTypedBroadPhaseHandle),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpTypedBroadPhaseHandle::Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkpTypedBroadPhaseHandle::staticClass() {
    return hkpTypedBroadPhaseHandleClass;
}

static void finishLoadedObjecthkpTypedBroadPhaseHandle(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpTypedBroadPhaseHandle(f);
}

static void cleanupLoadedObjecthkpTypedBroadPhaseHandle(void *p) {
    static_cast<hkpTypedBroadPhaseHandle *>(p)->~hkpTypedBroadPhaseHandle();
}

const hkTypeInfo hkpTypedBroadPhaseHandleTypeInfo(
    "hkpTypedBroadPhaseHandle",
    "!hkpTypedBroadPhaseHandle",
    finishLoadedObjecthkpTypedBroadPhaseHandle,
    cleanupLoadedObjecthkpTypedBroadPhaseHandle,
    0,
    sizeof(hkpTypedBroadPhaseHandle));
