// The inline functions and templates of headers that the original's compiler wrote out for hknpMotionManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpIdxRange;
class __declspec(dllexport) hknpMotionManager;
class __declspec(dllexport) hknpSpaceSplitter;

#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/physics/physics/hknptypes.h"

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

unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
unsigned int (*phkMath_max2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::max2<unsigned int, unsigned int>;
template void hkArrayUtil::destruct<hknpMotionManager::CellData>(hknpMotionManager::CellData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpMotion>(hknpMotion *, int, hkTrait::TraitBool<1>);
template hknpMotion * hkAlignedAllocate<hknpMotion>(int, int, int);
template void hkAlignedDeallocate<hknpMotion>(hknpMotion *);
template hknpMotionId * hkAllocateStack<hknpMotionId>(int, char const *);
template void hkDeallocateStack<hknpMotionId>(hknpMotionId *, int);
template void hkAlgorithm::quickSort<hknpMotionId>(hknpMotionId *, int);
template void hkAlgorithm::quickSort<hknpMotionId, hkAlgorithm::less<hknpMotionId>>(hknpMotionId *, int, hkAlgorithm::less<hknpMotionId>);
template void hkAlgorithm::quickSortRecursive<hknpMotionId, hkAlgorithm::less<hknpMotionId>>(hknpMotionId *, int, int, hkAlgorithm::less<hknpMotionId>);
template hkArray<hknpMotionManager::CellData, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpMotionId, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpMotion, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpMotionManager::CellData>::hkArrayBase();
template hkArrayBase<hknpMotion>::hkArrayBase();
template hkFixedArray<hknpMotionId>::hkFixedArray();
template hkLocalBuffer<hknpMotionId>::hkLocalBuffer(int, char const *);
template hkPadSpu<hknpMotionId *>::hkPadSpu();
template hkArray<hknpMotionManager::CellData, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpMotionId, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpMotion, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpMotionManager::CellData>::~hkArrayBase();
template hkArrayBase<hknpMotion>::~hkArrayBase();
template hkLocalBuffer<hknpMotionId>::~hkLocalBuffer();
template hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> & hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>::operator=(hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>);
template void hkPadSpu<hknpMotionId *>::operator=(hknpMotionId *);
template hknpMotionManager::CellData & hkArrayBase<hknpMotionManager::CellData>::operator[](int);
template hknpMotionId & hkFixedArray<hknpMotionId>::operator[](int);
template struct EmitConversion<hkPadSpu<hknpMotionId *>, hknpMotionId *>;
template bool hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::operator<(hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>) const;
template unsigned int hkAlgorithm::less<hknpMotionId>::operator()(hknpMotionId const &, hknpMotionId const &);
template void hkArrayBase<hknpMotionManager::CellData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpMotion>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hknpMotionManager::CellData>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpMotion>::_setData(hknpMotion *, int, int, hkTrait::TraitBool<1>);
template void hkArrayBase<hknpMotion>::_setDataUnchecked(hknpMotion *, int, int);
template hknpMotionId * hkFixedArray<hknpMotionId>::begin();
template void hkArrayBase<hknpMotionManager::CellData>::clear();
template void hkArrayBase<hknpMotion>::clear();
template void hkArray<hknpMotionManager::CellData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpMotionId, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpMotion, hkContainerHeapAllocator>::clearAndDeallocate();
template hknpMotionId * hkArrayBase<hknpMotionId>::expandByUnchecked(int);
template int hkArrayBase<hknpMotionManager::CellData>::getCapacity() const;
template struct Emit<hknpMotionId (hknpMotionManager::MotionIterator::*)() const, &hknpMotionManager::MotionIterator::getMotionId>;
template int hkArrayBase<hknpMotionManager::CellData>::getSize() const;
template int hkArrayBase<hknpMotion>::getSize() const;
template hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>::invalid();
template void hkArrayBase<hknpMotionId>::popBack(int);
template void hkArray<hknpMotionId, hkContainerHeapAllocator>::pushBack(hknpMotionId const &);
template hkResult hkArray<hknpMotionId, hkContainerHeapAllocator>::reserve(int);
template void hkArrayBase<hknpMotion>::setDataUserFree(hknpMotion *, int, int);
template void hkArray<hknpMotionManager::CellData, hkContainerHeapAllocator>::swap(hkArray<hknpMotionManager::CellData, hkContainerHeapAllocator> &);
template hknpMotionId * hkPadSpu<hknpMotionId *>::val() const;
