// The inline functions and templates of headers that the original's compiler wrote out for BSCoreMemory_Win32.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bscorememory.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bststatichashmap.h"
#endif

#ifdef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::GetAt<PlatformVirtualAllocLog>(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, void const *const &, PlatformVirtualAllocLog &) const;
template AddressSpaceInfo && std::move<AddressSpaceInfo &>(AddressSpaceInfo &);
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Page **&);
template AddressSpaceInfo * BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::operator->();
template unsigned int BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Add(AddressSpaceInfo &&);
template void BSTArray<AddressSpaceInfo::PAGE_STATE, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<void const *, PlatformVirtualAllocLog, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<void const *, PlatformVirtualAllocLog>>>::GetAt(void const *const &, PlatformVirtualAllocLog &) const;
template BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::GetAt(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, void const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::GetAtImpl(void const *const &, PlatformVirtualAllocLog &) const;
template BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::HashToEntry(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void * BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTArray<AddressSpaceInfo::PAGE_STATE, BSScrapArrayAllocator>::SetSize(unsigned int);
#endif
