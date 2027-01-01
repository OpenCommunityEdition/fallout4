// The inline functions and templates of headers that the original's compiler wrote out for hkPackfileSectionHeader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/serialize/resource/hkresource.h"

template void hkArrayUtil::construct<hkResource::Export>(hkResource::Export *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkResource::Import>(hkResource::Import *, int, hkTrait::TraitBool<0>);
template hkResource::Export & hkArrayBase<hkResource::Export>::_expandOne(hkMemoryAllocator &);
template hkResource::Import & hkArrayBase<hkResource::Import>::_expandOne(hkMemoryAllocator &);
template hkResource::Export & hkArray<hkResource::Export, hkContainerHeapAllocator>::expandOne();
template hkResource::Import & hkArray<hkResource::Import, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkResource::Export>::getCapacity() const;
template int hkArrayBase<hkResource::Import>::getCapacity() const;
