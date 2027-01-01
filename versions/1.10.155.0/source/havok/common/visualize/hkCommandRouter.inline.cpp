// The inline functions and templates of headers that the original's compiler wrote out for hkCommandRouter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/visualize/hkprocess.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template hkProcess * hkPointerMapCast<hkProcess *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<unsigned char, unsigned __int64>::StoreCast(unsigned char);
template unsigned __int64 hkPointerMapCast<hkProcess *, unsigned __int64>::StoreCast(hkProcess *);
