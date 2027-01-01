// The inline functions and templates of headers that the original's compiler wrote out for hkGeomHull.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/algorithm/sort/hksort.h"
#endif

#ifdef BETAVERSION
template void hkAlgorithm::quickSort<int>(int *, int);
template unsigned int hkAlgorithm::less<int>::operator()(int const &, int const &);
#endif
