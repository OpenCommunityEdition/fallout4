// The inline functions and templates of headers that the original's compiler wrote out for hkbParametricMotionGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbParametricMotionGenerator;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkaAnimation;

#include "havok/behavior/behavior/generator/parametricmotion/hkbparametricmotiongenerator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::constructWithArray<hkRefPtr<hkbGenerator>>(hkRefPtr<hkbGenerator> *, int, hkRefPtr<hkbGenerator> const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkSimdFloat32>(hkSimdFloat32 *, int, hkSimdFloat32 const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkbGenerator>>(hkRefPtr<hkbGenerator> *, int, hkTrait::TraitBool<0>);
template hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkRefPtr<hkbGenerator>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkbGenerator>>::hkArrayBase();
template hkEnum<hkbParametricMotionGenerator::MotionSpaceType, signed char>::hkEnum(hkbParametricMotionGenerator::MotionSpaceType);
template hkEnum<hkbParametricMotionGenerator::MotionSpaceType, signed char>::hkEnum();
template hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkRefPtr<hkbGenerator>>::~hkArrayBase();
template void hkRefPtr<hkbGenerator>::operator delete(void *, unsigned __int64);
template hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator> & hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>::operator=(hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator> const &);
template void hkRefPtr<hkbGenerator>::operator=(hkRefPtr<hkbGenerator> const &);
template hkBool hkEnum<hkbParametricMotionGenerator::MotionSpaceType, signed char>::operator==(hkbParametricMotionGenerator::MotionSpaceType) const;
template hkBool hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum, signed char>::operator==(hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum) const;
template hkBool hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum, signed char>::operator!=(hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum) const;
template hkRefPtr<hkbGenerator> & hkArrayBase<hkRefPtr<hkbGenerator>>::operator[](int);
template hkRefPtr<hkbGenerator> const & hkArrayBase<hkRefPtr<hkbGenerator>>::operator[](int) const;
template struct EmitConversion<hkEnum<hkbParametricMotionGenerator::MotionSpaceType, signed char>, hkbParametricMotionGenerator::MotionSpaceType>;
template void hkArrayBase<hkRefPtr<hkbGenerator>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkSimdFloat32 * hkArrayBase<hkSimdFloat32>::_expandBy(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkRefPtr<hkbGenerator>>::_reserve(hkMemoryAllocator &, int);
template hkSimdFloat32 const * hkArrayBase<hkSimdFloat32>::begin() const;
template void hkArrayBase<hkRefPtr<hkbGenerator>>::clear();
template void hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkRefPtr<hkbGenerator>>::copy(hkRefPtr<hkbGenerator> *, hkRefPtr<hkbGenerator> const *, int);
template void hkArrayBase<hkSimdFloat32>::copy(hkSimdFloat32 *, hkSimdFloat32 const *, int);
template hkArrayBase<hkRefPtr<hkbGenerator>> & hkArrayBase<hkRefPtr<hkbGenerator>>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkRefPtr<hkbGenerator>> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkSimdFloat32> & hkArrayBase<hkSimdFloat32>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkSimdFloat32> const &, hkTrait::TraitBool<0>);
template hkSimdFloat32 * hkArray<hkSimdFloat32, hkContainerHeapAllocator>::expandBy(int);
template int hkArrayBase<hkRefPtr<hkbGenerator>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkbGenerator>>::getSize() const;
template int hkArrayBase<hkSimdFloat32>::getSize() const;
