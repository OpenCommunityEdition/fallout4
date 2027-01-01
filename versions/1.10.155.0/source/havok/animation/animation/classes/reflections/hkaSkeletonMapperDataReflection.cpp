#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapperdata.h"

extern hkClass hkaSkeletonMapperDataClass;
extern hkClass hkaSkeletonMapperDataSimpleMappingClass;
extern hkClass hkaSkeletonMapperDataChainMappingClass;
extern hkClass hkaSkeletonMapperDataPartitionMappingRangeClass;

const hkClass &hkaSkeletonMapperData::SimpleMapping::staticClass() {
    return hkaSkeletonMapperDataSimpleMappingClass;
}

const hkClass &hkaSkeletonMapperData::ChainMapping::staticClass() {
    return hkaSkeletonMapperDataChainMappingClass;
}

const hkClass &hkaSkeletonMapperData::PartitionMappingRange::staticClass() {
    return hkaSkeletonMapperDataPartitionMappingRangeClass;
}

const hkClass &hkaSkeletonMapperData::staticClass() {
    return hkaSkeletonMapperDataClass;
}
