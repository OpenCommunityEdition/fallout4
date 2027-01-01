#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/utilities/serialize/hkpphysicsdata.h"

extern const hkClass hkpPhysicsDataClass;
extern const hkClass hkpWorldCinfoClass;
extern const hkClass hkpPhysicsSystemClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkpPhysicsDataTypeInfo;

const hkInternalClassMember hkpPhysicsData::Members[] = {
    {"worldCinfo", &hkpWorldCinfoClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpPhysicsData, m_worldCinfo), 0},
    {"systems", &hkpPhysicsSystemClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkpPhysicsData, m_systems), 0},
};

const hkClass hkpPhysicsDataClass(
    "hkpPhysicsData",
    &hkReferencedObjectClass,
    sizeof(hkpPhysicsData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpPhysicsData::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpPhysicsData::staticClass() {
    return hkpPhysicsDataClass;
}

static void finishLoadedObjecthkpPhysicsData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpPhysicsData(f);
}

static void cleanupLoadedObjecthkpPhysicsData(void *p) {
    static_cast<hkpPhysicsData *>(p)->~hkpPhysicsData();
}

static const void *getVtablehkpPhysicsData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpPhysicsData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpPhysicsData(f);
    return u.pointer;
}

const hkTypeInfo hkpPhysicsDataTypeInfo(
    "hkpPhysicsData",
    "!hkpPhysicsData",
    finishLoadedObjecthkpPhysicsData,
    cleanupLoadedObjecthkpPhysicsData,
    getVtablehkpPhysicsData(),
    sizeof(hkpPhysicsData));
