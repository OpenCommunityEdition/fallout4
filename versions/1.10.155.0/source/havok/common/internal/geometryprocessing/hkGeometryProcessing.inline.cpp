// The inline functions and templates of headers that the original's compiler wrote out for hkGeometryProcessing.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"

template unsigned int hkVector4fComparison::anyIsSet<1>() const;
template void hkArrayUtil::construct<hkGeometryProcessing::SurfaceSampler::Element>(hkGeometryProcessing::SurfaceSampler::Element *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkGeometryProcessing::SurfaceSampler::Element>(hkGeometryProcessing::SurfaceSampler::Element *, int, hkTrait::TraitBool<1>);
template hkSimdFloat32 const hkSimdFloat32::getConstant<51>();
template unsigned __int64 * hkAllocateStack<unsigned __int64>(int, char const *);
template void hkDeallocateStack<unsigned __int64>(unsigned __int64 *, int);
template void hkAlgorithm::swap<hkGeometryProcessing::IsoVertex>(hkGeometryProcessing::IsoVertex &, hkGeometryProcessing::IsoVertex &);
template hkLocalArray<unsigned __int64>::~hkLocalArray<unsigned __int64>();
template hkGeometryProcessing::SurfaceSampler::Element const & hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::operator[](int) const;
template hkSimdFloat32 const & hkArrayBase<hkSimdFloat32>::operator[](int) const;
template hkGeometry::Triangle * hkArrayBase<hkGeometry::Triangle>::_expandBy(hkMemoryAllocator &, int);
template hkGeometryProcessing::SurfaceSampler::Element & hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_reserve(hkMemoryAllocator &, int);
template hkSimdFloat32 * hkArrayBase<hkSimdFloat32>::begin();
template void hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::clear();
template hkGeometry::Triangle * hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandBy(int);
template hkGeometryProcessing::SurfaceSampler::Element & hkArray<hkGeometryProcessing::SurfaceSampler::Element, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::getCapacity() const;
template int hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::getSize() const;
template hkResult hkArray<hkGeometryProcessing::SurfaceSampler::Element, hkContainerHeapAllocator>::reserve(int);
template hkBool hkLocalArray<unsigned __int64>::wasReallocated() const;
