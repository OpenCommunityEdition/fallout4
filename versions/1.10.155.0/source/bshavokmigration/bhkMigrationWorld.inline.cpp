// The inline functions and templates of headers that the original's compiler wrote out for bhkMigrationWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkFixedBlockStreamAllocator;
#endif

#ifdef BETAVERSION
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkiworldsteplistener.h"
#include "havok/common/base/container/blockstream/allocator/fixed/hkfixedblockstreamallocator.h"
#include "havok/source/common/base/memory/system/hkmemorysystem.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
template bhkIWorldStepListener *&& std::move<bhkIWorldStepListener *&>(bhkIWorldStepListener *&);
template BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::BSTArray();
template hkFlags<hkMemorySystem::FlagBits, int>::hkFlags(int);
template BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::~BSTArray();
template bhkIWorldStepListener *const & BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::Add(bhkIWorldStepListener *&&);
template unsigned int BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
