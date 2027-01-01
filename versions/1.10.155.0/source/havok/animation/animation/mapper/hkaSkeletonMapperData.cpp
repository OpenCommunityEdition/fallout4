#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapperdata.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"

hkaSkeletonMapperData::hkaSkeletonMapperData() : m_keepUnmappedLocal(1) {
    m_extractedMotionMapping.setIdentity();
}

hkaSkeletonMapperData::hkaSkeletonMapperData(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_skeletonA(aFinishLoadedObjectFlag),
                                             m_skeletonB(aFinishLoadedObjectFlag), m_partitionMap(aFinishLoadedObjectFlag),
                                             m_simpleMappingPartitionRanges(aFinishLoadedObjectFlag),
                                             m_chainMappingPartitionRanges(aFinishLoadedObjectFlag),
                                             m_simpleMappings(aFinishLoadedObjectFlag), m_chainMappings(aFinishLoadedObjectFlag),
                                             m_unmappedBones(aFinishLoadedObjectFlag) {}

hkaSkeletonMapperData::~hkaSkeletonMapperData() {
}
