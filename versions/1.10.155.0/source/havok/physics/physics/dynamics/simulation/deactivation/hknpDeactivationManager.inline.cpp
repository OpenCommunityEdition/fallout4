// The inline functions and templates of headers that the original's compiler wrote out for hknpDeactivationManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkBlockStreamBase { class __declspec(dllexport) Writer; }
class __declspec(dllexport) hkUnionFind;
class __declspec(dllexport) hknpDeactivatedIsland;
class __declspec(dllexport) hknpWorld;
class __declspec(dllexport) hknpMotionManager;
struct __declspec(dllexport) hknpGskCollisionCache;
struct __declspec(dllexport) hknpSetShapeKeyACollisionCache;
namespace hkBlockStreamBase { class __declspec(dllexport) Range; }
struct __declspec(dllexport) hknpCollisionCache;
namespace hkBlockStreamBase { class __declspec(dllexport) Stream; }
struct __declspec(dllexport) hknpDeactivationState;
class __declspec(dllexport) hknpSpaceSplitter;
class __declspec(dllexport) hknpGridSpaceSplitter;
class __declspec(dllexport) hknpSingleCellSpaceSplitter;

#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/algorithm/unionfind/hkunionfind.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/common/base/container/blockstream/hkblockstreambasestream.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncacheutils.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpcollisionpair.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.local.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambasestream.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolverinfo.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventtype.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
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

