// The inline functions and templates of headers that the original's compiler wrote out for hkStaticClassNameRegistry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkStaticClassNameRegistry;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/util/hkstaticclassnameregistry.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkClass const ** hkArrayBase<hkClass const *>::_expandBy(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkClass const *>::_reserve(hkMemoryAllocator &, int);
template hkClass const ** hkArray<hkClass const *, hkContainerHeapAllocator>::expandBy(int);
