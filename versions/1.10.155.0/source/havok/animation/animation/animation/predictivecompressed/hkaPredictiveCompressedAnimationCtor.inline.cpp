// The inline functions and templates of headers that the original's compiler wrote out for hkaPredictiveCompressedAnimationCtor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaPredictiveCompressedAnimation;

#include <xmmintrin.h>
#include "havok/animation/animation/animation/predictivecompressed/hkapredictivecompressedanimation.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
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
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> * hkMemoryAllocator::_bufAlloc<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>(int &);
template void hkArrayUtil::construct<hkArray<short, hkContainerTempAllocator>>(hkArray<short, hkContainerTempAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>(hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> *, int, hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaPredictiveCompressedAnimation::TrackCompressionParams>(hkaPredictiveCompressedAnimation::TrackCompressionParams *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<short, hkContainerTempAllocator>>(hkArray<short, hkContainerTempAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>(hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> *, int, hkTrait::TraitBool<0>);
template hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> const * hkAddByteOffsetConst<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>(hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> const *, __int64);
template void hkSimdFloat32::setReciprocal<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)4>(hkSimdFloat32 const &);
template hkArray<short, hkContainerTempAllocator>::hkArray();
template hkArray<hkArray<short, hkContainerTempAllocator>, hkContainerTempAllocator>::hkArray();
template hkArray<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>, hkContainerHeapAllocator>::hkArray(int, hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> const &);
template hkArrayBase<hkArray<short, hkContainerTempAllocator>>::hkArrayBase();
template hkArrayBase<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>::hkArrayBase();
template hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>::hkEnum(hkaPredictiveCompressedAnimation::StorageClass);
template hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<short, hkContainerTempAllocator>, hkContainerTempAllocator>::~hkArray();
template hkArray<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkaPredictiveCompressedAnimation::TrackCompressionParams>::~hkArrayBase();
template hkArrayBase<hkArray<short, hkContainerTempAllocator>>::~hkArrayBase();
template hkArrayBase<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>::~hkArrayBase();
template void hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>::operator=(hkaPredictiveCompressedAnimation::StorageClass);
template hkBool hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>::operator==(hkaPredictiveCompressedAnimation::StorageClass) const;
template hkaPredictiveCompressedAnimation::TrackCompressionParams const & hkArrayBase<hkaPredictiveCompressedAnimation::TrackCompressionParams>::operator[](int) const;
template hkArray<short, hkContainerTempAllocator> & hkArrayBase<hkArray<short, hkContainerTempAllocator>>::operator[](int);
template hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> & hkArrayBase<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>::operator[](int);
template struct EmitConversion<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>, hkaPredictiveCompressedAnimation::StorageClass>;
template void hkArrayBase<hkaPredictiveCompressedAnimation::TrackCompressionParams>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<short, hkContainerTempAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<float>::_optimizeCapacity(hkMemoryAllocator &, int, unsigned int);
template hkResult hkArrayBase<hkArray<short, hkContainerTempAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>::_setDataUnchecked(hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> *, int, int);
template void hkArrayBase<hkArray<short, hkContainerTempAllocator>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkaPredictiveCompressedAnimation::TrackCompressionParams>::clear();
template void hkArrayBase<hkArray<short, hkContainerTempAllocator>>::clear();
template void hkArrayBase<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>::clear();
template void hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<short, hkContainerTempAllocator>, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>, hkContainerHeapAllocator>::clearAndDeallocate();
template unsigned short * hkArrayBase<unsigned short>::end();
template int hkArrayBase<hkaPredictiveCompressedAnimation::TrackCompressionParams>::getCapacity() const;
template int hkArrayBase<hkArray<short, hkContainerTempAllocator>>::getCapacity() const;
template int hkArrayBase<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>::getCapacity() const;
template struct Emit<unsigned int (hkaPredictiveCompressedAnimation::CompressionParams::*)(int) const, &hkaPredictiveCompressedAnimation::CompressionParams::getFloatTrackPaletteIndex>;
template struct Emit<unsigned int (hkaPredictiveCompressedAnimation::CompressionParams::*)(int) const, &hkaPredictiveCompressedAnimation::CompressionParams::getTransformTrackPaletteIndex>;
template struct Emit<unsigned int (*)(int), &hkBitmask>;
template void hkArray<float, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
template void hkArray<short, hkContainerTempAllocator>::pushBack(short const &);
template void hkArray<hkArray<short, hkContainerTempAllocator>, hkContainerTempAllocator>::setSize(int);

template void hkArrayBase<short>::operator delete(void *, unsigned __int64);
