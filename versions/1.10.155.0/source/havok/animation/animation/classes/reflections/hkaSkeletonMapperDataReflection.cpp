#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapperdata.h"

extern const hkClass hkaSkeletonMapperDataClass;
extern const hkClass hkaSkeletonMapperDataSimpleMappingClass;
extern const hkClass hkaSkeletonMapperDataChainMappingClass;
extern const hkClass hkaSkeletonMapperDataPartitionMappingRangeClass;
extern const hkTypeInfo hkaSkeletonMapperDataSimpleMappingTypeInfo;
extern const hkTypeInfo hkaSkeletonMapperDataChainMappingTypeInfo;
extern const hkTypeInfo hkaSkeletonMapperDataPartitionMappingRangeTypeInfo;
extern const hkClass hkaSkeletonClass;
extern const hkClassEnum *hkaSkeletonMapperDataMappingTypeEnum;
extern const hkTypeInfo hkaSkeletonMapperDataTypeInfo;

static const hkInternalClassMember hkaSkeletonMapperData_SimpleMappingClass_Members[] = {
    {"boneA", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData::SimpleMapping, m_boneA), 0},
    {"boneB", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData::SimpleMapping, m_boneB), 0},
    {"aFromBTransform", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData::SimpleMapping, m_aFromBTransform), 0},
};

const hkClass hkaSkeletonMapperDataSimpleMappingClass(
    "hkaSkeletonMapperDataSimpleMapping",
    0,
    sizeof(hkaSkeletonMapperData::SimpleMapping),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaSkeletonMapperData_SimpleMappingClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkaSkeletonMapperData::SimpleMapping::staticClass() {
    return hkaSkeletonMapperDataSimpleMappingClass;
}

static void cleanupLoadedObjecthkaSkeletonMapperDataSimpleMapping(void *p) {
    static_cast<hkaSkeletonMapperData::SimpleMapping *>(p)->~SimpleMapping();
}

const hkTypeInfo hkaSkeletonMapperDataSimpleMappingTypeInfo(
    "hkaSkeletonMapperDataSimpleMapping",
    "!hkaSkeletonMapperData::SimpleMapping",
    0,
    cleanupLoadedObjecthkaSkeletonMapperDataSimpleMapping,
    0,
    sizeof(hkaSkeletonMapperData::SimpleMapping));

static const hkInternalClassMember hkaSkeletonMapperData_ChainMappingClass_Members[] = {
    {"startBoneA", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData::ChainMapping, m_startBoneA), 0},
    {"endBoneA", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData::ChainMapping, m_endBoneA), 0},
    {"startBoneB", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData::ChainMapping, m_startBoneB), 0},
    {"endBoneB", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData::ChainMapping, m_endBoneB), 0},
    {"startAFromBTransform", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData::ChainMapping, m_startAFromBTransform), 0},
    {"endAFromBTransform", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData::ChainMapping, m_endAFromBTransform), 0},
};

