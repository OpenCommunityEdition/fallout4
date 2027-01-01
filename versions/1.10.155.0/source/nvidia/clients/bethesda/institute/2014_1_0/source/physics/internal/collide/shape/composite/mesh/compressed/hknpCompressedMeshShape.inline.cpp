// The inline functions and templates of headers that the original's compiler wrote out for hknpCompressedMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskdata.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h"
#include "havok/geometry/internal/types/hkcdray.h"
#include "havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"
#include "havok/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#ifdef BETAVERSION
#include "havok/source/common/base/container/array/hkarray.h"
#endif

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
hkSimdFloat32 (*phkVector4UtilInternal_surfaceArea)(const hkAabb &) = &hkVector4UtilInternal::surfaceArea;
unsigned int (*phkMath_max2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::max2<unsigned int, unsigned int>;
template unsigned __int64 hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::LoadCast<unsigned __int64>(unsigned __int64);
template unsigned __int64 hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::StoreCast<unsigned __int64>(unsigned __int64);
template short * hkMemoryAllocator::_bufAlloc<short>(int &);
template hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::RootToSectionData * hkMemoryAllocator::_bufAlloc<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::RootToSectionData>(int &);
template hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::VertexMap * hkMemoryAllocator::_bufAlloc<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::VertexMap>(int &);
template unsigned int hkVector4fComparison::anyIsSet<15>() const;
template void hkcdDynamicTree::cloneNode<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>>(hkcdDynamicTree::CodecRawUlong const *, hkcdDynamicTree::CodecRawUlong *);
template void hkArrayUtil::construct<unsigned char>(unsigned char *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<short>(short *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<int>(int *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdStaticTree::Codec3Axis4>(hkcdStaticTree::Codec3Axis4 *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdStaticTree::Codec3Axis5>(hkcdStaticTree::Codec3Axis5 *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdSimdTree::Node>(hkcdSimdTree::Node *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdStaticMeshTreeBase::Primitive>(hkcdStaticMeshTreeBase::Primitive *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdStaticMeshTreeBase::Connectivity::SectionHeader>(hkcdStaticMeshTreeBase::Connectivity::SectionHeader *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hknpCompressedMeshShapeTreeDataRun>(hknpCompressedMeshShapeTreeDataRun *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkPointerMap<int, int, hkContainerHeapAllocator>>(hkPointerMap<int, int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<unsigned __int64>(unsigned __int64 *, int, hkTrait::TraitBool<1>);

#ifdef BETAVERSION
template void hkArrayUtil::constructWithCopy<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::DynamicTree *>(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::DynamicTree **, int, hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::DynamicTree *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpCompressedMeshShapeInternals::GeometryProvider::PrimitiveCache *>(hknpCompressedMeshShapeInternals::GeometryProvider::PrimitiveCache **, int, hknpCompressedMeshShapeInternals::GeometryProvider::PrimitiveCache *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BuildEdge>(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BuildEdge *, int, hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BuildEdge const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::HalfEdge>(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::HalfEdge *, int, hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::HalfEdge const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext *, int, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::SubTree>(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::SubTree *, int, hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::SubTree const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::VertexMap>(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::VertexMap *, int, hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::VertexMap const &, hkTrait::TraitBool<0>);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::copyTo<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::DynamicTree>(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::DynamicTree &) const;
template void hkArrayUtil::destruct<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::DynamicTree *>(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::DynamicTree **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpCompressedMeshShapeInternals::GeometryProvider::PrimitiveCache *>(hknpCompressedMeshShapeInternals::GeometryProvider::PrimitiveCache **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BuildEdge>(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BuildEdge *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::HalfEdge>(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::HalfEdge *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdStaticMeshTreeBase::Links>(hkcdStaticMeshTreeBase::Links *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdSimdTree::Node>(hkcdSimdTree::Node *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Quad>(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Quad *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::RootToSectionData>(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::RootToSectionData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdStaticMeshTreeBase::Connectivity::SectionHeader>(hkcdStaticMeshTreeBase::Connectivity::SectionHeader *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::SubTree>(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::SubTree *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::VertexMap>(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::VertexMap *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpCompressedMeshShapeTreeDataRun>(hknpCompressedMeshShapeTreeDataRun *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkArray<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BuildEdge, hkContainerHeapAllocator>>(hkArray<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BuildEdge, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template unsigned int hkcdSimdTree::Node::getChildData<1>() const;
template unsigned int hkcdSimdTree::Node::getChildData<2>() const;
template unsigned int hkcdSimdTree::Node::getChildData<3>() const;
template unsigned int hkcdSimdTree::Node::getChildData<0>() const;
template hkSimdFloat32 const hkSimdFloat32::getConstant<4>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<6>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<10>();
#endif
