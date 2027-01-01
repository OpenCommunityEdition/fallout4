// The inline functions and templates of headers that the original's compiler wrote out for hkpBvCompressedMeshShape_Construction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkcdDynamicTree { struct __declspec(dllexport) AnisotropicMetric; }
namespace hkcdDynamicTree { struct __declspec(dllexport) CodecRawUint; }
namespace hkcdDynamicTree { struct __declspec(dllexport) CodecRawUlong; }
namespace hkcdStaticTree { class __declspec(dllexport) DynamicStorage4; }
namespace hkcdStaticTree { class __declspec(dllexport) DynamicStorage5; }
class __declspec(dllexport) hkBitField;
struct __declspec(dllexport) hkResult;
class __declspec(dllexport) hkpShapeContainer;
class __declspec(dllexport) hkpSingleShapeContainer;
class __declspec(dllexport) hkcdShape;
class __declspec(dllexport) hkpBvCompressedMeshShape;
class __declspec(dllexport) hkpBvTreeShape;
class __declspec(dllexport) hkpShape;
class __declspec(dllexport) hkpShapeBase;
class __declspec(dllexport) hkBool;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkStringBuf;
class __declspec(dllexport) hkVector4f;
struct __declspec(dllexport) hkContainerTempAllocator;
class __declspec(dllexport) hkAabb;
namespace hkcdStaticTree { struct __declspec(dllexport) Codec3Axis4; }
namespace hkcdStaticTree { struct __declspec(dllexport) Codec3Axis5; }
class __declspec(dllexport) hkpConvexShape;
class __declspec(dllexport) hkIntVector;
class __declspec(dllexport) hkpCylinderShape;
class __declspec(dllexport) hkVector4fComparison;

