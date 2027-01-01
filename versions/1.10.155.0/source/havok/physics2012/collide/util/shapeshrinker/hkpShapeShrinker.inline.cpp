// The inline functions and templates of headers that the original's compiler wrote out for hkpShapeShrinker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template int hkVector4f::getIndexOfMinComponent<3>() const;
template hkResult hkArrayBase<hkVector4f>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArray<hkVector4f, hkContainerHeapAllocator>::reserveExactly(int);
#endif
