// @f4 0x141d87c90
// hkArray<hknpShapeScalingUtil::ShapePair,hkContainerHeapAllocator>::~hkArray<hknpShapeScalingUtil::ShapePair,hkContainerHeapAllocator>   hkarray.inl:533
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#define clearAndDeallocate hkArray_dtor
#include "hkPlanarPrelude.h"

namespace hknpShapeScalingUtil
{
struct ShapePair
{
	~ShapePair();
	unsigned __int64 m_a;
	unsigned __int64 m_b;
};
}

// src: PC_PDB_2019 0x141d87ca0
template hkArray<hknpShapeScalingUtil::ShapePair,hkContainerHeapAllocator>::~hkArray();
