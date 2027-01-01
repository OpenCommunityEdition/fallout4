// The inline functions and templates of headers that the original's compiler wrote out for hkObjectResource.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkObjectResource;

#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/serialize/resource/hkobjectresource.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/base/reflection/registry/hktypeinforegistry.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/resource/hkobjectresource.h"

template void hkMemoryAllocator::_blockFree<void>(void *, int);
template void hkMemHeapBlockFree<void>(void *, int);
template hkRefPtr<hkTypeInfoRegistry const>::hkRefPtr(hkTypeInfoRegistry const *);
template hkTypeInfoRegistry const * hkRefPtr<hkTypeInfoRegistry const>::operator->() const;
