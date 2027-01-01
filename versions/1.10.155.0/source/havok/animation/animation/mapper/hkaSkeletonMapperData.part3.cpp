#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141988840
// hkaSkeletonMapperData::hkaSkeletonMapperData   hkaskeletonmapperdata.cpp:14
namespace f4m_141988850 {
// src: PC_PDB_2019 0x141988850
extern const __m128 DAT_143828650, DAT_143828480;
template<class T> struct hkRefPtr { T* ptr; hkRefPtr() : ptr(0) {} };
template<class T> struct hkArray { T* data; int size,capacity; hkArray() : data(0),size(0),capacity(0x80000000) {} };
struct hkQsTransformf {
    __m128 translation,rotation,scale;
    void setIdentity() { translation=_mm_setzero_ps(); rotation=DAT_143828650; scale=DAT_143828480; }
};
class hkaSkeleton;
class hkaSkeletonMapperData {
public:
    struct PartitionMappingRange;
    struct SimpleMapping;
    struct ChainMapping;
    hkRefPtr<const hkaSkeleton> skeletonA,skeletonB;
    hkArray<short> partitionMap;
    hkArray<PartitionMappingRange> simpleMappingPartitionRanges,chainMappingPartitionRanges;
    hkArray<SimpleMapping> simpleMappings;
    hkArray<ChainMapping> chainMappings;
    hkArray<short> unmappedBones;
    hkQsTransformf extractedMotionMapping;
    bool keepUnmappedLocal;
    int mappingType;
    hkaSkeletonMapperData();
};
hkaSkeletonMapperData::hkaSkeletonMapperData() : keepUnmappedLocal(true) {
    extractedMotionMapping.setIdentity();
}
}   // namespace f4m_141988850

// @f4 0x1419888e0
// hkaSkeletonMapperData::hkaSkeletonMapperData   hkaskeletonmapperdata.cpp:28
namespace f4m_1419888f0 {
// src: PC_PDB_2019 0x1419888f0  hkaSkeletonMapperData::hkaSkeletonMapperData(hkFinishLoadedObjectFlag f)
struct hkaSkeletonMapperData_ctor
{
    hkaSkeletonMapperData_ctor();
};

hkaSkeletonMapperData_ctor::hkaSkeletonMapperData_ctor()
{
}
}   // namespace f4m_1419888f0
