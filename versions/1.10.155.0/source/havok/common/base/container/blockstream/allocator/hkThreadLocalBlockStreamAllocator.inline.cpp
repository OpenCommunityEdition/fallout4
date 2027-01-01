// The inline functions and templates of headers that the original's compiler wrote out for hkThreadLocalBlockStreamAllocator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#ifdef BETAVERSION
#include "havok/common/base/math/functions/hkmathfuncs.h"
#endif

template hkBlockStreamAllocator * hkPadSpu<hkBlockStreamAllocator *>::operator->() const;

#ifdef BETAVERSION
int (*phkMath__min2_int)(int, int) = &hkMath::_min2<int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
#endif
