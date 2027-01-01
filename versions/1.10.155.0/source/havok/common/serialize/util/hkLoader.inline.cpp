// The inline functions and templates of headers that the original's compiler wrote out for hkLoader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkSerializeUtil { struct __declspec(dllexport) ErrorDetails; }
namespace hkSerializeUtil { struct __declspec(dllexport) LoadOptions; }

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/util/hkserializeutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/serialize/resource/hkresource.h"
#include "havok/source/common/serialize/util/hkserializeutil.h"

template void hkArrayUtil::construct<hkResource *>(hkResource **, int, hkTrait::TraitBool<1>);
template hkEnum<hkSerializeUtil::ErrorDetails::ErrorID, int>::hkEnum(hkSerializeUtil::ErrorDetails::ErrorID);
template hkResource *& hkArrayBase<hkResource *>::operator[](int);
template hkResult hkArrayBase<hkResource *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkResource *>::_setSize(hkMemoryAllocator &, int);
template int hkArrayBase<hkResource *>::getSize() const;
template void hkArray<hkResource *, hkContainerHeapAllocator>::setSize(int);
