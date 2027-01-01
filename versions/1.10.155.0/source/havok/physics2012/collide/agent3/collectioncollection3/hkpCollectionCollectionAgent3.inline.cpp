// The inline functions and templates of headers that the original's compiler wrote out for hkpCollectionCollectionAgent3.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/algorithm/collide/1axissweep/hk1axissweep.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#endif

#ifdef BETAVERSION
template hk1AxisSweep::AabbInt * hkAllocateStack<hk1AxisSweep::AabbInt>(int, char const *);
template void hkDeallocateStack<hk1AxisSweep::AabbInt>(hk1AxisSweep::AabbInt *, int);
template void hkAlgorithm::quickSort<hk1AxisSweep::AabbInt>(hk1AxisSweep::AabbInt *, int);
template void hkAlgorithm::quickSort<hk1AxisSweep::AabbInt, hkAlgorithm::less<hk1AxisSweep::AabbInt>>(hk1AxisSweep::AabbInt *, int, hkAlgorithm::less<hk1AxisSweep::AabbInt>);
#endif
