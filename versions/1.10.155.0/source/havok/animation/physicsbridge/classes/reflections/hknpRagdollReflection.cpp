#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"

extern const hkClass hkaSkeletonClass;
extern const hkClass hknpPhysicsSystemDataClass;
extern const hkClass hknpRagdollDataClass;
extern const hkTypeInfo hknpRagdollDataTypeInfo;

static const hkInternalClassMember hknpRagdollDataClass_Members[] = {
    {"skeleton", &hkaSkeletonClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpRagdollData, m_skeleton), 0},
    {"boneToBodyMap", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hknpRagdollData, m_boneToBodyMap), 0},
};

const hkClass hknpRagdollDataClass(
    "hknpRagdollData",
    &hknpPhysicsSystemDataClass,
    sizeof(hknpRagdollData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpRagdollDataClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hknpRagdollData::staticClass() {
    return hknpRagdollDataClass;
}

static void finishLoadedObjecthknpRagdollData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpRagdollData(f);
}

static void cleanupLoadedObjecthknpRagdollData(void *p) {
    static_cast<hknpRagdollData *>(p)->~hknpRagdollData();
}

static const void *getVtablehknpRagdollData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpRagdollData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpRagdollData(f);
    return u.pointer;
}

const hkTypeInfo hknpRagdollDataTypeInfo(
    "hknpRagdollData",
    "!hknpRagdollData",
    finishLoadedObjecthknpRagdollData,
    cleanupLoadedObjecthknpRagdollData,
    getVtablehknpRagdollData(),
    sizeof(hknpRagdollData));
