// The inline functions and templates of headers that the original's compiler wrote out for hkpWorldObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimpleProperty;
class __declspec(dllexport) hkpBroadPhaseHandle;
class __declspec(dllexport) hkpCdBody;
class __declspec(dllexport) hkpTypedBroadPhaseHandle;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/types/properties/hksimpleproperty.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"

template void hkArrayUtil::construct<hkSimpleProperty>(hkSimpleProperty *, int, hkTrait::TraitBool<0>);
template hkArray<hkSimpleProperty, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkSimpleProperty, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkSimpleProperty>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkSimpleProperty>::hkArrayBase();
template hkSimpleProperty & hkArrayBase<hkSimpleProperty>::operator[](int);
template hkSimpleProperty & hkArrayBase<hkSimpleProperty>::_expandOne(hkMemoryAllocator &);
template hkSimpleProperty & hkArray<hkSimpleProperty, hkContainerHeapAllocator>::expandOne();
template void hkArrayBase<hkSimpleProperty>::removeAtAndCopy(int);
