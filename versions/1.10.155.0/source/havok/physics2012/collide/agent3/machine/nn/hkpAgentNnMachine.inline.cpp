// The inline functions and templates of headers that the original's compiler wrote out for hkpAgentNnMachine.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
template hkPadSpu<unsigned char>::hkPadSpu(unsigned char);
template void hkPadSpu<unsigned char>::operator=(unsigned char);
