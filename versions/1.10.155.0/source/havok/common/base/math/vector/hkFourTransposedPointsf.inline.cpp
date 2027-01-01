// The inline functions and templates of headers that the original's compiler wrote out for hkFourTransposedPointsf.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkFourTransposedPointsf;
class __declspec(dllexport) hkIntVector;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/math/vector/hkfourtransposedpointsf.h"

template void hkArrayUtil::construct<hkFourTransposedPointsf>(hkFourTransposedPointsf *, int, hkTrait::TraitBool<1>);
template hkFourTransposedPointsf * hkArrayBase<hkFourTransposedPointsf>::_expandBy(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkFourTransposedPointsf>::_reserve(hkMemoryAllocator &, int);
template hkFourTransposedPointsf * hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::expandBy(int);
template int hkArrayBase<hkFourTransposedPointsf>::getCapacity() const;
