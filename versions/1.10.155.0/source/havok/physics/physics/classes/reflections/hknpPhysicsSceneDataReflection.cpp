#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/physicssystem/hknpphysicsscenedata.h"

extern const hkClass hknpRefWorldCinfoClass;
extern const hkClass hknpPhysicsSceneDataClass;
extern const hkClass hknpPhysicsSystemDataClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpPhysicsSceneDataTypeInfo;
extern const hkClass hknpWorldCinfoClass;
extern const hkTypeInfo hknpRefWorldCinfoTypeInfo;

const hkInternalClassMember hknpPhysicsSceneData::Members[] = {
    {"systemDatas", &hknpPhysicsSystemDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hknpPhysicsSceneData, m_systemDatas), 0},
    {"worldCinfo", &hknpRefWorldCinfoClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpPhysicsSceneData, m_worldCinfo), 0},
};

const hkClass hknpPhysicsSceneDataClass(
    "hknpPhysicsSceneData",
    &hkReferencedObjectClass,
    sizeof(hknpPhysicsSceneData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpPhysicsSceneData::Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hknpPhysicsSceneData::staticClass() {
    return hknpPhysicsSceneDataClass;
}

static void finishLoadedObjecthknpPhysicsSceneData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpPhysicsSceneData(f);
}

static void cleanupLoadedObjecthknpPhysicsSceneData(void *p) {
    static_cast<hknpPhysicsSceneData *>(p)->~hknpPhysicsSceneData();
}

static const void *getVtablehknpPhysicsSceneData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpPhysicsSceneData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpPhysicsSceneData(f);
    return u.pointer;
}

const hkTypeInfo hknpPhysicsSceneDataTypeInfo(
    "hknpPhysicsSceneData",
    "!hknpPhysicsSceneData",
    finishLoadedObjecthknpPhysicsSceneData,
    cleanupLoadedObjecthknpPhysicsSceneData,
    getVtablehknpPhysicsSceneData(),
    sizeof(hknpPhysicsSceneData));

static const hkInternalClassMember hknpRefWorldCinfoClass_Members[] = {
    {"info", &hknpWorldCinfoClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpRefWorldCinfo, m_info), 0},
};

const hkClass hknpRefWorldCinfoClass(
    "hknpRefWorldCinfo",
    &hkReferencedObjectClass,
    sizeof(hknpRefWorldCinfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpRefWorldCinfoClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpRefWorldCinfo::staticClass() {
    return hknpRefWorldCinfoClass;
}

static void finishLoadedObjecthknpRefWorldCinfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpRefWorldCinfo(f);
}

static void cleanupLoadedObjecthknpRefWorldCinfo(void *p) {
    static_cast<hknpRefWorldCinfo *>(p)->~hknpRefWorldCinfo();
}

static const void *getVtablehknpRefWorldCinfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpRefWorldCinfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpRefWorldCinfo(f);
    return u.pointer;
}

const hkTypeInfo hknpRefWorldCinfoTypeInfo(
    "hknpRefWorldCinfo",
    "!hknpRefWorldCinfo",
    finishLoadedObjecthknpRefWorldCinfo,
    cleanupLoadedObjecthknpRefWorldCinfo,
    getVtablehknpRefWorldCinfo(),
    sizeof(hknpRefWorldCinfo));
