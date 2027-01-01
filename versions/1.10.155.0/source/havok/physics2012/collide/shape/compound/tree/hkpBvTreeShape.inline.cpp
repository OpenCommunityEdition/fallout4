// The inline functions and templates of headers that the original's compiler wrote out for hkpBvTreeShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

int (*phkMath__min2_int)(int, int) = &hkMath::_min2<int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template bool hkShrinkAllocatedStack<unsigned int>(unsigned int *, int);

