// The inline functions and templates of headers that the original's compiler wrote out for hkFixedBlockStreamAllocator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkBlockStreamAllocator;
class __declspec(dllexport) hkFixedBlockStreamAllocator;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/blockstream/allocator/fixed/hkfixedblockstreamallocator.h"
#include "havok/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"

template hkBlockStreamBase::Block * hkAlignedAllocate<hkBlockStreamBase::Block>(int, int, int);
template void hkAlignedDeallocate<hkBlockStreamBase::Block>(hkBlockStreamBase::Block *);
template hkArray<hkBlockStreamBase::Block *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkBlockStreamBase::Block *>::hkArrayBase();
template void hkArrayBase<hkBlockStreamBase::Block *>::_setSize(hkMemoryAllocator &, int);
template hkBlockStreamBase::Block *& hkArrayBase<hkBlockStreamBase::Block *>::back();
template void hkArrayBase<hkBlockStreamBase::Block *>::pushBackUnchecked(hkBlockStreamBase::Block *const &);
template void hkArray<hkBlockStreamBase::Block *, hkContainerHeapAllocator>::setSize(int);
