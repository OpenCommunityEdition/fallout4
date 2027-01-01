// The inline functions and templates of headers that the original's compiler wrote out for BSCoreMemory_Win32.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bscorememory.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#endif

#ifdef BETAVERSION
template AddressSpaceInfo && std::move<AddressSpaceInfo &>(AddressSpaceInfo &);
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Page **&);
template AddressSpaceInfo * BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::operator->();
template unsigned int BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Add(AddressSpaceInfo &&);
template void BSTArray<AddressSpaceInfo::PAGE_STATE, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template unsigned int BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void * BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTArray<AddressSpaceInfo::PAGE_STATE, BSScrapArrayAllocator>::SetSize(unsigned int);
#endif
