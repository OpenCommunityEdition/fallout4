#include "havok/source/animation/animation/mapper/hkaskeletonmapperdata.h"

hkaSkeletonMapperData::hkaSkeletonMapperData(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_skeletonA(aFinishLoadedObjectFlag),
                                             m_skeletonB(aFinishLoadedObjectFlag), m_partitionMap(aFinishLoadedObjectFlag),
                                             m_simpleMappingPartitionRanges(aFinishLoadedObjectFlag),
                                             m_chainMappingPartitionRanges(aFinishLoadedObjectFlag),
                                             m_simpleMappings(aFinishLoadedObjectFlag), m_chainMappings(aFinishLoadedObjectFlag),
                                             m_unmappedBones(aFinishLoadedObjectFlag) {}
