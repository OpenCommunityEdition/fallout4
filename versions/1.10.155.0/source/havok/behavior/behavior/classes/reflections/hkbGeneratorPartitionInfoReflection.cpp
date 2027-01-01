#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"

extern const hkClass hkbGeneratorPartitionInfoClass;
extern const hkTypeInfo hkbGeneratorPartitionInfoTypeInfo;

const hkInternalClassMember hkbGeneratorPartitionInfo::Members[] = {
    {"boneMask", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 8, 0, HK_OFFSET_OF(hkbGeneratorPartitionInfo, m_boneMask), 0},
    {"partitionMask", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 1, 0, HK_OFFSET_OF(hkbGeneratorPartitionInfo, m_partitionMask), 0},
    {"numBones", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorPartitionInfo, m_numBones), 0},
    {"numMaxPartitions", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorPartitionInfo, m_numMaxPartitions), 0},
};

const hkClass hkbGeneratorPartitionInfoClass(
    "hkbGeneratorPartitionInfo",
    0,
    sizeof(hkbGeneratorPartitionInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbGeneratorPartitionInfo::Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkbGeneratorPartitionInfo::staticClass() {
    return hkbGeneratorPartitionInfoClass;
}

static void finishLoadedObjecthkbGeneratorPartitionInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbGeneratorPartitionInfo(f);
}

static void cleanupLoadedObjecthkbGeneratorPartitionInfo(void *p) {
    static_cast<hkbGeneratorPartitionInfo *>(p)->~hkbGeneratorPartitionInfo();
}

const hkTypeInfo hkbGeneratorPartitionInfoTypeInfo(
    "hkbGeneratorPartitionInfo",
    "!hkbGeneratorPartitionInfo",
    finishLoadedObjecthkbGeneratorPartitionInfo,
    cleanupLoadedObjecthkbGeneratorPartitionInfo,
    0,
    sizeof(hkbGeneratorPartitionInfo));
