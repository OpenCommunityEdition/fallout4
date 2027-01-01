// The inline functions and templates of headers that the original's compiler wrote out for hkpConvexVerticesShapeConstructor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpConvexVerticesConnectivity;

#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/math/vector/hkfourtransposedpointsf.h"

template void hkAlgorithm::swap<hkpConvexVerticesConnectivity const *>(hkpConvexVerticesConnectivity const *&, hkpConvexVerticesConnectivity const *&);
template void hkAlgorithm::swap<hkVector4f>(hkVector4f &, hkVector4f &);
template void hkArray<unsigned char, hkContainerHeapAllocator>::swap(hkArray<unsigned char, hkContainerHeapAllocator> &);
template void hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::swap(hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> &);
