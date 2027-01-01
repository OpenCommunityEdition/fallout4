// The inline functions and templates of headers that the original's compiler wrote out for CellOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#endif

#ifdef BETAVERSION
template unsigned int BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::Add(BSTPoint2<float, BSTPointDefaultOps<float>> &&);
#endif
