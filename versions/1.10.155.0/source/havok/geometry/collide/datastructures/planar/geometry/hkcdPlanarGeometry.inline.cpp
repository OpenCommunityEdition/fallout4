// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdPlanarGeometry;
class __declspec(dllexport) hkVector4d;
namespace hkcdPlanarGeometryPrimitives { struct __declspec(dllexport) Plane; }
class __declspec(dllexport) hkcdPlanarGeometryPolygonCollection;
class __declspec(dllexport) hkVector4dComparison;
class __declspec(dllexport) hkIntVector;
class __declspec(dllexport) hkcdPlanarGeometryPlanesCollection;
class __declspec(dllexport) hkInt64Vector4;
class __declspec(dllexport) hkSimdDouble64;
class __declspec(dllexport) hkTransformd;
class __declspec(dllexport) hkInt128Vector4;

#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/largeint/hkint128vector4.h"
#include "havok/common/base/math/largeint/hkint64vector4.h"
#include "havok/common/base/math/largeint/hksimdint.h"
#include "havok/common/base/math/largeint/sse/hksseint64vector4.inl"
#include "havok/common/base/math/largeint/sse/hkssesimdint128.inl"
#include "havok/common/base/math/matrix/hktransformd.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/math/vector/hkvector4dcomparison.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/utils/finduniquepositionsutil/hkfinduniquepositionsutil.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h"
#include "havok/geometry/collide/datastructures/planar/predicates/hkcdplanargeometrypredicates.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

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
__m128d (*phkMath_twoFabs)(const __m128d &) = &hkMath::twoFabs;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
void (*phkSimdInt128Impl_shlHelper_64_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<64, 1>;
void (*phkSimdInt128Impl_shlHelper_32_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<32, 1>;
void (*phkSimdInt128Impl_shlHelper_16_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<16, 1>;
void (*phkSimdInt128Impl_shlHelper_8_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<8, 1>;
void (*phkSimdInt128Impl_shlHelper_4_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<4, 1>;
void (*phkSimdInt128Impl_shlHelper_2_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<2, 1>;
void (*phkSimdInt128Impl_shlHelper_1_0)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<1, 0>;
void (*phkSimdInt128Impl_shrHelper_64_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<64, 1>;
void (*phkSimdInt128Impl_shrHelper_32_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<32, 1>;
void (*phkSimdInt128Impl_shrHelper_16_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<16, 1>;
void (*phkSimdInt128Impl_shrHelper_8_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<8, 1>;
void (*phkSimdInt128Impl_shrHelper_4_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<4, 1>;
void (*phkSimdInt128Impl_shrHelper_2_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<2, 1>;
void (*phkSimdInt128Impl_shrHelper_1_0)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<1, 0>;
__int64 (*phkMath_abs___int64)(__int64) = &hkMath::abs<__int64>;
bool (*phkcdPlanarGeometryPrimitives_coplanarPlaneIds)(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>) = &hkcdPlanarGeometryPrimitives::coplanarPlaneIds;
bool (*phkcdPlanarGeometryPrimitives_sameOrientationPlaneIds)(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>) = &hkcdPlanarGeometryPrimitives::sameOrientationPlaneIds;
unsigned int (*phkMath_max2_unsigned_int_unsigned___int64)(unsigned int, unsigned __int64) = &hkMath::max2<unsigned int, unsigned __int64>;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> * hkMemoryAllocator::_bufAlloc<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>(int &);
template void hkArray<hkVector4d, hkContainerHeapAllocator>::append<hkVector4d>(hkArrayBase<hkVector4d> const &);
template void hkArrayUtil::construct<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>(hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkVector4d>(hkVector4d *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdPlanarGeometryPredicates::Orientation>(hkcdPlanarGeometryPredicates::Orientation *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkVector4d>(hkVector4d *, int, hkVector4d const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkcdPlanarGeometryPrimitives::Plane>(hkcdPlanarGeometryPrimitives::Plane *, int, hkcdPlanarGeometryPrimitives::Plane const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkIntVector>(hkIntVector *, int, hkIntVector const &, hkTrait::TraitBool<0>);
template struct Emit<int (*)(unsigned __int64), &hkMath::countLeadingZeros<unsigned __int64>>;
template void hkArrayUtil::destruct<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>(hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkFindUniquePositionsUtil::Entry>(hkFindUniquePositionsUtil::Entry *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkIntVector>(hkIntVector *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkVector4d>(hkVector4d *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdPlanarGeometryPredicates::Orientation>(hkcdPlanarGeometryPredicates::Orientation *, int, hkTrait::TraitBool<0>);
template struct Emit<const hkSimdInt<256> (hkInt128Vector4::*)(const hkInt128Vector4 &), &hkInt128Vector4::dot<3>>;
template struct Emit<const hkSimdInt<256> (hkInt128Vector4::*)(const hkInt64Vector4 &), &hkInt128Vector4::dot<3>>;
template struct Emit<const hkVector4dComparison (hkSimdInt<128>::*)() const, &hkSimdInt<128>::equalZero<class hkVector4dComparison>>;
template struct Emit<const hkVector4fComparison (hkSimdInt<128>::*)() const, &hkSimdInt<128>::equalZero<class hkVector4fComparison>>;
template struct Emit<__int64 (hkInt64Vector4::*)() const, &hkInt64Vector4::getComponent<1>>;
template struct Emit<__int64 (hkInt64Vector4::*)() const, &hkInt64Vector4::getComponent<2>>;
template struct Emit<__int64 (hkInt64Vector4::*)() const, &hkInt64Vector4::getComponent<0>>;
template __int64 hkSimdInt<128>::getDoubleWord<1>() const;
template __int64 hkSimdInt<128>::getDoubleWord<0>() const;
template int hkSimdInt<128>::getWord<0>() const;
template hkcdPlanarGeometryPrimitives::Plane const * hkAddByteOffsetConst<hkcdPlanarGeometryPrimitives::Plane>(hkcdPlanarGeometryPrimitives::Plane const *, __int64);
template hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> * hkAllocateStack<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>(int, char const *);
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> * hkAllocateStack<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>(int, char const *);
template hkcdPlanarGeometryPredicates::Orientation * hkAllocateStack<hkcdPlanarGeometryPredicates::Orientation>(int, char const *);
template void hkDeallocateStack<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>(hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> *, int);
template void hkDeallocateStack<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *, int);
template void hkDeallocateStack<hkcdPlanarGeometryPredicates::Orientation>(hkcdPlanarGeometryPredicates::Orientation *, int);
template struct Emit<const hkVector4fComparison (hkVector4fComparison::*)() const, &hkVector4fComparison::horizontalAnd<4>>;
template struct Emit<int (hkIntVector::*)() const, &hkIntVector::horizontalXorS32<4>>;
template struct Emit<const hkVector4dComparison (hkSimdInt<128>::*)() const, &hkSimdInt<128>::lessZero<class hkVector4dComparison>>;
template struct Emit<const hkVector4fComparison (hkSimdInt<128>::*)() const, &hkSimdInt<128>::lessZero<class hkVector4fComparison>>;
template struct Emit<const hkVector4fComparison (hkInt64Vector4::*)() const, &hkInt64Vector4::lessZero<class hkVector4fComparison>>;
template void hkSimdDouble64::load<1, (hkMathIoMode)2>(double const *);
template void hkVector4d::load<4, (hkMathIoMode)1>(double const *);
template void hkInt64Vector4::load<4, (hkMathIoMode)2>(unsigned __int64 const *);
template int hkAlgorithm::removeDuplicatesFromSortedList<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *__restrict, int);
template int hkAlgorithm::removeDuplicatesFromSortedList<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkAlgorithm::eq<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>>(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *__restrict, int, hkAlgorithm::eq<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>);
template void hkVector4dComparison::set<0>();
template void hkIntVector::setComponent<2>(int);
template void hkIntVector::setComponent<3>(int);
template void hkSimdDouble64::setDiv<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)0>(hkSimdDouble64 const &, hkSimdDouble64 const &);
template struct Emit<void (hkInt128Vector4::*)(const hkInt128Vector4 &, const hkVector4fComparison &), &hkInt128Vector4::setFlipSign<3>>;
template struct Emit<void (hkInt128Vector4::*)(const hkSimdInt<128> &, const hkInt64Vector4 &), &hkInt128Vector4::setMul<3>>;
template struct Emit<void (hkInt128Vector4::*)(const hkInt64Vector4 &, const hkInt64Vector4 &), &hkInt128Vector4::setMul<3>>;
template void hkInt64Vector4::setNeg<4>(hkInt64Vector4 const &);
template struct Emit<void (hkVector4d::*)(const hkVector4d &), &hkVector4d::setNeg<4>>;
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)257>(hkIntVector const &);
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)4131>(hkIntVector const &);
template void hkInt64Vector4::setPermutation<4146>(hkInt64Vector4 const &);
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)275>(hkIntVector const &);
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)4403>(hkIntVector const &);
template struct Emit<void (hkInt64Vector4::*)(const hkInt64Vector4 &), &hkInt64Vector4::setPermutation<4611>>;
template void hkInt64Vector4::setPermutation<306>(hkInt64Vector4 const &);
template void hkVector4d::setPermutation<(hkVectorPermutation::Permutation)306>(hkVector4d const &);
template struct Emit<void (hkInt64Vector4::*)(const hkInt64Vector4 &), &hkInt64Vector4::setPermutation<8211>>;
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)8451>(hkIntVector const &);
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)34>(hkIntVector const &);
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)547>(hkIntVector const &);
template struct Emit<void (hkIntVector::*)(const hkIntVector &, const hkIntVector &), &hkIntVector::setSelect<7>>;
template void hkVector4dComparison::setSelect<7>(hkVector4dComparison const &, hkVector4dComparison const &);
template void hkSimdInt<128>::setShiftLeft<1>(hkSimdInt<128> const &);
template void hkSimdInt<128>::setShiftLeft<2>(hkSimdInt<128> const &);
template void hkSimdInt<128>::setShiftLeft<4>(hkSimdInt<128> const &);
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &), &hkSimdInt<128>::setShiftLeft<8>>;
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &), &hkSimdInt<128>::setShiftLeft<16>>;
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &), &hkSimdInt<128>::setShiftLeft<32>>;
template void hkSimdInt<128>::setShiftLeft<53>(hkSimdInt<128> const &);
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &), &hkSimdInt<128>::setShiftLeft<64>>;
template void hkSimdInt<128>::setShiftLeft<75>(hkSimdInt<128> const &);
template void hkInt64Vector4::setShiftLeft<14>(hkInt64Vector4 const &);
template void hkSimdInt<128>::setShiftRight<1, 1>(hkSimdInt<128> const &);
template void hkSimdInt<128>::setShiftRight<1>(hkSimdInt<128> const &);
template void hkSimdInt<128>::setShiftRight<2, 1>(hkSimdInt<128> const &);
template void hkSimdInt<128>::setShiftRight<2>(hkSimdInt<128> const &);
template void hkSimdInt<128>::setShiftRight<4, 1>(hkSimdInt<128> const &);
template void hkSimdInt<128>::setShiftRight<4>(hkSimdInt<128> const &);
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &), &hkSimdInt<128>::setShiftRight<8, 1>>;
template void hkSimdInt<128>::setShiftRight<8>(hkSimdInt<128> const &);
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &), &hkSimdInt<128>::setShiftRight<16, 1>>;
template void hkSimdInt<128>::setShiftRight<16>(hkSimdInt<128> const &);
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &), &hkSimdInt<128>::setShiftRight<32, 1>>;
template void hkSimdInt<128>::setShiftRight<32>(hkSimdInt<128> const &);
template void hkSimdInt<128>::setShiftRight<53, 1>(hkSimdInt<128> const &);
template void hkSimdInt<128>::setShiftRight<53, 0>(hkSimdInt<128> const &);
template void hkSimdInt<128>::setShiftRight<53>(hkSimdInt<128> const &);
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &), &hkSimdInt<128>::setShiftRight<64, 1>>;
template void hkSimdInt<128>::setShiftRight<64>(hkSimdInt<128> const &);
template void hkIntVector::setShiftRightS32<1>(hkIntVector const &);
template void hkIntVector::setShiftRightS32<0>(hkIntVector const &);
template struct Emit<void (hkInt128Vector4::*)(const hkInt128Vector4 &, const hkInt128Vector4 &), &hkInt128Vector4::setSub<3>>;
template struct Emit<void (hkInt64Vector4::*)(const hkInt64Vector4 &, const hkInt64Vector4 &), &hkInt64Vector4::setUnsignedMul_128<2>>;
template void hkSimdDouble64::store<1, (hkMathIoMode)2, (hkMathRoundingMode)0>(double *) const;
template void hkSimdDouble64::store<1, (hkMathIoMode)2>(double *) const;
template void hkVector4d::store<4, (hkMathIoMode)1>(double *) const;
template void hkVector4f::store<4, (hkMathIoMode)1>(double *) const;
template void hkInt64Vector4::store<4, (hkMathIoMode)2>(unsigned __int64 *) const;
template void hkInt128Vector4::subMul<3>(hkSimdInt<128> const &, hkInt64Vector4 const &);
template void hkAlgorithm::swap<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *>(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *&, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *&);
template struct Emit<void (hkInt64Vector4::*)(), &hkInt64Vector4::zeroComponent<3>>;
template hkArray<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>, hkContainerHeapAllocator>::hkArray(hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> *, int, int);
template hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::hkArray(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *, int, int);
template hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator>::hkArray();
template hkArray<hkIntVector, hkContainerHeapAllocator>::hkArray();
template hkArray<hkVector4d, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdPlanarGeometryPredicates::Orientation, hkContainerHeapAllocator>::hkArray(hkcdPlanarGeometryPredicates::Orientation *, int, int);
template hkArrayBase<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>::hkArrayBase(hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> *, int, int);
template hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::hkArrayBase(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *, int, int);
template hkArrayBase<hkFindUniquePositionsUtil::Entry>::hkArrayBase();
template hkArrayBase<hkIntVector>::hkArrayBase();
template hkArrayBase<hkVector4d>::hkArrayBase();
template hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::hkArrayBase(hkcdPlanarGeometryPredicates::Orientation *, int, int);
template hkFixedArray<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>::hkFixedArray();
template hkFixedArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::hkFixedArray();
template hkFixedArray<hkcdPlanarGeometryPredicates::Orientation>::hkFixedArray();
template hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>::hkHandle(int);
template hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>::hkHandle(int);
template hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>::hkHandle();
template hkInplaceArray<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkcdPlanarGeometryPredicates::Orientation, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalBuffer<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<hkcdPlanarGeometryPredicates::Orientation>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> *>::hkPadSpu();
template hkPadSpu<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *>::hkPadSpu();
template hkPadSpu<hkcdPlanarGeometryPredicates::Orientation *>::hkPadSpu();
template hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::hkPointerMap();
template hkRefPtr<hkcdPlanarGeometry::VertexStorage>::hkRefPtr(hkcdPlanarGeometry::VertexStorage *);
template hkRefPtr<hkcdPlanarGeometry::VertexStorage>::hkRefPtr();
template hkRefPtr<hkcdPlanarEntityDebugger>::hkRefPtr(hkRefPtr<hkcdPlanarEntityDebugger> const &);
template hkRefPtr<hkcdPlanarEntityDebugger>::hkRefPtr(hkcdPlanarEntityDebugger *);
template hkRefPtr<hkcdPlanarGeometryPlanesCollection>::hkRefPtr(hkRefPtr<hkcdPlanarGeometryPlanesCollection> const &);
template hkRefPtr<hkcdPlanarGeometryPlanesCollection>::hkRefPtr(hkcdPlanarGeometryPlanesCollection *);
template hkRefPtr<hkcdPlanarGeometryPlanesCollection>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkcdPlanarGeometryPolygonCollection>::hkRefPtr(hkcdPlanarGeometryPolygonCollection *);
template hkRefPtr<hkcdPlanarGeometryPolygonCollection>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkArray<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkIntVector, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkVector4d, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdPlanarGeometryPredicates::Orientation, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>::~hkArrayBase();
template hkArrayBase<hkFindUniquePositionsUtil::Entry>::~hkArrayBase();
template hkArrayBase<hkIntVector>::~hkArrayBase();
template hkArrayBase<hkVector4d>::~hkArrayBase();
template hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::~hkArrayBase();
template hkInplaceArray<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkcdPlanarGeometryPredicates::Orientation, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalBuffer<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>::~hkLocalBuffer();
template hkLocalBuffer<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::~hkLocalBuffer();
template hkLocalBuffer<hkcdPlanarGeometryPredicates::Orientation>::~hkLocalBuffer();
template hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::~hkPointerMap();
template hkRefPtr<hkcdPlanarGeometry::VertexStorage>::~hkRefPtr();
template hkRefPtr<hkcdPlanarGeometryPlanesCollection>::~hkRefPtr();
template void * hkcdPlanarGeometryPredicates::OrientationCacheBase<12>::operator new(unsigned __int64);
template hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> & hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>::operator=(hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>);
template void hkPadSpu<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> *>::operator=(hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> *);
template void hkPadSpu<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *>::operator=(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *);
template void hkPadSpu<hkcdPlanarGeometryPredicates::Orientation *>::operator=(hkcdPlanarGeometryPredicates::Orientation *);
template void hkRefPtr<hkcdPlanarGeometry::VertexStorage>::operator=(hkcdPlanarGeometry::VertexStorage *);
template void hkRefPtr<hkcdPlanarGeometryPlanesCollection>::operator=(hkcdPlanarGeometryPlanesCollection *);
template bool hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>::operator==(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>) const;
template bool hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>::operator==(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>) const;
template hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> & hkArrayBase<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>::operator[](int);
template hkcdPlanarGeometryPrimitives::Plane const & hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::operator[](int) const;
template hkIntVector & hkArrayBase<hkIntVector>::operator[](int);
template hkVector4d & hkArrayBase<hkVector4d>::operator[](int);
template hkcdPlanarGeometryPredicates::Orientation & hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::operator[](int);
template hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> & hkFixedArray<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>::operator[](int);
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> & hkFixedArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::operator[](int);
template hkcdPlanarGeometryPredicates::Orientation & hkFixedArray<hkcdPlanarGeometryPredicates::Orientation>::operator[](int);
template struct EmitConversion<hkPadSpu<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> *>, hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> *>;
template struct EmitConversion<hkPadSpu<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *>;
template struct EmitConversion<hkPadSpu<hkcdPlanarGeometryPredicates::Orientation *>, hkcdPlanarGeometryPredicates::Orientation *>;
template struct EmitConversion<hkRefPtr<hkcdPlanarGeometry::VertexStorage>, hkcdPlanarGeometry::VertexStorage *>;
template hkcdPlanarGeometry::VertexStorage * hkRefPtr<hkcdPlanarGeometry::VertexStorage>::operator->() const;
template hkcdPlanarGeometryPlanesCollection * hkRefPtr<hkcdPlanarGeometryPlanesCollection>::operator->() const;
template bool hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>::operator>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>) const;
template unsigned int hkAlgorithm::eq<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::operator()(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> const &, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> const &);
template void hkArrayBase<hkVector4d>::_append(hkMemoryAllocator &, hkVector4d const *, int);
template void hkArrayBase<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkFindUniquePositionsUtil::Entry>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkIntVector>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkVector4d>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::_clearAndDeallocate(hkMemoryAllocator &);
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> * hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::_expandBy(hkMemoryAllocator &, int);
template hkVector4d & hkArrayBase<hkVector4d>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_pushBack(hkMemoryAllocator &, hkcdPlanarGeometryPrimitives::Plane const &);
template hkResult hkArrayBase<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkIntVector>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkVector4d>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::_setDataUnchecked(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *, int, int);
template void hkArrayBase<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkIntVector>::_setSize(hkMemoryAllocator &, int, hkIntVector const &);
template void hkArrayBase<hkVector4d>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::_setSize(hkMemoryAllocator &, int);
template void hkSimdInt<256>::addMul(hkSimdInt<128> const &, hkSimdInt<128> const &);
template struct Emit<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> (hkcdPlanarGeometryPlanesCollection::*)(const hkcdPlanarGeometryPrimitives::Plane &), &hkcdPlanarGeometryPlanesCollection::addPlane>;
template void hkArray<hkVector4d, hkContainerHeapAllocator>::append(hkVector4d const *, int);
template hkVector4d * hkArrayBase<hkVector4d>::begin();
template hkVector4d const * hkArrayBase<hkVector4d>::begin() const;
template void hkArrayBase<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>::clear();
template void hkArrayBase<hkFindUniquePositionsUtil::Entry>::clear();
template void hkArrayBase<hkIntVector>::clear();
template void hkArrayBase<hkVector4d>::clear();
template void hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::clear();
template void hkArray<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkIntVector, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkVector4d, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdPlanarGeometryPredicates::Orientation, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkcdPlanarGeometryPrimitives::Collection<28>::computeMapIndicesAlloc(unsigned int, unsigned int &, unsigned int &) const;
template void hkcdPlanarGeometryPrimitives::Collection<28>::computeMapIndicesSearch(unsigned int, unsigned int &, unsigned int &) const;
template int hkSimdInt<256>::countLeadingZeros() const;
template struct Emit<int (hkSimdInt<128>::*)() const, &hkSimdInt<128>::countLeadingZeros>;
template struct Emit<const hkVector4fComparison (hkSimdInt<128>::*)(const hkSimdInt<128> &) const, &hkSimdInt<128>::equal>;
template hkVector4fComparison const hkSimdInt<256>::equalZero() const;
template struct Emit<const hkVector4fComparison (hkSimdInt<128>::*)() const, &hkSimdInt<128>::equalZero>;
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> * hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::expandBy(int);
template hkVector4d & hkArray<hkVector4d, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>::getCapacity() const;
template int hkArrayBase<hkFindUniquePositionsUtil::Entry>::getCapacity() const;
template int hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::getCapacity() const;
template int hkArrayBase<hkIntVector>::getCapacity() const;
template int hkArrayBase<hkVector4d>::getCapacity() const;
template int hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::getCapacity() const;
template hkcdPlanarGeometryPrimitives::Collection<28>::Block const * hkcdPlanarGeometryPrimitives::Collection<28>::getFreeBlock(unsigned int) const;
template struct Emit<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> (hkcdPlanarGeometryPolygonCollection::*)() const, &hkcdPlanarGeometryPolygonCollection::getLastPolygonId>;
template struct Emit<unsigned int (hkcdPlanarGeometryPolygonCollection::Polygon::*)() const, &hkcdPlanarGeometryPolygonCollection::Polygon::getMaterialId>;
template unsigned int hkcdPlanarGeometryPrimitives::Collection<28>::Block::getNextBlockAddress() const;
template unsigned int hkcdPlanarGeometryPrimitives::Collection<28>::getPrevAllocatedAddress(int) const;
template unsigned int hkcdPlanarGeometryPrimitives::Collection<28>::Block::getPrevBlockAddress() const;
template unsigned int hkcdPlanarGeometryPrimitives::Collection<28>::getPrevFreePhysicalBlockSize(unsigned int) const;
template struct Emit<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> (hkcdPlanarGeometryPolygonCollection::*)(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>) const, &hkcdPlanarGeometryPolygonCollection::getPrevPolygonId>;
template int hkArrayBase<hkVector4d>::getSize() const;
template unsigned int hkcdPlanarGeometryPrimitives::Collection<28>::Block::getSize() const;
template struct Emit<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> (hkcdPlanarGeometryPolygonCollection::Polygon::*)(int) const, &hkcdPlanarGeometryPolygonCollection::Polygon::getVertexId>;
template void hkSimdInt<256>::increment();
template struct Emit<void (hkSimdInt<128>::*)(), &hkSimdInt<128>::increment>;
template void hkcdPlanarGeometryPrimitives::Collection<28>::insert(unsigned int);
template hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>::invalid();
template hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>::invalid();
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>::invalid();
template int hkcdPlanarGeometryPrimitives::Collection<28>::Block::isAllocated() const;
template int hkcdPlanarGeometryPrimitives::Collection<28>::Block::isFree() const;
template int hkcdPlanarGeometryPrimitives::Collection<28>::isPrevPhysicalBlockFree(unsigned int) const;
template bool hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>::isValid() const;
template bool hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>::isValid() const;
template bool hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>::isValid() const;
template hkVector4fComparison const hkSimdInt<256>::lessZero() const;
template struct Emit<const hkVector4fComparison (hkSimdInt<128>::*)() const, &hkSimdInt<128>::lessZero>;
template void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::pushBack(hkcdPlanarGeometryPrimitives::Plane const &);
template hkResult hkArray<hkVector4d, hkContainerHeapAllocator>::reserve(int);
template unsigned int hkcdPlanarGeometryPrimitives::Collection<28>::searchForSuitableBlock(unsigned int &, unsigned int &) const;
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &), &hkSimdInt<128>::setAbs>;
template void hkSimdInt<256>::setAdd(hkSimdInt<256> const &, hkSimdInt<256> const &);
template void hkSimdInt<256>::setAnd(hkSimdInt<256> const &, hkSimdInt<256> const &);
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &, const hkSimdInt<128> &), &hkSimdInt<128>::setAnd>;
template void hkRefPtr<hkcdPlanarGeometry::VertexStorage>::setAndDontIncrementRefCount(hkcdPlanarGeometry::VertexStorage *);
template void hkSimdInt<256>::setFlipSign(hkSimdInt<256> const &, hkVector4fComparison const &);
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &, const hkVector4fComparison &), &hkSimdInt<128>::setFlipSign>;
template void hkcdPlanarGeometryPrimitives::Collection<28>::Block::setFree();
template struct Emit<void (hkSimdInt<256>::*)(int), &hkSimdInt<256>::setFromInt32>;
template struct Emit<void (hkSimdInt<128>::*)(int), &hkSimdInt<128>::setFromInt32>;
template struct Emit<void (hkSimdInt<128>::*)(unsigned __int64), &hkSimdInt<128>::setFromUint64>;
template struct Emit<void (hkcdPlanarGeometryPolygonCollection::Polygon::*)(int), &hkcdPlanarGeometryPolygonCollection::Polygon::setMaterialId>;
template void hkSimdInt<256>::setNeg(hkSimdInt<256> const &);
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &), &hkSimdInt<128>::setNeg>;
template void hkSimdInt<256>::setNot(hkSimdInt<256> const &);
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &), &hkSimdInt<128>::setNot>;
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &, const hkSimdInt<128> &), &hkSimdInt<128>::setOr>;
template void hkSimdInt<256>::setSelect(hkVector4fComparison const &, hkSimdInt<256> const &, hkSimdInt<256> const &);
template struct Emit<void (hkSimdInt<128>::*)(const hkVector4fComparison &, const hkSimdInt<128> &, const hkSimdInt<128> &), &hkSimdInt<128>::setSelect>;
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &, int), &hkSimdInt<128>::setShiftLeft>;
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &, int), &hkSimdInt<128>::setShiftRight>;
template void hkArray<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkIntVector, hkContainerHeapAllocator>::setSize(int, hkIntVector const &);
template void hkArray<hkVector4d, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkcdPlanarGeometryPredicates::Orientation, hkContainerHeapAllocator>::setSize(int);
template void hkSimdInt<256>::setSub(hkSimdInt<256> const &, hkSimdInt<256> const &);
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &, const hkSimdInt<128> &), &hkSimdInt<128>::setSub>;
template struct Emit<void (hkcdPlanarGeometryPolygonCollection::Polygon::*)(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>), &hkcdPlanarGeometryPolygonCollection::Polygon::setSupportPlaneId>;
template struct Emit<void (hkSimdInt<256>::*)(const hkSimdInt<128> &, const hkSimdInt<128> &), &hkSimdInt<256>::setUnsignedAdd>;
template struct Emit<void (hkSimdInt<128>::*)(), &hkSimdInt<128>::setZero>;
template void hkSimdInt128Impl::Shr<1, 1>::shr(hkSimdInt<128> const &, hkSimdInt<128> &);
template void hkSimdInt128Impl::Shr<2, 1>::shr(hkSimdInt<128> const &, hkSimdInt<128> &);
template void hkSimdInt128Impl::Shr<4, 1>::shr(hkSimdInt<128> const &, hkSimdInt<128> &);
template struct Emit<void (*)(const hkInt64Vector4 &, hkInt64Vector4 &, int), &hkInt64Vector4Impl::Shr<0>::shr>;
template void hkSimdInt128Impl::Shr<53, 1>::shr(hkSimdInt<128> const &, hkSimdInt<128> &);
template void hkSimdInt128Impl::Shr<53, 0>::shr(hkSimdInt<128> const &, hkSimdInt<128> &);
template hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> * hkPadSpu<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> *>::val() const;
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> * hkPadSpu<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *>::val() const;
template hkcdPlanarGeometryPredicates::Orientation * hkPadSpu<hkcdPlanarGeometryPredicates::Orientation *>::val() const;
template hkcdPlanarGeometry::VertexStorage * hkRefPtr<hkcdPlanarGeometry::VertexStorage>::val() const;
template unsigned int hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>::value() const;
template unsigned int hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>::valueUnchecked() const;
template unsigned int hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>::valueUnchecked() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(hkcdPlanarGeometry::VertexStorage *p) { p->hkcdPlanarGeometry::VertexStorage::~VertexStorage(); }
#pragma inline_depth()
