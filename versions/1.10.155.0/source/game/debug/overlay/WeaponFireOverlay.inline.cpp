// The inline functions and templates of headers that the original's compiler wrote out for WeaponFireOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#endif

#ifdef BETAVERSION
template BSScrapArray<BSTPoint2<float, BSTPointDefaultOps<float>>>::BSScrapArray<BSTPoint2<float, BSTPointDefaultOps<float>>>(unsigned int, unsigned int);
template BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>(unsigned int, unsigned int);
template void BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template bool BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
#endif
