#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"

extern const hkClass hkaSkeletonClass;
extern const hkClass hkaSkeletonLocalFrameOnBoneClass;
extern const hkClass hkaSkeletonPartitionClass;
extern const hkClass hkLocalFrameClass;
extern const hkTypeInfo hkaSkeletonLocalFrameOnBoneTypeInfo;
extern const hkTypeInfo hkaSkeletonPartitionTypeInfo;
extern const hkClass hkaBoneClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkaSkeletonTypeInfo;

static const hkInternalClassMember hkaSkeleton_LocalFrameOnBoneClass_Members[] = {
    {"localFrame", &hkLocalFrameClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaSkeleton::LocalFrameOnBone, m_localFrame), 0},
    {"boneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeleton::LocalFrameOnBone, m_boneIndex), 0},
};

const hkClass hkaSkeletonLocalFrameOnBoneClass(
    "hkaSkeletonLocalFrameOnBone",
    0,
    sizeof(hkaSkeleton::LocalFrameOnBone),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaSkeleton_LocalFrameOnBoneClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkaSkeleton::LocalFrameOnBone::staticClass() {
    return hkaSkeletonLocalFrameOnBoneClass;
}

static void finishLoadedObjecthkaSkeletonLocalFrameOnBone(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaSkeleton::LocalFrameOnBone(f);
}

static void cleanupLoadedObjecthkaSkeletonLocalFrameOnBone(void *p) {
    static_cast<hkaSkeleton::LocalFrameOnBone *>(p)->~LocalFrameOnBone();
}

const hkTypeInfo hkaSkeletonLocalFrameOnBoneTypeInfo(
    "hkaSkeletonLocalFrameOnBone",
    "!hkaSkeleton::LocalFrameOnBone",
    finishLoadedObjecthkaSkeletonLocalFrameOnBone,
    cleanupLoadedObjecthkaSkeletonLocalFrameOnBone,
    0,
    sizeof(hkaSkeleton::LocalFrameOnBone));

static const hkInternalClassMember hkaSkeleton_PartitionClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeleton::Partition, m_name), 0},
    {"startBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeleton::Partition, m_startBoneIndex), 0},
    {"numBones", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeleton::Partition, m_numBones), 0},
};

const hkClass hkaSkeletonPartitionClass(
    "hkaSkeletonPartition",
    0,
    sizeof(hkaSkeleton::Partition),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaSkeleton_PartitionClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkaSkeleton::Partition::staticClass() {
    return hkaSkeletonPartitionClass;
}

static void finishLoadedObjecthkaSkeletonPartition(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaSkeleton::Partition(f);
}

static void cleanupLoadedObjecthkaSkeletonPartition(void *p) {
    static_cast<hkaSkeleton::Partition *>(p)->~Partition();
}

const hkTypeInfo hkaSkeletonPartitionTypeInfo(
    "hkaSkeletonPartition",
    "!hkaSkeleton::Partition",
    finishLoadedObjecthkaSkeletonPartition,
    cleanupLoadedObjecthkaSkeletonPartition,
    0,
    sizeof(hkaSkeleton::Partition));

static const hkInternalClassMember hkaSkeletonClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeleton, m_name), 0},
    {"parentIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkaSkeleton, m_parentIndices), 0},
    {"bones", &hkaBoneClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaSkeleton, m_bones), 0},
    {"referencePose", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_QSTRANSFORM, 0, 0, HK_OFFSET_OF(hkaSkeleton, m_referencePose), 0},
    {"referenceFloats", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaSkeleton, m_referenceFloats), 0},
    {"floatSlots", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkaSkeleton, m_floatSlots), 0},
    {"localFrames", &hkaSkeletonLocalFrameOnBoneClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaSkeleton, m_localFrames), 0},
    {"partitions", &hkaSkeletonPartitionClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaSkeleton, m_partitions), 0},
};

const hkClass hkaSkeletonClass(
    "hkaSkeleton",
    &hkReferencedObjectClass,
    sizeof(hkaSkeleton),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaSkeletonClass_Members),
    8,
    0,
    0,
    0,
    5);

const hkClass &hkaSkeleton::staticClass() {
    return hkaSkeletonClass;
}

static void finishLoadedObjecthkaSkeleton(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaSkeleton(f);
}

static void cleanupLoadedObjecthkaSkeleton(void *p) {
    static_cast<hkaSkeleton *>(p)->~hkaSkeleton();
}

static const void *getVtablehkaSkeleton() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaSkeleton)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaSkeleton(f);
    return u.pointer;
}

const hkTypeInfo hkaSkeletonTypeInfo(
    "hkaSkeleton",
    "!hkaSkeleton",
    finishLoadedObjecthkaSkeleton,
    cleanupLoadedObjecthkaSkeleton,
    getVtablehkaSkeleton(),
    sizeof(hkaSkeleton));
