// The inline functions and templates of headers that the original's compiler wrote out for hkpWorldConstraintUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkConstraintInternal;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/dynamics/collide/hkpresponsemodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;



template hkResult hkArrayBase<unsigned char>::_reserveExactly(hkMemoryAllocator &, int);
template unsigned char * hkArrayBase<unsigned char>::end();
template void hkArrayBase<unsigned char>::popBack(int);
template void hkArrayBase<hkpConstraintInstance *>::popBack(int);
template hkResult hkArray<unsigned char, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArrayBase<unsigned char>::setSizeUnchecked(int);