#include <new>
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/misc/hkgeometryutils.h"
#include "havok/common/internal/math/hkvector4utilinternal.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h"
#include "havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h"
#include "havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h"
#include "havok/physics2012/collide/shape/convex/capsule/hkpcapsuleshape.h"
#include "havok/physics2012/internal/collide/bvcompressedmesh/hkpbvcompressedmeshshape_construction.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/source/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
hkSimdFloat32 (*phkVector4UtilInternal_surfaceArea)(const hkAabb &) = &hkVector4UtilInternal::surfaceArea;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
unsigned int (*phkMath_max2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::max2<unsigned int, unsigned int>;
template unsigned __int64 hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::LoadCast<unsigned __int64>(unsigned __int64);
template unsigned __int64 hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::StoreCast<unsigned __int64>(unsigned __int64);
template short * hkMemoryAllocator::_bufAlloc<short>(int &);



template hkAabb * hkMemoryAllocator::_bufAlloc<hkAabb>(int &);
template hkStringPtr * hkMemoryAllocator::_bufAlloc<hkStringPtr>(int &);
template unsigned __int64 * hkMemoryAllocator::_bufAlloc<unsigned __int64>(int &);
template void hkMemoryAllocator::_bufFree<unsigned int>(void *, int);
template void hkMemoryAllocator::_bufFree<unsigned __int64>(void *, int);
template struct Emit<float (*)(float), &hkMath::abs<float>>;


template int hkcdStaticMeshTreeBase::arraySizeInBytes<unsigned short>(hkArrayBase<unsigned short> const &);
template int hkcdStaticMeshTreeBase::arraySizeInBytes<unsigned int>(hkArrayBase<unsigned int> const &);
template int hkcdStaticMeshTreeBase::arraySizeInBytes<hkcdStaticTree::Codec3Axis4>(hkArrayBase<hkcdStaticTree::Codec3Axis4> const &);
template int hkcdStaticMeshTreeBase::arraySizeInBytes<hkcdStaticTree::Codec3Axis5>(hkArrayBase<hkcdStaticTree::Codec3Axis5> const &);
template int hkcdStaticMeshTreeBase::arraySizeInBytes<hkcdStaticMeshTreeBase::Primitive>(hkArrayBase<hkcdStaticMeshTreeBase::Primitive> const &);
template int hkcdStaticMeshTreeBase::arraySizeInBytes<hkcdStaticMeshTreeBase::Section>(hkArrayBase<hkcdStaticMeshTreeBase::Section> const &);

template int hkcdStaticMeshTreeBase::arraySizeInBytes<unsigned __int64>(hkArrayBase<unsigned __int64> const &);
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfBeginFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfEndFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> const &);
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfBeginFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfEndFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfGetFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery> &, int, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> const &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfGetFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery> &, int, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> const &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext &);
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfFilterNode<NeighborsQuery, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(NeighborsQuery &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfPopNode<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &);
template hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfProcessChildrenResult hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const *);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfPushFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &, bool);
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfSelect<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const *);
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfFilterNode<NeighborsQuery, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(NeighborsQuery &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfPopNode<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &);
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const *);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfPushFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &, bool);
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfSelect<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const *);
template void hkcdDynamicTree::cloneNode<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>>(hkcdDynamicTree::CodecRawUlong const *, hkcdDynamicTree::CodecRawUlong *);
template void hkArrayUtil::construct<char>(char *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<short>(short *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<unsigned short>(unsigned short *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<int>(int *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdStaticTree::Codec3Axis4>(hkcdStaticTree::Codec3Axis4 *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdStaticTree::Codec3Axis5>(hkcdStaticTree::Codec3Axis5 *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdDynamicTree::CodecRawUint>(hkcdDynamicTree::CodecRawUint *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdDynamicTree::CodecRawUlong>(hkcdDynamicTree::CodecRawUlong *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdStaticMeshTreeBase::Primitive>(hkcdStaticMeshTreeBase::Primitive *, int, hkTrait::TraitBool<1>);


template void hkArrayUtil::construct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask *, int, hkTrait::TraitBool<0>);

template void hkArrayUtil::construct<hkPointerMap<int, int, hkContainerHeapAllocator>>(hkPointerMap<int, int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkAabb>(hkAabb *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkStringPtr>(hkStringPtr *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<unsigned __int64>(unsigned __int64 *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<unsigned int>(unsigned int *, int, unsigned int const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<hkVector4f>(hkVector4f *, int, hkVector4f const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<unsigned __int64>(unsigned __int64 *, int, unsigned __int64 const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<unsigned short>(unsigned short *, int, unsigned short const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<unsigned int>(unsigned int *, int, unsigned int const &, hkTrait::TraitBool<1>);







template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::copyTo<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> &) const;
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::copyTo<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> &) const;






















template void hkArrayUtil::destruct<unsigned __int64>(unsigned __int64 *, int, hkTrait::TraitBool<1>);
template hkSimdFloat32 const hkVector4f::distanceTo<(hkMathAccuracyMode)0, (hkMathNegSqrtMode)1>(hkVector4f const &) const;
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::BaseWrapper<NeighborsQuery>::filterNode<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &) const;
template hkSimdFloat32 const hkSimdFloat32::getConstant<2>();



template hkStringPtr const * hkAddByteOffsetConst<hkStringPtr>(hkStringPtr const *, __int64);
template unsigned int * hkAllocateStack<unsigned int>(int, char const *);

template void hkDeallocateStack<unsigned int>(unsigned int *, int);

template hkSimdFloat32 const hkVector4f::horizontalAdd<3>() const;
template void hkIntVector::load<1>(unsigned int const *);
template void hkIntVector::load<2>(unsigned int const *);
template void hkVector4f::load<3, (hkMathIoMode)1>(float const *);
template void hkVector4f::load<4, (hkMathIoMode)1>(float const *);
template void hkMemUtil::memCpyOneAligned<4, 4>(void *, void const *);
template void hkMemUtil::memCpyOneAligned<8, 8>(void *, void const *);
template void hkcdDynamicTree::AnisotropicMetric::metricInitialize<hkAabb>(hkAabb const &, hkcdDynamicTree::AnisotropicMetric::MetricData &) const;
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>::processNode<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &) const;






template void hkIntVector::setBroadcast<1>(hkIntVector const &);
template void hkIntVector::setBroadcast<0>(hkIntVector const &);
template void hkcdDynamicTree::CodecRaw<unsigned __int64>::setData<unsigned __int64>(unsigned __int64);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)4611>(hkVector4f const &);
template void hkVector4f::setReciprocal<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)1>(hkVector4f const &);
template void hkVector4f::setReciprocal<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)1>(hkVector4f const &);
template void hkIntVector::setShiftRight128<1>(hkIntVector const &);
template void hkIntVector::setShiftRight128<2>(hkIntVector const &);
template void hkIntVector::setShiftRight128<0>(hkIntVector const &);
template void hkIntVector::setShiftRight32<3>(hkIntVector const &);
template void hkIntVector::setShiftRight32<5>(hkIntVector const &);
template void hkIntVector::setShiftRight32<10>(hkIntVector const &);
template void hkIntVector::setShiftRight32<21>(hkIntVector const &);
template void hkIntVector::setShiftRight32<22>(hkIntVector const &);
template void hkIntVector::setShiftRight32<11>(hkIntVector const &);
template hkSimdFloat32 const hkSimdFloat32::sqrtInverse<(hkMathAccuracyMode)0, (hkMathNegSqrtMode)1>() const;
template void hkVector4f::store<3, (hkMathIoMode)1>(float *) const;
template void hkVector4f::store<4, (hkMathIoMode)1>(float *) const;
template void hkMath::swap<int>(int &, int &);
template void hkMath::swap<unsigned int>(unsigned int &, unsigned int &);
template void hkMath::swap<unsigned __int64>(unsigned __int64 &, unsigned __int64 &);
template void hkcdStaticMeshTreeBase::swapBlocks<unsigned short, unsigned __int64>(unsigned __int64 *, int);
template void hkcdStaticMeshTreeBase::swapBlocks<unsigned int, unsigned __int64>(unsigned __int64 *, int);
template hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<NeighborsQuery>::AabbOverlapsNoEarlyExitWrapper(NeighborsQuery &);
template hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::BaseWrapper<NeighborsQuery>::BaseWrapper(NeighborsQuery &);
template hkcdDynamicTree::CodecRaw<unsigned int>::CodecRaw();
template hkcdDynamicTree::CodecRaw<unsigned __int64>::CodecRaw();
template hkcdTreeQueriesStacks::Dynamic<64, unsigned int>::Dynamic(int);
template hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>::DynamicStorage();
template hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>::DynamicStorage();
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::Tree();
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::Tree();

template hkArray<char, hkContainerTempAllocator>::hkArray(char *, int, int);
template hkArray<unsigned char, hkContainerHeapAllocator>::hkArray();
template hkArray<short, hkContainerTempAllocator>::hkArray(int);
template hkArray<unsigned short, hkContainerHeapAllocator>::hkArray();
template hkArray<unsigned int, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<unsigned int, hkContainerHeapAllocator>::hkArray();


template hkArray<hkcdStaticTree::Codec3Axis4, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdStaticTree::Codec3Axis5, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdDynamicTree::CodecRawUlong, hkContainerHeapAllocator>::hkArray();

template hkArray<hkcdStaticMeshTreeBase::Primitive, hkContainerHeapAllocator>::hkArray();


template hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdStaticMeshTreeBase::Section, hkContainerHeapAllocator>::hkArray();



template hkArray<hkPointerMap<int, int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkAabb, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkStringPtr, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkStringPtr, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<unsigned __int64, hkContainerHeapAllocator>::hkArray(unsigned __int64 *, int, int);
template hkArray<unsigned __int64, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<char>::hkArrayBase(char *, int, int);
template hkArrayBase<short>::hkArrayBase();
template hkArrayBase<unsigned short>::hkArrayBase();
template hkArrayBase<unsigned int>::hkArrayBase(hkFinishLoadedObjectFlag);


template hkArrayBase<hkcdStaticTree::Codec3Axis4>::hkArrayBase();
template hkArrayBase<hkcdStaticTree::Codec3Axis5>::hkArrayBase();
template hkArrayBase<hkcdDynamicTree::CodecRawUint>::hkArrayBase();
template hkArrayBase<hkcdDynamicTree::CodecRawUlong>::hkArrayBase();

template hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::hkArrayBase();



template hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::hkArrayBase();
template hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::hkArrayBase();
template hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::hkArrayBase();
template hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::hkArrayBase();
template hkArrayBase<hkcdStaticMeshTreeBase::Section>::hkArrayBase();



template hkArrayBase<hkPointerMap<int, int, hkContainerHeapAllocator>>::hkArrayBase();
template hkArrayBase<hkStringPtr>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<unsigned __int64>::hkArrayBase(unsigned __int64 *, int, int);
template hkArrayBase<unsigned __int64>::hkArrayBase();
template hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::hkBitFieldBase(int, hkBitFieldValue::Initialized);
template hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::hkBitFieldStorage(int, int);

template hkEnum<hkcdShapeDispatchType::ShapeDispatchTypeEnum, unsigned char>::hkEnum(hkcdShapeDispatchType::ShapeDispatchTypeEnum);
template hkEnum<hkcdShapeInfoCodecType::ShapeInfoCodecTypeEnum, unsigned char>::hkEnum(hkcdShapeInfoCodecType::ShapeInfoCodecTypeEnum);
template hkEnum<hkcdShapeType::ShapeTypeEnum, unsigned char>::hkEnum(hkcdShapeType::ShapeTypeEnum);


template hkFixedInplaceArray<unsigned short, 3>::hkFixedInplaceArray();
template hkFixedInplaceArray<int, 256>::hkFixedInplaceArray();
template hkFixedInplaceArray<int, 128>::hkFixedInplaceArray();
template hkFixedInplaceArray<unsigned int, 128>::hkFixedInplaceArray();
template hkFixedInplaceArray<hkcdStaticMeshTreeBase::Primitive, 128>::hkFixedInplaceArray();

template hkFixedInplaceArray<unsigned __int64, 128>::hkFixedInplaceArray();
template hkInplaceArray<char, 128, hkContainerTempAllocator>::hkInplaceArray(int);
template hkInplaceArray<unsigned int, 64, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<unsigned __int64, 64, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalArray<unsigned int>::hkLocalArray(int);

template hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::hkPointerMap();
template hkStringMap<unsigned int, hkContainerHeapAllocator>::hkStringMap();











template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin::SAHBin();
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin::SAHBin();
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask::SAHTask(unsigned int, int);
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask::SAHTask(unsigned __int64, int);
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin::Sorter::Sorter(int, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> const &);
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin::Sorter::Sorter(int, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> const &);

template hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>::~DefaultDynamicStorage();
template hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>::~DefaultDynamicStorage();
template hkcdTreeQueriesStacks::Dynamic<64, unsigned int>::~Dynamic();
template hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::~DynamicStorage();
template hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>::~DynamicStorage();
template hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>::~DynamicStorage();
template hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>::~DynamicStorage();
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::~Tree();
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::~Tree();
template hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::~Tree();
template hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::~Tree();
template hkArray<char, hkContainerTempAllocator>::~hkArray();
template hkArray<short, hkContainerTempAllocator>::~hkArray();


template hkArray<hkcdStaticTree::Codec3Axis4, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdStaticTree::Codec3Axis5, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdDynamicTree::CodecRawUlong, hkContainerHeapAllocator>::~hkArray();

template hkArray<hkcdStaticMeshTreeBase::Primitive, hkContainerHeapAllocator>::~hkArray();



template hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdStaticMeshTreeBase::Section, hkContainerHeapAllocator>::~hkArray();



template hkArray<unsigned __int64, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<char>::~hkArrayBase();
template hkArrayBase<short>::~hkArrayBase();


template hkArrayBase<hkcdStaticTree::Codec3Axis4>::~hkArrayBase();
template hkArrayBase<hkcdStaticTree::Codec3Axis5>::~hkArrayBase();
template hkArrayBase<hkcdDynamicTree::CodecRawUint>::~hkArrayBase();
template hkArrayBase<hkcdDynamicTree::CodecRawUlong>::~hkArrayBase();

template hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::~hkArrayBase();



template hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::~hkArrayBase();
template hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::~hkArrayBase();
template hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::~hkArrayBase();
template hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::~hkArrayBase();
template hkArrayBase<hkcdStaticMeshTreeBase::Section>::~hkArrayBase();



template hkArrayBase<hkPointerMap<int, int, hkContainerHeapAllocator>>::~hkArrayBase();
template hkArrayBase<unsigned __int64>::~hkArrayBase();
template hkInplaceArray<char, 128, hkContainerTempAllocator>::~hkInplaceArray();
template hkInplaceArray<unsigned int, 64, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<unsigned __int64, 64, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalArray<unsigned int>::~hkLocalArray();


template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin::~SAHBin();
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin::~SAHBin();
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask::~SAHTask();
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask::~SAHTask();
template void * hkStringMap<unsigned int, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void * hkStringMap<unsigned int, hkContainerHeapAllocator>::operator new(unsigned __int64, void *);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::operator delete(void *, unsigned __int64);
template void hkPointerMap<int, int, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkStringMap<unsigned int, hkContainerHeapAllocator>::operator delete(void *, void *);
template void hkStringMap<unsigned int, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin::operator delete(void *, unsigned __int64);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin::operator delete(void *, unsigned __int64);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask::operator delete(void *, unsigned __int64);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask::operator delete(void *, unsigned __int64);
template hkArray<unsigned int, hkContainerHeapAllocator> & hkArray<unsigned int, hkContainerHeapAllocator>::operator=(hkArray<unsigned int, hkContainerHeapAllocator> const &);
template hkArray<unsigned __int64, hkContainerHeapAllocator> & hkArray<unsigned __int64, hkContainerHeapAllocator>::operator=(hkArray<unsigned __int64, hkContainerHeapAllocator> const &);

template void hkEnum<hkcdShapeType::ShapeTypeEnum, unsigned char>::operator=(hkcdShapeType::ShapeTypeEnum);
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext & hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext::operator=(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &);

template char & hkArrayBase<char>::operator[](int);
template short & hkArrayBase<short>::operator[](int);
template unsigned short & hkArrayBase<unsigned short>::operator[](int);


template hkcdStaticTree::Codec3Axis4 & hkArrayBase<hkcdStaticTree::Codec3Axis4>::operator[](int);
template hkcdStaticTree::Codec3Axis4 const & hkArrayBase<hkcdStaticTree::Codec3Axis4>::operator[](int) const;
template hkcdStaticTree::Codec3Axis5 & hkArrayBase<hkcdStaticTree::Codec3Axis5>::operator[](int);
template hkcdDynamicTree::CodecRawUint & hkArrayBase<hkcdDynamicTree::CodecRawUint>::operator[](int);
template hkcdDynamicTree::CodecRawUlong & hkArrayBase<hkcdDynamicTree::CodecRawUlong>::operator[](int);

template hkcdStaticMeshTreeBase::Primitive & hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::operator[](int);
template hkcdStaticMeshTreeBase::Primitive const & hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::operator[](int) const;





template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin & hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::operator[](int);
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin & hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::operator[](int);
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask & hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::operator[](int);
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask & hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::operator[](int);
template hkcdStaticMeshTreeBase::Section & hkArrayBase<hkcdStaticMeshTreeBase::Section>::operator[](int);
template hkcdStaticMeshTreeBase::Section const & hkArrayBase<hkcdStaticMeshTreeBase::Section>::operator[](int) const;



template hkPointerMap<int, int, hkContainerHeapAllocator> & hkArrayBase<hkPointerMap<int, int, hkContainerHeapAllocator>>::operator[](int);
template hkStringPtr const & hkArrayBase<hkStringPtr>::operator[](int) const;
template unsigned __int64 & hkArrayBase<unsigned __int64>::operator[](int);
template unsigned short & hkFixedInplaceArray<unsigned short, 3>::operator[](int);
template int & hkFixedInplaceArray<int, 128>::operator[](int);
template unsigned int & hkFixedInplaceArray<unsigned int, 128>::operator[](int);
template hkcdStaticMeshTreeBase::Primitive & hkFixedInplaceArray<hkcdStaticMeshTreeBase::Primitive, 128>::operator[](int);

template unsigned __int64 & hkFixedInplaceArray<unsigned __int64, 128>::operator[](int);

template struct EmitConversion<hkEnum<hkcdShapeType::ShapeTypeEnum, unsigned char>, hkcdShapeType::ShapeTypeEnum>;
template hkcdDynamicTree::CodecRawUint const * hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext::operator->() const;




template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin::Sorter::operator()(unsigned int, unsigned int) const;
template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin::Sorter::operator()(unsigned __int64, unsigned __int64) const;
template void * hkStringMap<unsigned int, hkContainerHeapAllocator>::operator new[](unsigned __int64, void *);
template void hkStringMap<unsigned int, hkContainerHeapAllocator>::operator delete[](void *, void *);
template unsigned __int64 hkPointerMapCast<unsigned __int64, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<unsigned __int64, unsigned __int64>::StoreCast(unsigned __int64);
template void hkArrayBase<unsigned int>::_append(hkMemoryAllocator &, unsigned int const *, int);
template void hkArrayBase<hkVector4f>::_append(hkMemoryAllocator &, hkVector4f const *, int);
template void hkArrayBase<unsigned __int64>::_append(hkMemoryAllocator &, unsigned __int64 const *, int);
template void hkArrayBase<char>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<short>::_clearAndDeallocate(hkMemoryAllocator &);


template void hkArrayBase<hkcdStaticTree::Codec3Axis4>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdStaticTree::Codec3Axis5>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdDynamicTree::CodecRawUint>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdDynamicTree::CodecRawUlong>::_clearAndDeallocate(hkMemoryAllocator &);

template void hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::_clearAndDeallocate(hkMemoryAllocator &);



template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdStaticMeshTreeBase::Section>::_clearAndDeallocate(hkMemoryAllocator &);



template void hkArrayBase<unsigned __int64>::_clearAndDeallocate(hkMemoryAllocator &);
template hkcdDynamicTree::CodecRawUint * hkArrayBase<hkcdDynamicTree::CodecRawUint>::_expandBy(hkMemoryAllocator &, int);
template hkcdDynamicTree::CodecRawUlong * hkArrayBase<hkcdDynamicTree::CodecRawUlong>::_expandBy(hkMemoryAllocator &, int);
template unsigned __int64 * hkArrayBase<unsigned __int64>::_expandBy(hkMemoryAllocator &, int);
template unsigned int & hkArrayBase<unsigned int>::_expandOne(hkMemoryAllocator &);
template hkcdStaticMeshTreeBase::Primitive & hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::_expandOne(hkMemoryAllocator &);


template unsigned __int64 & hkArrayBase<unsigned __int64>::_expandOne(hkMemoryAllocator &);











template void hkArrayBase<hkStringPtr>::_pushBack(hkMemoryAllocator &, hkStringPtr const &);

template hkResult hkArrayBase<char>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<unsigned char>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<unsigned short>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<int>::_reserve(hkMemoryAllocator &, int);


template hkResult hkArrayBase<hkcdStaticTree::Codec3Axis4>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdStaticTree::Codec3Axis5>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdDynamicTree::CodecRawUint>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdDynamicTree::CodecRawUlong>::_reserve(hkMemoryAllocator &, int);

template hkResult hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::_reserve(hkMemoryAllocator &, int);

template hkResult hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdStaticMeshTreeBase::Section>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkPointerMap<int, int, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkStringPtr>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkVector4f>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<unsigned __int64>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdDynamicTree::CodecRawUint>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdDynamicTree::CodecRawUlong>::_reserveExactly(hkMemoryAllocator &, int);






template void hkArrayBase<char>::_setSize(hkMemoryAllocator &, int);

template void hkArrayBase<unsigned short>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<int>::_setSize(hkMemoryAllocator &, int);



template void hkArrayBase<hkcdStaticTree::Codec3Axis4>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkcdStaticTree::Codec3Axis5>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::_setSize(hkMemoryAllocator &, int);

template void hkArrayBase<hkVector4f>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<unsigned __int64>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<unsigned __int64>::_setSize(hkMemoryAllocator &, int, unsigned __int64 const &);
template hkResult hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::_trySetSize(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::_trySetSize(hkMemoryAllocator &, int);
template unsigned int hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::allocateNode();
template unsigned __int64 hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>::allocateNode();
template void hkArray<unsigned int, hkContainerHeapAllocator>::append(unsigned int const *, int);
template void hkArray<hkVector4f, hkContainerHeapAllocator>::append(hkVector4f const *, int);
template void hkArray<unsigned __int64, hkContainerHeapAllocator>::append(unsigned __int64 const *, int);
template void hkFixedInplaceArray<hkcdStaticMeshTreeBase::Primitive, 128>::append(hkcdStaticMeshTreeBase::Primitive const *, int);
template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::assignAll(int);
template char const * hkArrayBase<char>::begin() const;
template unsigned short const * hkArrayBase<unsigned short>::begin() const;
template unsigned int const * hkArrayBase<unsigned int>::begin() const;
template hkcdDynamicTree::CodecRawUint * hkArrayBase<hkcdDynamicTree::CodecRawUint>::begin();
template hkcdDynamicTree::CodecRawUint const * hkArrayBase<hkcdDynamicTree::CodecRawUint>::begin() const;
template hkcdDynamicTree::CodecRawUlong * hkArrayBase<hkcdDynamicTree::CodecRawUlong>::begin();
template hkcdDynamicTree::CodecRawUlong const * hkArrayBase<hkcdDynamicTree::CodecRawUlong>::begin() const;

template hkcdStaticMeshTreeBase::Primitive * hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::begin();
template hkcdStaticMeshTreeBase::Primitive const * hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::begin() const;

template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin * hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::begin();
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin * hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::begin();
template hkcdStaticMeshTreeBase::Section * hkArrayBase<hkcdStaticMeshTreeBase::Section>::begin();

template hkVector4f * hkArrayBase<hkVector4f>::begin();
template unsigned __int64 * hkArrayBase<unsigned __int64>::begin();
template unsigned __int64 const * hkArrayBase<unsigned __int64>::begin() const;
template int * hkFixedInplaceArray<int, 128>::begin();
template unsigned int * hkFixedInplaceArray<unsigned int, 128>::begin();
template void hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>::clear();
template void hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>::clear();
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::clear();
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::clear();
template void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::clear();
template void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::clear();
template void hkArrayBase<char>::clear();
template void hkArrayBase<short>::clear();


template void hkArrayBase<hkcdStaticTree::Codec3Axis4>::clear();
template void hkArrayBase<hkcdStaticTree::Codec3Axis5>::clear();
template void hkArrayBase<hkcdDynamicTree::CodecRawUint>::clear();
template void hkArrayBase<hkcdDynamicTree::CodecRawUlong>::clear();

template void hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::clear();



template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::clear();
template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::clear();
template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::clear();
template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::clear();
template void hkArrayBase<hkcdStaticMeshTreeBase::Section>::clear();



template void hkArrayBase<unsigned __int64>::clear();
template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::clear(int);
template void hkFixedInplaceArray<hkcdStaticMeshTreeBase::Primitive, 128>::clear();
template void hkStringMap<unsigned int, hkContainerHeapAllocator>::clear();
template void hkArray<char, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<short, hkContainerTempAllocator>::clearAndDeallocate();


template void hkArray<hkcdStaticTree::Codec3Axis4, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdStaticTree::Codec3Axis5, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdDynamicTree::CodecRawUlong, hkContainerHeapAllocator>::clearAndDeallocate();

template void hkArray<hkcdStaticMeshTreeBase::Primitive, hkContainerHeapAllocator>::clearAndDeallocate();



template void hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdStaticMeshTreeBase::Section, hkContainerHeapAllocator>::clearAndDeallocate();



template void hkArray<unsigned __int64, hkContainerHeapAllocator>::clearAndDeallocate();





template hkArrayBase<unsigned int> & hkArrayBase<unsigned int>::copyFromArray(hkMemoryAllocator &, hkArrayBase<unsigned int> const &, hkTrait::TraitBool<1>);
template hkArrayBase<unsigned __int64> & hkArrayBase<unsigned __int64>::copyFromArray(hkMemoryAllocator &, hkArrayBase<unsigned __int64> const &, hkTrait::TraitBool<1>);
template int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::countLeaves(unsigned __int64) const;

template unsigned int hkMapOperations<unsigned __int64>::equal(unsigned __int64, unsigned __int64);

template void hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::exchange(hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint> &);
template void hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>::exchange(hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong> &);
template hkcdDynamicTree::CodecRawUint * hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::expandBy(int);
template hkcdDynamicTree::CodecRawUlong * hkArray<hkcdDynamicTree::CodecRawUlong, hkContainerHeapAllocator>::expandBy(int);
template unsigned __int64 * hkArray<unsigned __int64, hkContainerHeapAllocator>::expandBy(int);
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask * hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::expandByUnchecked(int);
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask * hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::expandByUnchecked(int);
template unsigned int & hkArray<unsigned int, hkContainerHeapAllocator>::expandOne();
template hkcdStaticMeshTreeBase::Primitive & hkArray<hkcdStaticMeshTreeBase::Primitive, hkContainerHeapAllocator>::expandOne();


template unsigned __int64 & hkArray<unsigned __int64, hkContainerHeapAllocator>::expandOne();
template unsigned short & hkFixedInplaceArray<unsigned short, 3>::expandOne();
template int & hkFixedInplaceArray<int, 256>::expandOne();
template hkcdStaticMeshTreeBase::Primitive & hkFixedInplaceArray<hkcdStaticMeshTreeBase::Primitive, 128>::expandOne();
template unsigned __int64 & hkFixedInplaceArray<unsigned __int64, 128>::expandOne();

template Dummy * hkPointerMap<int, int, hkContainerHeapAllocator>::findKey(int) const;
template Dummy * hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::findKey(unsigned __int64) const;
template Dummy * hkStringMap<unsigned int, hkContainerHeapAllocator>::findKey(char const *) const;
template Dummy * hkStringMap<unsigned int, hkContainerHeapAllocator>::findOrInsertKey(char const *, unsigned int);


template void hkcdDynamicTree::CodecRaw<unsigned int>::getAabb(hkAabb &) const;
template void hkcdDynamicTree::CodecRaw<unsigned __int64>::getAabb(hkAabb &) const;
template int hkArrayBase<char>::getCapacity() const;
template int hkArrayBase<short>::getCapacity() const;


template int hkArrayBase<hkcdStaticTree::Codec3Axis4>::getCapacity() const;
template int hkArrayBase<hkcdStaticTree::Codec3Axis5>::getCapacity() const;
template int hkArrayBase<hkcdDynamicTree::CodecRawUint>::getCapacity() const;
template int hkArrayBase<hkcdDynamicTree::CodecRawUlong>::getCapacity() const;

template int hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::getCapacity() const;



template int hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::getCapacity() const;
template int hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::getCapacity() const;
template int hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::getCapacity() const;
template int hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::getCapacity() const;
template int hkArrayBase<hkcdStaticMeshTreeBase::Section>::getCapacity() const;



template int hkArrayBase<hkPointerMap<int, int, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<unsigned __int64>::getCapacity() const;
template int hkStringMap<unsigned int, hkContainerHeapAllocator>::getCapacity() const;
template unsigned int hkcdDynamicTree::CodecRaw<unsigned int>::getChild(int) const;
template unsigned __int64 hkcdDynamicTree::CodecRaw<unsigned __int64>::getChild(int) const;
template int hkcdStaticMeshTreeBase::PrimitiveDataRunBase<unsigned int>::getCount() const;
template struct Emit<unsigned int (hkcdStaticMeshTreeBase::Section::DataRuns::*)() const, &hkcdStaticMeshTreeBase::Section::DataRuns::getCount>;
template struct Emit<unsigned int (hkcdStaticMeshTreeBase::Section::Primitives::*)() const, &hkcdStaticMeshTreeBase::Section::Primitives::getCount>;

template unsigned int hkcdDynamicTree::CodecRaw<unsigned int>::getData() const;
template unsigned __int64 hkcdDynamicTree::CodecRaw<unsigned __int64>::getData() const;
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getDomain(hkAabb &) const;
template void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::getDomain(hkAabb &) const;
template struct Emit<unsigned int (hkcdStaticMeshTreeBase::Section::DataRuns::*)() const, &hkcdStaticMeshTreeBase::Section::DataRuns::getFirst>;
template struct Emit<unsigned int (hkcdStaticMeshTreeBase::Section::Primitives::*)() const, &hkcdStaticMeshTreeBase::Section::Primitives::getFirst>;

template struct Emit<unsigned int (hkcdStaticMeshTreeBase::Section::SharedVertices::*)() const, &hkcdStaticMeshTreeBase::Section::SharedVertices::getFirstLocal>;
template struct Emit<unsigned int (hkcdStaticMeshTreeBase::Section::SharedVertices::*)() const, &hkcdStaticMeshTreeBase::Section::SharedVertices::getFirstShared>;
template int hkcdStaticMeshTreeBase::PrimitiveDataRunBase<unsigned int>::getIndex() const;
template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::getIndex(hkcdDynamicTree::CodecRawUint const *) const;
template unsigned __int64 hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getIndex(hkcdDynamicTree::CodecRawUlong const *) const;
template Dummy * hkStringMap<unsigned int, hkContainerHeapAllocator>::getIterator() const;
template char const * hkStringMap<unsigned int, hkContainerHeapAllocator>::getKey(Dummy *) const;

template int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getLevel(unsigned __int64) const;
template Dummy * hkStringMap<unsigned int, hkContainerHeapAllocator>::getNext(Dummy *) const;

template hkcdStaticTree::Codec3Axis4 * hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>::getNode(int);
template hkcdStaticTree::Codec3Axis4 const * hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>::getNode(int, bool) const;
template hkcdStaticTree::Codec3Axis5 * hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>::getNode(int);
template hkcdDynamicTree::CodecRawUint * hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::getNode(unsigned int);
template hkcdDynamicTree::CodecRawUint const * hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::getNode(unsigned int, bool) const;
template hkcdDynamicTree::CodecRawUlong * hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getNode(unsigned __int64);
template hkcdDynamicTree::CodecRawUlong const * hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getNode(unsigned __int64, bool) const;
template int hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::getNodeCapacity() const;
template int hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>::getNodeCapacity() const;
template int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::getNodeCapacity() const;
template int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getNodeCapacity() const;
template hkcdDynamicTree::CodecRawUint * hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::getNodesBuffer();
template hkcdDynamicTree::CodecRawUint const * hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::getNodesBuffer() const;
template hkcdDynamicTree::CodecRawUlong * hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>::getNodesBuffer();
template hkcdDynamicTree::CodecRawUlong const * hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>::getNodesBuffer() const;
template int hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>::getNumNodes() const;
template int hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>::getNumNodes() const;
template struct Emit<int (hkcdStaticMeshTreeBase::Primitive::*)() const, &hkcdStaticMeshTreeBase::Primitive::getNumTriangles>;
template unsigned int hkStringMap<unsigned int, hkContainerHeapAllocator>::getOrInsert(char const *, unsigned int);
template unsigned int hkcdDynamicTree::CodecRaw<unsigned int>::getParent() const;
template unsigned __int64 hkcdDynamicTree::CodecRaw<unsigned __int64>::getParent() const;

template struct Emit<unsigned int (hkcdStaticMeshTreeBase::ExpandedPrimitiveKey::*)() const, &hkcdStaticMeshTreeBase::ExpandedPrimitiveKey::getPrimitiveKey>;

template unsigned __int64 hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getRoot() const;
template int hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::getRoot() const;
template int hkcdTreeQueriesStacks::Dynamic<64, unsigned int>::getSize() const;
template int hkArrayBase<short>::getSize() const;
template int hkArrayBase<unsigned short>::getSize() const;
template int hkArrayBase<unsigned int>::getSize() const;

template int hkArrayBase<hkcdStaticTree::Codec3Axis4>::getSize() const;
template int hkArrayBase<hkcdStaticTree::Codec3Axis5>::getSize() const;
template int hkArrayBase<hkcdDynamicTree::CodecRawUint>::getSize() const;
template int hkArrayBase<hkcdDynamicTree::CodecRawUlong>::getSize() const;

template int hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::getSize() const;


template int hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::getSize() const;
template int hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::getSize() const;
template int hkArrayBase<hkcdStaticMeshTreeBase::Section>::getSize() const;



template int hkArrayBase<unsigned __int64>::getSize() const;
template int hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::getSize() const;
template int hkFixedInplaceArray<unsigned short, 3>::getSize() const;
template int hkFixedInplaceArray<int, 256>::getSize() const;
template int hkFixedInplaceArray<int, 128>::getSize() const;

template int hkFixedInplaceArray<unsigned __int64, 128>::getSize() const;
template int hkStringMap<unsigned int, hkContainerHeapAllocator>::getSize() const;
template struct Emit<hkcdStaticMeshTreeBase::Primitive::Type (hkcdStaticMeshTreeBase::Primitive::*)() const, &hkcdStaticMeshTreeBase::Primitive::getType>;
template struct Emit<hkcdStaticMeshTreeBase::Primitive::Type (*)(int, int, int, int), &hkcdStaticMeshTreeBase::Primitive::getType>;
template unsigned int const & hkcdStaticMeshTreeBase::PrimitiveDataRunBase<unsigned int>::getValue() const;
template int hkPointerMap<int, int, hkContainerHeapAllocator>::getValue(Dummy *) const;
template unsigned __int64 hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::getValue(Dummy *) const;
template unsigned int hkStringMap<unsigned int, hkContainerHeapAllocator>::getValue(Dummy *) const;
template unsigned int hkStringMap<unsigned int, hkContainerHeapAllocator>::getWithDefault(char const *, unsigned int) const;
template hkBool hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::hasKey(unsigned __int64) const;
template hkBool hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::hasKey(unsigned __int64) const;
template hkBool hkPointerMap<int, int, hkContainerHeapAllocator>::hasKey(int) const;
template hkBool hkStringMap<unsigned int, hkContainerHeapAllocator>::hasKey(char const *) const;
template unsigned int hkMapOperations<unsigned __int64>::hash(unsigned __int64, unsigned int);
template struct Emit<unsigned int (*)(unsigned int), &hkNextPowerOf2>;
template void hkcdDynamicTree::CodecRaw<unsigned int>::include(hkAabb const &);
template void hkcdDynamicTree::CodecRaw<unsigned __int64>::include(hkAabb const &);

template int hkFixedInplaceArray<int, 256>::indexOf(int const &) const;
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask::init(unsigned int, int);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask::init(unsigned __int64, int);

template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::initializeRootContext(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext &, bool) const;
template unsigned int hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::insert(unsigned __int64, unsigned __int64);
template void hkStringMap<unsigned int, hkContainerHeapAllocator>::insert(char const *, unsigned int);
template int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::internalIndex(unsigned int, unsigned int) const;
template int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::internalIndex(unsigned __int64, unsigned __int64) const;
template void hkMapOperations<unsigned __int64>::invalidate(unsigned __int64 &);
template bool hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::isEmpty() const;
template bool hkFixedInplaceArray<int, 256>::isFull() const;
template unsigned int hkcdDynamicTree::CodecRaw<unsigned int>::isInternal() const;
template unsigned int hkcdDynamicTree::CodecRaw<unsigned __int64>::isInternal() const;
template hkBool hkStringMap<unsigned int, hkContainerHeapAllocator>::isOk() const;
template hkBool hkStringMap<unsigned int, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkcdDynamicTree::CodecRaw<unsigned int>::merge(hkAabb const &, hkAabb const &);
template void hkcdDynamicTree::CodecRaw<unsigned __int64>::merge(hkAabb const &, hkAabb const &);
template void hkStringMap<unsigned int, hkContainerHeapAllocator>::merge(hkStringMap<unsigned int, hkContainerHeapAllocator> const &);
template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::nextLeftNode(unsigned int, unsigned int) const;
template unsigned __int64 hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::nextLeftNode(unsigned __int64, unsigned __int64) const;
template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::nextRightNode(unsigned int, unsigned int) const;
template unsigned __int64 hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::nextRightNode(unsigned __int64, unsigned __int64) const;

template void hkArray<unsigned short, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
template void hkArray<unsigned int, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
template void hkArray<hkcdStaticTree::Codec3Axis4, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
template void hkArray<hkcdStaticTree::Codec3Axis5, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
template void hkArray<hkcdStaticMeshTreeBase::Primitive, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);

template void hkArray<hkStringPtr, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
template void hkArray<unsigned __int64, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
template unsigned int const & hkcdTreeQueriesStacks::Dynamic<64, unsigned int>::pop();
template void hkArrayBase<unsigned int>::popBack(int);

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::popBack(int);
template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::popBack(int);

template void hkArrayBase<unsigned __int64>::popBack(int);
template unsigned int & hkcdTreeQueriesStacks::Dynamic<64, unsigned int>::push();
template void hkArray<unsigned short, hkContainerHeapAllocator>::pushBack(unsigned short const &);
template void hkArray<unsigned int, hkContainerHeapAllocator>::pushBack(unsigned int const &);

template void hkArray<hkStringPtr, hkContainerHeapAllocator>::pushBack(hkStringPtr const &);
template void hkArray<unsigned __int64, hkContainerHeapAllocator>::pushBack(unsigned __int64 const &);
template void hkFixedInplaceArray<unsigned short, 3>::pushBack(unsigned short const &);
template void hkFixedInplaceArray<int, 256>::pushBack(int const &);
template void hkFixedInplaceArray<hkcdStaticMeshTreeBase::Primitive, 128>::pushBack(hkcdStaticMeshTreeBase::Primitive const &);
template void hkFixedInplaceArray<unsigned __int64, 128>::pushBack(unsigned __int64 const &);
template void hkArrayBase<unsigned int>::pushBackUnchecked(unsigned int const &);

template void hkArrayBase<unsigned __int64>::pushBackUnchecked(unsigned __int64 const &);
template hkResult hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::rebuildSAH(int, int, int);
template hkResult hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::rebuildSAH(int, int, int);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::refitUpdate(unsigned __int64, hkAabb const &);
template void hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::releaseAll();
template void hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>::releaseAll();
template void hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::releaseNode(unsigned int);
template void hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>::releaseNode(unsigned __int64);
template hkResult hkStringMap<unsigned int, hkContainerHeapAllocator>::remove(char const *);
template void hkStringMap<unsigned int, hkContainerHeapAllocator>::remove(Dummy *);
template void hkArrayBase<unsigned int>::removeAt(int);
template void hkArrayBase<unsigned __int64>::removeAt(int);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::replaceChild(unsigned int, unsigned int, unsigned int);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::replaceChild(unsigned __int64, unsigned __int64, unsigned __int64);
template hkResult hkArray<unsigned short, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkcdDynamicTree::CodecRawUlong, hkContainerHeapAllocator>::reserve(int);

template hkResult hkArray<hkcdStaticMeshTreeBase::Primitive, hkContainerHeapAllocator>::reserve(int);

template hkResult hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkStringPtr, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<unsigned __int64, hkContainerHeapAllocator>::reserve(int);
template void hkPointerMap<int, int, hkContainerHeapAllocator>::reserve(int);
template void hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::reserve(int);
template void hkStringMap<unsigned int, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::reserveExactly(int);
template hkResult hkArray<hkcdDynamicTree::CodecRawUlong, hkContainerHeapAllocator>::reserveExactly(int);
template hkResult hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::reserveLeaves(int);
template hkResult hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>::reserveLeaves(int);
template hkResult hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::reserveNodes(int);
template hkResult hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>::reserveNodes(int);
template void hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>::reserveNodes(int);
template void hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>::reserveNodes(int);
template void hkStringMap<unsigned int, hkContainerHeapAllocator>::reset();
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin::reset();
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin::reset();
template unsigned __int64 hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::rotateLeft(unsigned __int64);
template unsigned __int64 hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::rotateRight(unsigned __int64);


template void hkcdDynamicTree::CodecRaw<unsigned int>::setAabb(hkAabb const &);
template void hkcdDynamicTree::CodecRaw<unsigned __int64>::setAabb(hkAabb const &);
template void hkcdDynamicTree::CodecRaw<unsigned int>::setChild(int, unsigned int);
template void hkcdDynamicTree::CodecRaw<unsigned __int64>::setChild(int, unsigned __int64);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::setContextFromSlot(unsigned int const &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext &, bool) const;
template void hkcdStaticMeshTreeBase::PrimitiveDataRunBase<unsigned int>::setCount(int);
template struct Emit<void (hkcdStaticMeshTreeBase::Section::DataRuns::*)(unsigned int), &hkcdStaticMeshTreeBase::Section::DataRuns::setCount>;
template struct Emit<void (hkcdStaticMeshTreeBase::Section::Primitives::*)(unsigned int), &hkcdStaticMeshTreeBase::Section::Primitives::setCount>;
template struct Emit<void (hkcdStaticMeshTreeBase::Section::DataRuns::*)(unsigned int), &hkcdStaticMeshTreeBase::Section::DataRuns::setFirst>;
template struct Emit<void (hkcdStaticMeshTreeBase::Section::Primitives::*)(unsigned int), &hkcdStaticMeshTreeBase::Section::Primitives::setFirst>;
template struct Emit<void (hkcdStaticMeshTreeBase::Section::SharedVertices::*)(unsigned int), &hkcdStaticMeshTreeBase::Section::SharedVertices::setFirstLocal>;
template struct Emit<void (hkcdStaticMeshTreeBase::Section::SharedVertices::*)(unsigned int), &hkcdStaticMeshTreeBase::Section::SharedVertices::setFirstShared>;
template void hkcdStaticMeshTreeBase::PrimitiveDataRunBase<unsigned int>::setIndex(int);
template void hkcdDynamicTree::CodecRaw<unsigned int>::setParent(unsigned int);
template void hkcdDynamicTree::CodecRaw<unsigned __int64>::setParent(unsigned __int64);
template struct Emit<void (hkcdStaticMeshTreeBase::ExpandedPrimitiveKey::*)(unsigned int), &hkcdStaticMeshTreeBase::ExpandedPrimitiveKey::setPrimitiveKey>;
template void hkArray<char, hkContainerTempAllocator>::setSize(int);
template void hkArray<unsigned char, hkContainerHeapAllocator>::setSize(int, unsigned char const &);
template void hkArray<unsigned short, hkContainerHeapAllocator>::setSize(int);
template void hkArray<int, hkContainerHeapAllocator>::setSize(int);
template void hkArray<unsigned int, hkContainerHeapAllocator>::setSize(int, unsigned int const &);


template void hkArray<hkcdStaticTree::Codec3Axis4, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkcdStaticTree::Codec3Axis5, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkcdStaticMeshTreeBase::Primitive, hkContainerHeapAllocator>::setSize(int);

template void hkArray<hkVector4f, hkContainerHeapAllocator>::setSize(int);
template void hkArray<unsigned __int64, hkContainerHeapAllocator>::setSize(int);
template void hkArray<unsigned __int64, hkContainerHeapAllocator>::setSize(int, unsigned __int64 const &);
template void hkFixedInplaceArray<int, 128>::setSize(int);
template void hkFixedInplaceArray<unsigned int, 128>::setSize(int);

template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::setSlotFromContext(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &, unsigned int &) const;
template void hkcdStaticMeshTreeBase::PrimitiveDataRunBase<unsigned int>::setValue(unsigned int const &);
template void hkStringMap<unsigned int, hkContainerHeapAllocator>::setValue(Dummy *, unsigned int);
template hkSimdFloat32 hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::surfaceArea(unsigned __int64) const;
template void hkArray<unsigned int, hkContainerHeapAllocator>::swap(hkArray<unsigned int, hkContainerHeapAllocator> &);
template void hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::swap(hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator> &);
template void hkArray<hkcdDynamicTree::CodecRawUlong, hkContainerHeapAllocator>::swap(hkArray<hkcdDynamicTree::CodecRawUlong, hkContainerHeapAllocator> &);
template void hkArray<unsigned __int64, hkContainerHeapAllocator>::swap(hkArray<unsigned __int64, hkContainerHeapAllocator> &);
template void hkStringMap<unsigned int, hkContainerHeapAllocator>::swap(hkStringMap<unsigned int, hkContainerHeapAllocator> &);

template unsigned int hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::tryAllocateNode(hkResult &);
template unsigned __int64 hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>::tryAllocateNode(hkResult &);
template hkResult hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin, hkContainerHeapAllocator>::trySetSize(int);
template hkResult hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin, hkContainerHeapAllocator>::trySetSize(int);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::updateAabbFromChildren(unsigned int);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::updateAabbFromChildren(unsigned __int64);

template hkBool hkLocalArray<unsigned int>::wasReallocated() const;


// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkcdStaticMeshTreeBase::BuildConfig(); }
void EmitCall2(void *p) { ::new (p) hkcdStaticMeshTreeBase::CodecParameters(); }
void EmitCall3(void *p, unsigned int a0) { ::new (p) hkcdStaticMeshTreeBase::ExpandedPrimitiveKey(a0); }
void EmitCall4(hkGeometryUtils::IVertices *p) { p->hkGeometryUtils::IVertices::~IVertices(); }
void EmitCall5(const hkGeometryUtils::IVertices *p, int a0, int a1) { p->hkGeometryUtils::IVertices::isWeldingAllowed(a0, a1); }
#pragma inline_depth()
