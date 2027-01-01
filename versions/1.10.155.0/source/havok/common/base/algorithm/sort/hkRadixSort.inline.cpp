// The inline functions and templates of headers that the original's compiler wrote out for hkRadixSort.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/algorithm/sort/hkradixsort.h"

void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
template hkRadixSort::SortData16 const * hkAddByteOffsetConst<hkRadixSort::SortData16>(hkRadixSort::SortData16 const *, __int64);
template hkRadixSort::SortData32 const * hkAddByteOffsetConst<hkRadixSort::SortData32>(hkRadixSort::SortData32 const *, __int64);
template hkRadixSort::SortData64 const * hkAddByteOffsetConst<hkRadixSort::SortData64>(hkRadixSort::SortData64 const *, __int64);
