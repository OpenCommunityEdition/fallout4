// The inline functions and templates of headers that the original's compiler wrote out for hknpCompressedMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#ifdef BETAVERSION
#include "havok/common/base/math/header/hkmathheaderenums.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned __int64 hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::LoadCast<unsigned __int64>(unsigned __int64);
template unsigned __int64 hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::StoreCast<unsigned __int64>(unsigned __int64);
template short * hkMemoryAllocator::_bufAlloc<short>(int &);
template unsigned int hkVector4fComparison::anyIsSet<15>() const;
template void hkArrayUtil::construct<unsigned char>(unsigned char *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<short>(short *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<int>(int *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkPointerMap<int, int, hkContainerHeapAllocator>>(hkPointerMap<int, int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<unsigned __int64>(unsigned __int64 *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<short>(short *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkPointerMap<int, int, hkContainerHeapAllocator>>(hkPointerMap<int, int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template hkSimdFloat32 const hkSimdFloat32::getConstant<4>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<6>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<10>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<20>();

#ifdef BETAVERSION
template hkVector4ComparisonMask::Mask hkVector4fComparison::getMask<1>() const;
template void hkMemUtil::memCpyOneAligned<12, 4>(void *, void const *);
template struct Emit<void (hkVector4fComparison::*)(), &hkVector4fComparison::set<0>>;
#endif
