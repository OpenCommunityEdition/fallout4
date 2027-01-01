#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/worldsnapshot/hknpworldsnapshot.h"

extern const hkClass hknpWorldSnapshotClass;
extern const hkClass hknpWorldCinfoClass;
extern const hkClass hknpBodyClass;
extern const hkClass hknpMotionClass;
extern const hkClass hknpConstraintCinfoClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpWorldSnapshotTypeInfo;

const hkInternalClassMember hknpWorldSnapshot::Members[] = {
    {"worldCinfo", &hknpWorldCinfoClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpWorldSnapshot, m_worldCinfo), 0},
    {"bodies", &hknpBodyClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpWorldSnapshot, m_bodies), 0},
    {"bodyNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hknpWorldSnapshot, m_bodyNames), 0},
    {"motions", &hknpMotionClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpWorldSnapshot, m_motions), 0},
    {"constraints", &hknpConstraintCinfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpWorldSnapshot, m_constraints), 0},
};

const hkClass hknpWorldSnapshotClass(
    "hknpWorldSnapshot",
    &hkReferencedObjectClass,
    sizeof(hknpWorldSnapshot),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpWorldSnapshot::Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hknpWorldSnapshot::staticClass() {
    return hknpWorldSnapshotClass;
}

static void finishLoadedObjecthknpWorldSnapshot(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpWorldSnapshot(f);
}

static void cleanupLoadedObjecthknpWorldSnapshot(void *p) {
    static_cast<hknpWorldSnapshot *>(p)->~hknpWorldSnapshot();
}

static const void *getVtablehknpWorldSnapshot() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpWorldSnapshot)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpWorldSnapshot(f);
    return u.pointer;
}

const hkTypeInfo hknpWorldSnapshotTypeInfo(
    "hknpWorldSnapshot",
    "!hknpWorldSnapshot",
    finishLoadedObjecthknpWorldSnapshot,
    cleanupLoadedObjecthknpWorldSnapshot,
    getVtablehknpWorldSnapshot(),
    sizeof(hknpWorldSnapshot));
