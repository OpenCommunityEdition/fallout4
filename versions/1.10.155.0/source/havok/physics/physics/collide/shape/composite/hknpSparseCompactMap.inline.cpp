// The inline functions and templates of headers that the original's compiler wrote out for hknpSparseCompactMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/physics/physics/collide/shape/composite/hknpsparsecompactmap.h"
#include "havok/source/physics/physics/collide/shape/composite/hknpsparsecompactmap.h"

template void hkAlgorithm::quickSort<hknpSparseCompactMapUtil::Entry>(hknpSparseCompactMapUtil::Entry *, int);
template void hkAlgorithm::quickSort<hknpSparseCompactMapUtil::Entry, hkAlgorithm::less<hknpSparseCompactMapUtil::Entry>>(hknpSparseCompactMapUtil::Entry *, int, hkAlgorithm::less<hknpSparseCompactMapUtil::Entry>);
