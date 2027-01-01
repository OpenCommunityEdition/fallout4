#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"

extern const hkClass hkcdPlanarEntityClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkcdPlanarEntityTypeInfo;

const hkInternalClassMember hkcdPlanarEntity::Members[] = {
    {"debugger", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkcdPlanarEntity, m_debugger), 0},
};

const hkClass hkcdPlanarEntityClass(
    "hkcdPlanarEntity",
    &hkReferencedObjectClass,
    sizeof(hkcdPlanarEntity),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkcdPlanarEntity::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkcdPlanarEntity::staticClass() {
    return hkcdPlanarEntityClass;
}

static void cleanupLoadedObjecthkcdPlanarEntity(void *p) {
    static_cast<hkcdPlanarEntity *>(p)->~hkcdPlanarEntity();
}

static const void *getVtablehkcdPlanarEntity() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkcdPlanarEntity)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkcdPlanarEntity(f);
    return u.pointer;
}

static void finishLoadedObjecthkcdPlanarEntity(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkcdPlanarEntity(f);
}

const hkTypeInfo hkcdPlanarEntityTypeInfo(
    "hkcdPlanarEntity",
    "!hkcdPlanarEntity",
    finishLoadedObjecthkcdPlanarEntity,
    cleanupLoadedObjecthkcdPlanarEntity,
    getVtablehkcdPlanarEntity(),
    sizeof(hkcdPlanarEntity));
