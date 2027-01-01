// The inline functions and templates of headers that the original's compiler wrote out for hknpCacheSorter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpBodyIdPair;
class __declspec(dllexport) hknpBodyManager;
namespace hkBlockStreamBase { class __declspec(dllexport) Writer; }
namespace hkBlockStreamBase { class __declspec(dllexport) Range; }

#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/physics/physics/dynamics/simulation/utils/hknpcachesorter.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::construct<CacheInfo>(CacheInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<CacheInfo>(CacheInfo *, int, hkTrait::TraitBool<0>);
template CacheInfo * hkAllocateStack<CacheInfo>(int, char const *);
template void hkDeallocateStack<CacheInfo>(CacheInfo *, int);
template hkArray<CacheInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<CacheInfo>::hkArrayBase();
template hkFixedArray<CacheInfo>::hkFixedArray();
template hkLocalArray<CacheInfo>::hkLocalArray(int);
template hkLocalBuffer<CacheInfo>::hkLocalBuffer(int, char const *);
template hkPadSpu<CacheInfo *>::hkPadSpu();
template hkArray<CacheInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<CacheInfo>::~hkArrayBase();
template hkLocalArray<CacheInfo>::~hkLocalArray();
template hkLocalBuffer<CacheInfo>::~hkLocalBuffer();
template void hkPadSpu<CacheInfo *>::operator=(CacheInfo *);
template CacheInfo & hkArrayBase<CacheInfo>::operator[](int);
template CacheInfo & hkFixedArray<CacheInfo>::operator[](int);
template struct EmitConversion<hkPadSpu<CacheInfo *>, CacheInfo *>;
template void hkArrayBase<CacheInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template CacheInfo * hkArrayBase<CacheInfo>::begin();
template void hkArrayBase<CacheInfo>::clear();
template void hkArray<CacheInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template CacheInfo * hkArrayBase<CacheInfo>::expandByUnchecked(int);
template int hkArrayBase<CacheInfo>::getCapacity() const;
template int hkArrayBase<CacheInfo>::getSize() const;
template CacheInfo * hkPadSpu<CacheInfo *>::val() const;
template hkBool hkLocalArray<CacheInfo>::wasReallocated() const;

template hkFixedArray<int>::hkFixedArray();
template hkLocalBuffer<int>::hkLocalBuffer(int, char const *);
template hkPadSpu<int *>::hkPadSpu();
template hkLocalBuffer<int>::~hkLocalBuffer();
template void hkPadSpu<int *>::operator=(int *);
template int & hkFixedArray<int>::operator[](int);
template int * hkPadSpu<int *>::val() const;