const hkClass hkaSkeletonMapperDataChainMappingClass(
    "hkaSkeletonMapperDataChainMapping",
    0,
    sizeof(hkaSkeletonMapperData::ChainMapping),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaSkeletonMapperData_ChainMappingClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hkaSkeletonMapperData::ChainMapping::staticClass() {
    return hkaSkeletonMapperDataChainMappingClass;
}

static void cleanupLoadedObjecthkaSkeletonMapperDataChainMapping(void *p) {
    static_cast<hkaSkeletonMapperData::ChainMapping *>(p)->~ChainMapping();
}

const hkTypeInfo hkaSkeletonMapperDataChainMappingTypeInfo(
    "hkaSkeletonMapperDataChainMapping",
    "!hkaSkeletonMapperData::ChainMapping",
    0,
    cleanupLoadedObjecthkaSkeletonMapperDataChainMapping,
    0,
    sizeof(hkaSkeletonMapperData::ChainMapping));

static const hkInternalClassMember hkaSkeletonMapperData_PartitionMappingRangeClass_Members[] = {
    {"startMappingIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData::PartitionMappingRange, m_startMappingIndex), 0},
    {"numMappings", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData::PartitionMappingRange, m_numMappings), 0},
};

const hkClass hkaSkeletonMapperDataPartitionMappingRangeClass(
    "hkaSkeletonMapperDataPartitionMappingRange",
    0,
    sizeof(hkaSkeletonMapperData::PartitionMappingRange),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaSkeletonMapperData_PartitionMappingRangeClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkaSkeletonMapperData::PartitionMappingRange::staticClass() {
    return hkaSkeletonMapperDataPartitionMappingRangeClass;
}

static void cleanupLoadedObjecthkaSkeletonMapperDataPartitionMappingRange(void *p) {
    static_cast<hkaSkeletonMapperData::PartitionMappingRange *>(p)->~PartitionMappingRange();
}

const hkTypeInfo hkaSkeletonMapperDataPartitionMappingRangeTypeInfo(
    "hkaSkeletonMapperDataPartitionMappingRange",
    "!hkaSkeletonMapperData::PartitionMappingRange",
    0,
    cleanupLoadedObjecthkaSkeletonMapperDataPartitionMappingRange,
    0,
    sizeof(hkaSkeletonMapperData::PartitionMappingRange));

static const hkInternalClassEnumItem hkaSkeletonMapperDataMappingTypeEnumItems[] = {
    {0, "HK_RAGDOLL_MAPPING"},
    {1, "HK_RETARGETING_MAPPING"},
};

static const hkInternalClassEnum hkaSkeletonMapperDataEnums[] = {
    {"MappingType", hkaSkeletonMapperDataMappingTypeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkaSkeletonMapperDataMappingTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkaSkeletonMapperDataEnums[0]);

static const hkInternalClassMember hkaSkeletonMapperDataClass_Members[] = {
    {"skeletonA", &hkaSkeletonClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData, m_skeletonA), 0},
    {"skeletonB", &hkaSkeletonClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData, m_skeletonB), 0},
    {"partitionMap", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData, m_partitionMap), 0},
    {"simpleMappingPartitionRanges", &hkaSkeletonMapperDataPartitionMappingRangeClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData, m_simpleMappingPartitionRanges), 0},
    {"chainMappingPartitionRanges", &hkaSkeletonMapperDataPartitionMappingRangeClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData, m_chainMappingPartitionRanges), 0},
    {"simpleMappings", &hkaSkeletonMapperDataSimpleMappingClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData, m_simpleMappings), 0},
    {"chainMappings", &hkaSkeletonMapperDataChainMappingClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData, m_chainMappings), 0},
    {"unmappedBones", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData, m_unmappedBones), 0},
    {"extractedMotionMapping", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData, m_extractedMotionMapping), 0},
    {"keepUnmappedLocal", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData, m_keepUnmappedLocal), 0},
    {"mappingType", 0, hkaSkeletonMapperDataMappingTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkaSkeletonMapperData, m_mappingType), 0},
};

namespace {
struct hkaSkeletonMapperData_DefaultStruct {
    int s_defaultOffsets[11];
};
const hkaSkeletonMapperData_DefaultStruct hkaSkeletonMapperData_Default = {
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -2},
};
}  // namespace

const hkClass hkaSkeletonMapperDataClass(
    "hkaSkeletonMapperData",
    0,
    sizeof(hkaSkeletonMapperData),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkaSkeletonMapperDataEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkaSkeletonMapperDataClass_Members),
    11,
    &hkaSkeletonMapperData_Default,
    0,
    0,
    2);

const hkClass &hkaSkeletonMapperData::staticClass() {
    return hkaSkeletonMapperDataClass;
}

static void finishLoadedObjecthkaSkeletonMapperData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaSkeletonMapperData(f);
}

static void cleanupLoadedObjecthkaSkeletonMapperData(void *p) {
    static_cast<hkaSkeletonMapperData *>(p)->~hkaSkeletonMapperData();
}

const hkTypeInfo hkaSkeletonMapperDataTypeInfo(
    "hkaSkeletonMapperData",
    "!hkaSkeletonMapperData",
    finishLoadedObjecthkaSkeletonMapperData,
    cleanupLoadedObjecthkaSkeletonMapperData,
    0,
    sizeof(hkaSkeletonMapperData));