void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
void (*phknpCollisionCacheUtils_getLeafShapeKeys)(const hknpCollisionCache *, unsigned int *, unsigned int *) = &hknpCollisionCacheUtils::getLeafShapeKeys;
template unsigned __int64 hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::LoadCast<unsigned __int64>(unsigned __int64);
template hknpBodyIdPair const * hkBlockStream<hknpBodyIdPair>::Reader::access<hknpBodyIdPair>();
template hknpBodyIdPair const * hkBlockStream<hknpBodyIdPair>::Reader::advanceAndAccessNext<hknpBodyIdPair>();
template void hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::append<hknpBodyIdPair>(hkArrayBase<hknpBodyIdPair> const &);
template void hkArrayUtil::construct<hknpCollisionCacheRange>(hknpCollisionCacheRange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hknpBodyIdPair>(hknpBodyIdPair *, int, hknpBodyIdPair const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpDeactivatedIsland *>(hknpDeactivatedIsland **, int, hknpDeactivatedIsland *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpCollisionCacheRange>(hknpCollisionCacheRange *, int, hknpCollisionCacheRange const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpDeactivatedIsland *>(hknpDeactivatedIsland **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpDeactivatedIsland::ActivationInfo>(hknpDeactivatedIsland::ActivationInfo *, int, hkTrait::TraitBool<0>);
template hknpCollisionCacheRange const * hkAddByteOffsetConst<hknpCollisionCacheRange>(hknpCollisionCacheRange const *, __int64);
template int * hkAllocateChunk<int>(int, int);
template void hkDeallocateChunk<int>(int *, int, int);
template void hkMemUtil::memCpy<2>(void *, void const *, int);
template void hkAlgorithm::quickSort<hknpDeactivatedIsland *, CompareIslands>(hknpDeactivatedIsland **, int, CompareIslands);
template void hkAlgorithm::quickSort<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> *, int);
template void hkAlgorithm::quickSort<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkAlgorithm::less<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>>(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> *, int, hkAlgorithm::less<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>);
template void hkAlgorithm::quickSortRecursive<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkAlgorithm::less<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>>(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> *, int, int, hkAlgorithm::less<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>);
template hkArray<hknpDeactivatedIsland *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpDeactivatedIsland::ActivationInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpDeactivationState, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpDeactivatedIsland *>::hkArrayBase();
template hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::hkArrayBase();
template hkArrayBase<hknpDeactivatedIsland::ActivationInfo>::hkArrayBase();
template hkArrayBase<hknpBodyIdPair>::hkArrayBase();
template hkArrayBase<hknpDeactivationState>::hkArrayBase();
template hkArrayBase<hknpCollisionCacheRange>::hkArrayBase();
template hkFixedArray<int>::hkFixedArray(int *, int);
template hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>::hkHandle();
template hkInplaceArray<int, 5, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<int, 256, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkPadSpu<int *>::hkPadSpu(int *);
template hkPadSpu<hkBlockStream<char> *>::hkPadSpu();
template hkPadSpu<hknpSpaceSplitter *>::hkPadSpu();
template hkPadSpu<hknpSolverInfo const *>::hkPadSpu();
template hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::hkPointerMap();
template hkArray<hknpDeactivatedIsland *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpDeactivatedIsland::ActivationInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpDeactivationState, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpDeactivatedIsland *>::~hkArrayBase();
template hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::~hkArrayBase();
template hkArrayBase<hknpDeactivatedIsland::ActivationInfo>::~hkArrayBase();
template hkArrayBase<hknpDeactivationState>::~hkArrayBase();
template hkArrayBase<hknpCollisionCacheRange>::~hkArrayBase();
template hkInplaceArray<int, 5, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<int, 256, hkContainerHeapAllocator>::~hkInplaceArray();
template void * hkFixedArray<int>::operator new(unsigned __int64);
template void hkFixedArray<int>::operator delete(void *, unsigned __int64);
template void hkPadSpu<hknpSpaceSplitter *>::operator=(hknpSpaceSplitter *);
template void hkPadSpu<hknpSolverInfo const *>::operator=(hknpSolverInfo const *);
template hkBool hkEnum<hknpCollisionCacheType::Enum, unsigned char>::operator==(hknpCollisionCacheType::Enum) const;
template hkBool hkEnum<hknpEventType::Enum, unsigned short>::operator==(hknpEventType::Enum) const;
template bool hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>::operator==(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>) const;
template hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> & hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::operator[](int);
template hknpDeactivatedIsland::ActivationInfo & hkArrayBase<hknpDeactivatedIsland::ActivationInfo>::operator[](int);
template hknpMotionManager::CellData const & hkArrayBase<hknpMotionManager::CellData>::operator[](int) const;
template hknpEventDispatcher::Entry & hkArrayBase<hknpEventDispatcher::Entry>::operator[](int);
template hknpIdxRange & hkArrayBase<hknpIdxRange>::operator[](int);
template hknpIdxRange const & hkArrayBase<hknpIdxRange>::operator[](int) const;
template hknpMotionId const & hkArrayBase<hknpMotionId>::operator[](int) const;
template hknpCollisionCacheRange & hkArrayBase<hknpCollisionCacheRange>::operator[](int);
template struct EmitConversion<hkEnum<hknpCollisionCacheType::Enum, unsigned char>, hknpCollisionCacheType::Enum>;
template struct EmitConversion<hkPadSpu<hknpWorld *>, hknpWorld *>;
template struct EmitConversion<hkPadSpu<hknpMaterial const *>, hknpMaterial const *>;
template bool hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>::operator<(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>) const;
template bool hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::operator<(hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>) const;
template unsigned int hkAlgorithm::less<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::operator()(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> const &, hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> const &);
template void hkArrayBase<hknpBodyIdPair>::_append(hkMemoryAllocator &, hknpBodyIdPair const *, int);
template void hkArrayBase<hknpDeactivatedIsland *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpDeactivatedIsland::ActivationInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpDeactivationState>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpCollisionCacheRange>::_clearAndDeallocate(hkMemoryAllocator &);
template hknpBodyIdPair & hkArrayBase<hknpBodyIdPair>::_expandOne(hkMemoryAllocator &);
template hknpCollisionCacheRange & hkArrayBase<hknpCollisionCacheRange>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hknpDeactivatedIsland *>::_pushBack(hkMemoryAllocator &, hknpDeactivatedIsland *const &);
template void hkArrayBase<hknpCollisionCacheRange>::_pushBack(hkMemoryAllocator &, hknpCollisionCacheRange const &);
template hknpCollisionCache const * hkBlockStream<hknpCollisionCache>::Reader::access();
template hknpCollisionPair const * hkBlockStream<hknpCollisionPair>::Reader::access();
template hknpCollisionCache const * hkBlockStream<hknpCollisionCache>::Reader::advanceAndAccessNext(int);
template hknpCollisionPair const * hkBlockStream<hknpCollisionPair>::Reader::advanceAndAccessNext(int);
template void hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::append(hknpBodyIdPair const *, int);
template hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> & hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::back();
template hknpDeactivatedIsland ** hkArrayBase<hknpDeactivatedIsland *>::begin();
template hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> * hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::begin();
template hknpBodyIdPair const * hkArrayBase<hknpBodyIdPair>::begin() const;
template hknpMotion * hkArrayBase<hknpMotion>::begin();
template void hkArrayBase<hknpDeactivatedIsland *>::clear();
template void hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::clear();
template void hkArrayBase<hknpDeactivatedIsland::ActivationInfo>::clear();
template void hkArrayBase<hknpDeactivationState>::clear();
template void hkFlags<hknpBodyQuality::FlagsEnum, unsigned short>::clear(unsigned short);
template void hkArray<hknpDeactivatedIsland *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpDeactivatedIsland::ActivationInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpDeactivationState, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::clearAndDeallocate();
template hknpBodyIdPair & hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::expandOne();
template hknpCollisionCacheRange & hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hknpDeactivatedIsland *>::getCapacity() const;
template int hkArrayBase<hknpDeactivatedIsland::ActivationInfo>::getCapacity() const;
template int hkArrayBase<hknpCollisionCacheRange>::getCapacity() const;
template Dummy * hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::getIterator() const;
template unsigned __int64 hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::getSize() const;
template int hkArrayBase<hknpDeactivatedIsland::ActivationInfo>::getSize() const;
template int hkArrayBase<hknpIdxRange>::getSize() const;
template int hkArrayBase<hknpCollisionCacheRange>::getSize() const;
template struct Emit<const hkArray<hknpMotionId, hkContainerHeapAllocator> & (hknpMotionManager::*)(int) const, &hknpMotionManager::getSolverIdToMotionIdForCell>;
template unsigned int hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::insert(unsigned __int64, int);
template hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>::invalid();
template hkBool hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::isEmpty() const;
template hkBool hkArrayBase<hknpBodyIdPair>::isEmpty() const;
template hkBool hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkFlags<hknpBodyQuality::FlagsEnum, unsigned short>::orWith(unsigned short);
template void hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::popBack(int);
template void hkArray<hknpDeactivatedIsland *, hkContainerHeapAllocator>::pushBack(hknpDeactivatedIsland *const &);
template void hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::pushBack(hknpCollisionCacheRange const &);
template hkResult hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::remove(unsigned __int64);
template hknpCollisionCache * hkBlockStream<hknpCollisionCache>::Writer::reserve(int);

template int hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template unsigned __int64 hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::StoreCast<unsigned __int64>(unsigned __int64);
template struct EmitConversion<hkPadSpu<int *>, int *>;
template int * hkFixedArray<int>::begin();
template int hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::getWithDefault(unsigned __int64, int) const;
