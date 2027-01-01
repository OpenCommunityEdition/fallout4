// The inline functions and templates of headers that the original's compiler wrote out for hknpSpaceSplitter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpSpaceSplitter;
class __declspec(dllexport) hknpDynamicSpaceSplitter;
class __declspec(dllexport) hknpGridSpaceSplitter;
class __declspec(dllexport) hknpSingleCellSpaceSplitter;
class __declspec(dllexport) hknpMotionManager;
class __declspec(dllexport) hkIntSpaceUtil;

#include <new>
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/intspaceutil/hkintspaceutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/intspaceutil/hkintspaceutil.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkArrayUtil::construct<hknpSpaceSplitter::Link>(hknpSpaceSplitter::Link *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpSpaceSplitter::Link>(hknpSpaceSplitter::Link *, int, hknpSpaceSplitter::Link const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpSpaceSplitter::Link>(hknpSpaceSplitter::Link *, int, hkTrait::TraitBool<0>);
template __int64 hknpSpaceSplitterData::Int64Vector4::getComponent<3>() const;
template hkIntVector const & hkIntVector::getConstant<4>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<13>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<14>();
template hkVector4f const & hkVector4f::getConstant<15>();
template hknpSpaceSplitter::Link const * hkAddByteOffsetConst<hknpSpaceSplitter::Link>(hknpSpaceSplitter::Link const *, __int64);
template void hkIntVector::store<1>(int *) const;
template hkArray<hknpSpaceSplitter::Link, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpSpaceSplitter::Link>::hkArrayBase();
template hkArray<hknpSpaceSplitter::Link, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpSpaceSplitter::Link>::~hkArrayBase();
template hknpSpaceSplitter::Link & hkArrayBase<hknpSpaceSplitter::Link>::operator[](int);
template void hkArrayBase<hknpSpaceSplitter::Link>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<unsigned char>::_pushBack(hkMemoryAllocator &, unsigned char const &);
template void hkArrayBase<hknpSpaceSplitter::Link>::_pushBack(hkMemoryAllocator &, hknpSpaceSplitter::Link const &);
template hkResult hkArrayBase<hknpSpaceSplitter::Link>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpSpaceSplitter::Link>::_setSize(hkMemoryAllocator &, int);
template struct Emit<void (hknpSpaceSplitterData::Int64Vector4::*)(const hknpSpaceSplitterData::Int64Vector4 &), &hknpSpaceSplitterData::Int64Vector4::add>;
template hknpSpaceSplitter::Link * hkArrayBase<hknpSpaceSplitter::Link>::begin();
template void hkArrayBase<hknpSpaceSplitter::Link>::clear();
template void hkArray<hknpSpaceSplitter::Link, hkContainerHeapAllocator>::clearAndDeallocate();
template struct Emit<void (hknpSpaceSplitterData::Int64Vector4::*)(hkVector4f &) const, &hknpSpaceSplitterData::Int64Vector4::convertToF32>;
template int hkArrayBase<hknpSpaceSplitter::Link>::getCapacity() const;
template int hkArrayBase<hknpSpaceSplitter::Link>::getSize() const;
template void hkArray<unsigned char, hkContainerHeapAllocator>::pushBack(unsigned char const &);
template void hkArray<hknpSpaceSplitter::Link, hkContainerHeapAllocator>::pushBack(hknpSpaceSplitter::Link const &);
template void hkArray<hknpSpaceSplitter::Link, hkContainerHeapAllocator>::setSize(int);
template struct Emit<void (hknpSpaceSplitterData::Int64Vector4::*)(), &hknpSpaceSplitterData::Int64Vector4::setZero>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, unsigned char a0, unsigned char a1) { ::new (p) hknpSpaceSplitter::Link(a0, a1); }
void EmitCall2(void *p) { ::new (p) hknpSpaceSplitter::Link(); }
#pragma inline_depth()
